#ifndef DEFS_H
#define DEFS_H
#include "image_utils.h"

#define MAX_COMMANDS 100

typedef enum 
{
    ct_Center = 1,
    ct_Zoom = 2,
    ct_Rotate = 3,
    ct_Hold = 4
} cmd_type;


typedef struct _cmd
{
    cmd_type cmd;
    int steps;
    double cx,cy;
    double zoom;
    double angle;
} Cmd;


typedef struct _config
{
    Cmd Commands[MAX_COMMANDS];
    int CmdCount;
} Config;

typedef struct _image_state
{
    double cx, cy;
    double minx, maxx, miny, maxy;
    double angle;
    int height, width;
    int image_count;
    BitMapFile bmFileData;
} ImageState;
#endif