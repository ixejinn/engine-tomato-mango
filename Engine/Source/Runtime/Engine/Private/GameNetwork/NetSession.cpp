#include "GameNetwork/NetSession.h"
#include "Network/ClientNetwork.h"

#include "GameNetwork/Message/NetMessage.h"
#include "GameNetwork/Message/InputMessage.h"

#include "State/State.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"

namespace tomato
{
	namespace
	{
		// 로컬 시뮬레이션 틱이 진행되지 않을 때 미확인 입력과 ack를 재전송하는 간격
		constexpr std::chrono::milliseconds RESEND_INTERVAL{16};
	}

	GameNetSession::GameNetSession(State* state) : state_(state) {}

	void GameNetSession::BeginMatch(const int64_t startTick)
	{
		for (auto& peer : peers_)
			peer.active = false;

		rollbackTick_ = startTick;
		lastSentTick_ = startTick - 1;
		lastSendTime_ = {};

		if (!network_ || !network_->IsPlaying())
			return;

		const PlayerId myId = network_->GetMyPlayerID();
		const uint8_t playerCnt = std::min(network_->GetPlayerCount(), MAX_MATCH_PLAYERS);

		for (PlayerId id = 0; id < playerCnt; ++id)
		{
			if (id == myId)
				continue;

			auto& peer = peers_[id];
			peer.active = true;
			peer.confirmedTick = startTick - 1;
			peer.confirmedInput = {};
			peer.ackedTick = startTick - 1;
			for (int i = 0; i < ROLLBACK_WINDOW; ++i)
				peer.received[i] = -1;
		}
	}

	void GameNetSession::OnMatchEnded()
	{
		state_ = nullptr;
		for (auto& peer : peers_)
			peer.active = false;
	}

	void GameNetSession::OnInputReceived(const InputCommand& inputCmd)
	{
		//std::cout << "[Recv] from " << int(inputCmd.id) << " ack" << inputCmd.ackTick << " start" << inputCmd.startTick << " count" << inputCmd.count << '\n';
		if (!state_ || inputCmd.id >= MAX_MATCH_PLAYERS)
			return;

		auto& peer = peers_[inputCmd.id];
		if (!peer.active)
			return;

		peer.ackedTick = std::max(peer.ackedTick, inputCmd.ackTick);	// 패킷 순서가 꼬여도 더 큰 ack가 저장됨
		for (int i = 0; i < inputCmd.count; ++i)
			StoreRemoteInput(inputCmd.id, inputCmd.inputs[i]);
	}

	void GameNetSession::PredictRemoteInputs(const int64_t tick)
	{
		if (!state_)
			return;

		for (PlayerId id = 0; id < MAX_MATCH_PLAYERS; ++id)
		{
			const auto& peer = peers_[id];
			if (!peer.active || tick <= peer.confirmedTick || IsReceived(peer, tick))
				continue;

			ActionSnapshot predicted;
			predicted.tick = tick;
			predicted.down = FindLatestReceivedInput(id, tick).down;
			predicted.pressed = InputAction::None;

			state_->SetPlayerInput(tick, predicted, id);
		}
	}

	void GameNetSession::SendLocalInput(const int64_t tick)
	{
		if (!state_ || !network_ || !network_->IsPlaying())
			return;

		// 로컬 시뮬레이션이 진행되지 않는 경우 RESEND_INTERVAL 마다 재전송
		const auto now = std::chrono::steady_clock::now();
		if (tick == lastSentTick_ && now - lastSendTime_ < RESEND_INTERVAL)
			return;

		lastSentTick_ = tick;
		lastSendTime_ = now;

		const PlayerId myId = network_->GetMyPlayerID();
		const auto& myTimeline = state_->GetPlayerInputTimelines()[myId];

		// 각 피어에게 로컬 입력을 보냄
		for (PlayerId id = 0; id < MAX_MATCH_PLAYERS; ++id)
		{
			const auto& peer = peers_[id];
			if (!peer.active)
				continue;

			// 상대가 받지 못한 틱부터 최신 틱까지 (payload 한도 내에서)
			const int64_t start = std::max(peer.ackedTick + 1, tick - MAX_INPUTS_PER_MESSAGE + 1);
			if (start > peer.ackedTick + 1)
			{
				TMT_WARN << "Unacked inputs exceed message capacity (player: " << id
				<< ", acked: " << peer.ackedTick << ", tick: " << tick << ")";
			}

			InputCommand inputCmd;
			inputCmd.ackTick = peer.confirmedTick;
			inputCmd.startTick = start;
			inputCmd.count = 0;
			for (int64_t t = start; t <= tick; ++t)
			{
				const auto& input = myTimeline[t];
				if (input.tick != t)
				{
					TMT_WARN << "Local input missing in timeline (tick: " << t << ")";
					break;
				}

				inputCmd.inputs[inputCmd.count++] = input;
			}
			//std::cout << "[Send] to " << int(id) << " ack " << inputCmd.ackTick << " start " << inputCmd.startTick << " count " << inputCmd.count << '\n';
			network_->SendUDPInputPacket(id, inputCmd);
		}
	}

	int64_t GameNetSession::GetConfirmedTick() const
	{
		int64_t confirmed = std::numeric_limits<int64_t>::max();
		for (const auto& peer : peers_)
		{
			if (peer.active)
				confirmed = std::min(confirmed, peer.confirmedTick);
		}
		return confirmed;
	}

	int64_t GameNetSession::GetConfirmedTick(PlayerId playerId) const
	{
		if (playerId < 0 || peers_.size() <= playerId)
			return -1;

		return peers_[playerId].confirmedTick;
	}

	bool GameNetSession::ShouldStall(const int64_t tick) const
	{
		return tick - GetConfirmedTick() > MAX_ROLLBACK_TICKS;
	}

	void GameNetSession::DebugPrintInputStatus(const int64_t currT) const
	{
		std::cout << "[Stall] tick " << currT << " confirmed " << GetConfirmedTick() << "\n";
		for (PlayerId id = 0; id < MAX_MATCH_PLAYERS; ++id)
		{
			const auto& peer = peers_[id];
			if (!peer.active)
				continue;

			std::cout << " player " << int(id) << " confirmed " << peer.confirmedTick << " | received after: ";
			for (int64_t t = peer.confirmedTick + 1; t <= peer.confirmedTick + ROLLBACK_WINDOW; ++t)
			{
				if (IsReceived(peer, t))
					std::cout << " " << t;
			}
			std::cout << "\n";
		}
	}

	bool GameNetSession::IsPeerInputActive(PlayerId id)
	{
		if (id < 0 || id >= peers_.size())
			return false;

		return peers_[id].active;
	}

	void GameNetSession::StoreRemoteInput(PlayerId id, const ActionSnapshot& input)
	{
		auto& peer = peers_[id];
		const int64_t tick = input.tick;

		// 이미 확정된 입력
		if (tick <= peer.confirmedTick)
			return;

		// ROLLBACK_WINDOW 크기를 넘는 미래 틱의 입력은 확정되지 않은 슬롯을 덮어쓰게 되므로 버림
		if (tick - peer.confirmedTick > ROLLBACK_WINDOW)
		{
			TMT_WARN << "Input too far ahead (player: " << static_cast<int>(id)
				<< ", tick: " << tick
				<< ", confirmed: " << peer.confirmedTick << ")";
			return;
		}

		// 이미 받은 틱의 입력
		if (IsReceived(peer, tick))
			return;

		const auto& stored = state_->GetPlayerInputTimelines()[id][tick];
		const bool mispredicted = (stored.tick == tick)	// 일치하는 경우 이 틱은 예측 입력으로 이미 시뮬레이션 됨
			&& (stored.down != input.down || stored.pressed != input.pressed);

		peer.received[tick] = tick;
		state_->SetPlayerInput(tick, input, id);
		AdvanceConfirmedTick(id);

		// 예측이 틀렸을 때만 롤백 틱 갱신
		if (mispredicted)
			rollbackTick_ = std::min(rollbackTick_, tick);
	}

	void GameNetSession::AdvanceConfirmedTick(const PlayerId id)
	{
		auto& peer = peers_[id];

		int64_t next = peer.confirmedTick + 1;
		while (IsReceived(peer, next))
			++next;

		if (next - 1 == peer.confirmedTick)
			return;

		peer.confirmedTick = next - 1;
		peer.confirmedInput = state_->GetPlayerInputTimelines()[id][peer.confirmedTick];
	}

	ActionSnapshot GameNetSession::FindLatestReceivedInput(const PlayerId id, const int64_t tick) const
	{
		const auto& peer = peers_[id];
		const auto& timeline = state_->GetPlayerInputTimelines()[id];

		// confirmed tick보다 더 후에 도착한 실제 입력이 있으면 그 입력을 반환
		for (int64_t t = tick - 1; t > peer.confirmedTick; --t)
		{
			if (IsReceived(peer, t))
				return timeline[t];
		}
		return peer.confirmedInput;
	}
}
