#pragma once
#include "image.h"

enum class ButtonType {
	Pencil, Eraser, Line, Rectangle, Triangle,
	ClearImage, LoadImage, SaveImage, ColorBlack,
	ColorWhite, ColorRed, ColorGreen, ColorBlue, ColorYellow,
	ColorPink, ColorCyan
};

class Button {

public:

	Image icon;
	Vector2 pos;
	Vector2 size;
	ButtonType type;

	Button(ButtonType type, Image Icon, Vector2 pos, Vector2 size);

	ButtonType getButton();

	bool IsMouseInside(Vector2 m);
};

class Toolbar {
    
public:
    Color color;
    Vector2 pos;
    Vector2 size;
    
    Toolbar(Vector2 windowSize);
    
    void Render(Image* framebuffer);
    
};
