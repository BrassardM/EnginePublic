#pragma once
#include "../OpenGLBases/Model/Model.h"
#include "../OpenGLBases/FrameBuffer/FrameBuffer.h"
#include "../OpenGLBases/Shader/Shader.h"
#include "../../../Global/CentererGL/CentererGL.h"
#include "../Constants.h"
#pragma once
class FramebufferOverlay {
public:
	FramebufferOverlay(CentererGL& cgl);
	~FramebufferOverlay();

	void create();

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);
	void draw(OpenGLBases::Shader* shader = nullptr);

	void clear();

	OpenGLBases::FrameBuffer* operator*();

private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::FrameBuffer* fbo;
	inline static OpenGLBases::Model* _fullscreen = nullptr;
	CentererGL& _cgl;
};