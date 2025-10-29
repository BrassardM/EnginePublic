#include "ImageExtractor.h"
#include "../../../Debug/Errors/ImageLoadError/ImageLoadError.h"

ImagesExtractorComponent::ImageExtractor::ImageExtractor(std::string path) : data{ nullptr }, height{0}, width{0}, bpp{0}
{
	stbi_set_flip_vertically_on_load(1);
	data = stbi_load(path.c_str(), &width, &height, &bpp, 4);
	if (data == nullptr) {
		throw ImageLoadError("Image load error in " + path);
	}
}

ImagesExtractorComponent::ImageExtractor::~ImageExtractor()
{
}

unsigned char* ImagesExtractorComponent::ImageExtractor::getData() const
{
	return data;
}

int ImagesExtractorComponent::ImageExtractor::getWidth() const
{
	return width;
}

int ImagesExtractorComponent::ImageExtractor::getHeight() const
{
	return height;
}

int ImagesExtractorComponent::ImageExtractor::getBPP() const
{
	return bpp;
}

void ImagesExtractorComponent::ImageExtractor::freeData()
{
	stbi_image_free(data);
}
