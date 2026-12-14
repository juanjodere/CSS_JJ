#pragma once

#include "Label.h"
#include "EventHandler.h" 

using Callback = function<void(Game* game)>;

class Button : public Label, public EventHandler
{
private:

	Callback cb;

	SDL_Color color = { 255, 255, 255, 255 };

public:

	~Button();

	Button(GameState* myGame, Texture* myTexture, Point2D<float> myPos, float myWidht, float myHeight) :
		Label(myGame, myTexture, myPos, myWidht, myHeight)
	{};

	void connect(Callback);

	virtual void destroyThis() override; // Se encargadrá de llamar al destructor.

	bool update(float dt) override; 
	
	void render() const override; // Renderiza un objeto en función de su rectángulo pos, con la textura text.

	void handleEvent(const SDL_Event& event) override;
};

