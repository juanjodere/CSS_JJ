#include "ImageObject.h"

void ImageObject::render() const {
	text->renderFrame(pos.to_sdl(), animIndex, frameIndex);
}

bool ImageObject::update(float dt) {
	return true;
};

GameState* ImageObject::getState() {
	return gameState;
}

void ImageObject::destroyThis() {
	delete this;
}
