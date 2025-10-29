#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 texPos;

void main()
{
	gl_Position = vec4(position.x, position.y, -1.0f, 1.0f);
	texPos = vec2(1.0f-texCoord.x, texCoord.y);
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 texPos;

uniform sampler2D uTexture;

$RESX = 3;
$RESY = 4;

const float resolutionX = float(RESX);
const float resolutionY = float(RESY);
const float offsetx = 1.0f / resolutionX;
const float offsety = 1.0f / resolutionY;

uniform vec3 outlineColor;
uniform float outlineAlpha;

~3

void main()
{
	color = texture(uTexture, texPos);
	if (color.w != 1.0f) {
		for (int i = 0; i < kernelSize; i++) {
			if (texture(uTexture, texPos + offsets[i]).w == 1.0f) {
				color = vec4(outlineColor, outlineAlpha);
				break;
			}
		}
	}
	if (color.a == 0.0f) {
		discard;
	}
};