#pragma once

#include "GameState.h"
#include "ImageObject.h"

class MainMenuState : public GameState
{
private:

	ImageObject* background;
	
public:

	~MainMenuState();

	MainMenuState(Game* game);

	void update(int dt) override;
	
	void render() const override;

	void handleEvent(const SDL_Event& event) override;

	void saveState(string filePath) override;

	void loadState(string filePath) override;

};

