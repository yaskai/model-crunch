#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "conf.h"

typedef struct { const char *title; uint value; } FlagOpt;
const FlagOpt flag_opts[] = {
	{ "vsync", 			FLAG_VSYNC_HINT					},
	{ "fullscreen", 	FLAG_FULLSCREEN_MODE 			},
	{ "msaa4x", 		FLAG_MSAA_4X_HINT				},
	{ "borderless", 	FLAG_BORDERLESS_WINDOWED_MODE	},
	{ "highdpi",		FLAG_WINDOW_HIGHDPI				}
};

uint8_t opt_count = (sizeof(flag_opts) / sizeof(flag_opts[0]));

void ReadConfig(Config *conf, char *path) {
	FILE *pf = fopen(path, "r");

	if(pf) {
		puts("CONFIG FOUND!");
		conf->flags |= CONF_OPENED;
		
		char line[32];
		while(fgets(line, sizeof(line), pf)) {
			if(line[0] == COMMENT_MARKER) continue;	// Skip commented lines

			if(line[0] == 'r') {
				// Set resolution
				sscanf(line, "resolution: %dx%d", &conf->ww, &conf->wh);
			} else if(line[0] == 'f') {
				// Set framerate
				sscanf(line, "fps: %d", &conf->fps);
			} else if(line[0] == FLAG_MARKER) {
				// Set window flags
				char *flag_name = strtok(line + 1, "\n");

				for(uint8_t i = 0; i < opt_count; i++) if(strcmp(flag_name, flag_opts[i].title) == 0)
					conf->window_flags |= flag_opts[i].value;
			}

			printf("%s", line); 
		}
		
		printf("\n");
		
		fclose(pf);	// Close file
	} else printf("ERROR: COULD NOT OPEN FILE, \"%s\"\n", path);
}

void ApplyConfig(Config *conf, int *ww, int *wh, int *fps, uint *flags) {
	if((conf->flags & CONF_OPENED) == 0) return;

	conf->flags &= ~CONF_OPENED;
	*ww = conf->ww, *wh = conf->wh, *fps = conf->fps;
	*flags = conf->window_flags;
}

