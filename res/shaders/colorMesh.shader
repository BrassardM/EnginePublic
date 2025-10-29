#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec3 worldpos;

uniform mat4 uMVP;
uniform mat4 modelMat;

void main()
{
	vec4 wpos = modelMat * position;
	gl_Position = uMVP * wpos;
	worldpos = wpos.xyz;
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec3 worldpos;
uniform vec3 camPos;
uniform float fEnd;
uniform float fStart;
uniform vec3 fogColor;

float camdist = length(worldpos - camPos);
float range = fEnd - fStart;
float dist = fEnd - camdist;

uniform vec3 flatColor;
uniform float alpha;

void main()
{
	float fact = clamp(dist / range, 0.0f, 1.0f);
	vec4 texColor = vec4(flatColor.x, flatColor.y, flatColor.z,alpha);
	color = mix(vec4(fogColor, 1.0f), texColor, fact);
	if (texColor.a == 0.0f) {
		discard;
	}
};