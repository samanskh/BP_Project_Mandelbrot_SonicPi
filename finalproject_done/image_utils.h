#ifndef IMAGE_UTILS_H
#define IMAGE_UTILS_H

#include<stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include<stdio.h>

#define COLORBITS 8

#define NUMCOLORS (1<<COLORBITS)

#pragma pack(push,1)
typedef struct tagBITMAPFILEHEADER
{
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BITMAPFILEHEADER;

typedef struct tagBITMAPINFOHEADER
{
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
}BITMAPINFOHEADER;

typedef struct tagCOLORTABLE {
    unsigned char b,g,r,junk;
} COLORINDEX;

typedef struct tagBitmapImageHeader {
    BITMAPFILEHEADER bmFileHeader;
    BITMAPINFOHEADER bmInfoHeader;
    COLORINDEX colorIdx[NUMCOLORS];
} BitmapImageHeader;

#pragma pack(pop)

typedef struct tagBitMapFile
{
    BitmapImageHeader bmHeader;
    unsigned char *bmData;
    size_t rowSize;
} BitMapFile;

static bool InitImage(BitMapFile *pbmFile, int height, int width)
{
    unsigned int headerSize = sizeof(BitmapImageHeader);
    uint64_t rowSize = ((uint64_t)width + 3) & ~(uint64_t)3;
    uint64_t dataSize = rowSize * (uint64_t)height;
    if (dataSize > UINT32_MAX - headerSize || dataSize > SIZE_MAX)
        return false;

    pbmFile->rowSize = (size_t)rowSize;
    pbmFile->bmData = calloc((size_t)dataSize, 1);
    if (pbmFile->bmData == NULL)
        return false;

    pbmFile->bmHeader.bmFileHeader.bfType = 0x4d42;
    pbmFile->bmHeader.bmFileHeader.bfSize = headerSize + (unsigned int)dataSize;
    pbmFile->bmHeader.bmFileHeader.bfOffBits = headerSize;
    pbmFile->bmHeader.bmInfoHeader.biWidth = width;
    pbmFile->bmHeader.bmInfoHeader.biHeight = height;
    pbmFile->bmHeader.bmInfoHeader.biSize = sizeof(BITMAPINFOHEADER);
    pbmFile->bmHeader.bmInfoHeader.biPlanes = 1;
    pbmFile->bmHeader.bmInfoHeader.biBitCount = COLORBITS;
    pbmFile->bmHeader.bmInfoHeader.biSizeImage = (unsigned int)dataSize;
    pbmFile->bmHeader.bmInfoHeader.biClrUsed = NUMCOLORS;
    for (int i = 0; i < NUMCOLORS - 1; i++)
    {
        pbmFile->bmHeader.colorIdx[i].b = (unsigned char)(185 * i / 20);
        pbmFile->bmHeader.colorIdx[i].g = (unsigned char)(180 * i / 30);
    }

    return true;
}

static bool WriteBitmapFile(int fileNumber, const BitMapFile *pbmFile)
{
    char filename[32];
    snprintf(filename, sizeof(filename), "%05d.bmp", fileNumber);
    FILE *fp = fopen(filename, "wbx");
    if (fp == NULL)
    {
        perror(filename);
        return false;
    }

    size_t size = pbmFile->bmHeader.bmInfoHeader.biSizeImage;
    bool ok = fwrite(&pbmFile->bmHeader, sizeof(BitmapImageHeader), 1, fp) == 1 &&
              fwrite(pbmFile->bmData, 1, size, fp) == size;
    if (fclose(fp) != 0)
        ok = false;
    if (!ok)
    {
        fprintf(stderr, "%s: could not write complete bitmap\n", filename);
        remove(filename);
    }
    return ok;
}

#endif
