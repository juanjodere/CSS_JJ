#include "UIObject.h"


void UIObject::destroyThis() {
	delete this;
}

bool UIObject::update(float dt) {
	return true;
}

void UIObject::render() const {

	texture->renderFrame(pos.to_sdl(), animIndex, frameIndex);

}
