// Hecho por Camilo Sandoval Sánchez y Juan José de Reyna Godoy.

#pragma once

#include "MobileObject.h"


// Tiempo que pasa entre un frame y otro en la animación de destruir.
constexpr float CICLES_BETWEEN_FRAMES = 150;

class PlayState;
class MobileObject;

class Balloon : public MobileObject
{
private:
	// Detecta el estado del globo.
	bool explotado = false;

	// Guarda el tiempo actual de la animación de destrucción.
	float ciclAnimAct = CICLES_BETWEEN_FRAMES;

	// Los puntos que da romper cada globo.
	int pointsGiven = 20;

public:

	~Balloon();

	Balloon(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight, Vector2D<float> myVel, int myColor) :
		MobileObject(myGame, myTexture, myPos, myWidht, myHeight, myVel, myColor)
	{};

	Balloon(GameState* game, Texture* myTexture, istream& juegoGuardado);

	virtual void destroyThis() override;

	virtual bool hit(const Rectangle&) override; // Cambia el estado de explotado en función de si colisiona con el rectángulo pasado o no.

	bool update(float dt) override; // Actualiza el estado del globo, en función de si está explotado o no.

	bool popBalloon(); // Cambia los frames del globo. Se usa en el update.

	void saveObj(ostream& archivo); // Cambia los frames del globo. Se usa en el update.
};

