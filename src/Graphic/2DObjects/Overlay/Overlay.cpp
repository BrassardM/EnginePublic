#include "Overlay.h"

Overlay::Overlay(OpenGLBases::Texture* texture, float z, float alpha) : _texture(texture), _color({ 0.0f,0.0f,0.0f }), col{ false }, _alpha(alpha), _z(z)
{
}

Overlay::Overlay(glm::vec3 color, float z, float alpha) : _texture(nullptr), _color(color), col{ true }, _alpha(alpha), _z(z)
{
}

Overlay::~Overlay()
{
}

void Overlay::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model, OpenGLBases::Shader* colorshader)
{
	_shader = shader;
	_fullscreen = model;
	_colorshader = colorshader;
}

void Overlay::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	if (col) {
		_colorshader->setUniform1f("posz", _z);
		_colorshader->setUniform3f("colorI", _color);
		_colorshader->setUniform1f("alpha", _alpha);
		_fullscreen->bind();
		_colorshader->bind();

		glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);

		_colorshader->unbind();
		_fullscreen->unbind();
	}
	else {
		_shader->setUniform1f("posz", _z);
		_shader->setUniform1f("alpha", _alpha);
		_fullscreen->bind();
		_texture->activate(_shader);
		_shader->bind();

		glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);

		_shader->unbind();
		_fullscreen->unbind();
		_texture->unbind();
	}
}

void Overlay::changeAlpha(const float& alpha)
{
	_alpha = alpha;
}
