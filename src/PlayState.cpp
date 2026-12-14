
#include "PlayState.h"
#include "EndState.h"
#include "PauseState.h"
#include "Arco.h"
#include "butterfly.h"
#include "flecha.h"
#include "Balloon.h"
#include "Button.h"
#include "Reward.h"
#include "ImageObject.h"
#include <random>

//Random Generator
mt19937_64 randomGenerator;

// Variables de tipo punto, que guardan lugares base en los que instanciar globos y flechas
Point2D<float>  originBalloon(400, 600);
Point2D<float>  relativeOriginArrow(0, 4);

// Almacena los milisegundos que pasan entre la aparición de un globo y el siguiente.
int ballTimeCount = 0;

bool partidaCargada = false;
bool btf = false;

PlayState::~PlayState() {}

PlayState::PlayState(Game* game, int nivel, int puntos) : GameState(game), numIniFlechas(5), numButterflies(5), Nivel(nivel), points(puntos), endGame(false) {

	float wW = Game::WINDOW_WIDTH;
	float wH = Game::WINDOW_HEIGHT;

	background = new ImageObject(this, game->getTexture(game->PAUSE_BACKGROUND), Point2D<float>{0, 0}, wW, wH, 0);
	addOnlyObj(background);
	// Crear los objetos del juego
	Jugador = new Arco(this, game->getTexture(game->BOW), { 0,250 }, 90, 90, { 0, 0.5 });
	addObj(Jugador);
	addEventListener(Jugador);
	Jugador->setNumArrows(numIniFlechas);

	for (int i = 0; i < numButterflies; ++i) {
		Point2D<float> pos = { uniform_real_distribution<float>(100,100)(randomGenerator), uniform_real_distribution<float>(100, 100)(randomGenerator) };
		createButterfly(pos);
	}

}

void PlayState::ArrowDied() {if (++numFlechasMuertas == numIniFlechas) endGame = true; }

void PlayState::OnBalloonPopped(const Rectangle& pos, int pts) {
	// Sumar puntos.
	points += pts;

	// Probabilidad spawnear item.
	int prob = 100;
	int num = uniform_int_distribution<int>(0, 100)(randomGenerator);
	if (num <= prob) {
		int type = uniform_int_distribution<int>(0, 1)(randomGenerator);
		// Spawnear item
		createReward(pos, type);

	}

}

void PlayState::GoToNextLevel() {

	game->pushState(new PlayState(game, Nivel + 1, points));

}

void PlayState::OnAddingArrows(int ar) {
	numIniFlechas += ar;
	Jugador->giveMoreArrows(ar);
}

void PlayState::update(int dt) {

	auto it = sceneObjects.begin();

	while (it != sceneObjects.end()) { // Los globos realizan sus cambios de estado.
		
		bool active = (*it)->update(dt);
		if (!active) { // Si debe borrar el objeto, lo borra.

			auto temp = it;
			++it;
			delete* temp;

			if (endGame) {

				game->pushState(new EndState(game, Nivel, points));

			}

			if (it == sceneObjects.end()) it--;

		}
		else ++it;

	}
	background->update(dt);

	ballTimeCount += dt; // Actualiza el tiempo para que se cree otro globo.
	if (ballTimeCount >= baldelay) {
		createBalloon(originBalloon);  // Si el tiempo ha pasado, crea un globo, y reinicia el tiempo.


		ballTimeCount = 0;
	}
}

void PlayState::render() const {


	SDL_SetRenderDrawBlendMode(game->getRenderer(), SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(game->getRenderer(), 0, 190, 80, 0);
	SDL_RenderClear(game->getRenderer());

	for (auto it = sceneObjects.begin(); it != sceneObjects.end(); ++it) {
		(*it)->render();
	}

	if (pause) background->render();

	SDL_RenderPresent(game->getRenderer());
}

void PlayState::handleEvent(const SDL_Event& event) {

	if (pause) {
		game->pushState(new PauseState(game, this));
		update(0);
		render();
	}

	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
		(*it)->handleEvent(event);
	}

}

// Crea una mariposa y la mete al array de objetos.
void PlayState::createButterfly(Point2D<float> origin) {
	Vector2D<float> vel = { float(uniform_int_distribution<int>(-1, 0)(randomGenerator)) , float(uniform_int_distribution<int>(-1, 0)(randomGenerator)) };
	if (vel.getX() == 0)
		vel = { 1, vel.getY() };
	if (vel.getY() == 0)
		vel = { vel.getX(), 1 };

	addObj(new butterfly(this, game->getTexture(game->BUTTERFLY), origin, 30, 30, { 0.25f * vel.getX(), 0.25f * vel.getY() }, 0));
}

// Crea una recompensa en posy con el tipo en función del número recibido en type.
void PlayState::createReward(const Rectangle& pos, int type) {

	Type a;
	if (type == 1) a = L;
	else a = E;

	addObj(new Reward(this, game->getTexture(game->REWARD), { pos.getTopLeftCorner().getX() + ( pos.getWidth() / 2 ), pos.getTopLeftCorner().getY() + pos.getHeight()},
		53.75, 29.75, a)); // Lo crea y mete al vector.

}

// Crea una mariposa y la mete al array de objetos.
void PlayState::initButterfly() {

	if (!btf) {
		for (int i = 0; i < numButterflies; ++i) {
			Point2D<float> pos = { uniform_real_distribution<float>(100,700)(randomGenerator), uniform_real_distribution<float>(100, 500)(randomGenerator) };
			createButterfly(pos);
		}
		btf = true;
	}

}

// Crea un globo, con coordenada en x, color y velocidad aleatoria.
void PlayState::createBalloon(Point2D<float> origin)
{	// Aleatoriza el color (fila de la textura), velocidad y posición del globo.
	int color = uniform_int_distribution<int>(0, 6)(randomGenerator);
	float speedVar = uniform_real_distribution<float>(0.05, 0.5)(randomGenerator);
	float posVar = uniform_real_distribution<float>(-100, 325)(randomGenerator);
	Point2D<float> pos = { origin.getX() + posVar, origin.getY() };

	addObj(new Balloon(this, game->getTexture(game->BALLOON), pos, 90, 90, { 0, -speedVar }, color)); // Lo crea y mete al vector.
}

// Crea una flecha y la mete al vector de objetos..
void PlayState::createArrow(Point2D<float> reltvOrigin, Point2D<float> bowPos) {
	
	addObj(new flecha(this, game->getTexture(game->ARROW), bowPos + reltvOrigin, 90, 20, {0.75, 0}));

}

// Recibe el rectángulo de la punta de la flecha y comprueba si explota globos.
bool PlayState::checkCollison(const Rectangle& tip) {
	int i = 0;
	bool enc = false;

	auto it = sceneObjects.begin();
	while (it != sceneObjects.end() && !enc) { // Cada globo comprueba si choca.
		if ( !(*it)->hit(tip) )
			++it;
		else
			enc = true;
	}

	return enc;
}

// Recibe el rectángulo de la punta de la flecha y comprueba si explota globos.
int PlayState::getPoints() {

	return points;
}

// Recibe el rectángulo de la punta de la flecha y comprueba si explota globos.
void PlayState::setPoints(int pts) {

	points += pts;
}

GameObject* PlayState::addOnlyObj(GameObject* object) {
	return GameState::addObj(object);
}

GameObject* PlayState::addObj(GameObject* object) {
	GameState::addObj(object);

	auto it = sceneObjects.end();
	auto sce = sceneObjects.insert(it, static_cast<SceneObject*>(object));

	auto obj = --gameObjects.end();
	
	(*sce)->SetEsListIterator(sce);
	(*sce)->SetGaListIterator(obj);

	return object;
}

EventHandler* PlayState::addEventListener(EventHandler* object) {
	GameState::addEventListener(object);
	return object;
}

// Cambia variables del game y otros elementos en base a un archivo en la carpeta LEVEL_ROOT.
// Relanza excepciones en caso de capturar alguna.
void PlayState::LoadLevel(const string& entrada) {
	ifstream guardado;
	guardado.open(game->getLVLRoot() + entrada); // Abre el archivo.

	if (!guardado.is_open()) throw FileNotFoundError(game->getLVLRoot() + entrada); // Excepción
	else {
		string clave = " ";
		while (!guardado.fail()) { // Mientras siga abierto.
			guardado >> clave;
			//cout << clave;
			if (clave[0] == '#') guardado.ignore('\n'); // Si es un comentario, ignora la línea.
			else if (clave == "bgcolor") {} // lee número de flechas.
			else if (clave == "arrows") { // lee número de flechas.
				int na = 0;
				guardado >> na;
				numIniFlechas = na;
				//guardado.ignore('\n');
			}
			else if (clave == "baldelay") guardado >> baldelay; // lee baldelay.
			else if (clave == "balpoints"); // lee baldelay
			else if (clave == "balspeed"); // lee baldelay.
			else if (clave == "balgoal"); // lee baldelay.
			else if (clave == "butterflies") {
				guardado >> numButterflies;
			}
			else guardado.ignore('\n'); // Si no se sabe qué pone, se ignora la línea entera.
		}
	}

	guardado.close(); // Cierra el archivo.
}

void PlayState::saveState(string filePath) {

	saveGame(filePath);
}

void PlayState::loadState(string filePath) {

	openGame(filePath);
}

void PlayState::saveGame(string filePath) {
	ofstream juego;
	juego.open(/*game->getSAVERoot() + string*/(filePath), std::ofstream::out | std::ofstream::trunc);

	if (!juego.is_open()) throw FileNotFoundError(filePath + " no encontrado"); // Excepción
	else {

		try {

			juego << "N " << Nivel << " P " << points << "\n";

			for (auto it = sceneObjects.begin(); it != sceneObjects.end(); ++it) {
				(*it)->saveObj(juego);
			}
		}
		catch (GameError error) {
			throw FileFormatError((filePath + " no encontrado"), 3);
		}
	}
	juego.close(); // Cierra el archivo.
}

void PlayState::openGame(string filePath) {
	ifstream juego;
	juego.open(filePath); // Abre el archivo.

	if (!juego.is_open()) throw new FileNotFoundError(filePath + " no encontrado"); // Excepción
	else {

		try {
			auto it = gameObjects.begin();
			while (it != gameObjects.end()) {

				auto temp = ++it;
				(*--it)->destroyThis();
				it = temp;

			}
			sceneObjects.clear();
			eventHandlers.clear();

			char clave = juego.get();

			if (clave == 'N') {
				juego.get();
				string nivel;
				while (clave != ' ')
				{
					clave = juego.get();
					nivel += clave;
				}
				Nivel = stoi(nivel);
			}
			clave = juego.get();
			if (clave == 'P') {
				juego.get();
				string pts;
				while (clave != ' ' && clave != '\n')
				{
					clave = juego.get();
					pts += clave;
				}
				points = stoi(pts);
			}

			clave = juego.get();

			Jugador = new Arco(this, game->getTexture(game->BOW), juego);
			addObj(Jugador);
			addEventListener(Jugador);

			//std::cout << clave;
			while (!juego.fail()) { // Mientras siga abierto.
				clave = juego.get();
				if (clave == 'B') {
					addObj(new Balloon(this, game->getTexture(game->BALLOON), juego)); 
				}
				else if (clave == 'A') {
					flecha* newFlecha = new flecha(this, game->getTexture(game->ARROW), juego);
					addObj(newFlecha);
				}
				else if (clave == 'M') {
					addObj(new butterfly(this, game->getTexture(game->BUTTERFLY), juego));
				}
				else if (clave == 'R') {
					addObj(new Reward(this, game->getTexture(game->REWARD), juego));
				}
				else juego.get();
			}

		}
		catch (GameError error) {
			throw FileFormatError(filePath + " no encontrado", 3);
		}
	}

	juego.close(); // Cierra el archivo.
}

void PlayState::removeObject(list<SceneObject*>::iterator puntEs, list<GameObject*>::iterator puntGa) {

	sceneObjects.erase(puntEs);

	gameObjects.erase(puntGa);

}

void PlayState::renderPrePause(bool pausa) {

	pause = pausa;
}
