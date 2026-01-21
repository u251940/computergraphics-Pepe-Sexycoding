#include "Button.h"
#include "image.h"

Button::Button(ButtonType type, Image icon, Vector2 pos, Vector2 size) {
	this->type = type;
	this->icon = icon;
	this->pos = pos;
	this->size = size;
};

ButtonType Button : getButton() {
	return type;
};



bool Button::IsMouseInside(Vector2 m) {
	//Checking if mouse is in a pixel belonging to button
	return (m.x >= pos.x && m.x < pos.x + size.x &&
		m.y >= pos.y && m.y < pos.y + size.y)


};