#ifndef MANGO_NETSESSION_H
#define MANGO_NETSESSION_H

#include "Network/NetworkFwd.h"
#include "GameNetwork/GameNetworkFwd.h"
#include "State/StateFwd.h"

namespace tomato
{
	/**
	 * @brief Bridge between ClientNetwork and the game simulation for one match.
	 *
	 * 하나의 매치 동안 ClientNetwork와 게임 시뮬레이션 사이를 잇는다.
	 * - 로컬 입력 송신, 원격 입력 수신
	 * TODO:
	 * - 플레이어별 입력 확정/예측, confirmed tick, 롤백할 틱 계산
	 * - 연결이 끊긴 플레이어의 제거 틱 관리
	 */
	class NetSession
	{
	public:
		NetSession(State* state);

		void OnInputReceived(const InputCommand& inputCmd);

		void SendLocalInput(uint32_t tick);

		void OnMatchEnded() { currentStatePtr_ = nullptr; }

		void SetState(State* newState) { currentStatePtr_ = newState; }
		void SetNetwork(ClientNetwork* network) { network_ = network; }

        void ResetRollbackTick(uint32_t t) { rollbackTick_ = t; }
        int64_t GetRollbackTick() const { return rollbackTick_; }

	private:
		State* currentStatePtr_{ nullptr };
		ClientNetwork* network_{ nullptr };

        int64_t rollbackTick_{0};
	};
}
#endif //MANGO_NETSESSION_H
