#pragma once

#include "Label.h"

class UIObject : public Label
{
public:

	UIObject(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight, int frame = 0) :
		Label(myGame, myTexture, myPos, myWidht, myHeight)
	{
		if (frame < 10)frameIndex = frame;
		else frame = 9;
	};

	void render() const override; // Renderiza un objeto en función de su rectángulo pos, con la textura text.

	bool update(float dt) override;

	virtual void destroyThis() override; // Se encargadrá de llamar al destructor.

};

