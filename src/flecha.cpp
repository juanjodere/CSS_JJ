// Hecho por Camilo Sandoval Sánchez y Juan José de Reyna Godoy.

#include "flecha.h"

// Se mueve, y comprueba si ha habido colisión con algún globo.
// Si ha salido de la ventana, devuelve false para que el Game lo destruya.
bool flecha::update(float dt) {
	MobileObject::update(dt);
	float tip_width = pos.getWidth() / 4; // Colisión de la punta de la flecha.
	getState()->checkCollison(Rectangle({tip_width * 3 + pos.getTopLeftCorner().getX(), pos.getTopLeftCorner().getY()}, tip_width, pos.getHeight())); // Envia rectángulo de la punta de flecha a ver si colisiona.
	if (pos.getTopLeftCorner().getX() > Game::WINDOW_WIDTH) {
		getState()->ArrowDied();
		return false; // Si se sale de la pantalla se elimina.
	}
	else if (pos.getTopLeftCorner().getX() < -pos.getWidth()) {
		getState()->ArrowDied();
		return false; // Si se sale de la pantalla se elimina.
	}
	return true;

}

void flecha::saveObj(ostream& archivo) {
	archivo << "A";
	MobileObject::saveObj(archivo);
	archivo << "\n";
}
