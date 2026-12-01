#pragma once

#include <functional>
#include <List>
#include "Game.h" 
#include "rectangle.h"
#include "vector2D.h"
#include "GameObject.h"

using namespace std;

class Game;
class GameObject;
class EventHandler;


class GameState
{
protected:

	//Puntero a game
	Game* game;

	list<GameObject*> gameObjects;

	list<EventHandler*> eventHandlers;

	GameState(Game* game) : game(game) {};

public:

	~GameState() { game = nullptr; };

	virtual void update(int dt) = 0;

	virtual void render() const = 0;

	virtual	void handleEvent(const SDL_Event& event) = 0;

	Game* getGame() const;

	virtual GameObject* addObj(GameObject* object);

	virtual EventHandler* addEventListener(EventHandler* listener);
};

