#include "GameNetwork/NetSession.h"
#include "Network/ClientNetwork.h"

#include "GameNetwork/Message/NetMessage.h"
#include "GameNetwork/Message/InputMessage.h"

#include "State/State.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"

namespace tomato
{
	NetSession::NetSession(State* state) : currentStatePtr_(state) {}

	void NetSession::BeginMatch(const int64_t startTick)
	{
		for (auto& peer : peers_)
			peer.active = false;

		rollbackTick_ = startTick;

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
			for (int i = 0; i < ROLLBACK_WINDOW; ++i)
				peer.received[i] = -1;
		}
	}

	void NetSession::OnMatchEnded()
	{
		currentStatePtr_ = nullptr;
		for (auto& peer : peers_)
			peer.active = false;
	}

	void NetSession::OnInputReceived(const InputCommand& inputCmd)
	{
		if (!currentStatePtr_ || inputCmd.id >= MAX_MATCH_PLAYERS)
		{
			std::cout << "[Drop] no state or bad id " << int(inputCmd.id) << "\n";
			return;
		}

		auto& peer = peers_[inputCmd.id];
		if (!peer.active)
		{
			std::cout << "[Drop] inactive peer " << int(inputCmd.id) << " tick " << inputCmd.snapshot.tick << "\n";
			return;
		}

		const int64_t tick = inputCmd.snapshot.tick;
		// 이미 확정된 입력
		if (tick <= peer.confirmedTick)
			return;

		// ROLLBACK_WINDOW 크기를 넘는 미래 틱의 입력은 확정되지 않은 슬롯을 덮어쓰게 되므로 버림
		if (tick - peer.confirmedTick > ROLLBACK_WINDOW)
		{
			TMT_WARN << "Input too far ahead (player: " << static_cast<int>(inputCmd.id)
				<< ", tick: " << tick
				<< ", confirmed: " << peer.confirmedTick << ")";
			return;
		}

		// 이미 받은 틱의 입력
		if (IsReceived(peer, tick))
			return;

		const auto& stored = currentStatePtr_->GetPlayerInputTimelines()[inputCmd.id][tick];
		const bool mispredicted = (stored.tick == tick)	// 일치하는 경우 이 틱은 예측 입력으로 이미 시뮬레이션 됨
			&& (stored.down != inputCmd.snapshot.down || stored.pressed != inputCmd.snapshot.pressed);

		peer.received[tick] = tick;
		currentStatePtr_->SetPlayerInput(tick, inputCmd.snapshot, inputCmd.id);
		AdvanceConfirmedTick(inputCmd.id);

		// 예측이 틀렸을 때만 롤백 틱 갱신
		if (mispredicted)
			rollbackTick_ = std::min(rollbackTick_, tick);
	}

	void NetSession::PredictRemoteInputs(const int64_t tick)
	{
		if (!currentStatePtr_)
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

			currentStatePtr_->SetPlayerInput(tick, predicted, id);
		}
	}

	void NetSession::SendLocalInput(int64_t tick)
	{
		if (!currentStatePtr_ || !network_ || !network_->IsPlaying())
			return;

		PlayerId myId = network_->GetMyPlayerID();
		auto currInput = currentStatePtr_->GetPlayerInputTimelines()[myId][tick];

		InputCommand inputCmd{myId, currInput};

		if(currInput.tick == tick)
			network_->SendUDPInputPacket(inputCmd);
	}

	int64_t NetSession::GetConfirmedTick() const
	{
		int64_t confirmed = std::numeric_limits<int64_t>::max();
		for (const auto& peer : peers_)
		{
			if (peer.active)
				confirmed = std::min(confirmed, peer.confirmedTick);
		}
		return confirmed;
	}

	bool NetSession::ShouldStall(const int64_t tick) const
	{
		return tick - GetConfirmedTick() > MAX_ROLLBACK_TICKS;
	}

	void NetSession::DebugPrintInputStatus(const int64_t currT) const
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

	void NetSession::AdvanceConfirmedTick(const PlayerId id)
	{
		auto& peer = peers_[id];

		int64_t next = peer.confirmedTick + 1;
		while (IsReceived(peer, next))
			++next;

		if (next - 1 == peer.confirmedTick)
			return;

		peer.confirmedTick = next - 1;
		peer.confirmedInput = currentStatePtr_->GetPlayerInputTimelines()[id][peer.confirmedTick];
	}

	ActionSnapshot NetSession::FindLatestReceivedInput(const PlayerId id, const int64_t tick) const
	{
		const auto& peer = peers_[id];
		const auto& timeline = currentStatePtr_->GetPlayerInputTimelines()[id];

		// confirmed tick보다 더 후에 도착한 실제 입력이 있으면 그 입력을 반환
		for (int64_t t = tick - 1; t > peer.confirmedTick; --t)
		{
			if (IsReceived(peer, t))
				return timeline[t];
		}
		return peer.confirmedInput;
	}
}
