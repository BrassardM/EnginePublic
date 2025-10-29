#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 vTexCoord;

uniform float posz;

void main()
{
	gl_Position = vec4(position.x, position.y, posz, 1.0f);
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

uniform vec3 colorI;
uniform float alpha;


void main()
{
	color = vec4(colorI, alpha);
};