#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../../Constants.h"
#pragma once

class GlobalView {
public:
	GlobalView(float x, float y, float z, float cox, float coy, float coz);
	~GlobalView();

	void changePos(glm::vec3 pos);
	void changeOrientation(glm::vec3 orientation);

	void changeFogColor(const glm::vec3& fog);
	void changeFogStart(float start);
	void changeFogEnd(float end);

	glm::vec3 getEyePos() const;
	glm::vec3 getOrientation() const;

	glm::mat4 operator*() const;
	glm::mat4 ortho() const;

	glm::vec3 getFogColor() const;
	float getFogStart() const;
	float getFogEnd() const;
private:
	glm::vec3 cameraPos;
	glm::vec3 cameraOrientation;

	float fov; //degrees
	float near;
	float far;

	glm::mat4 proj;
	glm::mat4 view;
	glm::mat4 orthoView;
	glm::mat4 globalView;

	glm::vec3 fogColor;
	float fogStart;
	float fogEnd;
};