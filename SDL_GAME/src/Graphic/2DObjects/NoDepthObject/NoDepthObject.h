#pragma once
#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

class NoDepthObject : public WorldObjects {
public:
	NoDepthObject(WorldObjects* wo);

	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;
private:
	WorldObjects* _wo;
};