/*  
	+ This class encapsulates the application, is in charge of creating the data, getting the user input, process the update and render.
*/

#pragma once

#include "main/includes.h"
#include "framework.h"
#include "image.h"
#include "particle.h"

//including the new Button class
#include "Button.h"

class Application
{
public:

	// Window

	SDL_Window* window = nullptr;
	int window_width;
	int window_height;

	float time;

	// Input
	const Uint8* keystate;
	int mouse_state; // Tells which buttons are pressed
	Vector2 mouse_position; // Last mouse position
	Vector2 mouse_delta; // Mouse movement in the last frame

	void OnKeyPressed(SDL_KeyboardEvent event);
	void OnMouseButtonDown(SDL_MouseButtonEvent event);
	void OnMouseButtonUp(SDL_MouseButtonEvent event);
	void OnMouseMove(SDL_MouseMotionEvent event);
	void OnWheel(SDL_MouseWheelEvent event);
	void OnFileChanged(const char* filename);

	// CPU Global framebuffer
	Image framebuffer;

	//What the user paints
	Image canvas;

	//UI
	std::vector<Button> buttons;
	int toolbarHeight = 64;

	//Current tool state
	Color currentColor = Color::WHITE;
	ButtonType currentTool = ButtonType::Pencil;

	// Mouse / drag state
	bool dragging = false;
	Vector2 dragStart;
	Vector2 lastMouse;


	// Constructor and main methods
	Application(const char* caption, int width, int height);
	~Application();

	void Init( void );
	void Render( void );
	void Update( float dt );

	// Other methods to control the app
	void SetWindowSize(int width, int height) {
		glViewport( 0,0, width, height );
		this->window_width = width;
		this->window_height = height;
		this->framebuffer.Resize(width, height);
	}

	Vector2 GetWindowSize()
	{
		int w,h;
		SDL_GetWindowSize(window,&w,&h);
		return Vector2(float(w), float(h));
	}
    
    //Particle system
    ParticleSystem particleSystem;

	void AddButton(ButtonType type, const char* filename, int x, int y, int size);
	void AddAllButtons();
    void CheckToolbarClick(const Vector2& mousePos);
    
    Toolbar toolbar;

	const int iconSpace = 8;
	const int iconWidth = 32;
	const int iconY = 5;
	int iconX = iconSpace;

	void DrawButtons();
};


