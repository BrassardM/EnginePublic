#include "../IndexBuffer/IndexBuffer.h"
#include "../VertexBuffer/VertexBuffer.h"
#include "../VertexArray/VertexArray.h"
#include <vector>
#pragma once
namespace OpenGLBases {
	class Model {
	public:
		Model(std::vector<float> vertices, std::vector<unsigned int> indices);
		~Model();

		void bind() const;
		void unbind() const;

		unsigned int getCount() const;

		void changeVertex(unsigned int index, float x, float y, float z);

	private:
		std::vector<float> _vertices;

		IndexBuffer ibo;
		VertexBuffer vbo;
		VertexArray vao;
	};
}