#include "Global\Game\Game.h"
#include "Debug\Errors\InitError\InitError.h"
#include "Debug\Errors\WindowError\WindowError.h"
#include "Debug\Errors\RendererError\RendererError.h"
#include "Debug\Memleaks\Memleaks.h"
#include "Debug\Errors\GlewError\GlewError.h"
#include "Debug\Errors\ShaderReadError\ShaderReadError.h"
#include "Debug\Errors\ImageLoadError\ImageLoadError.h"
#include "Debug\Errors\FreetypeError\FreetypeError.h"
#include <iostream>

//debug
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

int main(int argc, char** argv) {
	Memleaks m; // memory leaks

	try {
		Game g;
		g.run();
	}
	catch (InitError &e){
		std::cout << "Error Init SDL : "<< e.what() << std::endl;
		return -1;
	}
	catch (WindowError & e) {
		std::cout << "Error creating Window : " << e.what() << std::endl;
		return -2;
	}
	catch (RendererError& e) {
		std::cout << "Error creating Renderer : " << e.what() << std::endl;
		return -3;
	}
	catch (GlewError& e) {
		std::cout << "Error Init GLEW : " << e.what() << std::endl;
		return -4;
	}
	catch (ShaderReadError& e) {
		std::cout << "Error Reading Shader : " << e.what() << std::endl;
		return -5;
	}
	catch (ImageLoadError& e) {
		std::cout << "Error Loading Images : " << e.what() << std::endl;
		return -6;
	}
	catch (FreetypeError& e){
		std::cout << "Error Loading Freetype : " << e.what() << std::endl;
		return -7;
	}
	return 0;
}

int WinMain() {
	Game g;
	g.run();
}