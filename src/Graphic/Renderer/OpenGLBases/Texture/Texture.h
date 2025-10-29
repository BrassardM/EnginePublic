#include "../Shader/Shader.h"
#pragma once
namespace OpenGLBases {
	class Texture {
	public:
		Texture(unsigned char* data, int width, int height);
		~Texture();

		void bind() const;
		void activate(OpenGLBases::Shader* sh, int slot = 0) const;
		void unbind() const;

		int getWidth() const;
		int getHeight() const;
	private:
		unsigned int id;
		int _width;
		int _height;
	};
}