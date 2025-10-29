#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

$MAX = 0;

out vec2 texPos;
out vec3 worldpos;

uniform mat4 uMVP;

uniform int width;

uniform int cf;

uniform float ratioWidth;
uniform float ratioHeight;

uniform vec3 instancePos[MAX];

uniform vec3 scale;
uniform vec3 pos;

int abc = cf % width;
int def = cf / width;

void main()
{	
	vec4 wpos = vec4(scale.x * (position.x + instancePos[gl_InstanceID].x) + pos.x, scale.y * (position.y + instancePos[gl_InstanceID].y) + pos.y, scale.z * (position.z + instancePos[gl_InstanceID].z) + pos.z, position.w);

	gl_Position = uMVP * wpos;
	vec2 texture = vec2(ratioWidth * (abc + texCoord.x), ratioHeight * (def + texCoord.y));
	texPos = texture;

	worldpos = wpos.xyz;
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 texPos;

uniform sampler2D uTexture;

in vec3 worldpos;

uniform vec3 camPos;

uniform float fEnd;
uniform float fStart;
uniform vec3 fogColor;

float camdist = length(worldpos - camPos);
float range = fEnd - fStart;
float dist = fEnd - camdist;

void main()
{
	float fact = clamp(dist / range, 0.0f, 1.0f);
	vec4 texColor = texture(uTexture, texPos);
	color = mix(vec4(fogColor, 1.0f), texColor, fact);
	if (texColor.a == 0.0f) {
		discard;
	}
};