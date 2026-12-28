#ifndef MANGO_UIPREFAB_H
#define MANGO_UIPREFAB_H

#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include <string>
#include "Resource/Render/Texture.h"
#include "Resource/Render/Font.h"
#include "ECS/Components/UI.h"

namespace tomato::UIPrefab
{
	entt::entity CreateBaseUIEntity(
		entt::registry& reg,
		const std::string& name,
		entt::entity canvas = entt::null,
		UIType type = UIType::Default
	);

	entt::entity CreateCanvas(entt::registry& reg, RenderMode mode = RenderMode::ScreenOverlay);

	entt::entity CreateButton(
		entt::registry& reg,
		std::string	text = "Button",
		glm::vec2 size = {100.f, 100.f},
		glm::vec2		pos = {0.f, 0.f},
		entt::entity canvas = entt::null
	);

	entt::entity CreateText(
		entt::registry& reg,
		entt::entity canvas = entt::null,
		glm::vec2		pos = { 0.f, 0.f },
		std::string		inText = "Text",
		glm::vec4		color = { 1.f, 1.f, 1.f, 1.f },
		float			size = 12.f,
		//const char*		fontName = Font::defaultFontPath
		const std::filesystem::path&		fontName = Font::DefaultFontPath
	);

	entt::entity CreateTextInputField(
		entt::registry& reg,
		glm::vec2 size,
		glm::vec2 pos,
		entt::entity canvas
	);

	entt::entity CreateImage(
		entt::registry& reg,
		entt::entity canvas = entt::null,
		//const char*		textureName = Texture::PrimitiveName,
		const std::filesystem::path& textureName = Texture::PrimitiveName,
		glm::vec2		pos = { 0.f, 0.f },
		glm::vec2		size = { 0.f, 0.f }
	);

	entt::entity GetCanvas(entt::registry& reg, RenderMode mode = RenderMode::ScreenOverlay);

}

#endif // !MANGO_UIPREFAB_H
