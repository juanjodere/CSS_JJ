#include "PauseState.h"

#include "fileDialog.h"
#include "PlayState.h"

#define SDL_ALPHA_TRANSPARENT 0;
//#define SDL_BLENDMODE_BLEND;

PauseState::PauseState(Game* game, GameState* state) : GameState(game), prevState(state) {

	float wW = Game::WINDOW_WIDTH;
	float wH = Game::WINDOW_HEIGHT;


	FileDialog* dialog = new FileDialog(this, "../assets/savedgames/");
	addObj(dialog);

	Button* continuarPart = new Button((this), game->getTexture(game->LBL_CONTINUAR), Point2D<float>{wW / 2 - wW / 8, wH * 3 / 10 - wW / 32}, wW / 4, wW / 16);
	addObj(continuarPart);
	addEventListener(continuarPart);

	continuarPart->connect([this](Game* game) {

		static_cast<PlayState*>(prevState)->renderPrePause(false);
		game->popState();

	});

	Button* guardarPart = new Button((this), game->getTexture(game->LBL_GUARDAR_PART), Point2D<float>{wW / 2 - wW / 8, wH * 5 / 10 - wW / 32}, wW / 4, wW / 16);
	addObj(guardarPart);
	addEventListener(guardarPart);

	guardarPart->connect([this, dialog](Game* game) {
		
		dialog->saveFile([this](string str) {prevState->saveState(str);});
	});

	Button* cargarPart = new Button((this), game->getTexture(game->LBL_CARGAR_PART), Point2D<float>{wW / 2 - wW / 8, wH * 6 / 10 - wW / 32}, wW / 4, wW / 16);
	addObj(cargarPart);
	addEventListener(cargarPart);

	cargarPart->connect([this, dialog](Game* game) {

		dialog->openFile([this](string str) {prevState->loadState(str);});
	});

	Button* salir = new Button((this), game->getTexture(game->LBL_VOLVER_MENU), Point2D<float>{wW / 2 - wW / 16, wH * 8 / 10 - wW / 32}, wW / 8, wW / 16);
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

	//background->update(dt);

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

	SDL_RenderPresent(game->getRenderer());
}

void PauseState::handleEvent(const SDL_Event& event) {

	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
		(*it)->handleEvent(event);
	}

}

void PauseState::saveState(string filePath) {


}
void PauseState::loadState(string filePath) {


}
