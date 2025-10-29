#pragma once
#include <stdexcept>

class ImageLoadError : public std::logic_error {
public:
	using logic_error::logic_error;
};