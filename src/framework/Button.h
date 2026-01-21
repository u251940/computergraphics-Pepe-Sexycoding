#include "image.h"


class Button {
	enum class ButtonType {
		Pencil, Eraser, Line, Rectangle, Triangle,
		ClearIMage, LoadImage, SaveImage, ColorBlack,
		ColorWhite, ColorRed, ColorGreen, ColorBlue, ColorYellow,
		ColorPink, ColorGrey, ColorBrown
	};

	struct Attributes {
		Image icon;
		Vector2 pos;
		Vector2 size;
		ButtonType type;
	};

	Button(ButtonType type, Image Icon, Vector2 pos, Vector2 size);

	ButtonType getButton();

	bool IsMouseInside(Vector2 m);
};