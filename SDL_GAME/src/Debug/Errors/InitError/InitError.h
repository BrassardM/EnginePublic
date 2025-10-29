// init SDL error
#pragma once
#include <stdexcept>

class InitError : public std::runtime_error {
public : 
	using runtime_error::runtime_error;
};