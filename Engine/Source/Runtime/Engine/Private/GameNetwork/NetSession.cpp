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
			return;

		auto& peer = peers_[inputCmd.id];
		if (!peer.active)
			return;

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
		if (peer.received[tick] == tick)
			return;

		peer.received[tick] = tick;
		currentStatePtr_->SetPlayerInput(tick, inputCmd.snapshot, inputCmd.id);
		AdvanceConfirmedTick(peer);

		rollbackTick_ = std::min(rollbackTick_, tick);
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

	void NetSession::AdvanceConfirmedTick(PeerInputStatus& peer)
	{
		int64_t next = peer.confirmedTick + 1;
		while (peer.received[next] == next)
			++next;
		peer.confirmedTick = next - 1;
	}
}
