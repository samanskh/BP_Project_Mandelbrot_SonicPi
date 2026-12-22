#ifndef UTILS_H
#define UTILS_H

#include "defs.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <string.h>

static bool ReadPositiveInt(char **text, int *value)
{
    char *end;
    errno = 0;
    long number = strtol(*text, &end, 10);
    if (end == *text || errno != 0 || number <= 0 || number > INT_MAX)
        return false;
    *value = (int)number;
    *text = end;
    return true;
}

static bool ReadNumber(char **text, double *value)
{
    char *end;
    errno = 0;
    double number = strtod(*text, &end);
    if (end == *text || errno != 0 || !isfinite(number))
        return false;
    *value = number;
    *text = end;
    return true;
}

static void SkipSpaces(char **text)
{
    while (isspace((unsigned char)**text))
        (*text)++;
}

static bool ReadSeparator(char **text, char separator)
{
    SkipSpaces(text);
    if (**text != separator)
        return false;
    (*text)++;
    return true;
}

static bool ReadCommand(char *line, Cmd *command)
{
    char name[10];
    int offset = 0;
    if (sscanf(line, "%9s%n", name, &offset) != 1 || !isspace((unsigned char)line[offset]))
        return false;
    line += offset;

    if (strcmp(name, "zoom") == 0)
    {
        command->cmd = ct_Zoom;
        if (!ReadNumber(&line, &command->zoom) || command->zoom <= 0 || !ReadSeparator(&line, ':'))
            return false;
    }
    else if (strcmp(name, "center") == 0)
    {
        command->cmd = ct_Center;
        if (!ReadNumber(&line, &command->cx) || !ReadSeparator(&line, ',') ||
            !ReadNumber(&line, &command->cy) || !ReadSeparator(&line, ':'))
            return false;
    }
    else if (strcmp(name, "rotate") == 0)
    {
        command->cmd = ct_Rotate;
        if (!ReadNumber(&line, &command->angle) || !ReadSeparator(&line, ':'))
            return false;
    }
    else if (strcmp(name, "hold") == 0)
        command->cmd = ct_Hold;
    else
        return false;

    if (!ReadPositiveInt(&line, &command->steps))
        return false;
    SkipSpaces(&line);
    return *line == '\0';
}

static bool ReadConfig(FILE *fp, const char *path, Config *cfg, ImageState *state)
{
    char buffer[256];
    size_t lineNumber = 0;
    int fields = 0;
    int frameCount = 1;
    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        lineNumber++;
        if (strchr(buffer, '\n') == NULL && !feof(fp))
        {
            fprintf(stderr, "%s:%zu: config line is too long\n", path, lineNumber);
            return false;
        }
        char *line = buffer;
        SkipSpaces(&line);
        if (*line == '\0')
            continue;

        bool valid;
        if (fields == 0)
        {
            valid = ReadPositiveInt(&line, &state->width) && ReadSeparator(&line, '*') &&
                    ReadPositiveInt(&line, &state->height);
            SkipSpaces(&line);
            valid = valid && *line == '\0';
            fields++;
        }
        else if (fields == 1)
        {
            valid = ReadNumber(&line, &state->minx) && ReadSeparator(&line, ',') &&
                    ReadNumber(&line, &state->maxx) && ReadSeparator(&line, ',') &&
                    ReadNumber(&line, &state->miny) && ReadSeparator(&line, ',') &&
                    ReadNumber(&line, &state->maxy);
            SkipSpaces(&line);
            valid = valid && *line == '\0' && state->minx < state->maxx && state->miny < state->maxy &&
                    isfinite(state->maxx - state->minx) && isfinite(state->maxy - state->miny);
            fields++;
        }
        else
        {
            if (cfg->CmdCount == MAX_COMMANDS)
            {
                fprintf(stderr, "%s:%zu: too many animation commands\n", path, lineNumber);
                return false;
            }
            Cmd *command = &cfg->Commands[cfg->CmdCount];
            valid = ReadCommand(line, command) && command->steps <= INT_MAX - frameCount;
            if (valid)
            {
                frameCount += command->steps;
                cfg->CmdCount++;
            }
        }
        if (!valid)
        {
            fprintf(stderr, "%s:%zu: invalid config entry\n", path, lineNumber);
            return false;
        }
    }
    if (ferror(fp) || fields != 2)
    {
        fprintf(stderr, "%s: could not read the image size and bounds\n", path);
        return false;
    }

    state->cx = state->minx + (state->maxx - state->minx) / 2;
    state->cy = state->miny + (state->maxy - state->miny) / 2;
    return true;
}

#endif
