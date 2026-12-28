#version 450 core

in vec2 vTexCoord;

out vec4 FragColor;

uniform sampler2D tex;
uniform vec4 uColor;

void main()
{   
	//color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	FragColor = texture(tex, vTexCoord) * uColor;
}