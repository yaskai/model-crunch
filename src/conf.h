#ifndef CONF_H_ 
#define	CONF_H_ 

#include <stdint.h>
#include <sys/types.h>

#define COMMENT_MARKER	'#'
#define FLAG_MARKER		'_'

#define CONF_OPENED		0x01

typedef struct {
	uint8_t flags;
	uint window_flags;	
	int ww, wh;
	int fps;
} Config; 

void ReadConfig(Config *conf, char *path);
void WriteConfig(Config *conf, char *path);
void ApplyConfig(Config *conf, int *ww, int *wh, int *fps, uint *flags);

#endif // !CONF_H_
