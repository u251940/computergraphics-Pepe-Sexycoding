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
    delete texture;
    delete shader;
}

void Application::Init(void)
{
	std::cout << "Initiating app..." << std::endl;


    // Create camera
    camera = new Camera();

 
    camera->LookAt(Vector3(0.0f, 1.5f, 3.0f), Vector3(0.0f, 1.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f));    
    camera->SetPerspective(45.0f, (float)window_width / window_height, 0.1f, 10000.0f);

    distance_to_target = (camera->eye - camera->center).Length();
    
    mesh = new Mesh();
    mesh->CreateQuad();

    //Initializing current task
    currentTask = Task::FILTERS;

    shader = Shader::Get("/shaders/quad.vs", "/shaders/quad.fs");
    texture = Texture::Get("images/fruits.png");
    if(!texture){
        std::cout << "ERROR: Texture failed to load!" << std::endl;
        return; // Stop, do not continue
    }
    if(!shader){
        std::cout << "ERROR: Shader failed to load!" << std::endl;
        return;
    }
    currentTask = Task::QUAD;
    
    time = 0.0f;
   

//Material initialization    
    Material* myMaterial = new Material();
    myMaterial->shader = Shader::Get("shaders/Lab5/Phong.vs", "shaders/Lab5/Phong.fs");
    myMaterial->texture = Texture::Get("textures/anna_color_specular.tga");
    if(!myMaterial->texture){
        std::cout << "ERROR: Texture failed to load!" << std::endl;
        return; // Stop, do not continue
    }

    myMaterial->colorComponents = Vector3(1.0f, 0.4f, 0.32f); 
    myMaterial->kCoefficients = Vector3(0.2f, 0.1f, 0.12f);
    myMaterial->shininess = 40.0f;

    entity = new Entity("meshes/anna.obj", myMaterial);
    entity->model_matrix.SetIdentity();

    Lights.clear();

    sLight light1;
    light1.position = Vector3(15.0f, 15.0f, 15.0f);
    light1.intensity = 5000.0f;
    Lights.push_back(light1);

    sLight light2;
    light2.position = Vector3(-10.0f, 12.0f, 5.0f);
    light2.intensity = 3000.0f;
    Lights.push_back(light2);

    sLight light3;
    light3.position = Vector3(0.0f, 8.0f, -10.0f);
    light3.intensity = 4000.0f;
    Lights.push_back(light3);
    
    uniforms.numLights = std::min((int)Lights.size(), MAX_LIGHTS);

    Matrix44 makeScale;
    makeScale.MakeScaleMatrix(4, 4, 4);
    entity->model_matrix = entity->model_matrix * makeScale;

    //Initializing currentLAB
    currentLAB = TaskL::LAB4;
}

// Render one frame
void Application::Render(void)
{
  if(currentLAB != TaskL::LAB5){
        shader->Enable();
        shader->SetVector2("resolution", Vector2(window_width, window_height));
        glDisable(GL_DEPTH_TEST);
        if(currentTask == Task::TRANSFORMATIONS || currentTask == Task::FILTERS){
            if(texture) shader->SetTexture("u_texture", texture);
            shader->SetUniform1("u_useTexture", true);
            shader->SetUniform1("time", time);
            shader->SetMatrix44("view", camera->view_matrix);
            shader->SetMatrix44("projection", camera->projection_matrix);
            shader->SetTexture("u_texture", texture);
            mesh->Render();
        }
        else{
            shader->SetUniform1("u_useTexture", false);
            mesh->Render();
        }


        if (currentTask == Task::FILTERS && texture != nullptr) {
            shader->SetTexture("u_texture", texture);
            shader->SetVector2("resolution", Vector2(window_width, window_height));

        }
        
        mesh->Render();
        shader->Disable();
    }  

    //Filters    
    if(currentLAB == TaskL::LAB5){
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        //entity->Render(camera);

        uniforms.viewProjectionMatrix = camera->viewprojection_matrix;
        uniforms.camera_pos = camera->eye;
        uniforms.ambientLight = 0.5f;

        

        for (int i = 0; i < uniforms.numLights; i++) {
            uniforms.lights[i] = Lights[i];
        }

        if (entity) {
            entity->Render(uniforms);
        }
     
    }
}

// Called after render
void Application::Update(float seconds_elapsed)
{
    time += seconds_elapsed;
}

//keyboard press event 
void Application::OnKeyPressed(SDL_KeyboardEvent event)
{
    // KEY CODES: https://wiki.libsdl.org/SDL2/SDL_Keycode
    switch (event.keysym.sym) {
    case SDLK_ESCAPE: exit(0); break; // ESC key, kill the app


     //---Task and subtask interactivity---
    case SDLK_l: {
        if (currentLAB == TaskL::LAB5) {
            currentLAB = TaskL::LAB4;
            break;
        }
        
        else {
            currentLAB = TaskL::LAB5;
            break;
        }
    }
            
    case SDLK_a: {
    
        if (currentTask == Task::FORMULAS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/ColorGradient.fs");

            break;
        }

        else if (currentTask == Task::FILTERS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/BlackWhite.fs");

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/ChromaticAberration.fs");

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
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Negative.fs");


            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Rotate.fs");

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
            shader = Shader::Get("/shaders/quad.vs", "/shaders/YellowFilter.fs");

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
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Burned.fs");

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
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Focused.fs");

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
            shader = Shader::Get("/shaders/quad.vs", "/shaders/Blurr.fs");

            break;
        }

        else if (currentTask == Task::TRANSFORMATIONS) {
            //Code to be written once freature implemented

            break;
        }


        else break;
    }


    case SDLK_g: {
        if (currentLAB == TaskL::LAB5)
            entity->material->shader = Shader::Get("shaders/Lab5/Gouraud.vs", "shaders/Lab5/Gouraud.fs");
        break;
    }

    case SDLK_p: {
        if (currentLAB == TaskL::LAB5)
            entity->material->shader = Shader::Get("shaders/Lab5/Phong.vs", "shaders/Lab5/Phong.fs");
        break;
    }

    case SDLK_PLUS: {}


    case SDLK_MINUS: {}


    case SDLK_1: {
        
        
        if(currentLAB == TaskL::LAB5){
            uniforms.numLights = 1;
        }
        
        else{
            if (currentTask == Task::QUAD) break;
            currentTask = Task::QUAD;
            shader = Shader::Get("/shaders/quad.vs", "/shaders/quad.fs");
        }
        
        break;
    }


    case SDLK_2: {
        
        if(currentLAB == TaskL::LAB5){
            uniforms.numLights = 2;
        }
        
        else{
            if (currentTask == Task::FORMULAS) break;

            currentTask = Task::FORMULAS;
            shader = Shader::Get("/shaders/quad.vs", "/shaders/ColorGradient.fs");
        }
        break;
    }

    case SDLK_3: {
        
        if(currentLAB == TaskL::LAB5){
            uniforms.numLights = 3;
        }
        else{
            if (currentTask == Task::FILTERS) break;
            currentTask = Task::FILTERS;
            shader = Shader::Get("/shaders/quad.vs", "/shaders/BlackWhite.fs");

        }
        break;
    }

    case SDLK_4: {
        if(currentLAB == TaskL::LAB4){
            if (currentTask == Task::TRANSFORMATIONS) break;
            currentTask = Task::TRANSFORMATIONS;
            shader = Shader::Get("/shaders/quad.vs", "/shaders/quad.fs");

        }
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
