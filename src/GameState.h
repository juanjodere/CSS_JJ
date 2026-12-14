#pragma once

#include <SDL3/SDL.h>

#include <functional>
#include <list>
#include "rectangle.h"
#include "vector2D.h"
#include "texture.h"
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

	bool isGOinEH(GameObject* obj);

public:

	~GameState();

	virtual void update(int dt) = 0;

	virtual void render() const = 0;

	virtual	void handleEvent(const SDL_Event& event) = 0;

	virtual	void saveState(string filename) = 0;

	virtual	void loadState(string filename) = 0;

	Game* getGame() const;

	virtual GameObject* addObj(GameObject* object);

	virtual EventHandler* addEventListener(EventHandler* listener);
};

