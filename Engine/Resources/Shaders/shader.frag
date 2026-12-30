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
#include "Light.glsl"

uniform sampler2D uTexture;
uniform vec4 uColor;

void main()
{
	vec4 texColor = texture(uTexture, vTexCoord) * uColor;

#ifdef UNLIT
	FragColor = texColor;	// 조명, 그림자 효과 없이 색만 출력 (for 광원)
#else // UNLIT
	vec3 n = normalize(vNormal);
	vec3 l = uLightDir.xyz; // 이미 정규화된 벡터
	//float diff = max(dot(n, l), 0.0);						// Lambert
	float diff = clamp(dot(n, l) * 0.5 + 0.5, 0.0, 1.0);	// Half Lambert

	float amb = 0.2;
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
	
	vec3 color = ambient + diffuse * (1.0 - maxShadow);

	for (int i = 0; i < uPointLightCount; ++i)
	{
		vec3 toLight = uPointLights[i].position - vPosition;
		float distance = length(toLight);
		if (distance >= uPointLights[i].range)
		    continue;

		float NdotL = max(dot(n, toLight / distance), 0.0);
		float t = 1.0 - distance / uPointLights[i].range;
		float decay = t * t;

		color += texColor.rgb * uPointLights[i].color * uPointLights[i].strength * NdotL * decay;
	}

	for (int i = 0; i < uSpotlightLightCount; ++i)
	{
		vec3 toLight = uSpotlightLights[i].light.position - vPosition;
		float distance = length(toLight);
		if (distance >= uSpotlightLights[i].light.range)
		    continue;

		float cosTheta = dot(-toLight / distance, uSpotlightLights[i].direction);
		if (cosTheta < uSpotlightLights[i].cosConeAngleOuter)
		    continue;

		float NdotL = max(dot(n, toLight / distance), 0.0);
		float t = 1.0 - distance / uSpotlightLights[i].light.range;
		float decay = t * t;

		float strength = uSpotlightLights[i].light.strength
		* smoothstep(uSpotlightLights[i].cosConeAngleOuter, uSpotlightLights[i].cosConeAngleInner, cosTheta);

		color += texColor.rgb * uSpotlightLights[i].light.color * strength * NdotL * decay;
	}

	for (int i = 0; i < uRingLightCount; ++i)
	{
		vec2 toFragXZ = vPosition.xz - uRingLights[i].light.position.xz;
		if (length(toFragXZ) < 0.001)
		    continue;

		vec2 toFragXZNorm = normalize(toFragXZ);
		vec3 ringPos = uRingLights[i].light.position + vec3(toFragXZNorm.x, 0, toFragXZNorm.y) * uRingLights[i].radius;

		vec3 toLight = ringPos - vPosition;
		float distance = length(toLight);
		if (distance >= uRingLights[i].light.range)
		    continue;

		float NdotL = max(dot(n, toLight / distance), 0.0);
		float t = 1.0 - distance / uRingLights[i].light.range;
		float decay = t * t;

		color += texColor.rgb * uRingLights[i].light.color * uRingLights[i].light.strength * NdotL * decay;
	}

	FragColor = vec4(color, texColor.a);
#endif // UNLIT
}