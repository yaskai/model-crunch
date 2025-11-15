#ifndef SPRITESHEET_H_
#define SPRITESHEET_H_

#include <stdint.h>
#include "raylib.h"

typedef struct {
	uint32_t cols, rows;
	uint32_t frame_w, frame_h;
	uint32_t frame_count;
	Rectangle *frame_rec;
	Texture2D texture;
} Spritesheet;

Spritesheet SpritesheetInit(uint32_t w, uint32_t h, Texture2D texture);
void SpritesheetClose(Spritesheet *spritesheet);
uint32_t GetFrame(Spritesheet *spritesheet, uint32_t c, uint32_t r);
void DrawSprite(Spritesheet *spritesheet, Vector2 position, Rectangle spr_rec, float alpha);
Spritesheet ModelToSprite(int w, int h, Model model, ModelAnimation *animations, int anim_id, Camera3D *cam, RenderTexture2D *export_tex);

#endif // !SPRITESHEET_H_
