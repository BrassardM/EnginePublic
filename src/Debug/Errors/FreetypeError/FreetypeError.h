//freetype error
#pragma once
#include <stdexcept>

class FreetypeError : public std::runtime_error {
public:
	using runtime_error::runtime_error;
};