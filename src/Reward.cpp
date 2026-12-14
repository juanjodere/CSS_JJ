#include "Reward.h"

bool Reward::update(float dt) {
	MobileObject::update(dt);
	
	if (pos.getTopLeftCorner().getY() >= Game::WINDOW_HEIGHT) {
		return false;
	}
	
	if (ciclAnimAct >= CICLES_BETWEEN_FRAMES) {
		frameIndex++;

		if (frameIndex >= text->getNumColumns()) {
			frameIndex = 1;
		}

		ciclAnimAct = 0;

	}
	else ciclAnimAct += dt;
	
	return !destroy;
}
Reward::Reward(GameState* game, Texture* myTexture, istream& juegoGuardado) : MobileObject(game, myTexture, juegoGuardado) {

	char clave = juegoGuardado.get();
	string c;
	while (clave != ' ')
	{
		c += clave;
		clave = juegoGuardado.get();
	}
	string anim_str;
	clave = juegoGuardado.get();
	while (clave != ' ' && clave != '\n')
	{
		anim_str += clave;
		clave = juegoGuardado.get();
	}
	string action_str;
	clave = juegoGuardado.get();
	while (clave != ' ' && clave != '\n')
	{
		action_str += clave;
		clave = juegoGuardado.get();
	}
	string destroy_str;
	clave = juegoGuardado.get();
	while (clave != ' ' && clave != '\n')
	{
		destroy_str += clave;
		clave = juegoGuardado.get();
	}
	SceneObject::animIndex = stoi(c);
	ciclAnimAct = stof(anim_str);
	action = Type(stoi(action_str));
	destroy = stoi(destroy_str);

};

void Reward::destroyThis() {
	delete this;
}

bool Reward::hit(const Rectangle& tip) {
	if (MobileObject::hit(tip)) {

		destroy = true;

		if (action == L) {

			getState()->GoToNextLevel();

		}
		else if (action == E) {

			getState()->OnAddingArrows(3);

		}

	}

	return destroy; // Lo elimina
	
}

void Reward::saveObj(ostream& archivo) {

	archivo << "R";
	MobileObject::saveObj(archivo);
	archivo << " " << SceneObject::animIndex << " " << ciclAnimAct;
	archivo << " " << action << " " << destroy << "\n";
}
