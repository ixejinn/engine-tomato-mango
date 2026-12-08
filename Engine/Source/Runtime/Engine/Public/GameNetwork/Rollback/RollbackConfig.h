#ifndef MANGO_ROLLBACKCONFIG_H
#define MANGO_ROLLBACKCONFIG_H

namespace tomato
{
    /// 롤백 후 한 번에 재시뮬레이션할 수 있는 최대 틱 수
    /// 현재 틱과 confirmed tick의 차가 MAX_ROLLBACK_TICKS를 넘으면 로컬 시뮬레이션을 멈추고 원격 입력을 기다림
    inline constexpr int MAX_ROLLBACK_TICKS{16};    // (60틱 기준 약 0.27초)

    /// 입력 타임라인이 보존하는 틱 수
    /// 과거 방향으로 MAX_ROLLBACK_TICKS와 미래 방향으로 앞서 도착하는 원격 입력을 함께 저장할 수 있는 크기여야 함
    /// @note Must be a power of 2, as this value is used as the RingArray size.
    inline constexpr int ROLLBACK_WINDOW{64};

    static_assert(ROLLBACK_WINDOW >= 2 * MAX_ROLLBACK_TICKS,
        "ROLLBACK_WINDOW must cover both past rollback range and early-arriving remote inputs");
}

#endif //MANGO_ROLLBACKCONFIG_H