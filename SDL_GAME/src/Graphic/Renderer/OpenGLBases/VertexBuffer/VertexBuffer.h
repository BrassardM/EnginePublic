#include <vector>
#pragma once
namespace OpenGLBases {
	class VertexBuffer {
	public:
		VertexBuffer(const float* data, unsigned int count); // count of attributes (x,y,z,t1,t2) = 5
		~VertexBuffer();

		void bind() const;
		void unbind() const;

		void resetBuffer(const float* data, unsigned int count);
	private:
		unsigned int id;
	};
}
