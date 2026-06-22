#ifndef COLORS_H
#define COLORS_H

#include <ncurses.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define CYAN 4
#define BLUE 5
#define MAGENTA 6
#define WHITE 7
#define BLACK 8

void InitColors();
int Color(int color);
int BoldColor(int color);
unsigned int NextColor(unsigned int color);

#endif // #ifndef COLORS_H
