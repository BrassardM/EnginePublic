#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 texPos;

void main()
{
	gl_Position = vec4(position.x, position.y, 1.0f, 1.0f);
	texPos = texCoord;
};

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 texPos;

uniform sampler2D uTexture;

float warp = 0.75; // simulate curvature of CRT monitor
float scan = 0.75; // simulate darkness between scanlines

float redOffset   =  0.0019;
float greenOffset =  0.0016;
float blueOffset  = -0.0016;

float sizeLines = 400;
void main()
{
    // squared distance from center
    vec2 uv = texPos;
    vec2 dc = abs(0.5-uv);
    dc *= dc;
    
    // warp the fragment coordinates
    uv.x -= 0.5; uv.x *= 1.0+(dc.y*(0.3*warp)); uv.x += 0.5;
    uv.y -= 0.5; uv.y *= 1.0+(dc.x*(0.4*warp)); uv.y += 0.5;

    // sample inside boundaries, otherwise set to black
    if (uv.y > 1.0 || uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0)
        color = vec4(0.0,0.0,0.0,1.0);
    else
    	{
        // determine if we are drawing in a scanline
        float apply = pow(abs(sin(texPos.y * sizeLines)),10)*scan;

        // sample the texture
        color.r  = texture(uTexture, texPos + (texPos * vec2(redOffset))).r;
        color.g  = texture(uTexture, texPos + (texPos * vec2(greenOffset))).g;
        color.b = texture(uTexture, texPos + (texPos * vec2(blueOffset ))).b;
        color = vec4(mix(color.rgb,vec3(0.0),apply),1.0);

    }
};