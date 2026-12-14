#include "EndState.h"
#include "UIObject.h"

EndState::EndState(Game* game, int level, int points) : GameState(game), lvl(level), pts(points) {
	
	float wW = Game::WINDOW_WIDTH;
	float wH = Game::WINDOW_HEIGHT;

	float wordWidth = 100;
	float wordHeigth = 50;

	float numWidth = 50;
	float numHeigth = 50;

	Button* volverPart = new Button((this), game->getTexture(game->LBL_VOLVER_MENU), Point2D<float>{wW / 2 - wW / 8, wH * 3 / 5 - wW / 32}, wW / 4, wW / 16);
	addObj(volverPart);
	addEventListener(volverPart);

	volverPart->connect([this](Game* game) {

		for (int i = 0; i < lvl + 1; ++i) {
			game->popState();
		}

	});

	Button* salir = new Button((this), game->getTexture(game->LBL_SALIR), Point2D<float>{wW / 2 - wW / 16, wH * 4 / 5 - wW / 32}, wW / 8, wW / 16);
	addObj(salir);
	addEventListener(salir);

	salir->connect([this](Game* game) {

		game->appExit();

	});

	addObj(new UIObject((this), game->getTexture(game->SCORE), Point2D<float>{wW / 8, wH /4}, wordWidth , wordHeigth));
	addObj(new UIObject((this), game->getTexture(game->LEVEL), Point2D<float>{ 4 * (wW / 8), wH / 4}, wordWidth, wordHeigth));

	addObj(new UIObject((this), game->getTexture(game->DIGITS), Point2D<float>{ 4 * (wW / 8) + wordWidth, wH / 4}, numWidth, numHeigth, level));

	bool end = false;
	int actDig = 0;
	int numCifs = 0;
	while (!end) {

		actDig = pts % 10;
		pts /= 10;

		++numCifs;

		addObj(new UIObject((this), game->getTexture(game->DIGITS), Point2D<float>{ 4 * (wW / 8) - numCifs * numWidth, wH / 4}, numWidth, numHeigth, actDig));


		end = pts == 0;

	}
}

void EndState::saveState(string filePath) {

}

void EndState::loadState(string filePath) {

}

EndState::~EndState() {



}

void EndState::update(int dt) {

	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) { // Los globos realizan sus cambios de estado.
		bool active = (*it)->update(dt);
		if (!active) { // Si debe borrar un globo, lo borra.
			it = gameObjects.erase(it);
		}
	}

}

void EndState::render() const {

	SDL_SetRenderDrawColor(game->getRenderer(), 0, 190, 80, 0);
	SDL_RenderClear(game->getRenderer());

	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) {
		(*it)->render();
	}

	SDL_RenderPresent(game->getRenderer());
}

void EndState::handleEvent(const SDL_Event& event) {

	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
		(*it)->handleEvent(event);
	}

}
