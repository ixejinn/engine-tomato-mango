#version 450 core
layout(location = 0) in vec3 aPos;

out vec3 vTexDir;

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
    mat4 viewProj = uProjection * mat4(mat3(uView));    // 카메라 이동 X, 회전만 반영
	vec4 position = viewProj * uModel * vec4(aPos, 1.0);
    gl_Position = position.xyww;

	vTexDir = aPos;
}