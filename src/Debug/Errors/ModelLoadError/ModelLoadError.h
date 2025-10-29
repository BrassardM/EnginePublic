#pragma once
#include <stdexcept>

class ModelLoadError : public std::logic_error {
public:
	using logic_error::logic_error;
};