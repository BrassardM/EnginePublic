#include <string>
#include <iostream>
#include "ShaderExtractor.h"
#include "..\..\..\Debug\Errors\ShaderReadError\ShaderReadError.h"
#include "..\..\..\Constants.h"

ShadersExtractorComponent::ShaderExtractor::ShaderExtractor(std::string filename) : FileExtractor(filename), vertexShader{}, fragmentShader{}
{
	int shaderVariables[] = SHADERVARIABLES;
	bool isValid = false;
	bool isFragment = false;
	std::list<std::string> raw = read();
	int externalVarNums{};
	for (std::string n : raw) {
		if (n.find("#shader") == 0) {
			if (isValid) {
				throw ShaderReadError("Shader did not terminate properly in " + filename);
			}
			if (n.find("vertex") == 8) {
				isValid = true;
				isFragment = false;
			}
			else if (n.find("fragment") == 8) {
				isValid = true;
				isFragment = true;
			}
			else {
				throw ShaderReadError("No Shader Definition in " + filename);
			}
		}
		else if (isValid) {
			if (n[0] == '$') {
				std::string varname = {};
				bool eq = false;
				std::string indexNo;
				for (char x : n) {
					if (x == '=') {
						eq = true;
					}
					else if (!eq && x != ' ' && x != '$') {
						varname += x;
					}
					else if (x != ' ' && x != ';' && x !='$') {
						indexNo += x;
					}
				}
				int indexLocation = std::stoi(indexNo);
				if (!isFragment) {
					vertexShader += "const int " + varname + " = " + std::to_string(shaderVariables[indexLocation]) + ";\n";
				}
				else {
					fragmentShader += "const int " + varname + " = " + std::to_string(shaderVariables[indexLocation]) + ";\n";
				}
			}
			else if (n[0] == '~' && isFragment) {
				std::string sizeofKernel;
				for (int i = 1; i < n.length(); i++) {
					sizeofKernel += n[i];
				}
				int size = std::stoi(sizeofKernel);
				fragmentShader += "const int kernelSize = " + std::to_string(size * size) + ";\n";
				fragmentShader += "vec2 offsets[" + std::to_string(size * size) + "] = vec2[](";
				for (int i = -(size/2); i < size - (size / 2); i++) {
					for (int j = -(size / 2); j < size - (size / 2); j++) {
						fragmentShader += "vec2(" + std::to_string(i) + ".0f * offsetx, " + std::to_string(j) + ".0f * offsety),";
					}
				}
				fragmentShader.erase(fragmentShader.end()-1);
				fragmentShader += ");";
			}
			else if (isFragment) {
				fragmentShader += n + "\n";
			}
			else {
				vertexShader += n + "\n";
			}

			if (n == "};") {
				isValid = false;
			}
		}
	}
}

ShadersExtractorComponent::ShaderExtractor::~ShaderExtractor()
{
}

std::string ShadersExtractorComponent::ShaderExtractor::getVertexShader() const
{
	return vertexShader;
}

std::string ShadersExtractorComponent::ShaderExtractor::getFragmentShader() const
{
	return fragmentShader;
}

void ShadersExtractorComponent::ShaderExtractor::saveEmpty()
{
}
