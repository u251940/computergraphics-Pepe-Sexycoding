#include "Button.h"
#include "image.h"

bool Button::IsMouseInside(Vector2 m) {
	//Checking if mouse is in a pixel belonging to button
	return (m.x >= pos.x && m.x < pos.x + size.x &&
			m.y >= pos.y && m.y < pos.y + size.y)
}