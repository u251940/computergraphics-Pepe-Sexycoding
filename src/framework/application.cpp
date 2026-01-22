#include "application.h"
#include "mesh.h"
#include "shader.h"
#include "utils.h" 

Application::Application(const char* caption, int width, int height)
: toolbar(Vector2(float(width), float(height)))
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
	//Initializing canvas for user to paint
	canvas.Resize(w, h);
	canvas.Fill(Color::BLACK);
}

Application::~Application()
{
}

void Application::Init(void)
{
	std::cout << "Initiating app..." << std::endl;
    //particleSystem.Init(GetWindowSize());

	//Initializing Canvas
	canvas.Resize(framebuffer.width, framebuffer.height);
	canvas.Fill(Color::BLACK);

	//Initializing buttons
	buttons.clear();
	AddAllButtons();

}

// Render one frame
void Application::Render(void)
{
	// 
	/*framebuffer.DrawLineDDA(50, 50, 150, 100, Color::GREEN);
	framebuffer.DrawRect(11, 11, 111, 111, Color::PURPLE, 1, true, Color::YELLOW);*/
    
    framebuffer.Fill(Color::BLACK);
    
    toolbar.Render(&framebuffer);
    
    //particleSystem.Render(&framebuffer);
    
	//copying canvas to framebuffer;
	/*framebuffer = canvas;

	for (const auto& b : buttons) {
		framebuffer.DrawImage(b.icon, (int)b.pos.x, (int)b.pos.y);
	}*/
	framebuffer.Render();
}

// Called after render
void Application::Update(float seconds_elapsed)
{
    //particleSystem.Update(seconds_elapsed);
}

//keyboard press event 
void Application::OnKeyPressed( SDL_KeyboardEvent event )
{
	// KEY CODES: https://wiki.libsdl.org/SDL2/SDL_Keycode
	switch(event.keysym.sym) {
		case SDLK_ESCAPE: exit(0); break; // ESC key, kill the app
	}
}

void Application::OnMouseButtonDown( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {
		if (event.y < 2 * iconWidth + iconSpace) {
			//Analyze which button has been pressed
		}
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

void Application::AddButton(ButtonType type, const char* filename, int x, int y, int size) {
	Image icon;
	icon.LoadPNG(filename);
	buttons.emplace_back(type, icon, Vector2(x,y), Vector2(size, size));
}

void Application::AddAllButtons() {
	//Adding action Buttons
	AddButton(ButtonType::Pencil, "res/images/pencil.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::Eraser, "res/images/eraser.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::Triangle, "res/images/triangle.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::Line, "res/images/line.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::Rectangle, "res/images/rectangle.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::ClearImage, "res/images/clear.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::LoadImage, "res/images/load.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::SaveImage, "res/images/save.png", iconX, iconY, iconWidth);
	iconX += iconWidth + iconSpace;

	//Adding colors
	int firstRow = iconY;
	int secondRow = iconY + iconSpace + iconWidth;

	AddButton(ButtonType::ColorBlack, "res/images/black.png", iconX, firstRow, iconWidth);
	AddButton(ButtonType::ColorWhite, "res/images/white.png", iconX, secondRow, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::ColorBlue, "res/images/blue.png", iconX, firstRow, iconWidth);
	AddButton(ButtonType::ColorCyan, "res/images/cyan.png", iconX, secondRow, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::ColorGreen, "res/images/green.png", iconX, firstRow, iconWidth);
	AddButton(ButtonType::ColorYellow, "res/images/yellow.png", iconX, secondRow, iconWidth);
	iconX += iconWidth + iconSpace;
	AddButton(ButtonType::ColorRed, "res/images/red.png", iconX, firstRow, iconWidth);
	AddButton(ButtonType::ColorPink, "res/images/pink.png", iconX, secondRow, iconWidth);
}
