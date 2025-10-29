#include <SDL3\SDL.h>
#include "..\..\Debug\Errors\RendererError\RendererError.h"
#include "OpenGLBases/IndexBuffer/IndexBuffer.h"
#include "GlobalView/GlobalView.h"
#include "../Handlers/TextureHandler/TextureHandler.h"
#include "../Handlers/ShaderHandler/ShaderHandler.h"
#include "../Handlers/ModelHandler/ModelHandler.h"
#include "../Handlers/FontHandler/FontHandler.h"
#include "../Global/CentererGL/CentererGL.h"

#include "Background/Background.h"

#include "../2DObjects/AnimatedSprite/AnimatedSprite.h"
#include "../2DObjects/InstancedSprite/InstancedSprite.h"
#include "../2DObjects/Text/Text.h"
#include "../2DObjects/Overlay/Overlay.h"
#include "../2DObjects/Sprite/Sprite.h"
#include "../2DObjects/AnimatedOverlay/AnimatedOverlay.h"

#include "../3DObjects/AnimatedBillboard/AnimatedBillboard.h"
#include "../3DObjects/AnimatedInstancedMesh/AnimatedInstancedMesh.h"
#include "../3DObjects/AnimatedMesh/AnimatedMesh.h"
#include "../3DObjects/InstancedMesh/InstancedMesh.h"
#include "../3DObjects/Mesh/Mesh.h"
#include "../3DObjects/Rfl/Rfl.h"
#include "../3DObjects/Outline/Outline.h"
#include "../3DObjects/ColorMesh/ColorMesh.h"

#include "ParentWorldObject/ParentWorldObject.h"

#include "FramebufferOverlay/FramebufferOverlay.h"
#include "../RenderQueue/RenderQueue.h"


#pragma once
class Renderer {
public:
	Renderer(CentererGL& _cgl, TextureHandler& _tHand, ShaderHandler& _sHand, ModelHandler& _mHand, FontHandler& _fHand);
	~Renderer();

	void render(RenderQueue* renderQueue);
private:
	CentererGL& cgl;

	FramebufferOverlay framebufferoverlay;

	RenderQueue* prevRenderQueue;
	
	Background bg;
	GlobalView gv;	
};