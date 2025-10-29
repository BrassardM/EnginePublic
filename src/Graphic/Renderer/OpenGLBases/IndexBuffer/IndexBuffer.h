#pragma once
namespace OpenGLBases {
	class IndexBuffer {
	public:
		IndexBuffer(unsigned int* data, unsigned int count);
		~IndexBuffer();

		void bind() const;
		void unbind() const;

		unsigned int getCount() const;
	private:
		unsigned int id;
		unsigned int count;
	};
}
