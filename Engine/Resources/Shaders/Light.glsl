#define MAX_LIGHTS 20

struct PointLight
{
    vec3 position;
    float range;
    vec3 color;
    float strength;
};

struct SpotlightLight
{
    PointLight light;
    vec3 direction;
    float cosConeAngleInner;
    float cosConeAngleOuter;
};

struct RingLight
{
    PointLight light;
    float radius;
};

layout(std140, binding = 2) uniform Light
{
    PointLight uPointLights[MAX_LIGHTS];
    SpotlightLight uSpotlightLights[MAX_LIGHTS];
    RingLight uRingLights[MAX_LIGHTS];

    int uPointLightCount;
    int uSpotlightLightCount;
    int uRingLightCount;
};