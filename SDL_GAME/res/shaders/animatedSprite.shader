#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 texPos;

uniform mat4 proj;

uniform float ratioWidth;
uniform float ratioHeight;

uniform int frameX;
uniform int frameY;

uniform float locationX;
uniform float locationY;

uniform float scale;
uniform float textureRatio;

uniform float layer;

void main()
{
	gl_Position = proj * vec4((textureRatio * position.x * scale) + locationX, (position.y * scale) + locationY, layer, 1.0f);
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