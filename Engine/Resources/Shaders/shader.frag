#version 450 core

// fragment color
out vec4 FragColor;

// varying
in vec3 vPosition;
in vec3 vNormal;
in vec2 vTexCoord;

// uniform
#include "View.glsl"
#include "BlobShadow.glsl"

uniform sampler2D uTexture;
uniform vec4 uColor;

void main()
{
	float amb = 0.2;

	vec3 n = normalize(vNormal);
	vec3 l = uLightDir.xyz; // 이미 정규화된 벡터
	//float diff = max(dot(n, l), 0.0);						// Lambert
	float diff = clamp(dot(n, l) * 0.5 + 0.5, 0.0, 1.0);	// Half Lambert

	vec4 texColor = texture(uTexture, vTexCoord) * uColor;
	vec3 ambient = amb * texColor.rgb;
	vec3 diffuse = diff * texColor.rgb;

	float maxShadow = 0.0;
	for (int i = 0; i < uShadowCount; ++i)
	{
	    vec3 d = vPosition - uShadows[i].footPos;

	    // 그림자 주인의 발보다 위에 있는 프래그먼트에는 그림자를 그리지 않음
	    if (d.y > 0.01)
	        continue;

        // 높이에 따라 크기와 진하기 결정
        const float FadeOutEndHeight = 12.0; // (그림자 반지름의 배수)
        const float MinSizeScale     = 0.0;
        const float MinHeightFade    = 0.5;
        float h = -d.y / uShadows[i].radius;  // 반지름을 기준으로 상대적으로 적용
        float k = clamp(h / FadeOutEndHeight, 0.0, 1.0);

        float sizeScale  = mix(1.0, MinSizeScale, k);  // 높을수록 그림자가 작아짐
        float heightFade = mix(1.0, MinHeightFade, k); // 높을수록 연해짐

	    // 그림자 범위와 모양
	    float r = length(d.xz) / (uShadows[i].radius * sizeScale);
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
	
	FragColor = vec4(ambient + diffuse * (1.0 - maxShadow), texColor.a);
}