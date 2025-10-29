#include "Memleaks.h"
#include <crtdbg.h>
#include <iostream>

Memleaks::Memleaks()
{
	std::cout << "\033[93mMemory Leak Object Created, Remove For Build\033[0m" << std::endl;
}

Memleaks::~Memleaks()
{
	if (_CrtDumpMemoryLeaks()) {
		std::cout << "\033[91mMemory Leaks\033[0m" << std::endl;
	}
	else {
		std::cout << "\033[92mNo Memory Leaks\033[0m" << std::endl;
	}
}
