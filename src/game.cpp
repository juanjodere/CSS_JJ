// Alterado por Camilo Sandoval Sánchez y Juan José de Reyna Godoy.

#include "game.h"

#include <SDL3_image/SDL_image.h>


using namespace std;

// Constantes 
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";
constexpr const char* SAVE_ROOT = "../assets/savedgames/";



// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	{"balloons.png", 7, 6},
	{"arrow.png",1,1},
	{"butterfly.png",4,10},
	{"cargarPartida.png",1,1},
	{"continuar.png",1,1},
	{"guardarPartida.png",1,1},
	{"nivel.png",1,1}, 
	{"nuevaPartida.png",1,1},
	{"puntuacion.png",1,1},
	{"salir.png",1,1},
	{"volverAlMenu.png",1,1},
	{"menuBackground.png",1,1},
	{ "rewards.png", 10, 8},
	{"pauseBackground.png",1,1},
	{"puntuacion.png", 1, 1},
	{ "nivel.png", 1, 1 },
	{ "digits.png", 1, 10 }
};

// Guardan unidades de tiempo:
uint64_t startTime; // Momento en el que se inicia un ciclo.
uint64_t frameTime; // Tiempo que dura un frame.
const char* Title = WINDOW_TITLE;

// Construye el objeto Game e instancia un jugador.
// Relanza excepciones si captura alguna.
Game::Game()
  : exit(false)
{

	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw new SDLError(); // Excepción

	if (!SDL_CreateWindowAndRenderer(Title,
	                                 WINDOW_WIDTH, WINDOW_HEIGHT,
	                                 0, &window, &renderer))
	throw new SDLError(); // Excepción

	// Carga las texturas.
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols); // Guarda las texturas en el array textures.
		}
	}
	catch (...) {
		// Libera la memoria que se haya reservado.
		for (size_t i = 0; i < textures.size(); i++) {
			delete textures[i];
			textures[i] = nullptr;
		}
		throw FileNotFoundError(IMAGE_ROOT); // Excepción
	}
}

// Se libera la posible memoria reservada.
Game::~Game()
{
	
	for (size_t i = 0; i < textures.size(); i++) { // Borra las texturas del heap.
		delete textures[i];
		textures[i] = nullptr;
	}
	// Deja que el resto de variables salgan de término.
}

// Renderiza La pantalla.
void
Game::render() const
{
	//SDL_RenderClear(renderer);

	// Delega a los métodos de la maquina de estados
	GameStateMachine::render();

	//SDL_RenderPresent(renderer);
}

// Delega a los métodos de la maquina de estados
void
Game::update(float dt)
{
	GameStateMachine::update(dt);
}

// Lleva el bucle principal del programa, llamando a handle events, update y render.
// fuerza que se ejecute un bucle cada FRAME_PERIOD tiempo.
void
Game::run()
{
	while (!exit) {
		startTime = SDL_GetTicks(); // Momento en el que inicia
		
		handleEvents();
		update(FRAME_PERIOD);
		render();
		
		frameTime = SDL_GetTicks() - startTime; // Actualiza el tiempo actual.
		if (frameTime < FRAME_PERIOD) // Fuerza que el bucle empiece cada FRAME_PERIOD
			SDL_Delay(FRAME_PERIOD - frameTime);

	}
}

// Maneja el input del jugador, llamando los métodos handleevents de los objetos que lo necesiten.
void
Game::handleEvents()
{
	SDL_Event event;

	
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT) // Si se pulsa la tecla de salir del juego, acaba el bucle.
			exit = true;

		GameStateMachine::handleEvent(event);
		/*
		const bool* keys = SDL_GetKeyboardState(nullptr); // Analiza teclado.
		if (keys[SDL_SCANCODE_LCTRL]) {
			if (keys[SDL_SCANCODE_S]) {
				saveGame();
			}
			else if (keys[SDL_SCANCODE_O]) {
				openGame();
			}
		}*/
	}
}
SDL_Window* Game::getWindow() const {

	return window;
}
SDL_Renderer* Game::getRenderer() const {

	return renderer;
}
string Game::getLVLRoot() const {

	return LEVEL_ROOT;
}
string Game::getIMGRoot() const {

	return IMAGE_ROOT;
}
string Game::getSAVERoot() const {

	return SAVE_ROOT;
}
void Game::appExit() {

	exit = true;
}
