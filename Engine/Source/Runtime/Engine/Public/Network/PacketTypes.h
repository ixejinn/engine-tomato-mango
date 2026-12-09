#ifndef MANGO_PACKET_TYPES_H
#define MANGO_PACKET_TYPES_H

#include <vector>
#include "Network/NetworkFwd.h"
#include "Network/NetTypes.h"
#include "Network/SocketAddress.h"

namespace tomato
{
	enum class SendPolicy
	{
		Unicast,
		Broadcast
	};

	////////////////////////////////////////// UDP //////////////////////////////////////////
	struct Packet
	{
		RawBuffer* buffer{ nullptr };
		std::size_t size;
		SocketAddress addr;

		Packet() = default;
		Packet(RawBuffer* bufPtr, std::size_t size, SocketAddress addr)
			: buffer(bufPtr), size(size), addr(addr) {
		}
	};

	enum class UDPPacketType : uint16_t
	{
		HELLO,
		WELCOME,

		INPUT,

		COUNT
	};


	////////////////////////////////////////// TCP //////////////////////////////////////////
	struct TCPPacket
	{
		std::vector<uint8_t> buffer;
		SessionId sessionId;

		explicit TCPPacket(std::size_t size, SessionId client)
			: buffer(size), sessionId(client) {
		}

		//Not allow to copy, only move
		TCPPacket(const TCPPacket&) = delete;
		TCPPacket& operator= (const TCPPacket&) = delete;

		TCPPacket(TCPPacket&&) = default;
		TCPPacket& operator=(TCPPacket&&) = default;

		size_t size() const { return buffer.size(); }
	};
	using TCPPacketPtr = std::unique_ptr<TCPPacket>;

	enum class TCPPacketType : uint16_t
	{
		/* 게임 전: 매치 과정 중 필요한 패킷 */
		MATCH_REQUEST,
		MATCH_CANCEL,
		MATCH_CANCEL_SUCCESS,
		MATCH_CANCEL_FAILED,
		MATCH_INTRO,
		TIME_SYNC_REQ,
		TIME_SYNC_RES,
		MATCH_INTRO_SUCCESS,
		MATCH_INTRO_FAILED,
		MATCH_START,

		/* 게임 중: 매치 관리에 필요한 패킷 */
		GAME_END,
		MATCH_LEAVE,
		MATCH_PEER_STATUS,
		MATCH_PEER_TICK_REPORT,
		MATCH_PEER_TICK_SYNC,

		/* recv 스레드 -> 메인 스레드용 이벤트 (네트워크로 오가지 않음) */
		SESSION_DISCONNECTED,

		COUNT
	};

#pragma pack(push, 1)
	struct TCPHeader
	{
		uint16_t size; // Total packet size (include header)
		TCPPacketType type; // Packet type (ex: 1 = MatchRequest, 2 = MatchCancel...)
	};
#pragma pack(pop)
}

#endif // !MANGO_PACKET_TYPES_H
