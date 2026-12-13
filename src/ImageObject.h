#pragma once

#include "GameObject.h"


class ImageObject : public GameObject
{
protected:

	Texture* text; // Puntero a la textura que se usará en el renderizado.

	int animIndex; // El índice de la fila en la matriz de frames.

	int frameIndex = 0; // El índice de la columna en la matriz de frames.

	Rectangle pos; // Rectángulo que contiene la posición en la escena del objeto, y en base al cual se renderizará este.

	float width; // Ancho del objeto.

	float height; // Alto del objeto.



public:

	ImageObject(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight, int anim = 0) :
		GameObject((myGame)),
		text(myTexture),
		width(myWidht),
		height(myHeight),
		pos(myPos, myWidht, myHeight),
		animIndex(anim)
	{
	};

	~ImageObject() {
		text = nullptr;
	};

	virtual void destroyThis() override;

	bool update(float dt) override;

	void render() const override; // Renderiza un objeto en función de su rectángulo pos, con la textura text.

	GameState* getState();

};

