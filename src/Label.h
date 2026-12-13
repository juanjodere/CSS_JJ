#pragma once

#include "GameObject.h"


class Label : public GameObject
{
protected:

	string text;

	Texture* texture;

	int animIndex; // El índice de la fila en la matriz de frames.

	int frameIndex = 0; // El índice de la columna en la matriz de frames.

	Rectangle pos;

	float width; // Ancho del objeto.

	float height; // Alto del objeto.

public:

	Label(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight, int anim = 0) :
		GameObject(myGame),
		texture(myTexture),
		width(myWidht),
		height(myHeight),
		pos(myPos, myWidht, myHeight),
		animIndex(anim)
	{
	};

	~Label();

	virtual void destroyThis() override;

	GameState* getState();

};

