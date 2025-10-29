#include "../../FileExtractor/FileExtractor.h"
#include <vector>
#include <unordered_map>
#pragma once
namespace ModelsExtractorComponent {
	class ModelExtractor : public FileExtractor {
	public:
		ModelExtractor(std::string filename);
		~ModelExtractor();

		std::vector<float> getVertices() const;
		std::vector<unsigned int> getIndices() const;

	private:
		enum coord { x, y, z };
		enum texCoord {t1,t2};

		struct Position {
			float x;
			float y;
			float z;
		};
		std::vector<Position> positionData;
		struct TextureCoords {
			float t1;
			float t2;
		};
		std::vector<TextureCoords> textureData;

		struct Exists {
			bool exists = false;
			unsigned int index = 0;
		};

		std::unordered_map<std::string, Exists> existMap;

		std::vector<float> vertices;
		std::vector<unsigned int> indices;
	};
}