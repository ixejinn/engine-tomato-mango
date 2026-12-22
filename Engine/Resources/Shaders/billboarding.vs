#version 450 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;

out vec2 vTexCoord;

layout(std140, binding = 0) uniform View
{
    mat4 uViewProj;
    mat4 uView;
    mat4 uProjection;
    vec4 uLightPos;
};
uniform mat4 uModel;

void main()
{
    // CameraTransformSystem.cpp 참고
    vec3 camRight = vec3(uView[0][0], uView[1][0], uView[2][0]);
    vec3 camUp    = vec3(uView[0][1], uView[1][1], uView[2][1]);

    vec3 localPos = aPos.x * camRight + aPos.y * camUp;

	vec4 position = uModel * vec4(localPos, 1.0);
    gl_Position = uViewProj * position;

	vTexCoord = aTexCoord;
}