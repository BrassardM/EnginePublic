#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 texPos;

uniform float ratioWidth;
uniform float ratioHeight;

uniform int frameX;
uniform int frameY;

void main()
{
	gl_Position = vec4(position.x, position.y, -1.0f, 1.0f);
	texPos = vec2(ratioWidth * (frameX + texCoord.x), ratioHeight * (frameY + texCoord.y));
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 texPos;

uniform sampler2D uTexture;

void main()
{
	vec4 texColor = texture(uTexture, texPos);
	color = texColor;
	if (color.a == 0.0f) {
		discard;
	}
};