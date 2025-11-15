#ifndef LIGHTS_H_
#define LIGHTS_H_

#include <stdint.h>
#include "raylib.h"

#define MAX_LIGHTS	8

enum SHADER_LOCS {
	ENABLED_LOC,
	RANGE_LOC,
	POSITION_LOC,
	COLOR_LOC,
	COUNT_LOC,
	AMBIENT_LOC
};

typedef struct {
	int enabled;
	float range;
	Vector3 position;
	Color color;
} Light;

typedef struct {
	uint8_t light_count;
	Light lights[MAX_LIGHTS];

	Color ambient_color;
	Shader shader;

	int shader_locs[5];
} LightHandler;

void MakeLight(float range, Vector3 position, Color color, LightHandler *lh);
void DeleteLight(LightHandler *lh, int id);

void LightsInit(LightHandler *lh);
void LightsClose(LightHandler *lh);
void LightsUpdate(LightHandler *lh);

Vector3 Quantized(Color color);
void DrawModelShaded(Model model, Vector3 position, LightHandler *lh);

#endif 
