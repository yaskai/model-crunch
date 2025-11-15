#include <stdint.h>
#include <string.h>
#include "raylib.h"
#include "raymath.h"
#include "lights.h"

void MakeLight(float range, Vector3 position, Color color, LightHandler *lh) {
	Light light = (Light) { 
		.enabled = 1,
		.range = range,
		.position = position,
		.color = color 
	};

	lh->lights[lh->light_count++] = light;
}

void DeleteLight(LightHandler *lh, int id) {
	for(uint8_t i = id; i < lh->light_count; i++)
		lh->lights[i] = lh->lights[i + 1];
	
	lh->light_count--;
}

void LightsInit(LightHandler *lh) {
	lh->light_count = 0;
	lh->shader = LoadShader("shaders/light_v.glsl", "shaders/light_f.glsl");
	
	int locs[6] = {
		GetShaderLocation( lh->shader,	"light_enabled"		),
		GetShaderLocation( lh->shader,	"light_ranges"		),
		GetShaderLocation( lh->shader,	"light_positions"	),
		GetShaderLocation( lh->shader,	"light_colors"		),
		GetShaderLocation( lh->shader,	"light_count"		),
		GetShaderLocation( lh->shader,	"ambient"			)
	};

	memcpy(&lh->shader_locs, &locs, sizeof(int) * 6);

	lh->ambient_color = ColorBrightness(WHITE, -0.95f);
	Vector3 ambient = Quantized(lh->ambient_color);
	SetShaderValue(lh->shader, lh->shader_locs[AMBIENT_LOC], &ambient, SHADER_UNIFORM_VEC3);

	MakeLight(30.1f, (Vector3){ 0, 3, -10 }, WHITE, lh);
}

void LightsClose(LightHandler *lh) {
	UnloadShader(lh->shader);
}

void LightsUpdate(LightHandler *lh) {
	int enabled[lh->light_count];
	float range[lh->light_count];
	Vector3 pos[lh->light_count];
	Vector3 clr[lh->light_count];

	SetShaderValue(lh->shader, lh->shader_locs[COUNT_LOC], &lh->light_count, SHADER_UNIFORM_INT);

	float time = GetTime();
	SetShaderValue(lh->shader, GetShaderLocation(lh->shader, "time"), &time, SHADER_UNIFORM_FLOAT);

	for(uint8_t i = 0; i < lh->light_count; i++) {
		enabled[i] = lh->lights[i].enabled;
		SetShaderValueV(lh->shader, lh->shader_locs[ENABLED_LOC], enabled, SHADER_UNIFORM_INT, lh->light_count);

		range[i] = lh->lights[i].range;
		SetShaderValueV(lh->shader, lh->shader_locs[RANGE_LOC], range, SHADER_UNIFORM_FLOAT, lh->light_count);

		pos[i] = lh->lights[i].position;
		SetShaderValueV(lh->shader, lh->shader_locs[POSITION_LOC], pos, SHADER_UNIFORM_VEC3, lh->light_count);

		clr[i] = Quantized(lh->lights[i].color);
		SetShaderValueV(lh->shader, lh->shader_locs[COLOR_LOC], clr, SHADER_UNIFORM_VEC3, lh->light_count);
	}
}

Vector3 Quantized(Color color) {
	return (Vector3) {
		color.r / 255.0f,
		color.g / 255.0f,
		color.b / 255.0f
	};
}

void DrawModelShaded(Model model, Vector3 position, LightHandler *lh) {
	BeginShaderMode(lh->shader);
	Matrix mat = model.transform;
	mat = MatrixMultiply(mat, MatrixTranslate(position.x, position.y, position.z));

	int mat_model_loc = GetShaderLocation(lh->shader, "mat_model");
	SetShaderValueMatrix(lh->shader, mat_model_loc, mat);

	DrawModel(model, position, 1.0f, WHITE);
	EndShaderMode();
}

