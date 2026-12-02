#pragma once

#include "GameState.h"
#include "game.h"
#include "SceneObject.h"

using namespace std;

// Declaraciones anticipadas
class GameState;
class SceneObject;
class flecha;
class Arco;
class Balloon;
class butterfly;

class PlayState : public GameState
{
private:

	list<SceneObject*> sceneObjects;

	Arco* Jugador;

	int numIniFlechas;
	
	int baldelay;
	
	int points;

	int Nivel;

	void createBalloon(Point2D<float> origin);

	void createButterfly(Point2D<float> origin);
	
	void initButterfly();

public:

	PlayState(Game* game);

	void update(int dt) override;

	void render() const override;

	void handleEvent(const SDL_Event& event) override;



	GameObject* addObj(GameObject* object) override;

	EventHandler* addEventListener(EventHandler* listener);
	// Comprueba si hay algún objeto colocado en ese rectángulo
	// bool checkCollision(const Rectangle& rect);
	void createArrow(Point2D<float> reltvOrigin, Point2D<float> bowPos);

	// Comprueba si el rectángulo recibido, que es el de la punta de la flecha, colisiona con algún globo.
	// Devuelve true si es el caso.
	bool checkCollison(const Rectangle&);

	int getPoints();
	
	void setPoints(int pts);



	// Carga el archivo de un nivel.
	void LoadLevel(const string& entrada);
	// Carga el archivo de un nivel.
	void saveGame();
	// Carga el archivo de una partida.
	void openGame();
};

