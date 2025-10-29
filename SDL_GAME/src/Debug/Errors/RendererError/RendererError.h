// renderer creation error
#pragma once
#include <stdexcept>
class RendererError : public std::runtime_error {
public:
	using runtime_error::runtime_error;
};