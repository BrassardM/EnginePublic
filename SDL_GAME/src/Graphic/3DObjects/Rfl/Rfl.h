#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../../Renderer/OpenGLBases/StencilBuffer/StencilBuffer.h"
#include "../../Renderer/OpenGLBases/FrameBuffer/FrameBuffer.h"

#include <vector>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../Mesh/Mesh.h"
#include "../InstancedMesh/InstancedMesh.h"
#include "../AnimatedBillboard/AnimatedBillboard.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"


#pragma once
class Rfl : public WorldObjects { // do not parent
public:
	Rfl(std::vector<OpenGLBases::Texture*> textures, std::vector<std::vector<glm::vec2>> positions, float x, float y, float z, float scale , std::vector<Mesh*> reflectedMeshes = {}, std::vector<AnimatedBillboard*> reflectedBillboards = {});
	~Rfl();

	void addReflectionMesh(Mesh* mesh); // must be unparented
	void addReflectionBillboard(AnimatedBillboard* ab); // must be unparented

	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;

	static void attachComponents(OpenGLBases::Model* fullscreen, OpenGLBases::Shader* fbrShader, OpenGLBases::Model* model, OpenGLBases::FrameBuffer* mainFramebuffer);
private:
	glm::vec3 _position;

	glm::vec2 _bottomLeft;
	glm::vec2 _topRight;
	float _y;

	std::vector<InstancedMesh*> _floorMeshes;
	std::vector<Mesh*> _reflectedMeshes;
	std::vector<AnimatedBillboard*> _reflectedBillboards;

	glm::mat4 reflectionMatrix;

	std::vector<OpenGLBases::Texture*> _textures;
	std::vector<std::vector<glm::vec2>> _positions;

	OpenGLBases::FrameBuffer reflectionFB;
	inline static OpenGLBases::FrameBuffer* _mainFramebuffer = nullptr;

	inline static OpenGLBases::Model* _fullscreen = nullptr;
	inline static OpenGLBases::Shader* _fbrShader = nullptr;

	inline static OpenGLBases::Model* _model = nullptr;	
};