#ifndef ENVIRONMENTTYPE_H
#define ENVIRONMENTTYPE_H

/*
* 환경 종류
* 1. Normal: 영향을 미치는 요소가 아무 것도 없는 일반적인 설정
* 2. IceAge: 바닥 마찰력이 감소, 미끄러짐
* 3. UnderWater: 중력이 약화되어 점프에 영향
* 4. Typhoon: 특정 방향으로 바람이 불어 플레이어의 이동 방향에 영향
* 5. Blackout: 화면이 까맣게 변함.
*	- 주기적 암전: 짧은 시간 시야를 회복
*	- 실루엣 모드: 실루엣만 보이게 함
* 6. Lightning: 맵의 랜덤한 위치에 번개 예고 후 번개 생성. 번개에 맞은 플레이어는 디버프(둔화, 기절 등)
* 7. Rainbow: 유일한 긍정적인 환경. 점수 및 아이템 2배
*/

enum class EnvironmentType : uint8_t
{
	Normal,
	IceAge,
	UnderWater,
	Typhoon,
	Blackout,
	Lightning,
	Rainbow,

	COUNT
};

#endif // !ENVIRONMENTTYPE_H
