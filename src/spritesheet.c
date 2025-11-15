#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h>
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include "spritesheet.h"

Spritesheet SpritesheetInit(uint32_t w, uint32_t h, Texture2D texture) {
	Spritesheet spritesheet;

	spritesheet.texture = texture;
	
	spritesheet.frame_w = w;
	spritesheet.frame_h = h;

	spritesheet.cols = texture.width / w;
	spritesheet.rows = texture.height / h;
	spritesheet.frame_count = spritesheet.cols * spritesheet.rows;
	
	spritesheet.frame_rec = (Rectangle*)malloc(sizeof(Rectangle) * spritesheet.frame_count);

	for(uint32_t i = 0; i < spritesheet.frame_count; i++) {
		uint32_t c = i % spritesheet.cols;
		uint32_t r = i / spritesheet.cols;

		spritesheet.frame_rec[i] = (Rectangle) {
			c * spritesheet.frame_w,
			r * spritesheet.frame_h, 
			spritesheet.frame_w,
			spritesheet.frame_h
		};
	}
	
	return spritesheet;
}

void SpritesheetClose(Spritesheet *spritesheet) {
	free(spritesheet->frame_rec);
	UnloadTexture(spritesheet->texture);
}

uint32_t GetFrame(Spritesheet *spritesheet, uint32_t c, uint32_t r) {
	return c + r * spritesheet->cols;
}

void DrawSprite(Spritesheet *spritesheet, Vector2 position, Rectangle spr_rec, float alpha) {
	DrawTextureRec(spritesheet->texture, spr_rec, position, ColorAlpha(WHITE, alpha));
}

Spritesheet ModelToSprite(int w, int h, Model model, ModelAnimation *animations, int anim_id, Camera3D *cam, RenderTexture2D *export_tex) {
	Spritesheet spritesheet = {0};

	uint32_t frame_count = animations[anim_id].frameCount;
	
	RenderTexture2D frame_tex = LoadRenderTexture(w, h);
	RenderTexture2D sheet_tex = LoadRenderTexture(w * frame_count, h);
	UnloadRenderTexture(*export_tex);
	export_tex = &sheet_tex;

	for(uint32_t i = 0; i < frame_count; i++) {
		BeginTextureMode(frame_tex);
		ClearBackground((Color){0, 0, 0, 0});
		BeginMode3D(*cam);

		UpdateModelAnimation(model, animations[anim_id], i);
		DrawModel(model, Vector3Zero(), 1.0f, WHITE);

		EndMode3D();
		EndTextureMode();

		BeginTextureMode(sheet_tex);

		DrawTextureRec(
			frame_tex.texture,
			(Rectangle){0, 0, w, h},
			(Vector2){w * i, 0},
			WHITE);

		EndTextureMode();
	}

	spritesheet = SpritesheetInit(w, h, sheet_tex.texture);

	UnloadRenderTexture(frame_tex);
	return spritesheet;
}

