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
    // 1. Start from canvas
    framebuffer = canvas;

    // 2. Draw toolbar background
    toolbar.Render(&framebuffer);

    // 3. Draw toolbar buttons ON TOP
    for (const auto& b : buttons) {
        framebuffer.DrawImage(b.icon, (int)b.pos.x, (int)b.pos.y);
    }
    

    // 4. Particles last (optional)
    //particleSystem.Render(&framebuffer);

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
        mouse_position = Vector2(event.x, event.y);
        dragging = true;
        dragStart = mouse_position;
	}
}

void Application::OnMouseButtonUp( SDL_MouseButtonEvent event )
{
	if (event.button == SDL_BUTTON_LEFT) {
        mouse_position = Vector2(event.x, event.y);
        dragging = false;
        lastMouse = mouse_position;
        
        if(event.y < toolbar.size.y){
            CheckToolbarClick(mouse_position);
        }
	}
}

void Application::OnMouseMove(SDL_MouseMotionEvent event)
{
    mouse_position = Vector2(event.x, event.y);
}

void Application::OnWheel(SDL_MouseWheelEvent event)
{
	float dy = event.preciseY;

	// ...
}

void Application::OnFileChanged(const char* filename)
{ 
	Shader::ReloadSingleShader(filename);
}

void Application::AddButton(ButtonType type, const char* filename, int x, int y, int size) {
    iconX = iconSpace;
	Image icon;
	icon.LoadPNG(filename);
	buttons.emplace_back(type, icon, Vector2(x,y), Vector2(size, size));
}

void Application::CheckToolbarClick(const Vector2& mousePos)
{
    for (auto& btn : buttons)
    {
        float left   = btn.pos.x;
        float top    = btn.pos.y;
        float right  = btn.pos.x + btn.size.x;
        float bottom = btn.pos.y + btn.size.y;

        if (mousePos.x >= left && mousePos.x <= right &&
            mousePos.y >= top  && mousePos.y <= bottom)
        {
            // Determine if it's a tool or color
            switch (btn.type)
            {
                case ButtonType::Pencil:
                case ButtonType::Eraser:
                case ButtonType::Line:
                case ButtonType::Rectangle:
                case ButtonType::Triangle:
                case ButtonType::ClearImage:
                case ButtonType::LoadImage:
                case ButtonType::SaveImage:
                    currentTool = btn.type; // update tool
                    break;

                case ButtonType::ColorBlack:
                    currentColor = Color::BLACK;
                    break;
                case ButtonType::ColorWhite:
                    currentColor = Color::WHITE;
                    break;
                case ButtonType::ColorRed:
                    currentColor = Color::RED;
                    break;
                case ButtonType::ColorGreen:
                    currentColor = Color::GREEN;
                    break;
                case ButtonType::ColorBlue:
                    currentColor = Color::BLUE;
                    break;
                case ButtonType::ColorYellow:
                    currentColor = Color::YELLOW;
                    break;
                case ButtonType::ColorPink:
                    currentColor = Color::PINK;
                    break;
                case ButtonType::ColorCyan:
                    currentColor = Color::CYAN;
                    break;
            }

            break; // stop at first hit
        }
    }
}

void Application::AddAllButtons() {
    iconX = iconSpace;
    int firstRow = iconY;
    int secondRow = iconY + iconSpace + iconWidth;

    // Adding action buttons
    AddButton(ButtonType::Pencil, "/Users/pepe/CGFrameworkStudent/res/images/pencil.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::Eraser, "/Users/pepe/CGFrameworkStudent/res/images/eraser.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::Triangle, "/Users/pepe/CGFrameworkStudent/res/images/triangle.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::Line, "/Users/pepe/CGFrameworkStudent/res/images/line.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::Rectangle, "/Users/pepe/CGFrameworkStudent/res/images/rectangle.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::ClearImage, "/Users/pepe/CGFrameworkStudent/res/images/clear.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::LoadImage, "/Users/pepe/CGFrameworkStudent/res/images/load.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::SaveImage, "/Users/pepe/CGFrameworkStudent/res/images/save.png", iconX, iconY, iconWidth);
    iconX += iconWidth + iconSpace;

    // Reset iconX for colors
    iconX = iconSpace;

    // Adding color buttons
    AddButton(ButtonType::ColorBlack, "/Users/pepe/CGFrameworkStudent/res/images/black.png", iconX, firstRow, iconWidth);
    AddButton(ButtonType::ColorWhite, "/Users/pepe/CGFrameworkStudent/res/images/white.png", iconX, secondRow, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::ColorBlue, "/Users/pepe/CGFrameworkStudent/res/images/blue.png", iconX, firstRow, iconWidth);
    AddButton(ButtonType::ColorCyan, "/Users/pepe/CGFrameworkStudent/res/images/cyan.png", iconX, secondRow, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::ColorGreen, "/Users/pepe/CGFrameworkStudent/res/images/green.png", iconX, firstRow, iconWidth);
    AddButton(ButtonType::ColorYellow, "/Users/pepe/CGFrameworkStudent/res/images/yellow.png", iconX, secondRow, iconWidth);
    iconX += iconWidth + iconSpace;
    AddButton(ButtonType::ColorRed, "/Users/pepe/CGFrameworkStudent/res/images/red.png", iconX, firstRow, iconWidth);
    AddButton(ButtonType::ColorPink, "/Users/pepe/CGFrameworkStudent/res/images/pink.png", iconX, secondRow, iconWidth);
}
