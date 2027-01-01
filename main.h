#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <SDL2/SDL.h>
#define WIDTH 900
#define HEIGHT 600
#define Csize 20
#define ROW (HEIGHT/Csize)
#define COL (WIDTH/ Csize)
#define GRIDS_COLOR 0x42ACAB
#define trq 0x40E0D0
#define red 0xd30c0c
#define gold_c 0xe1fe26
#define line_W 2
#define snake(x,y) fillc(surface,x,y,trq);
#define apple(x,y) fillc(surface,x,y,red);
#define bonus(x,y) fillc(surface,x,y,gold);
#define draw_apple(x,y) fillc(surface, x, y, red)


typedef struct snakebody
{
    int x,y;
    struct snakebody *next;
    
    
}snakebody;

typedef struct{
    int x,y;
    int value;
}Apple;
typedef struct 
{
    int x,y;
    int active;
}bonus;




#endif