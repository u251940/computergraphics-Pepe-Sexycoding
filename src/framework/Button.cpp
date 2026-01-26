#include "Button.h"
#include "image.h"

Button::Button(ButtonType type, Image icon, Vector2 pos, Vector2 size) {
	this->type = type;
	this->icon = icon;
	this->pos = pos;
	this->size = size;
}

ButtonType Button::getButton() {
	return type;
};



bool Button::IsMouseInside(Vector2 m) {
	//Checking if mouse is in a pixel belonging to button
	return (m.x >= pos.x && m.x < pos.x + size.x &&
		m.y >= pos.y && m.y < pos.y + size.y);
};

Toolbar::Toolbar(Vector2 windowSize){
    pos = Vector2(0, 0);
    size = Vector2(windowSize.x, 104);
    color = Color::GRAY;
};


void Toolbar::Render(Image* framebuffer){
    for(int x = 0; x < size.x; x++){
        for(int y = 0; y < size.y; y++){
            framebuffer->SetPixel(x, y, color);
        }
    }
};
