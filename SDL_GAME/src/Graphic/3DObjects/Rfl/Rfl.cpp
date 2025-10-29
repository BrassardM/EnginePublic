#include "Rfl.h"

Rfl::Rfl(std::vector<OpenGLBases::Texture*> textures, std::vector<std::vector<glm::vec2>> positions, float x, float y, float z, float scale, std::vector<Mesh*> reflectedMeshes, std::vector<AnimatedBillboard*> reflectedBillboards) : _textures(textures), _positions(positions), _y(y), _reflectedMeshes(reflectedMeshes), reflectionMatrix{1.0f}, _reflectedBillboards(reflectedBillboards)
{
	reflectionMatrix = glm::translate(reflectionMatrix, { 0,_y, 0 });
	reflectionMatrix = glm::scale(reflectionMatrix, { 1,-1, 1 });
	reflectionMatrix = glm::translate(reflectionMatrix, { 0,-_y, 0 });

	for (unsigned int i{}; i < textures.size(); i++) {
		std::vector <glm::vec3> instancePos;
		for (glm::vec2 pos : positions[i]) {
			instancePos.push_back({ pos.x, 0, pos.y });
		}
		InstancedMesh* im = new InstancedMesh(x,y,z,scale, 1.0f, scale, textures[i], _model, instancePos);
		im->enable();
		_floorMeshes.push_back(im);
	}
}

Rfl::~Rfl()
{
	for (InstancedMesh* im : _floorMeshes) {
		delete im;
	}
}

void Rfl::addReflectionMesh(Mesh* mesh)
{
	_reflectedMeshes.push_back(mesh);
}

void Rfl::addReflectionBillboard(AnimatedBillboard* ab)
{
	_reflectedBillboards.push_back(ab);
}

void Rfl::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	reflectionFB.clear();
	reflectionFB.bind();

	for (Mesh* m : _reflectedMeshes) {
		m->reflect(globalView, reflectionMatrix, _y);
	}
	for (AnimatedBillboard* ab : _reflectedBillboards) {
		ab->reflect(globalView, _y);
	}

	_mainFramebuffer->bind();


	OpenGLBases::StencilBuffer stencil;
	
	//draw floor
	stencil.modifyBuffer();
	for (InstancedMesh* im : _floorMeshes) {
		im->draw(globalView);
	}
	stencil.useBuffer();

	reflectionFB.activateTexture(_fbrShader);
	_fullscreen->bind();
	_fbrShader->bind();
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);

	glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);

	glEnable(GL_DEPTH_TEST);
	glDepthMask(GL_TRUE);
	_fbrShader->unbind();
	_fullscreen->unbind();
	reflectionFB.deactivateTexture();
}

void Rfl::attachComponents(OpenGLBases::Model* fullscreen, OpenGLBases::Shader* fbrShader, OpenGLBases::Model* model, OpenGLBases::FrameBuffer* mainFramebuffer)
{
	_fullscreen = fullscreen;
	_fbrShader = fbrShader;
	_model = model;
	_mainFramebuffer = mainFramebuffer;
}
