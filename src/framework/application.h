/*  
	+ This class encapsulates the application, is in charge of creating the data, getting the user input, process the update and render.
*/

#pragma once

#include "main/includes.h"
#include "framework.h"
#include "image.h"
#include "particle.h"
#include "Entity.h"
#include "shader.h"
#include "Light.h"
#include "Material.h"


class Application

		
{
public:

	// Window
    Entity* entity = nullptr;   // pointer, will create later
    Camera* camera = nullptr;
    float distance_to_target = 0.0f;
    Entity* entity2 = nullptr;
    Entity* entity3 = nullptr;
    eRenderMode4 mode4;
    Shader* shader = nullptr;
    Mesh* mesh = nullptr;
    Texture* texture = nullptr;

	SDL_Window* window = nullptr;
	int window_width;
	int window_height;

	float time;

	sUniformData uniforms;

	//Current displayed task
	enum class Task {
		QUAD,
		FORMULAS,
		FILTERS,
		TRANSFORMATIONS
	};
	Task currentTask;
    
    enum class TaskL {
        LAB4,
        LAB5
    };
    TaskL currentLAB;

	//Current displayed sub task
	enum class subTask {
		A,
		B,
		C,
		D,
		E,
		F
	};


	subTask currentSubTask;

	//Lab5 Attributes
	std::vector<Entity> Entities;
	std::vector<sLight> Lights;

	float ambientIntensity;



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
    FloatImage zbuffer;

	//Editing state
	enum { CAMERA_NEAR, CAMERA_FAR, FOV };
	char currentProperty;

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


    
};


