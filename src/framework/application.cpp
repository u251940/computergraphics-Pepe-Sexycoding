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
    /*entity = new Entity("/meshes/anna.obj", "/textures/anna_color_specular.tga", true, false, false);
    entity2 = new Entity("/meshes/lee.obj", "/textures/lee_color_specular.tga", false, true, true);
    entity3 = new Entity("/meshes/cleo.obj", "/textures/cleo_color_specular.tga", false, true, false);
    entity->mode1 = eRenderMode1::TRIANGLES_INTERPOLATED;
    entity->mode2 = eRenderMode2::OCCLUSION;
    entity2->mode1 = eRenderMode1::TRIANGLES_INTERPOLATED;
    entity2->mode2 = eRenderMode2::OCCLUSION;
    entity3->mode1 = eRenderMode1::TRIANGLES_INTERPOLATED;
    entity3->mode2 = eRenderMode2::OCCLUSION;
    eRenderMode4 mode4 = eRenderMode4::SINGLE_ENTITY;
    
    
    Matrix44 tr_entity2;
    tr_entity2.MakeTranslationMatrix(1, 1, -1);

    Matrix44 tr_entity3;
    tr_entity3.MakeTranslationMatrix(-1, 0, 1);

    Matrix44 sc_entity2;
    sc_entity2.MakeScaleMatrix(2, 2, 2);

    Matrix44 sc_entity3;
    sc_entity3.MakeScaleMatrix(5, 5, 5);
    
    Vector3 ya = Vector3(0, 1, 0);

    Matrix44 ro_entity2;
    ro_entity2.MakeRotationMatrix(0.1f, ya);

    Matrix44 ro_entity3;
    ro_entity3.MakeRotationMatrix(0.5f, ya);
    
    tr_entity2 = tr_entity2 * ro_entity2 * sc_entity2;
    tr_entity3 = tr_entity3 * ro_entity3 * sc_entity3;
    
    entity2->Update2(tr_entity2);
    entity3->Update2(tr_entity3);
    

	Matrix44 Scale, Translation;
	Scale.MakeScaleMatrix(5, 5, 5);
	Translation.MakeTranslationMatrix(0, 0, 0);

	entity->model_matrix = entity->model_matrix * Translation * Scale;*/ //Lab 2
    // Create camera
    camera = new Camera();
    camera->LookAt(Vector3(0,0,5), Vector3(0,0,0), Vector3(0,1,0));
    camera->SetPerspective(50.0f, (float)window_width/window_height, 0.1f, 100.0f);
	//camera->SetOrthographic(-10, 10, -10, 10, 0.2f, 50.0f);
    distance_to_target = (camera->eye - camera->center).Length();
    
    mesh = new Mesh();
    mesh->CreateQuad();
    shader = Shader::Get("/shaders/quad.vs", "/shaders/quad.fs", nullptr);
}

// Render one frame
void Application::Render(void)
{
    
    /*framebuffer.Fill(Color::BLACK);
    zbuffer.Fill(std::numeric_limits<float>::infinity());
    entity->Render(&framebuffer, camera, Color::WHITE, &zbuffer);
    if(mode4 == eRenderMode4::MULTIPLE_ENTITIES){
        entity2->Render(&framebuffer, camera, Color::WHITE, &zbuffer);
        entity3->Render(&framebuffer, camera, Color::WHITE, &zbuffer);
    }
    
    framebuffer.Render();*/ //Lab 2
    
    shader->Enable();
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
                entity->mode1 = eRenderMode1::TRIANGLES;
            }
            else{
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
				if (camera->near_plane + 0.5f > camera->far_plane) {
					std::cout << "Near plane can't be larger than Far\n";                    
				}
				else {
                    camera->near_plane += 0.5f;
					std::cout << "Near plane larger by:\n";
                    printf("%f\n", camera->near_plane);

					camera->UpdateProjectionMatrix();
				}
				break;
			}

			else if (currentProperty == CAMERA_FAR) {
				std::cout << "Far plane larger by:\n";
                printf("%f\n", camera->far_plane);

				camera->far_plane = camera->far_plane + 0.5f;
				camera->UpdateProjectionMatrix();
				break;
			}

			else if (currentProperty == FOV) {
                if (camera->fov + 1.0f >= 90) {
                    std::cout << "Didn't increase FOV: \nFov can't be higher than 90!\n";
                    break;
                }
				std::cout << "FOV larger\n";
                camera->fov += 1.0f;
				camera->UpdateProjectionMatrix();
				break;
			}


		case SDLK_MINUS:
			if (currentProperty == CAMERA_NEAR) {
				std::cout << "Near plane smaller by:\n";
                printf("%f\n", camera->near_plane);

				camera->near_plane = camera->near_plane - 0.5f;
				camera->UpdateProjectionMatrix();
				break;
			}

			else if (currentProperty == CAMERA_FAR) {
				if (camera->far_plane - 0.5f < camera->near_plane) {
					std::cout << "Far plane can't be smaller than near_plane\n";
                    break;
				}
                else {
                    camera->far_plane -= 0.5f;
                    std::cout << "Far plane smaller:\n";
                    printf("%f\n", camera->far_plane);
                    camera->UpdateProjectionMatrix();
                    break;
                }
			}

			else if (currentProperty == FOV) {
				if (camera->fov - 1.0f <= 0) {
					std::cout << "Didn't reduce Fov: \nFov can't be 0 nor negative!\n";
					camera->fov = camera->fov + 1.f;
                    break;
				}
                camera->fov -= 1.0f;
				camera->UpdateProjectionMatrix();
                std::cout << "FOV smaller\n";
				break;
			}
        
        case SDLK_1:
            mode4 = eRenderMode4::SINGLE_ENTITY;
            entity->model_matrix = entity->base_model_matrix;
            entity2->model_matrix = entity2->base_model_matrix;
            entity3->model_matrix = entity3->base_model_matrix; 
            break;
            
        case SDLK_2:
            mode4 = eRenderMode4::MULTIPLE_ENTITIES;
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
    std::cout << "Mouse move: dragging=" << dragging << ", state=" << mouse_state << "\n";
    mouse_position = Vector2((float)event.x, (float)event.y);
    mouse_delta = Vector2((float)event.xrel, (float)event.yrel);

    if (!camera || !dragging) return;

    if (mouse_state == 1) {
        // Orbit: rotate eye around center
        float yaw = mouse_delta.x * 0.005f;
        float pitch = mouse_delta.y * 0.005f;

        Vector3 dir = camera->eye - camera->center;
        float radius = dir.Length();

        // Convert to spherical
        float theta = atan2f(dir.z, dir.x);
        float phi = asinf(dir.y / radius);

        // Apply rotation
        theta -= yaw;
        phi += pitch;
        phi = clamp(phi, -1.5f, 1.5f);

        // Back to Cartesian
        dir.x = radius * cosf(phi) * cosf(theta);
        dir.y = radius * sinf(phi);
        dir.z = radius * cosf(phi) * sinf(theta);

        camera->eye = camera->center + dir;
        distance_to_target = radius;
        camera->UpdateViewMatrix();
    }
    else if (mouse_state == 4) {
        // Pan: move center (and eye) in camera local XY
        float sx = 1.0f, sy = 1.0f;
        if (camera->type == Camera::ORTHOGRAPHIC) {
            sx = (camera->right - camera->left) / (float)window_width;
            sy = (camera->top - camera->bottom) / (float)window_height;
        } else {
            sx = sy = 0.01f; // sensitivity
        }

        Vector3 localDelta(mouse_delta.x * sx, -mouse_delta.y * sy, 0.0f);
        Vector3 worldDelta = camera->GetLocalVector(localDelta);

        camera->center = camera->center + worldDelta;
        camera->eye = camera->eye + worldDelta;
        camera->UpdateViewMatrix();
    }
}

void Application::OnWheel(SDL_MouseWheelEvent event)
{
    if (!camera) return;

    if (camera->type == Camera::ORTHOGRAPHIC){
        float zoomFactor = 1.0f - 0.1f * event.preciseY; // 10% per scroll tick
        camera->left   *= zoomFactor;
        camera->right  *= zoomFactor;
        camera->top    *= zoomFactor;
        camera->bottom *= zoomFactor;
        camera->UpdateProjectionMatrix();
    }
    
    if (camera->type == Camera::PERSPECTIVE){
        Vector3 dir = (camera->center - camera->eye);
        float distance = dir.Length();
        dir.Normalize();

        float zoomSpeed = 0.2f; // tweak
        float zoomDelta = distance * zoomSpeed * -event.preciseY; // negative for natural scroll

        // Move eye along dir toward/away from center
        camera->eye = camera->eye + dir * zoomDelta;
        distance_to_target = (camera->eye - camera->center).Length();
        camera->UpdateViewMatrix();
    }
}

void Application::OnFileChanged(const char* filename)
{ 
	Shader::ReloadSingleShader(filename);
}
