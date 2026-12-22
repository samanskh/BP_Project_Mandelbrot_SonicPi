#include <stdio.h>
#include <stdlib.h>
#include "defs.h"
#include "utils.h"
#include "mandelbrotset.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <animation.cfg>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    Config cfg = {0};
    ImageState state = {0};
    bool ok = ReadConfig(fp, argv[1], &cfg, &state);
    fclose(fp);
    if (!ok)
        return EXIT_FAILURE;

    if (!InitImage(&state.bmFileData, state.height, state.width))
    {
        fprintf(stderr, "Could not allocate a bitmap for %d x %d\n", state.width, state.height);
        return EXIT_FAILURE;
    }

    ok = RenderFrame(&state);
    for (int i = 0; ok && i < cfg.CmdCount; i++)
    {
        const Cmd *command = &cfg.Commands[i];
        switch (command->cmd)
        {
            case ct_Center:
                ok = ChangeCenter(&state, command->cx, command->cy, command->steps);
                break;
            case ct_Zoom:
                ok = ChangeZoom(&state, command->zoom, command->steps);
                break;
            case ct_Rotate:
                ok = ChangeRotation(&state, command->angle, command->steps);
                break;
            case ct_Hold:
                ok = Hold(&state, command->steps);
                break;
        }
    }

    if (ok)
        printf("Wrote %d frames (%d x %d).\n", state.image_count, state.width, state.height);
    free(state.bmFileData.bmData);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
