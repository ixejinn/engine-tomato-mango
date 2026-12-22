#ifndef MANGO_NETTYPES_H
#define MANGO_NETTYPES_H

#include <cstdint>
#include <array>

namespace tomato
{
	using PlayerId = uint8_t;
	using MatchId = uint16_t;
	using RequestId = uint32_t;
	using SessionId = uint32_t;
	using ServerTimeMs = uint32_t;

	enum class NetMode
	{
		NM_Alone,
		NM_Client,
		NM_DedicatedServer
	};

	/// Maximum payload byte size.
	/// IP fragmentation을 피하기 위해 MTU 미만으로 제한.
	inline constexpr uint16_t MaxPacketSize{ 1024 };
	inline constexpr uint16_t MatchServerPort{ 7777 };
	inline constexpr uint16_t GameUdpPort{ 9001 };

	/// Raw byte buffer for network
	using RawBuffer = std::array<uint8_t, MaxPacketSize>;
}

#endif // !MANGO_NETTYPES_H
