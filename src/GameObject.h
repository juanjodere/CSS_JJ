// Juan José de Reyna Godoy y Camilo Sandoval Sánchez.

// Esta clase es un objeto del juego. Será una clase abstracta con métodos para actualizar su estado cada ciclo
// (update), y otra para dibujarse en pantalla (render).
#pragma once

#include "GameState.h"

class GameState;

class GameObject
{

protected:
	GameState* gameState; // Puntero al GameState

	GameObject(GameState* myGame) :
		gameState(myGame)
	{
	};
	
public:

	 ~GameObject() {
		 gameState = nullptr;
	};

	virtual bool update(float dt) = 0; // Actualiza el estado del objeto en función de su lógica.

	virtual void render() const = 0; // Se encarga de redibujar el objeto en función de sus atributos actualizados con update.

	virtual void destroyThis() = 0; // Se encargadrá de llamar al destructor.
};

