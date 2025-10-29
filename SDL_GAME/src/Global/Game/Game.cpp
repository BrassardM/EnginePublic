#include "Game.h"
#include "../../constants.h"
//errors
#include "../../Debug/Errors/InitError/InitError.h"
#include "../../Debug/Errors/RendererError/RendererError.h"
#include "../../Debug/Errors/WindowError/WindowError.h"
#include "../../Debug/Errors/GlewError/GlewError.h"


//glew
#include <GL/glew.h>


Game::Game() : window(nullptr), windowName(WINDOWNAME), windowWidth(WINDOWWIDTH), windowHeight(WINDOWHEIGHT), isRunning(false), event(), instructions(), eventHandler(isRunning, &window, cgl), frameRate(FRAMERATE), rqueue(nullptr), aqueue(nullptr), gameplay(tHand,mHand,fHand,abHand,gtHand,lHand, sHand)
{
	//debugging
	PART2

	//init
	bool initResult = SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO | SDL_INIT_EVENTS);

	Random::initRandom();

	if (!initResult) {
		throw InitError(SDL_GetError());
	}

	//openGL + SDL init
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

	//create window
	window = SDL_CreateWindow(windowName.c_str(), windowWidth, windowHeight, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
	if (window == nullptr) {
		throw WindowError(SDL_GetError());
	}

	//create context
	context = SDL_GL_CreateContext(window);
	if (window == NULL) {
		throw RendererError(SDL_GetError());
	}

	//opengl
	glewExperimental = GL_TRUE;
	if (GLEW_OK != glewInit()) {
		throw GlewError("ERROR INITIALIZING GLEW");
	}
	
	cgl.init(&window);

	glEnable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_FRAMEBUFFER_SRGB);

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthFunc(GL_LEQUAL);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	//fill handlers
	sHand.fill();
	tHand.fill();
	mHand.fill();
	fHand.fill();
	abHand.fill();

	//configure 3d objects
	renderer = new Renderer(cgl, tHand, sHand, mHand, fHand);


	//gameplay handlers
	lHand.fill(mHand,tHand);
	gtHand.fill();



	//player
	player = new AudioPlayer(abHand);

	gameplay.createScenes();
}

Game::~Game()
{
	delete renderer;
	delete player;
	//debugging 
	PART3

	SDL_GL_DestroyContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void Game::run()
{
	isRunning = true;

	//main loop
	while (isRunning) {
		//event update
		instructions = eventHandler.handleAndReturnInstructions(event);
		
		//logic update 
		gameplay.play(instructions, rqueue, aqueue);

		//graphics undate
		renderer->render(rqueue);

		//audio update
		player->play(aqueue);

		//updateframe
		frameRate();
	}
}