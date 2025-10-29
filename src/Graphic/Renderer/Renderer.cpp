#include "Renderer.h"
#include "../Files/ImagesExtractor/ImagesExtractor.h"
#include "../Files/ShadersExtractor/ShadersExtractor.h"
#include"../Files/ModelsExtractor/ModelsExtractor.h"
#include <GL/glew.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Constants.h"



#include "OpenGLBases/FrameBuffer/Framebuffer.h"

//debug
#include <iostream>

Renderer::Renderer(CentererGL& _cgl, TextureHandler& tHand, ShaderHandler& sHand, ModelHandler& mHand, FontHandler& fHand) : cgl(_cgl), framebufferoverlay(cgl), gv{ 0.0f,3.0f,-4.0f,0.0f,-3.0f,4.0f }, prevRenderQueue()
{	
	//framebufferoverlay creation
	framebufferoverlay.create();

	//attach components for primative objects
	Mesh::attachComponents(sHand["meshShader"],sHand["meshReflShader"]);
	AnimatedMesh::attachComponents(sHand["animatedMesh"]);
	Background::attachComponents(sHand["background"], mHand["overlayflat"]);
	AnimatedBillboard::attachComponents(sHand["animatedBillboard"], mHand["billboardflat"]);
	InstancedMesh::attachComponents(sHand["instancedMesh"]);
	AnimatedInstancedMesh::attachComponent(sHand["animatedInstanced"]);
	AnimatedOverlay::attachComponents(sHand["animatedOverlay"], mHand["overlayflat"]);
	AnimatedSprite::attachComponents(sHand["animatedSprite"], mHand["overlayflat"]);
	InstancedSprite::attachComponents( sHand["instancedSprite"], mHand["overlayflat"] );
	Text::attachComponents(sHand["letter"], mHand["overlayflat"]);
	Rfl::attachComponents(mHand["billboardflat"], sHand["fbrShader"], mHand["floorflat"], *framebufferoverlay);
	FramebufferOverlay::attachComponents(sHand["frameBufferOverlay"], mHand["overlayflat"]);
	Outline::attachComponents(sHand["outlineShader"], mHand["billboardflat"], *framebufferoverlay);
	Overlay::attachComponents(sHand["overlay"], mHand["billboardflat"], sHand["overlaycolor"]);
	Sprite::attachComponents(sHand["sprite"], mHand["overlayflat"]);
	ColorMesh::attachComponents(sHand["colorMesh"]);
}

Renderer::~Renderer()
{
}

void Renderer::render(RenderQueue* renderQueue)
{
	if (renderQueue != prevRenderQueue) {
		bg.changeBackground(renderQueue->getbgtex());
		gv.changeFogColor(renderQueue->getFogColor());
		gv.changeFogEnd(renderQueue->getFogEnd());
		gv.changeFogStart(renderQueue->getFogStart());
	}
	prevRenderQueue = renderQueue;
	gv.changePos(renderQueue->getCamPosition());
	gv.changeOrientation(renderQueue->getCamOrientation());

	//animated billboard rotation calc
	AnimatedBillboard::calcRot(gv);

	//framebuffer
	framebufferoverlay.clear();
	bg.draw();
	
	renderQueue->draw(gv);

	framebufferoverlay.draw(renderQueue->getfbshader());
	cgl.swapWindow();
}