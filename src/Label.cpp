#include "Label.h"

GameState* Label::getState() {
	return gameState;
}

void Label::destroyThis() {
	delete this;
}

Label::~Label() {
	texture = nullptr;
}
