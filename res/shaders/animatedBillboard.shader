#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 texPos;
out vec3 worldpos;

uniform mat4 uMVP;
uniform mat4 modelMat;

uniform float ratioWidth;
uniform float ratioHeight;

uniform int frameX;
uniform int frameY;

uniform float textureRatio;

void main()
{
	vec4 wpos = modelMat * vec4(textureRatio * position.x, position.y, position.z, position.w);
	gl_Position = uMVP * wpos;
	texPos = vec2(ratioWidth * (frameX + texCoord.x), ratioHeight * (frameY + texCoord.y));
	worldpos = wpos.xyz;
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 texPos;

uniform sampler2D uTexture;

in vec3 worldpos;

uniform vec3 ocol;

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
	texColor = vec4(ocol * texColor.xyz, texColor.a);
	color = mix(vec4(fogColor, 1.0f), texColor, fact);
	if (texColor.a == 0.0f) {
		discard;
	}
};