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
    delete camera;
}

void Application::Init(void)
{
	std::cout << "Initiating app..." << std::endl;
    entity = new Entity("/meshes/anna.obj", "/textures/anna_color_specular.tga");
    entity->mode1 = eRenderMode1::TRIANGLES_INTERPOLATED;
    entity->mode2 = eRenderMode2::OCCLUSION;

    // Create camera
    camera = new Camera();
    camera->LookAt(Vector3(0,0,5), Vector3(0,0,0), Vector3(0,10,0));
    camera->SetPerspective(10.0f, (float)window_width/window_height, 0.1f, 100.0f);
}

// Render one frame
void Application::Render(void)
{
    
    framebuffer.Fill(Color::BLACK);
    zbuffer.Fill(std::numeric_limits<float>::infinity());
    entity->Render(&framebuffer, camera, Color::WHITE, &zbuffer);
    framebuffer.Render();
}

// Called after render
void Application::Update(float seconds_elapsed)
{
}

//keyboard press event 
void Application::OnKeyPressed( SDL_KeyboardEvent event )
{
	// KEY CODES: https://wiki.libsdl.org/SDL2/SDL_Keycode
	switch(event.keysym.sym) {
		case SDLK_ESCAPE: exit(0); break; // ESC key, kill the app
        case SDLK_t:
            if(entity->mode3 == eRenderMode3::TEXTURIZED){
                entity->mode3 = eRenderMode3::NOT_TEXTURIZED;
            }
            else{
                entity->mode3 = eRenderMode3::TEXTURIZED;
            } break;
        case SDLK_z:
            if(entity->mode2 == eRenderMode2::OCCLUSION){
                entity->mode2 = eRenderMode2::NO_OCCLUSION;
            }
            else{
                entity->mode2 = eRenderMode2::OCCLUSION;
            } break;
        case SDLK_c:
            if(entity->mode1 == eRenderMode1::TRIANGLES_INTERPOLATED){
                entity->mode3 = eRenderMode3::NOT_TEXTURIZED;
                entity->mode1 = eRenderMode1::TRIANGLES;
            }
            else{
                entity->mode3 = eRenderMode3::NOT_TEXTURIZED;
                entity->mode1 = eRenderMode1::TRIANGLES_INTERPOLATED;
            } break;
	}
}

void Application::OnMouseButtonDown( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {
		//if () {
			//Analyze which button has been pressed
		//}
	}
}

void Application::OnMouseButtonUp( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {

	}
}

void Application::OnMouseMove(SDL_MouseMotionEvent event)
{

}

void Application::OnWheel(SDL_MouseWheelEvent event)
{
	float dy = event.preciseY;

	
}

void Application::OnFileChanged(const char* filename)
{ 
	Shader::ReloadSingleShader(filename);
}
