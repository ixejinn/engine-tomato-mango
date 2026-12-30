layout(std140, binding = 0) uniform View
{
    mat4 uViewProj;
    mat4 uView;
    mat4 uProjection;
    vec4 uLightDir;
};