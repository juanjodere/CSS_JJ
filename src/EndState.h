#pragma once

#include "game.h"
#include "Button.h"
#include "GameState.h"

class EndState : public GameState
{
private:

	int lvl;

	int pts;

public:

	EndState(Game* game, int level, int points);
	
	~EndState();

	void update(int dt) override;

	void render() const override;

	void handleEvent(const SDL_Event& event) override;

	void saveState(string filename) override;

	void loadState(string filename) override;

};

