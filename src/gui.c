#include <stdint.h>
#include "lights.h"
#include "raylib.h"
#include "raymath.h"
#include "spritesheet.h"
#include "gui.h"

#define RAYGUI_IMPLEMENTATION
#include "include/raygui.h"
#undef RAYGUI_IMPLEMENTATION

#define GUI_WINDOW_FILE_DIALOG_IMPLEMENTATION
#include "gui_window_file_dialog.h"

#include "include/styles/style_cyber.h"             // raygui style: cyber
#include "include/styles/style_jungle.h"            // raygui style: jungle
#include "include/styles/style_lavanda.h"           // raygui style: lavanda
#include "include/styles/style_dark.h"              // raygui style: dark
#include "include/styles/style_bluish.h"            // raygui style: bluish
#include "include/styles/style_terminal.h"          // raygui style: terminal
#include "include/styles/style_cherry.h" 			// raygui style: cherry

Vector2 scale;

GuiWindowFileDialogState fd_state;
char import_path[512] = {0};
char export_path[512] = {0};

#define UP (Vector3){0, 1, 0}
#define MAX_PITCH 89.0f
float pitch = 0.0f, yaw = 0.0f, roll = 0.0f;
float cam_dist = 10.0f;

Vector2 sprite_canvas_pos = (Vector2){800, 200};
Vector2 sprite_canvas_drag_pos = (Vector2){0, 0};
bool sprite_canvas_drag = false;

void GuiInit(GUI *gui, Config *conf, LightHandler *lh) {
	GuiLoadStyleCyber();
	gui->scale = (Vector2){ ((float)conf->ww / V_WIDTH), ((float)conf->wh / V_HEIGHT) };
	scale = gui->scale;

	fd_state = InitGuiWindowFileDialog(GetWorkingDirectory());
	fd_state.windowBounds = RecScaled( ((float)conf->ww * 0.025f), ((float)conf->wh * 0.25f), 700, 500 );

	gui->model_cam = (Camera3D) {
		.position   = {0, 0, 0},
		.target  	= {0, 0, 1},
		.up			= UP,
		.fovy		= 90,
		.projection = CAMERA_PERSPECTIVE
	};

	gui->sprite_cam = (Camera2D) {
		.offset		= Vector2Zero(),
		.target		= Vector2Zero(),
		.zoom		= 1.0f,
		.rotation 	= 0.0f
	};

	gui->model_canvas = LoadRenderTexture(conf->ww, conf->wh);
	gui->sprite_canvas = LoadRenderTexture(64, 64);

	SetTextureFilter(gui->sprite_canvas.texture, TEXTURE_FILTER_POINT);

	gui->model_anim_id = 0, gui->model_anim_frame = 0;

	gui->lh = lh;

	GuiSetStyle(DEFAULT, TEXT_SIZE, 16 * gui->scale.x);
}

void GuiUpdate(GUI *gui) {
	GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
	GuiSetStyle(BUTTON, TEXT_PADDING, 16);
	GuiSetStyle(DEFAULT, TEXT_SIZE, 16 * gui->scale.x);

	if(gui->flags & MODEL_OPEN) {
		DrawModelCanvas(gui);
		DrawSpriteCanvas(gui);
		
		if((gui->flags & LIGHTING_MODE) == 0) UpdateModelView(gui);
		else EditLights(gui);
	}

	// Import button
	if(GuiButton(RecScaled(0, 0, 150, 60), "#03#IMPORT")) {
		fd_state.windowActive = !fd_state.windowActive;
	}
	
	// Export button	
	if(GuiButton(RecScaled(150, 0, 150, 60), "#02#EXPORT") && (gui->flags & MODEL_OPEN)) {
		Spritesheet spritesheet = ModelToSprite(
			gui->sprite_canvas.texture.width, 
			gui->sprite_canvas.texture.height,
			gui->model,
			gui->model_anims,
			gui->model_anim_id,
			&gui->model_cam,
			&gui->export_tex);

		Image img = LoadImageFromTexture(spritesheet.texture);

		char *export_name = "";
		
		ExportImage(img, TextFormat("%s_%d.png", export_name, gui->model_anim_id));

		gui->model_anim_frame = 0;
	}

	// Animation track selection
	if(GuiButton(RecScaled(300, 0, 150, 60), "TRACK")) {
		gui->flags ^= TRACK_TAB;
	}

	// Ligthing button
	if(GuiButton(RecScaled(450, 0, 150, 60), "#145#LIGHTING")) {
		gui->flags ^= LIGHTING_MODE;
	}

	if(gui->flags & TRACK_TAB) {
		for(uint16_t i = 0; i < gui->model_anim_count; i++) 
			if(GuiButton(RecScaled(300, 60 + (30 * i), 150, 30), TextFormat("%d", i))) gui->model_anim_id = i;
	}

	if(fd_state.windowActive) {
		GuiSetStyle(DEFAULT, TEXT_SIZE, 10 * gui->scale.x);
		GuiSetStyle(BUTTON, TEXT_PADDING, 0);
		GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_MIDDLE);
		GuiWindowFileDialog(&fd_state);

		if(fd_state.SelectFilePressed && IsFileExtension(fd_state.fileNameText, ".glb")) {
			strcpy(import_path, TextFormat("%s" PATH_SEPERATOR "%s", fd_state.dirPathText, fd_state.fileNameText));
			LoadModelData(gui, import_path);
		}
	}
}

void GuiClose(GUI *gui) {
	UnloadModel(gui->model);
	UnloadModelAnimations(gui->model_anims, gui->model_anim_count);
	UnloadRenderTexture(gui->model_canvas);
	UnloadRenderTexture(gui->sprite_canvas);
	UnloadRenderTexture(gui->export_tex);
}

Rectangle RecScaled(float x, float y, float w, float h) {
	return (Rectangle){ x * scale.x, y * scale.y, w * scale.x, h * scale.y };
}

void LoadModelData(GUI *gui, char *path) {
	gui->model = LoadModel(path);

	for(int i = 0; i < gui->model.materialCount; i++)
		gui->model.materials[i].shader = gui->lh->shader;

	gui->model_anims = LoadModelAnimations(path, &gui->model_anim_count);
	gui->flags |= MODEL_OPEN;
}

void DrawModelCanvas(GUI *gui) {
	BeginTextureMode(gui->model_canvas);
	ClearBackground((Color){0, 0, 0, 0});
	BeginMode3D(gui->model_cam);

	UpdateModelAnimation(gui->model, gui->model_anims[gui->model_anim_id], gui->model_anim_frame++);
	DrawModelShaded(gui->model, Vector3Zero(), gui->lh);

	EndMode3D();
	EndTextureMode();

	DrawTextureRec(
		gui->model_canvas.texture,
		(Rectangle){0, 0, gui->model_canvas.texture.width, -gui->model_canvas.texture.height},
		Vector2Zero(),
		WHITE);
}

void DrawSpriteCanvas(GUI *gui) {
	BeginTextureMode(gui->sprite_canvas);
	ClearBackground((Color){0, 0, 0, 0});
	
	DrawTexturePro(
		gui->model_canvas.texture, 
		(Rectangle){0, 0, gui->model_canvas.texture.width, gui->model_canvas.texture.height},
		(Rectangle){0, 0, gui->sprite_canvas.texture.width, gui->sprite_canvas.texture.height},
		Vector2Zero(),
		0.0f,
		WHITE);
	
	EndTextureMode();

	Rectangle dest_rec = RecScaled(
		sprite_canvas_pos.x,
		sprite_canvas_pos.y,
		gui->sprite_canvas.texture.width * 4,
		gui->sprite_canvas.texture.height * 4);

	
	Rectangle window_rec = (Rectangle){ dest_rec.x - 10, dest_rec.y - 30, dest_rec.width + 10, dest_rec.height + 30 };

	GuiWindowBox(window_rec, "SPRITE VIEW");

	Vector2 delta = GetMouseDelta();

	if(CheckCollisionPointRec(GetMousePosition(), window_rec) && IsMouseButtonDown(0)) {
		sprite_canvas_drag = true;
		if(!sprite_canvas_drag) sprite_canvas_drag_pos = GetMousePosition(); 
	} else sprite_canvas_drag = false;

	if(sprite_canvas_drag) {
		sprite_canvas_pos.x += delta.x;
		sprite_canvas_pos.y += delta.y;
	}
	
	DrawTexturePro(
		gui->sprite_canvas.texture,
		(Rectangle){0, 0, gui->sprite_canvas.texture.width, gui->sprite_canvas.texture.height},
		dest_rec,
		Vector2Zero(),
		0.0f,
		WHITE);
}

void UpdateModelView(GUI *gui) {
	Camera3D *cam = &gui->model_cam;

	Vector3 cam_forward = Vector3Normalize(Vector3Subtract(cam->target, cam->position));
	Vector3 cam_right = Vector3Normalize(Vector3CrossProduct(cam_forward, UP));

	if(IsKeyPressed(KEY_HOME)) cam->position = Vector3Zero();

	Vector2 delta = GetMouseDelta();
	if(IsMouseButtonDown(1)) {
		yaw   += delta.x * 0.01f;
		pitch += delta.y * 0.01f;
		pitch = Clamp(pitch, -MAX_PITCH, MAX_PITCH);
	} 

	if(IsMouseButtonDown(2)) {
		Vector3 offset = Vector3Add(
			Vector3Scale(cam_right, -delta.x * 0.01f),
			Vector3Scale(UP, delta.y * 0.01f));

		cam->position = Vector3Add(cam->position, offset);
		cam->target = Vector3Add(cam->target, offset);
	} else cam_dist -= GetMouseWheelMove() * 0.25f;

	if(cam_dist < 0.0f) cam_dist = 0.0f;

	Vector3 offset = Vector3Zero();

	if(IsKeyDown(KEY_H)) offset = Vector3Scale(cam_right, -1);
	if(IsKeyDown(KEY_L)) offset = cam_right;
	if(IsKeyDown(KEY_J)) offset = Vector3Scale(UP, -1);
	if(IsKeyDown(KEY_K)) offset = UP;

	offset = Vector3Scale(offset, GetFrameTime());

	if(Vector3Length(offset) != 0) {	
		cam->position = Vector3Add(cam->position, offset);
		cam->target = Vector3Add(cam->target, offset);
		return;
	}

	cam->position = (Vector3) { 
		.x = cam->target.x + cam_dist * cos(pitch) * sin(yaw),
		.y = cam->target.y + cam_dist * sin(pitch),
		.z = cam->target.z + cam_dist * cos(pitch) * cos(yaw) 
	};
}

void EditLights(GUI *gui) {
	LightHandler *lh = gui->lh;
	Light *light = &lh->lights[0];
	
	Vector3 forward = Vector3Normalize(Vector3Subtract(gui->model_cam.target, gui->model_cam.position));
	Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, UP));



	if(IsKeyDown(KEY_LEFT_CONTROL)) light->range += GetMouseWheelMove() * 5.0f;
	else light->position = Vector3Add(light->position, Vector3Scale(forward, GetMouseWheelMove()));
	
	if(IsMouseButtonDown(1)) {
		Ray mouse_ray = GetMouseRay(GetMousePosition(), gui->model_cam);
		float dist = Vector3Distance(mouse_ray.position, light->position);
		light->position = Vector3Add(mouse_ray.position, Vector3Scale(mouse_ray.direction, Vector3Distance(light->position, mouse_ray.position)));
	}
	
	BeginMode3D(gui->model_cam);
	DrawSphere(light->position, 1.0f, ORANGE);
	DrawSphereWires(light->position, light->range * 0.25f, 32, 32, ColorAlpha(light->color, 0.5f));
	EndMode3D();
}

