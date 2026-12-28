#include "Network/NetworkRuntime.h"
#include <WS2tcpip.h>

namespace tomato
{
	void NetworkRuntime::EnableClient(State* currentState)
	{
		client_ = std::make_unique<ClientRole>();
		client_->Network().SetName(playerName_);
		client_->GameNet().SetState(currentState);
		client_->Start();

		EnsureConnected(); // 실패해도 클라이언트 모드 유지, 매치 요청 시 다시 서버 연결 시도
	}

	void NetworkRuntime::EnableServer()
	{
		auto server = std::make_unique<ServerRole>();
		if (!server->Start())
		{
			std::cout << "Can not start server. Is the port already in use?\n";
			return;
		}
		server_ = std::move(server);
		hostIP_ = SocketUtil::GetLocalIPv4();
	}

	void NetworkRuntime::ApplyPending(State* currentState)
	{
		if (!currentState) return;

		// 끌 때: 클라이언트 -> 서버, 켤 때: 서버 -> 클라이언트
		if (pendingClient_ && !*pendingClient_)
		{
			pendingClient_.reset();
			if (client_)
			{
				DisableClient();
				netMode_ = NetMode::NM_Alone;
				std::cout << "Disable Client applied.\n";
			}
		}
		
		if (pendingServer_)
		{
			const bool enable = *pendingServer_;
			pendingServer_.reset(); // 중복 방지
			
			if (enable && !server_)
			{
				EnableServer();
				netMode_ = NetMode::NM_DedicatedServer;
				std::cout << "Enable Server applied\n";
			}
			else if (!enable && server_)
			{
				DisableServer();
				netMode_ = NetMode::NM_Alone;
				std::cout << "Disable Server applied\n";
			}
		}

		if (pendingClient_ && *pendingClient_)
		{
			pendingClient_.reset();
			if (!client_)
			{
				EnableClient(currentState);
				netMode_ = NetMode::NM_Client;
				std::cout << "Enable Client applied\n";
			}
		}
	}

	PlayerId NetworkRuntime::GetMyPlayerID()
	{
		return client_ ? client_->Network().GetMyPlayerID() : 0;
	}

	void NetworkRuntime::ProcessOutgoingMessages(Tick tick)
	{
		if (!client_) return;
		if (client_->Network().IsPlaying())
			client_->GameNet().SendLocalInput(tick);
	}

	void NetworkRuntime::OnStateChanged(State* state, SimContext& simCtx)
	{
		if (!client_) return;
		client_->GameNet().SetState(state);
		client_->GameNet().BeginMatch(simCtx.tick);
		client_->Rollback().Capture(simCtx);
	}

	bool NetworkRuntime::ShouldRollback(Tick currT, Tick& outLateT)
	{
		if (!client_) return false; // alone 모드일 때

		auto lateT = client_->GameNet().GetRollbackTick();
		if (currT > lateT)
		{
			if (currT - lateT < RollbackWindow)
			{
				std::cout << "Rollback len " << (currT - lateT) << "\n";
				// std::cout << "       Rollback " << lateT << "~" << currT << "\n";
				outLateT = lateT;
				return true;
			}
			else
			{
				TMT_ERR << "Rollback out of window (from: " << lateT << ", current: " << currT << ")";
				return false;
			}
		}

		return false;
	}

	void NetworkRuntime::CaptureSnapshot(SimContext& ctx)
	{
		if (!client_) return;
		client_->Rollback().Capture(ctx);
	}

	void NetworkRuntime::RollBack(SimContext& ctx)
	{
		if (!client_) return;
		client_->Rollback().Rollback(ctx);
	}

	bool NetworkRuntime::EnsureConnected()
	{
		if (!client_) return false;

		auto& net = client_->Network();
		if (net.IsConnected())
			return true;

		std::string ip = serverIP_;
		if (ip == "localhost")
			ip = "127.0.0.1";

		in_addr tmp{};
		if (inet_pton(AF_INET, ip.c_str(), &tmp) != 1) // IP 형식 확인
		{
			std::cout << "Invalid server IP: " << ip << '\n';
			return false;
		}

		SocketAddress addr{ ip.c_str(), serverPort_ };
		if (!net.ConnectToServer(addr))
		{
			std::cout << "Can not Connect Server. Please check if the server is active and try again.\n";
			return false;
		}

		return true;
	}
	void NetworkRuntime::SetServerAddress(std::string ip, uint16_t port)
	{
		serverIP_ = std::move(ip);
		serverPort_ = port;
	}

	bool NetworkRuntime::SetPlayerName(const std::string& name)
	{
		// 앞뒤 공백 제거
		const auto b = name.find_first_not_of(" \t\r\n");

		// 빈 이름
		if (b == std::string::npos)
			return false;

		std::string trimmed = name.substr(b, name.find_last_not_of(" \t\r\n") - b + 1);

		if (trimmed.size() > MAX_PLAYER_NAME_LEN)
			return false;

		// 매칭 중이면 거부
		if (client_ && !client_->Network().SetName(trimmed))
			return false;                                            

		playerName_ = std::move(trimmed);

		return true;
	}
}
