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


    shader = Shader::Get("/shaders/quad.vs", "/shaders/Checkerboard.fs");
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
    if (mode4 == eRenderMode4::MULTIPLE_ENTITIES) {
        entity->Update(seconds_elapsed);
        entity2->Update(seconds_elapsed);
        entity3->Update(seconds_elapsed);
    }

    //if (mode4 == eRenderMode4::SINGLE_ENTITY) {

    //}
}

//keyboard press event 
void Application::OnKeyPressed(SDL_KeyboardEvent event)
{
    // KEY CODES: https://wiki.libsdl.org/SDL2/SDL_Keycode
    switch (event.keysym.sym) {
    case SDLK_ESCAPE: exit(0); break; // ESC key, kill the app

        //Texture and phong interactivity
    case SDLK_t: {}

    case SDLK_z: {}

    case SDLK_c: {}


               //Camera Interactivity
    case SDLK_n: {}


    case SDLK_f: {}


    case SDLK_v: {}


    case SDLK_PLUS: {}


    case SDLK_MINUS: {}


    case SDLK_1: {}


    case SDLK_2: {}
    }
}

void Application::OnMouseButtonDown( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {
        std::cout << "DRAGGING TRUE\n";
        dragging = true;
        mouse_state = 1;
    }
	if (event.button == SDL_BUTTON_RIGHT) {
		std::cout << "DRAGGING TRUE\n";
		dragging = true;
        mouse_state = 3;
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
