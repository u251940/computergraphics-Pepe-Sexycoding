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


	Matrix44 Scale, Translation;
	Scale.MakeScaleMatrix(5, 5, 5);
	Translation.MakeTranslationMatrix(0, 0, 0);

	entity->model_matrix = entity->model_matrix * Translation * Scale;
    // Create camera
    camera = new Camera();
    camera->LookAt(Vector3(0,0,5), Vector3(0,0,0), Vector3(0,-1,0));
    //camera->SetPerspective(10.0f, (float)window_width/window_height, 0.1f, 100.0f);
	camera->SetOrthographic(-10, 10, -10, 10, 0.2f, 50.0f);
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
        
		//Texture and phong interactivity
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

		//Camera Interactivity
		case SDLK_n: 
			currentProperty = CAMERA_NEAR;
			std::cout << "Camera in Near Mode\n"; break;;

		case SDLK_f: 
			currentProperty = CAMERA_FAR;
			std::cout << "Camera in Far Mode\n"; break;

		case SDLK_v: 
			if (camera->type == Camera::PERSPECTIVE) {
				currentProperty = FOV;
				std::cout << "Camera in Fov Mode\n";
			}
			else {
				std::cout << "Camera in Orthographic Mode, FOV doesn't exist!\n";
			
			} break;

		case SDLK_PLUS:
			if (currentProperty == CAMERA_NEAR) {
				if (camera->near_plane + 0.1f > camera->far_plane) {
					std::cout << "Near plane can't be larger than Far\n";
					camera->near_plane = camera->near_plane - 0.1f;
				}
				else {
					std::cout << "Near plane larger\n";
					camera->near_plane = camera->near_plane + 0.1f;
					camera->UpdateProjectionMatrix();
				}
				break;
			}

			else if (currentProperty == CAMERA_FAR) {
				std::cout << "Far plane larger\n";
				camera->far_plane = camera->far_plane + 0.1f;
				camera->UpdateProjectionMatrix();
				break;
			}

			else if (currentProperty == FOV) {
				if (camera->fov + 0.1f <= 90) {
					std::cout << "Didn't increase FOV: \nFov can't be higher than 90!\n";
					camera->fov = camera->fov - 0.1f;
				}
				
				std::cout << "FOV larger\n";
				camera->fov = camera->fov + 0.1f;
				camera->UpdateProjectionMatrix();
				break;
			}break;

		case SDLK_MINUS:
			if (currentProperty == CAMERA_NEAR) {
				std::cout << "Near plane smaller\n";
				camera->near_plane = camera->near_plane - 0.1f;
				camera->UpdateProjectionMatrix();
				break;
			}
			else if (currentProperty == CAMERA_FAR) {
				if (camera->fov = camera->fov - 0.1f < camera->near_plane) {
					camera->far_plane = camera->far_plane + 0.1f;
					std::cout << "Far plane can't be smaller than near_plane\n";
				}
				std::cout << "Far plane smaller\n";
				camera->UpdateProjectionMatrix();
				break;
			}
			else if (currentProperty == FOV) {
				if (camera->fov - 0.1f <= 0) {
					std::cout << "Didn't reduce Fov: \nFov can't be 0 nor negative!\n";
					camera->fov = camera->fov + 0.1f;
				}
				camera->UpdateProjectionMatrix();
				break;
			}break;
	}
}

void Application::OnMouseButtonDown( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {
		//if () {
			//Analyze which button has been pressed
		}
	else if (event.button == SDL_BUTTON_RIGHT) {
		std::cout << "DRAGGING TRUE\n";
		dragging = true;
	}
}

void Application::OnMouseButtonUp( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {

	}

	if (event.button == SDL_BUTTON_RIGHT) {
		std::cout << "DRAGGING FALSE\n";
		dragging = false;
	}
}

void Application::OnMouseMove(SDL_MouseMotionEvent event)
{
		
		mouse_position = Vector2((float)event.x, (float)event.y);
		mouse_delta = Vector2((float)event.xrel, (float)event.yrel);

		if (!camera || !dragging)
			return;

		// Convert mouse pixels to world units (ORTHO case)
		float sx = 1.0f;
		float sy = 1.0f;

		if (camera->type == Camera::ORTHOGRAPHIC)
		{
			sx = (camera->right - camera->left) / (float)window_width;
			sy = (camera->top - camera->bottom) / (float)window_height;
		}
		else
		{
			// for perspective, use a small sensitivity (tweak later)
			sx = sy = 0.01f;
		}

		// Mouse Y goes down, camera local +Y goes up -> flip Y
		Vector3 localDelta(mouse_delta.x * sx, -mouse_delta.y * sy, 0.0f);

		// Convert camera-local movement into world movement
		Vector3 worldDelta = camera->GetLocalVector(localDelta);

		// Update target only (eye stays fixed)
		camera->center = camera->center + worldDelta;
		camera->UpdateViewMatrix();
	
}

void Application::OnWheel(SDL_MouseWheelEvent event)
{
	float dy = event.preciseY;

	
}

void Application::OnFileChanged(const char* filename)
{ 
	Shader::ReloadSingleShader(filename);
}
