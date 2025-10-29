// window creation error
#pragma once
#include <stdexcept>

class WindowError : public std::runtime_error {
public:
	using runtime_error::runtime_error;
};