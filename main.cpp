#include <iostream>
#include <SDL2/SDL.h>

void eventLoop(SDL_Rect &rect);
int main()
{
	// Initialize Library
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		std::cerr << "SDL could not be initialized: " << SDL_GetError() << std::endl;
		return EXIT_FAILURE;
	} else {
		std::cout << "SDL library initialized\n";
	}

	// Create a window
	SDL_Window *window = SDL_CreateWindow("SDL2 Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480,
	                                      SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
	if (window == nullptr) {
		std::cerr << "could not create window: %s" << SDL_GetError() << std::endl;
		return EXIT_FAILURE;
	}

	// draw a rectangle onto the window
	SDL_Surface *windowSurface = SDL_GetWindowSurface(window);
	SDL_Rect rect = {32, 24, 64, 48};
	SDL_FillRect(windowSurface, &rect, SDL_MapRGB(windowSurface->format, 0xFF, 0x00, 0x00));
	SDL_UpdateWindowSurface(window);

	// Handle Events
	eventLoop(rect);

	// Cleanup
	SDL_DestroyWindow(window);
	SDL_Quit();

	return EXIT_SUCCESS;
}
void eventLoop(SDL_Rect &rect)
{
	SDL_Event e;
	while (true) {
		while (SDL_PollEvent(&e)) {
			switch (e.type) {
			case SDL_QUIT: {
				std::cout << "quit event" << std::endl;
				return;
			}
			case SDL_MOUSEBUTTONUP: {
				std::cout << "mouse clicked to " << e.motion.x << "," << e.motion.y << std::endl;
				SDL_Point point = {e.motion.x, e.motion.y};
				SDL_PointInRect(&point, &rect) ? std::cout << "inside rect" << std::endl
				                               : std::cout << "outside rect" << std::endl;
				break;
			}
			}
		}
	}
}
