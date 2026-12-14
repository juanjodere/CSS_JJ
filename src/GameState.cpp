#include "GameState.h"
#include "game.h" 

GameObject* GameState::addObj(GameObject* object) {
	auto it = gameObjects.end();
	gameObjects.insert(it, object);

	return object;
}

EventHandler* GameState::addEventListener(EventHandler* listener) {
	auto it = eventHandlers.end();
	eventHandlers.insert(it, listener);

	return listener;
}

Game* GameState::getGame() const {
	
	return game;
}

GameState::~GameState() {
	
	auto it = gameObjects.begin();
	while (it != gameObjects.end()) {

		auto temp = ++it;
		(*--it)->destroyThis();
		it = temp;

	}

	game = nullptr;
	
}
