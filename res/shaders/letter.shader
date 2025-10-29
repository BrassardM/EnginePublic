#shader vertex
#version 330 core

$MAX = 2;

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 vTexCoord;

uniform mat4 uMVP;

uniform float dropDist;

uniform vec2 vertexPositions[MAX];
uniform vec2 vertexMultipliers[MAX];

uniform vec2 texturePositions[MAX];
uniform vec2 textureMultipliers[MAX];

void main()
{
	gl_Position = uMVP * vec4((vertexMultipliers[gl_InstanceID].x * (position.x*0.5f+0.5f)) + vertexPositions[gl_InstanceID].x + 0.5f*dropDist, (vertexMultipliers[gl_InstanceID].y * (position.y + 1.0f)/2.0f) + vertexPositions[gl_InstanceID].y - dropDist, 1.0f, 1.0f);
	vTexCoord = vec2(texturePositions[gl_InstanceID].x + textureMultipliers[gl_InstanceID].x*texCoord.x, texturePositions[gl_InstanceID].y + textureMultipliers[gl_InstanceID].y*texCoord.y);
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 vTexCoord;

$BSIZE = 5;

uniform sampler2D uTexture;
uniform vec3 textColor;

void main()
{
	color = vec4(textColor, texelFetch(uTexture, ivec2(vTexCoord.x*BSIZE, vTexCoord.y * BSIZE), 0).r);
	if (color.a == 0.0f) {
		discard;
	}
};