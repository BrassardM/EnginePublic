#include "../Mesh/Mesh.h"
#include "../../Renderer/OpenGLBases/Framebuffer/Framebuffer.h"
#pragma once
class Outline : public WorldObjects {
public:
	Outline(std::vector<Mesh*> mesh, glm::vec3 outlineColor,float outlineAlpha);
	~Outline();

	void changeOutlineColor(glm::vec3 outlineColor);
	void changeOutlineAlpha(float outlineAlpha);

	void draw(const GlobalView& globalView, const glm::mat4& ext = {1.0f}) override;

	static void attachComponents(OpenGLBases::Shader* outlineshader, OpenGLBases::Model* fullscreen, OpenGLBases::FrameBuffer* mainFrameBuffer);
private:
	std::vector<Mesh*> _mesh;

	OpenGLBases::FrameBuffer _fb;
	
	glm::vec3 _outlineColor;
	float _outlineAlpha;

	inline static OpenGLBases::Shader* _outlineshader;
	inline static OpenGLBases::FrameBuffer* _mainFrameBuffer;
	inline static OpenGLBases::Model* _fullscreen;
};