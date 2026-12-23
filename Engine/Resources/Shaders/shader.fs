#version 450 core
#define MAX_SHADOWS 40

out vec4 FragColor;

in vec3 vPosition;
in vec3 vNormal;
in vec2 vTexCoord;

layout(std140, binding = 0) uniform View
{
    mat4 uViewProj;
    mat4 uView;
    mat4 uProjection;
    vec4 uLightPos;
};

struct BlobShadowInfo
{
    vec3 footPos;
    float radius;
};
layout(std140, binding = 1) uniform BlobShadow
{
    BlobShadowInfo shadows[MAX_SHADOWS];
    int count;
};

uniform sampler2D uTexture;
uniform vec4 uColor;

void main()
{
	float amb = 0.2;

	vec3 n = normalize(vNormal);
	vec3 l = normalize(uLightPos.xyz - vPosition);
	//float diff = max(dot(n, l), 0.0);						// Lambert
	float diff = clamp(dot(n, l) * 0.5 + 0.5, 0.0, 1.0);	// Half Lambert

	vec4 texColor = texture(uTexture, vTexCoord) * uColor;
	vec3 ambient = amb * texColor.rgb;
	vec3 diffuse = diff * texColor.rgb;

	float maxShadow = 0.0;
	for (int i = 0; i < count; ++i)
	{
	    vec3 d = vPosition - shadows[i].footPos;

	    // 그림자 주인의 발보다 위에 있는 프래그먼트에는 그림자를 그리지 않음
	    if (d.y > 0.01)
	        continue;

        // 높이에 따라 크기와 진하기 결정
        const float FadeOutEndHeight = 12.0; // (그림자 반지름의 배수)
        const float MinSizeScale    = 0.0;
        const float MinHeightFade = 0.5;
        float h = -d.y / shadows[i].radius;  // 반지름을 기준으로 상대적으로 적용
        float k = clamp(h / FadeOutEndHeight, 0.0, 1.0);

        float sizeScale  = mix(1.0, MinSizeScale, k);  // 높을수록 그림자가 작아짐
        float heightFade = mix(1.0, MinHeightFade, k); // 높을수록 연해짐

	    // 그림자 범위와 모양
	    float r = length(d.xz) / (shadows[i].radius * sizeScale);
	    if (r > 1.0)
	        continue;

        // 각도
        const float CutoffUpDot = 0.2;
        const float FullUpDot   = 0.6;
        float a = smoothstep(CutoffUpDot, FullUpDot, n.y);

	    // 최종 그림자 값 결정
	    const float EdgeFadeStart  = 0.9;
	    const float ShadowStrength = 0.7;
        float shadow = 1.0;
        shadow *= heightFade;
        shadow *= (1.0 - smoothstep(EdgeFadeStart, 1.0, r));
        shadow *= a;
        shadow *= ShadowStrength;

	    maxShadow = max(maxShadow, shadow);
	}
	
	FragColor = vec4((ambient + diffuse) * (1.0 - maxShadow), texColor.a);
}