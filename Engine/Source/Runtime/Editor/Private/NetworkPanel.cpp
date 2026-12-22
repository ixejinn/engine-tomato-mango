#include "NetworkPanel.h"

#include "Services/Window.h"
#include "Engine/Engine.h"

#include "GLFW/glfw3.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Event/EventDispatcher.h"
#include "Network/NetworkEvents.h"
#include <iostream>
namespace tomato
{
	NetworkPanel::NetworkPanel(float width, float height, float x, float y) : EditorPanel(width, height, x, y)
	{
		EventDispatcher::Frame().Connect<Event::OnShowNetworkHUD, &NetworkPanel::OnSetOpen>(*this);
		open_ = false;
	}

	void NetworkPanel::Draw(EditorContext& eCtx)
	{
		ImGui::SetNextWindowPos(ImVec2(posX_, ImGui::GetFrameHeight()), ImGuiCond_Once, ImVec2(0.f, 0.f));
		ImGui::SetNextWindowSize(ImVec2(width_, height_), ImGuiCond_Once);
		if (ImGui::Begin("Network", &open_, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove))
		{
			if (!client && !server)
				DrawNetworkModeButton(eCtx);
			else if (client && server)
				DrawHostModeButton(eCtx);
			else if (client && !server)
				DrawClientModeButton(eCtx);
			else if (!client && server)
				DrawServerModeButton(eCtx);
		}
		ImGui::End();
	}

	void NetworkPanel::OnSetOpen(const Event::OnShowNetworkHUD& event)
	{
		open_ = event.open;
	}

	void NetworkPanel::DrawNetworkModeButton(EditorContext& eCtx)
	{
		static char buf[128] = "localhost"; // 127.0.0.1
		if (ImGui::Button("LAN Host (Server + Client)", ImVec2(200, 20)))
		{
			client = true;
			server = true;
			EventDispatcher::Frame().Enqueue(Event::SetServerAddressRequest{ buf, MatchServerPort });
			EventDispatcher::Frame().Enqueue(Event::NetworkModeRequest{ client, server }); // { client, server }
		}

		if (ImGui::Button("LAN Client", ImVec2(80, 20)))
		{
			client = true;
			EventDispatcher::Frame().Enqueue(Event::SetServerAddressRequest{ buf, MatchServerPort });
			EventDispatcher::Frame().Enqueue(Event::NetworkModeRequest{ client, false });
		}
		ImGui::SameLine();
		ImGui::SetNextItemWidth(112);
		ImGui::InputText("##localhost", buf, IM_COUNTOF(buf));

		if (ImGui::Button("LAN Match Server Only", ImVec2(200, 20)))
		{
			server = true;
			EventDispatcher::Frame().Enqueue(Event::NetworkModeRequest{ false, server });
		}
	}
	void NetworkPanel::DrawClientModeButton(EditorContext& eCtx)
	{
		// @TODO : show address
		ImGui::Text("Client: address ="); ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", eCtx.engine_->Network().GetServerAddress().c_str());
		ImGui::SameLine();

		ImGui::Text("port ="); ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%d", eCtx.engine_->Network().GetServerPort());

		ImGui::Text("Server Connect ="); ImGui::SameLine();
		std::string state = "";
		state = eCtx.engine_->Network().IsServerConnected() ? "true" : "false";
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", state.c_str());

		if (ImGui::Button("Stop Client", ImVec2(200, 20)))
		{
			client = false;
			EventDispatcher::Frame().Enqueue(Event::NetworkModeRequest{ client, false });
		}
	}
	void NetworkPanel::DrawServerModeButton(EditorContext& eCtx)
	{
		const auto& hostIP = eCtx.engine_->Network().GetHostIP();
		ImGui::Text("Server: address ="); ImGui::SameLine();
		if (hostIP)
			ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", hostIP->c_str());
		ImGui::SameLine();
		ImGui::Text(" port ="); ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%d", eCtx.engine_->Network().GetServerPort());

		if (ImGui::Button("Stop Server", ImVec2(200, 20)))
		{
			server = false;
			EventDispatcher::Frame().Enqueue(Event::NetworkModeRequest{ false, server });
		}
	}
	void NetworkPanel::DrawHostModeButton(EditorContext& eCtx)
	{
		const auto& hostIP = eCtx.engine_->Network().GetHostIP();
		ImGui::Text("Server: address =");
		ImGui::SameLine();
		if (hostIP)
			ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", hostIP->c_str());
		
		ImGui::SameLine();
		ImGui::Text("port ="); ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%d", eCtx.engine_->Network().GetServerPort());

		ImGui::Text("Client:");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", eCtx.engine_->Network().GetServerAddress().c_str());

		ImGui::Text("Server Connect ="); ImGui::SameLine();
		std::string state = "";
		state = eCtx.engine_->Network().IsServerConnected() ? "true" : "false";
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", state.c_str());

		if (ImGui::Button("Stop", ImVec2(200, 20)))
		{
			client = false;
			server = false;
			EventDispatcher::Frame().Enqueue(Event::NetworkModeRequest{ client, server });
		}
	}
}
