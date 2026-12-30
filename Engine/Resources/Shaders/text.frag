#version 450 core

in vec2 vTexCoord;
in vec4 vColor;

out vec4 FragColor;

uniform sampler2D text;

void main()
{   
	//color = vec4(1.0, 0.0, 0.0, 1.0);
    float sampled = texture(text, vTexCoord).r;
    FragColor = vec4(vColor.rgb, sampled * vColor.a);
}