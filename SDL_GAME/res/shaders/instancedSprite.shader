#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

$MAX = 1;

out vec2 texPos;

uniform mat4 proj;

uniform vec2 instancePos[MAX];

uniform mat2 rotations[MAX];

uniform float scale[MAX];
uniform float textureRatio;

uniform float layer;

void main()
{
	vec2 pos = (rotations[gl_InstanceID] * vec2((textureRatio * position.x * scale[gl_InstanceID]), (position.y * scale[gl_InstanceID]))) + instancePos[gl_InstanceID];
	gl_Position = proj * vec4(pos.x, pos.y, layer, 1.0f);
	texPos = texCoord;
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