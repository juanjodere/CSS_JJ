// Hecho por Camilo Sandoval Sánchez y Juan José de Reyna Godoy.

#pragma once

#include "MobileObject.h"


//Declaracioón anticipada


class flecha : public MobileObject
{
public:

	flecha(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight, Vector2D<float> myVel) :
		MobileObject(myGame, myTexture, myPos, myWidht, myHeight, myVel)
	{};

	flecha(GameState* game, Texture* myTexture, istream& juegoGuardado) : MobileObject(game, myTexture, juegoGuardado) { };
	
	virtual void destroyThis() override;

	bool update(float dt) override; // Actualiza el estado de la flecha (pos) y devuelve false si se tiene que eliminar.

	void saveObj(ostream& archivo);
};

