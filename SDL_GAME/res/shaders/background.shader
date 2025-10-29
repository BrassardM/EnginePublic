#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 vTexCoord;

void main()
{
	gl_Position = vec4(position.x, position.y, 1.0f, 1.0f);
	vTexCoord = texCoord;
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 vTexCoord;

uniform sampler2D uTexture;

void main()
{
	vec4 texColor = texture(uTexture, vTexCoord);
	color = texColor;
	if (color.a == 0.0f) {
		discard;
	}
};