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

void Reward::saveObj(ostream& o) {

}
