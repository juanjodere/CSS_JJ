#pragma once

#include "GameState.h"
#include "Button.h"
#include "game.h"

class PauseState : public GameState
{
private:

	GameState* prevState;

public:

	PauseState(Game* game, GameState* prevState);

	~PauseState();

	void update(int dt) override;

	void render() const override;

	void handleEvent(const SDL_Event& event) override;

	void saveState(string filename) override;

	void loadState(string filename) override;

};

