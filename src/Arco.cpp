 
#include "Arco.h"

#include "PauseState.h"

// Mueve el rectángulo pos del arco en función de la velocidad, la dirección, y el tiempo desde el último movimiento.
bool
Arco::update(float dt) {

	move(vel, dir, dt);

	return true;
}

// Comprueba si el arco debe moverse, o si está en los bordes de la pantalla.
// Si lo está, anula la dirección, y si no, realiza el movimiento.
void
Arco::move(Vector2D<float> vel, float dir, int dt) {
	if (pos.getTopLeftCorner().getY() < 0 && dir == -1)
		dir = 0;
	else if (pos.getTopLeftCorner().getY() + pos.getHeight() > Game::WINDOW_HEIGHT && dir == 1)
		dir = 0;
	else
	pos.move(vel * dir * dt);
}

// Recibe el input del teclado y ratón.
// Se moverá hacia arriba si se presiona la flecha hacia arriba o W.
// Se moverá hacia abajo si se presiona la flecha hacia abajo o S.
// Recargará con click derecho, flecha hacia derecha o D.
// Disparará con click izquierdo, flecha hacia izquierda o A.
// Los cambios de movimiento se realizarán cambiando la dirección del movimiento, que procesará en move.
void
Arco::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_EVENT_KEY_DOWN) {
		const bool* keys = SDL_GetKeyboardState(nullptr); // Analiza teclado.
		if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) { // si abajo o S.
			// Cambia dir de la velocidad
			dir = 1;
		}
		else if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) { // Si arriba o W.
			// Cambia dir de la velocidad
			dir = -1;
		}
		else if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) { // Si izq o A.
			// Dispara
			if (!descargado) {
				descargado = true;
				frameIndex = descargado;
				getState()->createArrow({2, 39}, pos.getTopLeftCorner());
				numFlechas--;
			}
		}
		else if ( (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) && numFlechas > 0) { // Si quedan flechas, y der o D.
			// Recarga
			if (descargado) { descargado = false; frameIndex = descargado; }
		}
		else if (keys[SDL_SCANCODE_ESCAPE]) {
			getState()->renderPrePause(true);
		}
	}
	else dir = 0;
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && numFlechas > 0) { // Comprueba ratón y tiene flechas.
		float x, y;
		SDL_MouseButtonFlags flags = SDL_GetMouseState(&x, &y);
		if (flags & SDL_BUTTON_MASK(SDL_BUTTON_LEFT)) { // Click izquierdo.
			if (!descargado) {
				descargado = true; 
				getState()->createArrow({2, 39}, pos.getTopLeftCorner());
				numFlechas--;
			}
		}
		if (flags & SDL_BUTTON_MASK(SDL_BUTTON_RIGHT)) { // Click derecho.
			if (descargado) descargado = false;
		}
	}
}
Arco::Arco(GameState* game, Texture* myTexture, istream& juegoGuardado) : SceneObject(game, myTexture, juegoGuardado) {
	
	//char clave = juegoGuardado.get();
	string u_str;
	char clave = juegoGuardado.get();
	while (clave != ' ')
	{
		u_str += clave;
		clave = juegoGuardado.get();
	}
	string v_str;
	clave = juegoGuardado.get();
	while (clave != ' ' && clave != '\n')
	{
		v_str += clave;
		clave = juegoGuardado.get();
	}
	string bool_str;
	clave = juegoGuardado.get();
	while (clave != ' ')
	{
		bool_str += clave;
		clave = juegoGuardado.get();
	}
	string dir_str;
	clave = juegoGuardado.get();
	while (clave != ' ' && clave != '\n')
	{
		dir_str += clave;
		clave = juegoGuardado.get();
	}
	string flechas_str;
	clave = juegoGuardado.get();
	while (clave != ' ' && clave != '\n')
	{
		flechas_str += clave;
		clave = juegoGuardado.get();
	}
	float u = stof(u_str);
	float v = stof(v_str);
	descargado = stoi(bool_str);
	dir = stoi(dir_str);
	numFlechas = stoi(flechas_str);
	vel = { u, v };
	SceneObject::animIndex = 0;
	SceneObject::frameIndex = descargado;
};
void Arco::setNumArrows(int na) {
	numFlechas = na;
}

void Arco::giveMoreArrows(int arr) {
	numFlechas += arr;
}

float Arco::getX() {
	return pos.getTopLeftCorner().getX();
}

float Arco::getY() {
	return pos.getTopLeftCorner().getY();
}

void Arco::setPos(float x, float y) {
	pos = Rectangle({x, y}, width, height);
}

void Arco::destroyThis() {
	delete this;
}
void Arco::saveObj(ostream& archivo) {
	archivo << "J";
	SceneObject::saveObj(archivo);
	archivo << vel.getX() << " " << vel.getY() << " " << descargado;
	archivo << " " << dir << " " << numFlechas << "\n";
}

Arco::~Arco() {
}
