// Hecho por Camilo Sandoval Sánchez y Juan José de Reyna Godoy.

#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>
#include <istream>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include "GameStateMachine.h"
#include "FileFormatError.h"
#include "SDLError.h"
#include "FileNotFoundError.h"

using namespace std;

// Declaraciones anticipadas
class Texture;


class Game : private GameStateMachine
{
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30; // act / s
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE; // ms / act
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;

	enum TextureName
	{
		BOW = 0,
		BALLOON, 
		ARROW,
		BUTTERFLY,
		LBL_CARGAR_PART,
		LBL_CONTINUAR,
		LBL_GUARDAR_PART,
		LBL_NIVEL,
		LBL_NUEVA_PART,
		LBL_PUNTUACION,
		LBL_SALIR,
		LBL_VOLVER_MENU,
		MENU_BACKGROUND,
		NUM_TEXTURES
	};
	
	// tamaño que tendrán los objetos en la pantalla:
	/*const float BOW_WIDTH = 90;
	const float BOW_HEIGHT = 90;
	const float BALLOON_WIDTH = 90;
	const float BALLOON_HEIGHT = 90;
	const float ARROW_WIDTH = 90;
	const float ARROW_HEIGHT = 20;
	const float BUTTERFLY_WIDTH = 90;
	const float BUTTERFLY_HEIGHT = 20;
	const float BUTTERFLY_VEL = 0.25;
    */

	// Métodos heredados de GameStateMachine
	/**/
	// Constantes 

private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::array<Texture*, NUM_TEXTURES> textures;

	string WINDOW_TITLE = "Bow & Arrow 1.0";
	string IMAGE_ROOT = "../assets/images/";
	string LEVEL_ROOT = "../assets/levels/";
	string SAVE_ROOT = "../assets/savedgames/";

	void render() const;
	void update(float dt);
	void handleEvents();

	bool exit;

	// Elemento del juego
	// TODO: añadir atributos para los objetos del juego
	

public:
	Game();
	~Game();

	// Obtiene una textura por su nombre.
	Texture* getTexture(TextureName name) const;

	SDL_Window* getWindow() const;

	SDL_Renderer* getRenderer() const;

	string getIMGRoot() const;

	string getLVLRoot() const;

	string getSAVERoot() const;

	void appExit();

	using GameStateMachine::render;
	using GameStateMachine::handleEvent;
	using GameStateMachine::update;
	using GameStateMachine::pushState;
	using GameStateMachine::popState;
	using GameStateMachine::replaceState;

	// Ejecuta el bucle principal del juego.
	void run();
};

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}

#endif // GAME_H
