#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 vTexCoord;

uniform float posz;
uniform float scale;

uniform float locationX;
uniform float locationY;

uniform float textureRatio;

uniform mat4 proj;

void main()
{
	gl_Position = proj * vec4((position.x * scale) + locationX, (position.y * textureRatio * scale) + locationY, posz, 1.0f);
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