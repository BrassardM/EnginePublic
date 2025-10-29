#include "../Shader/Shader.h"
#include <GL/glew.h>
#include "../Constants.h"
#pragma once
namespace OpenGLBases {
	class FrameBuffer {
	public:
		FrameBuffer(int textureWidth = RESOLUTIONX, int textureHeight = RESOLUTIONY);
		~FrameBuffer();

		void bind();
		void unbind() const;

		void bindDraw() const;
		void bindRead() const;

		void clear();

		void copyDepth(FrameBuffer& _fb);

		void activateTexture(Shader* shader, int slot = 0);
		void deactivateTexture();
		
		unsigned int getTextureHeight() const;
		unsigned int getTextureWidth() const;

	private:
		unsigned int _id;
		unsigned int _colorid;
		unsigned int _dsid;

		unsigned int _textureWidth;
		unsigned int _textureHeight;
	};
}