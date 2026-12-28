#define MAX_SHADOWS 40

struct BlobShadowInfo
{
    vec3 footPos;
    float radius;
};
layout(std140, binding = 1) uniform BlobShadow
{
    BlobShadowInfo uShadows[MAX_SHADOWS];
    int uShadowCount;
};