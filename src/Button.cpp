#include "Button.h"

Button::~Button() {

	cb = nullptr;

}

void Button::connect(Callback callback){
	cb = callback;
};

void Button::render() const {
	texture->renderFrame(pos.to_sdl(), animIndex, frameIndex);

}; // Renderiza un objeto en función de su rectángulo pos, con la textura text.
bool Button::update(float dt) {
	return true;
};

void Button::destroyThis() {
	delete this;
}

void Button::handleEvent(const SDL_Event& event) {

	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) { // Comprueba ratón y tiene flechas.
		float x, y;
		SDL_MouseButtonFlags flags = SDL_GetMouseState(&x, &y);
		if (flags & SDL_BUTTON_MASK(SDL_BUTTON_LEFT) && pos.isInside(Point2D<float>(x,y))) { // Click izquierdo.
			cb(getState()->getGame());
		}
	}
}
