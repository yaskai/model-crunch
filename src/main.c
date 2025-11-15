#include "raylib.h"
#include "../include/resource_dir.h"
#include "include/raygui.h"
#include "conf.h"
#include "lights.h"
#include "gui.h"

int main() {
	int ww = 1920, wh = 1080, fps = 60;
	uint window_flags = 0;

	Config conf = {0};
	ReadConfig(&conf, "options.conf");
	ApplyConfig(&conf, &ww, &wh, &fps, &window_flags);
	
	SetConfigFlags(window_flags);		
	InitWindow(ww, wh, "Model Crunch");
	SetTargetFPS(fps);
	HideCursor();
	
	SearchAndSetResourceDir("resources");

	LightHandler lh = {0};
	LightsInit(&lh);

	GUI gui = {0};
	GuiInit(&gui, &conf, &lh);
	
	while(!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);

		LightsUpdate(&lh);
		GuiUpdate(&gui);

		GuiDrawIcon(ICON_CURSOR_CLASSIC, GetMouseX(), GetMouseY(), 2, GetColor(GuiGetStyle(DEFAULT, TEXT_COLOR_FOCUSED)));

		EndDrawing();
	}
	
	GuiClose(&gui);
	LightsClose(&lh);
	CloseWindow();
	return 0;
}

