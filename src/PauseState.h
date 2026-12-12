#pragma once

#include "GameState.h"
#include "Button.h"
#include "game.h"

class PauseState : public GameState
{
private:



public:

	PauseState(Game* game);

	~PauseState();

	void update(int dt) override;

	void render() const override;

	void handleEvent(const SDL_Event& event) override;

};

