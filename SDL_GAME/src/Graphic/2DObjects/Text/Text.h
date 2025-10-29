#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Font/Font.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../Constants.h"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

#pragma once
class Text : public WorldObjects { // do not parent
public:
	Text(OpenGLBases::Font* font, std::string text, float x, float y, float scale, glm::vec3 color, float dropDist = 0.0f, glm::vec3 dropColor = {});
	~Text();

	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;
	void changeText(const std::string& text);
	void addText(const std::string& addText);
	void addLetter(char letter);
	void changePos(float x, float y);

	void clearText();

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* fullscreen);

	float getTextLengthOfLastLine() const;
private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Font* _font;
	inline static OpenGLBases::Model* _fullscreen = nullptr;

	glm::vec3 _color;
	glm::vec3 _dropColor;

	std::string _text;

	float _x;
	float _y;

	float _scale;

	float _dropDist;
	void loadText();

	float originx;
	float originy;

	std::vector<glm::vec2> vertexMultipliers;
	std::vector<glm::vec2> vertexPositions;
	std::vector<glm::vec2> texturePositions;
	std::vector<glm::vec2> textureMultipliers;

	unsigned int drawCount;
};