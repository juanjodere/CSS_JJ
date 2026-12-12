#include "PauseState.h"

PauseState::PauseState(Game* game) : GameState(game) {

	float wW = Game::WINDOW_WIDTH;
	float wH = Game::WINDOW_HEIGHT;

	Button* continuarPart = new Button((this), game->getTexture(game->LBL_CONTINUAR), Point2D<float>{wW / 2 - wW / 8, wH * 2 / 5 - wW / 32}, wW / 4, wW / 16);
	addObj(continuarPart);
	addEventListener(continuarPart);

	continuarPart->connect([this](Game* game) {

		game->popState();

	});

	Button* guardarPart = new Button((this), game->getTexture(game->LBL_GUARDAR_PART), Point2D<float>{wW / 2 - wW / 8, wH * 3 / 5 - wW / 32}, wW / 4, wW / 16);
	addObj(guardarPart);
	addEventListener(guardarPart);

	guardarPart->connect([this](Game* game) {

		// Guardar file dialog??

	});

	Button* salir = new Button((this), game->getTexture(game->LBL_VOLVER_MENU), Point2D<float>{wW / 2 - wW / 16, wH * 4 / 5 - wW / 32}, wW / 8, wW / 16);
	addObj(salir);
	addEventListener(salir);

	salir->connect([this](Game* game) {

		game->popState();
		game->popState();

		});

}

PauseState::~PauseState() {
	

	
}

void PauseState::update(int dt) {

	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) { // Los globos realizan sus cambios de estado.
		bool active = (*it)->update(dt);
		if (!active) { // Si debe borrar un globo, lo borra.
			//cout << "borra";
			it = gameObjects.erase(it);
		}
	}
}

void PauseState::render() const {

	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) {
		(*it)->render();
	}

}

void PauseState::handleEvent(const SDL_Event& event) {

	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
		(*it)->handleEvent(event);
	}

}
