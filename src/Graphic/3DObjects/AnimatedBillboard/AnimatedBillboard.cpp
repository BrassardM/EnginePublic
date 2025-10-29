#include "AnimatedBillboard.h"

AnimatedBillboard::AnimatedBillboard(float x, float y, float z, float sx, float sy, float sz, OpenGLBases::Texture* texture, int fw, int fh) : pos{ x,y,z }, scale{ sx,sy,sz }, positionMat(1.0f), scaleMat(1.0f), _texture(texture), frameX(0), frameY(0), framewidthratio{1.0f/(float)fw}, frameheightratio{ 1.0f / (float)fh }, framewidth{ fw }, textureRatio{(framewidthratio*(float)texture->getWidth())/ (frameheightratio*(float)texture->getHeight()) }, overlayCol{1.0f,1.0f,1.0f}
{
	positionMat = glm::translate({ 1.0f }, pos);
	scaleMat = glm::scale({ 1.0f }, scale);
	modelMat = positionMat * scaleMat;
}

AnimatedBillboard::~AnimatedBillboard()
{
}

void AnimatedBillboard::updatePos(float x, float y, float z)
{
	if (pos.x != x || pos.y != y || pos.z != z) {
		pos = { x,y,z };
		positionMat = glm::translate({ 1.0f }, pos);
		modelMat = positionMat * scaleMat;
	}
}

void AnimatedBillboard::updateScale(float sx, float sy, float sz)
{
	if (scale.x != sx || scale.x != sy || scale.x != sz) {
		scale = { sx,sy,sz };
		scaleMat = glm::scale({ 1.0f }, scale);
		modelMat = positionMat * scaleMat;
	}
}

void AnimatedBillboard::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniform1f("ratioWidth", framewidthratio);
	_shader->setUniform1f("ratioHeight", frameheightratio);
	_shader->setUniform1f("textureRatio", textureRatio);

	
	_shader->setUniformMat4f("uMVP", *globalView * ext);
	_shader->setUniformMat4f("modelMat", modelMat * rotationYZ);

	_shader->setUniform1i("frameX", frameX);
	_shader->setUniform1i("frameY", frameY);

	_shader->setUniform1f("fEnd", globalView.getFogEnd());
	_shader->setUniform1f("fStart", globalView.getFogStart());
	_shader->setUniform3f("fogColor", globalView.getFogColor());
	_shader->setUniform3f("camPos", globalView.getEyePos());
	_shader->setUniform3f("ocol", overlayCol);
	
	_model->bind();
	_texture->activate(_shader);
	_shader->bind();

	glDrawElements(GL_TRIANGLES, _model->getCount(), GL_UNSIGNED_INT, nullptr);

	_shader->unbind();
	_texture->unbind();
	_model->bind();
}

void AnimatedBillboard::reflect(const GlobalView& globalView, float y)
{
	_shader->setUniform1f("ratioWidth", framewidthratio);
	_shader->setUniform1f("ratioHeight", frameheightratio);
	_shader->setUniform1f("textureRatio", textureRatio);

	//handle rotation
	glm::vec3 refFromView = globalView.getOrientation();
	float distanceR = glm::sqrt(refFromView.x * refFromView.x + refFromView.z * refFromView.z);

	glm::vec3 reflpos = glm::vec3(-scale.x*refFromView.x/ distanceR + REFLECTIONSPRITEOFFSETX, 2 * y + REFLECTIONSPRITEOFFSETY, -scale.z*refFromView.z/distanceR + REFLECTIONSPRITEOFFSETZ);
	glm::mat4 translation = glm::translate({ 1.0f }, reflpos);

	_shader->setUniformMat4f("uMVP", *globalView * translation * reflMat);
	_shader->setUniformMat4f("modelMat", modelMat * rotationYZ * reflRot);

	_shader->setUniform1i("frameX", frameX);
	_shader->setUniform1i("frameY", frameY);
	_shader->setUniform3f("ocol", overlayCol);

	_model->bind();
	_texture->activate(_shader);
	_shader->bind();

	glDrawElements(GL_TRIANGLES, _model->getCount(), GL_UNSIGNED_INT, nullptr);

	_shader->unbind();
	_texture->unbind();
	_model->bind();
}

void AnimatedBillboard::changeTexture(OpenGLBases::Texture* texture)
{
	_texture = texture;
}

void AnimatedBillboard::changeFrame(int frame)
{
	frameX = frame % framewidth;
	frameY = frame / framewidth;
}

void AnimatedBillboard::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	_shader = shader;
	_model = model;
}

void AnimatedBillboard::calcRot(const GlobalView& globalView)
{
	glm::vec3 dirFromView = globalView.getOrientation();
	float distanceR = glm::sqrt(dirFromView.x * dirFromView.x + dirFromView.z * dirFromView.z);

	float theta = glm::atan(dirFromView.x, dirFromView.z);
	float phi = glm::atan(-dirFromView.y, distanceR);

	glm::mat4 rotationY = glm::rotate(glm::mat4{ 1.0f }, theta, { 0,1,0 });
	rotationYZ = glm::rotate(rotationY, phi, { 1,0,0 });
}

void AnimatedBillboard::resetOverlay()
{
	overlayCol = { 1.0f,1.0f,1.0f };
}

void AnimatedBillboard::changeOverlayCol(const glm::vec3& oCol)
{
	overlayCol = oCol;
}
