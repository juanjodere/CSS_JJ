// Hecho por Camilo Sandoval Sánchez y Juan José de Reyna Godoy.

#include "flecha.h"

// Se mueve, y comprueba si ha habido colisión con algún globo.
// Si ha salido de la ventana, devuelve false para que el Game lo destruya.
bool flecha::update(float dt) {
	if (pos.getTopLeftCorner().getX() > Game::WINDOW_WIDTH) {
		getState()->ArrowDied();
		return false; // Si se sale de la pantalla se elimina.
	}
	else if (pos.getTopLeftCorner().getX() < -pos.getWidth()) {
		getState()->ArrowDied();
		return false; // Si se sale de la pantalla se elimina.
	}
	else MobileObject::update(dt);
	float tip_width = width / 2; // Colisión de la punta de la flecha.
	getState()->checkCollison(Rectangle({tip_width + pos.getTopLeftCorner().getX(), pos.getTopLeftCorner().getY()}, tip_width, pos.getHeight())); // Envia rectángulo de la punta de flecha a ver si colisiona.
	
	return true;

}

flecha::flecha(GameState* game, Texture* myTexture, istream& juegoGuardado) : MobileObject(game, myTexture, juegoGuardado) {

	SceneObject::animIndex = 0;
};
void flecha::destroyThis() {
	delete this;
}

void flecha::saveObj(ostream& archivo) {
	archivo << "A";
	MobileObject::saveObj(archivo);
	archivo << "\n";
}
