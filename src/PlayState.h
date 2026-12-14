#pragma once

#include "GameState.h"
#include "game.h"
#include "SceneObject.h"
//#include "ImageObject.h"

using namespace std;

// Declaraciones anticipadas
class GameState;
class SceneObject;
class flecha;
class Arco;
class Balloon;
class butterfly;
class ImageObject;

class PlayState : public GameState
{
private:

	list<SceneObject*> sceneObjects;

	Arco* Jugador;

	int numFlechasMuertas = 0;

	int numButterflies;

	int numIniFlechas;
	
	int baldelay;
	
	int points;

	int Nivel;

	bool endGame;

	bool pause = false;

	ImageObject* background;

	void createBalloon(Point2D<float> origin);

	void createButterfly(Point2D<float> origin);
	
	void initButterfly();

	// Guarda el archivo de un nivel.
	void saveGame(string filePath);
	// Carga el archivo de una partida.
	void openGame(string filePath);

public:

	~PlayState();

	PlayState(Game* game, int nivel = 1, int puntos = 0);

	void update(int dt) override;

	void render() const override;

	void handleEvent(const SDL_Event& event) override;

	void OnBalloonPopped(const Rectangle& pos, int pts);

	void OnAddingArrows(int ar);

	void GoToNextLevel();

	void ArrowDied();

	GameObject* addObj(GameObject* object) override;

	GameObject* addOnlyObj(GameObject* object);

	void removeObject(list<SceneObject*>::iterator puntEs, list<GameObject*>::iterator puntGa);
	
	EventHandler* addEventListener(EventHandler* listener);

	void createArrow(Point2D<float> reltvOrigin, Point2D<float> bowPos);

	void createReward(const Rectangle& pos, int type);

	// Comprueba si el rectángulo recibido, que es el de la punta de la flecha, colisiona con algún globo.
	// Devuelve true si es el caso.
	bool checkCollison(const Rectangle&);

	int getPoints();
	
	void setPoints(int pts);

	void renderPrePause(bool pausa);

	// Carga el archivo de un nivel.
	void LoadLevel(const string& entrada);

	void saveState(string filePath) override;
	
	void loadState(string filePath) override;
};


