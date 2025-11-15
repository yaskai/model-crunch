#ifndef UI_H_
#define UI_H_

#include <stdint.h>
#include "raylib.h"
#include "conf.h"
#include "lights.h"

#define V_WIDTH		1366	
#define V_HEIGHT 	768	

#define UI_SHOW			0x01
#define MODEL_OPEN		0x02
#define TRACK_TAB		0x04
#define LIGHTING_MODE	0x08
#define EXPORT_PROMPT	0x10

typedef struct {
	uint8_t flags;
	Vector2 scale;

	Model model;
	
	int model_anim_count;
	int model_anim_id;
	int model_anim_frame;
	ModelAnimation *model_anims;

	Camera3D model_cam;
	Camera2D sprite_cam;

	RenderTexture model_canvas;
	RenderTexture sprite_canvas;
	RenderTexture2D export_tex;

	LightHandler *lh;
} GUI;

void GuiInit(GUI *gui, Config *conf, LightHandler *lh);
void GuiUpdate(GUI *gui);
void GuiClose(GUI *gui);

Rectangle RecScaled(float x, float y, float w, float h);
void LoadModelData(GUI *gui, char *path);

void DrawModelCanvas(GUI *gui);
void DrawSpriteCanvas(GUI *gui);

void UpdateModelView(GUI *gui);
void EditLights(GUI *gui);

#endif // !GUI_H_
