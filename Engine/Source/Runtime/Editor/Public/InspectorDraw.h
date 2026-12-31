#ifndef MANGO_INSPECTORDRAW_H
#define MANGO_INSPECTORDRAW_H

#include <glm/vec3.hpp>
#include <filesystem>
#include <entt/fwd.hpp>
#include "ECS/Forward/ComponentFwd.h"

namespace tomato
{
	struct EditorContext;

	bool DrawCameraInspector(EditorContext&, entt::registry&, CameraComponent&);
	bool DrawInputChannelInspector(EditorContext&, entt::registry&, PlayerControlledComponent&);
	bool DrawTransformInspector(EditorContext&, entt::registry&, TransformComponent&);
	bool DrawMovementInspector(EditorContext&, entt::registry&, MovementComponent&);
	bool DrawVelocityInspector(EditorContext&, entt::registry&, VelocityComponent&);
	bool DrawFrictionInspector(EditorContext&, entt::registry&, FrictionComponent&);
	bool DrawSurfaceInspector(EditorContext&, entt::registry&, SurfaceComponent&);
	bool DrawColliderInspector(EditorContext&, entt::registry&, ColliderComponent&);
	bool DrawRenderInspector(EditorContext&, entt::registry&, RenderComponent&);
	bool DrawStencilInspector(EditorContext&, entt::registry&, StencilComponent&);
	bool DrawHierarchyInspector(EditorContext&, entt::registry&, HierarchyComponent&);
	bool DrawInputFieldInspector(EditorContext&, entt::registry&, InputFieldComponent&);
	bool DrawUIInspector(EditorContext&, entt::registry&, UIComponent&);
	bool DrawCanvasInspector(EditorContext&, entt::registry&, CanvasComponent&);
	bool DrawRectTransformInspector(EditorContext&, entt::registry&, RectTransformComponent&);
	bool DrawTextInspector(EditorContext&, entt::registry&, TextComponent&);
	bool DrawTargetInspector(EditorContext&, entt::registry&, TargetComponent&);
	bool DrawSelectableInspector(EditorContext&, entt::registry&, SelectableComponent&);
	bool DrawParticleInspector(EditorContext&, entt::registry&, ParticleEmitterComponent&);
	bool DrawBlobShadowInspector(EditorContext&, entt::registry&, BlobShadowComponent&);
	bool DrawLightInspector(EditorContext&, entt::registry&, LightComponent&);
	bool DrawDirectionalLightInspector(EditorContext&, entt::registry&, DirectionalLightComponent&);
	
	std::filesystem::path DrawLoadResourceButton(const char* title, const char* filter, const std::filesystem::path& initDir);
	bool DrawVec3Control(const char* label, float* vec, float min = 0.f, float max = 0.f, int flags = 0);
}

#endif // MANGO_INSPECTORDRAW_H
