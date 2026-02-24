#include "application.h"
#include "mesh.h"
#include "shader.h"
#include "utils.h"
#include <limits>

Application::Application(const char* caption, int width, int height)
{
	this->window = createWindow(caption, width, height);

	int w,h;
	SDL_GetWindowSize(window,&w,&h);

	this->mouse_state = 0;
	this->time = 0.f;
	this->window_width = w;
	this->window_height = h;
	this->keystate = SDL_GetKeyboardState(nullptr);

	this->framebuffer.Resize(w, h);
    float FAR_Z = std::numeric_limits<float>::infinity();
    this->zbuffer.Resize(w, h);
}

Application::~Application()
{
    delete entity;
    delete entity2;
    delete entity3;
    delete camera;
}

void Application::Init(void)
{
	std::cout << "Initiating app..." << std::endl;



    // Create camera
    camera = new Camera();
    camera->LookAt(Vector3(0,0,5), Vector3(0,0,0), Vector3(0,1,0));
    camera->SetPerspective(50.0f, (float)window_width/window_height, 0.1f, 100.0f);
	//camera->SetOrthographic(-10, 10, -10, 10, 0.2f, 50.0f);
    distance_to_target = (camera->eye - camera->center).Length();
    
    mesh = new Mesh();
    mesh->CreateQuad();


    shader = Shader::Get("/shaders/quad.vs", "/shaders/quad.fs");

    currentTask = Task::QUAD;
}

// Render one frame
void Application::Render(void)
{
    
    
    shader->Enable();
    shader->SetVector2("resolution", Vector2(window_width, window_height));
    mesh->Render();
    shader->Disable();
}

// Called after render
void Application::Update(float seconds_elapsed)
{

}

//keyboard press event 
void Application::OnKeyPressed(SDL_KeyboardEvent event)
{
    // KEY CODES: https://wiki.libsdl.org/SDL2/SDL_Keycode
    switch (event.keysym.sym) {
    case SDLK_ESCAPE: exit(0); break; // ESC key, kill the app


     //---Task and subtask interactivity---
    case SDLK_a: {
    
        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/ColorGradient.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            //Code to be written once feature implemented

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }

    case SDLK_b: {

        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/RadialGradient.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            //Code to be written once feature implemented

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }

    case SDLK_c: {
        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Grid.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            //Code to be written once feature implemented

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }
               //Camera Interactivity
    case SDLK_d: {

        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/ColorGrid.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            //Code to be written once feature implemented

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }

    case SDLK_e: {
        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Checkerboard.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            //Code to be written once feature implemented

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }

    case SDLK_f: {
        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Sinusoid.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            //Code to be written once feature implemented

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }


    case SDLK_PLUS: {}


    case SDLK_MINUS: {}


    case SDLK_1: {
        if (currentTask == Task::QUAD) break;
        currentTask = Task::QUAD;
        shader = Shader::Get("/shaders/quad.vs", "/shaders/quad.fs");
        break;
    }


    case SDLK_2: {
        if (currentTask == Task::FORMULAS) break;

        currentTask = Task::FORMULAS;
        shader = Shader::Get("/shaders/quad.vs", "/shaders/ColorGradient.fs");
        break;
    }

    case SDLK_3: {
        if (currentTask == Task::FILTERS) break;
        currentTask = Task::FILTERS;
        //Code to be written once feature implemented

        break;
    }

    case SDLK_4: {
        if (currentTask == Task::TRANSFORMATIONS) break;
        currentTask = Task::TRANSFORMATIONS;
        //Code to be written once feature implemented

        break;
    }
    }

 
}

void Application::OnMouseButtonDown( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {

    }
	if (event.button == SDL_BUTTON_RIGHT) {

	}
}

void Application::OnMouseButtonUp( SDL_MouseButtonEvent event )
{
    if (event.button == SDL_BUTTON_LEFT && mouse_state == 1) {
        dragging = false;
        mouse_state = 0;
    }
    if (event.button == SDL_BUTTON_RIGHT && mouse_state == 2) {
        dragging = false;
        mouse_state = 0;
    }
}

void Application::OnMouseMove(SDL_MouseMotionEvent event)
{
    
}

void Application::OnWheel(SDL_MouseWheelEvent event)
{
}

void Application::OnFileChanged(const char* filename)
{ 
	Shader::ReloadSingleShader(filename);
}
