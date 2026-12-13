#pragma once

#include "MobileObject.h"

enum Type {
	L, E
};

class Reward : public MobileObject
{
private:

	// Tiempo que pasa entre un frame y otro en la animación de caer.
	float CICLES_BETWEEN_FRAMES = 300;

	// Tiempo actual de la animación de caer.
	float ciclAnimAct = CICLES_BETWEEN_FRAMES;

	Type action;

	bool destroy = false;

protected:



public:

	Reward(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight, Type a, int anim = 0) :
		MobileObject(myGame, myTexture, myPos, myWidht, myHeight, {0, 0.15}, anim),
		action(a)
	{
		if (action == L) animIndex = 0;
		else if (action == E) animIndex = 1;
	};

	Reward(GameState* game, Texture* myTexture, istream& juegoGuardado);

	virtual void destroyThis() override;

	bool update(float dt) override;

	virtual bool hit(const Rectangle&) override;

	virtual void saveObj(ostream&);

};

