#include "..\..\FileExtractor\FileExtractor.h"
#pragma once
namespace ShadersExtractorComponent {
	class ShaderExtractor : public FileExtractor {
	public:
		ShaderExtractor(std::string filename);
		~ShaderExtractor();

		std::string getVertexShader() const;
		std::string getFragmentShader() const;
		void saveEmpty();
	private:
		std::string vertexShader;
		std::string fragmentShader;
	};
}