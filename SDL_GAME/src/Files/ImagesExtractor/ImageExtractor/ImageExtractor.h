#include <string>
#include <stbi/stb_image.h>
#pragma once

namespace ImagesExtractorComponent {
	class ImageExtractor {
	public:
		ImageExtractor(std::string path);
		~ImageExtractor();

		unsigned char* getData() const;
		int getWidth() const;
		int getHeight() const;
		int getBPP() const;

		void freeData();

	private:
		unsigned char* data;
		int width, height, bpp;
	};
}