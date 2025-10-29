#include "../VertexBuffer/VertexBuffer.h"
#include <GL/glew.h>
#pragma once
namespace OpenGLBases {
	class VertexArray {
	public:
		VertexArray();
		~VertexArray();
		void addVertex(const VertexBuffer& vb) const;
		void bind() const;
		void unbind() const;
	private:
		void addpb() const; //add 3 position buffer
		void addtb() const; //add 2 texture coordinate buffer
		unsigned int id;
	};
}