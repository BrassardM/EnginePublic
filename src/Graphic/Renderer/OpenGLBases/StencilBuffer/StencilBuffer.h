#include <GL/glew.h>
#pragma once
namespace OpenGLBases {
	class StencilBuffer {
	public:
		StencilBuffer();
		~StencilBuffer();

		void modifyBuffer() const;
		void useBuffer() const;
		void useInvertedBuffer() const;
	private:
		inline static bool inUse = false;
	};
}
