#ifndef MANGO_NETSESSION_H
#define MANGO_NETSESSION_H

#include <array>
#include <cstdint>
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

		/**
		 * 새로운 매치 시작 전 각 원격 플레이어의 상태를 초기화
		 * @param startTick 매치에서 시뮬레이션 시작할 틱
		 */
		void BeginMatch(int64_t startTick);
		void OnMatchEnded();

		void OnInputReceived(const InputCommand& inputCmd);

		void SendLocalInput(int64_t tick);

		void SetState(State* newState) { currentStatePtr_ = newState; }
		void SetNetwork(ClientNetwork* network) { network_ = network; }

        void ResetRollbackTick(int64_t t) { rollbackTick_ = t; }
        int64_t GetRollbackTick() const { return rollbackTick_; }

		/**
		 * 모든 원격 플레이어의 입력을 빠짐없이 받은 가장 마지막 틱(최대 틱).
		 * 이 틱 이하로는 롤백이 일어나지 않는다.
		 * @return 원격 플레이어가 없으면 INT64_MAX
		 */
		int64_t GetConfirmedTick() const;

	private:
		/// 원격 플레이어 한 명에 대한 입력 수신 상태
		struct PeerInputStatus
		{
			bool active{false};
			/// 연속 수신 마지막 틱
			int64_t confirmedTick{-1};
			/// 수신 여부 확인용 (received[t] == t 이면 t틱의 입력 수신 완료)
			Timeline<int64_t> received;
		};

		/// PeerInputStatus의 received를 참고하여 confirmedTick를 연속 수신된 곳까지 전진
		static void AdvanceConfirmedTick(PeerInputStatus& peer);

		std::array<PeerInputStatus, MAX_MATCH_PLAYERS> peers_;

		State* currentStatePtr_{ nullptr };
		ClientNetwork* network_{ nullptr };

        int64_t rollbackTick_{0};
	};
}
#endif //MANGO_NETSESSION_H
