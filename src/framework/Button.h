#include "image.h"


class Button {
	enum class ButtonType {
		Pencil, Eraser, Line, Rectangle, Triangle,
		ClearIMage, LoadImage, SaveImage, ColorBlack,
		ColorWhite, ColorRed, ColorGreen, ColorBlue, ColorYellow,
		ColorPink, ColorGrey, ColorBrown
	}

	struct Button {
		Image icon;
		Vector2 pos;
		Vector2 size;
		ButtonType type;
	};

	bool IsMouseInside(Vector2 m);
};