#include <vector>
#include <string>
#include "../Renderer/WorldObjects/WorldObjects.h"
#include "../Renderer/GlobalView/GlobalView.h"
#include "../Renderer/OpenGLBases/Shader/Shader.h"
#include "../Renderer/OpenGLBases/Texture/Texture.h"

#pragma once
class RenderQueue {
public:
	RenderQueue(OpenGLBases::Texture* bgtex, std::vector<WorldObjects*> twoobjs = {}, std::vector<WorldObjects*> twodepthobj = {}, glm::vec3 pos = { 0,0,0 }, glm::vec3 ori = { 0,0,1 }, std::vector<WorldObjects*> thrdobjs = {}, std::vector<WorldObjects*> prio = {}, std::vector<WorldObjects*> lateobjs = {}, bool fogEnabled = false, float fogStart = 1.0f, float fogEnd = 0.0f, glm::vec3 fogCol = {0.0f,0.0f,0.0f}, OpenGLBases::Shader* fbshader = nullptr);
	~RenderQueue();

	void draw(const GlobalView& globalview);
	void priorityPush(WorldObjects* torender);
	void push3d(WorldObjects* torender);
	void pushBulk(WorldObjects** objects, int nObjs);
	void push2d(WorldObjects* torender);
	void push2dNoDepth(WorldObjects* torender);
	void latePush(WorldObjects* torender);

	void changeCameraPos(glm::vec3 pos);
	void changeCameraOrientation(glm::vec3 ori);

	OpenGLBases::Texture* getbgtex() const;
	OpenGLBases::Shader* getfbshader() const;

	glm::vec3& getCamPosition();
	glm::vec3& getCamOrientation();

	glm::vec3& getFogColor();

	float getFogStart();
	float getFogEnd();
private:
	std::vector<WorldObjects*> priority;
	std::vector<WorldObjects*> thrd;
	std::vector<WorldObjects*> twodepth;
	std::vector<WorldObjects*> twod;
	std::vector<WorldObjects*> late;

	OpenGLBases::Texture* backgroundtexture;

	glm::vec3 camera_position;
	glm::vec3 camera_orientation;

	glm::vec3 fogColor;
	float start;
	float end;
	bool fogDisabled;

	OpenGLBases::Shader* framebuffershader;
};