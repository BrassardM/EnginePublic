#pragma once
#include <stdexcept>

class ShaderReadError : public std::logic_error {
public:
	using logic_error::logic_error;
};