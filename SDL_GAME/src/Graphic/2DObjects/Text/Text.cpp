#include "Text.h"
#include <iostream>

Text::Text(OpenGLBases::Font* font, std::string text, float x, float y, float scale, glm::vec3 color, float dropDist, glm::vec3 dropColor) : _font(font), _x(x), _y(y),  _scale(scale * 0.001f), _color(color), _dropColor(dropColor), _dropDist(dropDist), _text(text) {
	loadText();
}

Text::~Text()
{
}

void Text::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniformMat4f("uMVP", gv.ortho() * ext);
	_shader->setUniform2fv("vertexPositions", vertexPositions);
	_shader->setUniform2fv("vertexMultipliers", vertexMultipliers);
	_shader->setUniform2fv("texturePositions", texturePositions);
	_shader->setUniform2fv("textureMultipliers", textureMultipliers);

	_fullscreen->bind();
	_font->activate();

	if (_dropDist != 0.0) {
		_shader->setUniform3f("textColor", _dropColor);
		_shader->setUniform1f("dropDist", _dropDist * _scale);

		_shader->bind();

		glDrawElementsInstanced(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr, drawCount);
	}

	_shader->setUniform3f("textColor", _color);
	_shader->setUniform1f("dropDist", 0.0f);

	_shader->bind();

	glDrawElementsInstanced(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr, drawCount);


	_shader->unbind();
	_font->unbind();
	_fullscreen->unbind();
	
}

void Text::changeText(const std::string& text)
{
	_text = text;
	loadText();
}

void Text::addText(const std::string& addText)
{
	_text += addText;
	float posx;
	float posy;

	for (char c : addText) {
		if (c == '\n') {
			originy -= _scale * (FONTNEWLINEDIFF);
			originx = _x;
		}
		else if (c == ' ') {
			originx += _scale * _font->letter(c).advance;
		}
		else if (c > 32) {
			OpenGLBases::Letter currletter = _font->letter(c);
			posx = originx + currletter.bearingX * _scale;
			posy = originy - (currletter.height - currletter.bearingY) * _scale;


			vertexPositions.push_back({ posx,posy });
			vertexMultipliers.push_back({ _scale * currletter.width, _scale * currletter.height });



			texturePositions.push_back({ currletter.coordX, currletter.coordY });
			textureMultipliers.push_back({ currletter.textureWidth, currletter.textureHeight });
			originx += _scale * _font->letter(c).advance;
			drawCount++;
		}
	}
}

void Text::addLetter(char letter)
{
	_text += letter;
	float posx;
	float posy;

	if (letter == '\n') {
		originy -= _scale * (FONTNEWLINEDIFF);
		originx = _x;
	}
	else if (letter == ' ') {
		originx += _scale * _font->letter(letter).advance;
	}
	else if (letter > 32) {
		OpenGLBases::Letter currletter = _font->letter(letter);
		posx = originx + currletter.bearingX * _scale;
		posy = originy - (currletter.height - currletter.bearingY) * _scale;


		vertexPositions.push_back({ posx,posy });
		vertexMultipliers.push_back({ _scale * currletter.width, _scale * currletter.height });



		texturePositions.push_back({ currletter.coordX, currletter.coordY });
		textureMultipliers.push_back({ currletter.textureWidth, currletter.textureHeight });
		originx += _scale * _font->letter(letter).advance;
		drawCount++;
	}
}

void Text::changePos(float x, float y)
{
	_x = x;
	_y = y;
	loadText();
}

void Text::clearText()
{
	_text = {};

	vertexPositions = {};
	vertexMultipliers = {};
	texturePositions = {};
	textureMultipliers = {};
	drawCount = {};

	originx = _x;
	originy = _y;
}


void Text::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* fullscreen)
{
	_shader = shader;
	_fullscreen = fullscreen;
}

float Text::getTextLengthOfLastLine() const
{
	return vertexPositions[vertexPositions.size()-1].x + vertexMultipliers[vertexMultipliers.size()-1].x - vertexPositions[0].x;
}

void Text::loadText()
{
	vertexPositions = {};
	vertexMultipliers = {};
	texturePositions = {};
	textureMultipliers = {};
	drawCount = {};

	originx = _x;
	originy = _y;

	for (char c : _text) {
		float posx;
		float posy;

		if (c == '\n') {
			originy -= _scale * (FONTNEWLINEDIFF);
			originx = _x;
		}
		else if (c == ' ') {
			originx += _scale * _font->letter(c).advance;
		}
		else if (c > 32) {
			OpenGLBases::Letter currletter = _font->letter(c);
			posx = originx + currletter.bearingX * _scale;
			posy = originy - (currletter.height - currletter.bearingY) * _scale;
			vertexPositions.push_back({ posx,posy });
			vertexMultipliers.push_back({ _scale * currletter.width, _scale * currletter.height });
			texturePositions.push_back({ currletter.coordX, currletter.coordY });
			textureMultipliers.push_back({ currletter.textureWidth, currletter.textureHeight });
			originx += _scale * _font->letter(c).advance;
			drawCount++;
		}
	}
}