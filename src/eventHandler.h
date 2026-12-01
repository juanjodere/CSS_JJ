#pragma once

#include <SDL3/SDL_render.h>

class EventHandler
{
public:
	virtual void handleEvent(const SDL_Event& event) = 0;
};

