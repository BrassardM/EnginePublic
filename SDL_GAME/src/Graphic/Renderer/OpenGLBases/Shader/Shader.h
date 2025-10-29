#pragma once
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <vector>

namespace OpenGLBases {
	class Shader {
	public:
		Shader(const std::string& vertexShader, const std::string& fragmentShader);
		~Shader();

		void bind() const;
		void unbind() const;
		void setUniform1i(const std::string& name, int value);
		void setUniformMat4f(const std::string& name, const glm::mat4& matrix);
		void setUniform1f(const std::string& name, float value);
		void setUniform3fv(const std::string& name, const std::vector<glm::vec3>& value);
		void setUniform3f(const std::string& name, const glm::vec3& value);
		void setUniform1iv(const std::string& name, unsigned int count, int* value);
		void setUniform2fv(const std::string& name, const std::vector<glm::vec2>& value);
		void setUniform2f(const std::string& name, const glm::vec2& value);
		void setUniform1fv(const std::string& name, unsigned int count, float* value);
		void setUniformMat2fv(const std::string& name, unsigned int count, glm::mat2* value);


	private:
		unsigned int getUniformLocation(const std::string& name);
		unsigned int id;
		std::unordered_map<std::string, unsigned int> cache;
	};
}