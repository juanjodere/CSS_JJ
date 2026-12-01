#pragma once

#include "GameState.h"
#include "Button.h"
#include "ImageObject.h"

class MainMenuState : public GameState
{
private:

	ImageObject* background;
	
public:

	MainMenuState(Game* game);

	void update(int dt) override;

	void render() const override;

	void handleEvent(const SDL_Event& event) override;

};

