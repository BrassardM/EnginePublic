#include "Outline.h"

Outline::Outline(std::vector<Mesh*> mesh, glm::vec3 outlineColor, float outlineAlpha) : _mesh(mesh), _fb(), _outlineColor(outlineColor), _outlineAlpha(outlineAlpha)
{
	_mainFrameBuffer->copyDepth(_fb);
}

Outline::~Outline()
{
}

void Outline::changeOutlineColor(glm::vec3 outlineColor)
{
	_outlineColor = outlineColor;
}

void Outline::changeOutlineAlpha(float outlineAlpha)
{
	_outlineAlpha = outlineAlpha;
}

void Outline::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_fb.clear();
	_fb.bind();
	_mainFrameBuffer->copyDepth(_fb);
	_fb.bind();

	for (Mesh* mesh : _mesh) {
		mesh->draw(globalView, ext);
	}
	_fb.copyDepth(*_mainFrameBuffer);
	_mainFrameBuffer->bind();

	_fb.activateTexture(_outlineshader);
	_fullscreen->bind();
	_outlineshader->setUniform3f("outlineColor", _outlineColor);
	_outlineshader->setUniform1f("outlineAlpha", _outlineAlpha);
	_outlineshader->bind();
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);

	glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);

	glEnable(GL_DEPTH_TEST);
	glDepthMask(GL_TRUE);
	_outlineshader->unbind();
	_fullscreen->unbind();
	_fb.deactivateTexture();
}

void Outline::attachComponents(OpenGLBases::Shader* outlineshader, OpenGLBases::Model* fullscreen, OpenGLBases::FrameBuffer* mainFrameBuffer)
{
	_outlineshader = outlineshader;
	_fullscreen = fullscreen;
	_mainFrameBuffer = mainFrameBuffer;
}
