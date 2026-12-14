#include "MainMenuState.h"
#include "Button.h"
#include "fileDialog.h"
#include "PlayState.h"


MainMenuState::~MainMenuState() {

}

void MainMenuState::update(int dt) {

	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) { // Los globos realizan sus cambios de estado.
		bool active = (*it)->update(dt);
		if (!active) { // Si debe borrar un globo, lo borra.
			it = gameObjects.erase(it);
		}
	}
}
void MainMenuState::render() const {

	SDL_RenderClear(game->getRenderer());
	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) {
		(*it)->render();
	}
	SDL_RenderPresent(game->getRenderer());

}

void MainMenuState::handleEvent(const SDL_Event& event) {

	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
		(*it)->handleEvent(event);
	}

}

MainMenuState::MainMenuState(Game* game) : GameState(game){

	float wW = Game::WINDOW_WIDTH;
	float wH = Game::WINDOW_HEIGHT;

	FileDialog* dialog = new FileDialog(this, "../assets/savedgames/");
	addObj(dialog);
    
	background = new ImageObject(this, game->getTexture(game->MENU_BACKGROUND), Point2D<float>{0, 0}, wW, wH);
	addObj(background);

	Button* nuevaPart = new Button((this), game->getTexture(game->LBL_NUEVA_PART), Point2D<float>{wW/2 - wW/8, wH*2/5 - wW / 32}, wW / 4, wW / 16);
	addObj(nuevaPart);
	addEventListener(nuevaPart);

	nuevaPart->connect([this](Game* game) {

		game->pushState(new PlayState(game));
		
	});
	Button* cargarPart = new Button((this), game->getTexture(game->LBL_CARGAR_PART), Point2D<float>{wW / 2 - wW / 8, wH * 3 / 5 - wW / 32}, wW / 4, wW / 16);
	addObj(cargarPart);
	addEventListener(cargarPart);

	cargarPart->connect([this, dialog](Game* game) {

		PlayState* playState = new PlayState(game);
		dialog->openFile([this, playState, game](string str) {
			playState->loadState(str);
			game->pushState(playState);
		});

	});
	Button* salir = new Button((this), game->getTexture(game->LBL_SALIR), Point2D<float>{wW / 2 - wW / 16, wH * 4 / 5 - wW / 32}, wW / 8, wW / 16);
	addObj(salir);
	addEventListener(salir);

	salir->connect([this](Game* game) {
		
		game->appExit();

	});
}

void MainMenuState::saveState(string filePath) {
	
}

void MainMenuState::loadState(string filePath) {

}
