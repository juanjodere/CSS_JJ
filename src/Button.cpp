#include "Button.h"

Button::~Button() {

	cb = nullptr;

}

void Button::connect(Callback callback){
	cb = callback;
};

void Button::render() const {
	texture->render(pos.to_sdl(), color);

}; // Renderiza un objeto en función de su rectángulo pos, con la textura text.
bool Button::update(float dt) {
	

	return true;
};

void Button::destroyThis() {
	delete this;
}

void Button::handleEvent(const SDL_Event& event) {

	float x, y;
	SDL_MouseButtonFlags flags = SDL_GetMouseState(&x, &y);

	if (pos.isInside(Point2D<float>(x, y))) {
		color.r = 0;
		color.b = 0;
		color.g = 218;
	}
	else {
		color.r = 255;
		color.b = 255;
		color.g = 255;
	}
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) { // Comprueba ratón y tiene flechas.
		if (pos.isInside(Point2D<float>(x, y))) {
			if (flags & SDL_BUTTON_MASK(SDL_BUTTON_LEFT)) { // Click izquierdo.
				cb(getState()->getGame());
			}
		}
	}
}
