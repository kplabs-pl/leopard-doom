#include "doomgeneric.h"
#include "m_argv.h"
#include "i_system.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static int ticks = 0;
static int ticks_increment = 5;
static int frames = 0;
static int runid = 0;
static int quality = 95;
static char filename[50];

void PrintNumberOfGeneratedFrames() {
    printf("Generated %d frames\n", frames);
}

void DG_Init()
{
    char dirname[50];

    int p;
    p = M_CheckParmWithArgs("-runid", 1);
    if(p) {
        runid = atoi(myargv[p + 1]);
    }

    p = M_CheckParmWithArgs("-quality", 1);
    if(p) {
        quality = atoi(myargv[p + 1]);
    }

    p = M_CheckParmWithArgs("-ticks", 1);
    if(p) {
        ticks_increment = atoi(myargv[p + 1]);
    }

    printf("===========================================================================\n"
           "                             Leopard DOOM\n"
           "===========================================================================\n");
    printf("Run ID: %d\n", runid);
    printf("Quality: %d\n", quality);
    printf("Ticks increment: %d\n", ticks_increment);
    printf("===========================================================================\n");

    memset(filename, 0, 50);

    memset(dirname, 0, 50);
    sprintf(dirname, "frames");
    mkdir(dirname, 0755);

    memset(dirname, 0, 50);
    sprintf(dirname, "frames/%06d", runid);
    mkdir(dirname, 0755);
}

void DG_DrawFrame()
{
    sprintf(filename, "frames/%06d/frame-%06d.jpg", runid, frames++);
    stbi_write_jpg(filename, DOOMGENERIC_RESX, DOOMGENERIC_RESY, 4, DG_ScreenBuffer, quality);
}

void DG_SleepMs(uint32_t ms)
{
}

uint32_t DG_GetTicksMs()
{
    ticks += ticks_increment;
    return ticks;
}

int DG_GetKey(int* pressed, unsigned char* doomKey)
{
    return 0;
}

void DG_SetWindowTitle(const char * title)
{
}

int main(int argc, char **argv)
{
    doomgeneric_Create(argc, argv);
    I_AtExit(PrintNumberOfGeneratedFrames, 0);

    while(1)
    {
      doomgeneric_Tick(); 
    }

    return 0;
}
