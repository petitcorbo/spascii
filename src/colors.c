#include "colors.h"
#include <ncurses.h>

void InitColors() {
	start_color();
	
	init_pair(RED, COLOR_RED, COLOR_BLACK);
	init_pair(YELLOW, COLOR_YELLOW, COLOR_BLACK);
	init_pair(GREEN, COLOR_GREEN, COLOR_BLACK);
	init_pair(CYAN, COLOR_CYAN, COLOR_BLACK);
	init_pair(BLUE, COLOR_BLUE, COLOR_BLACK);
	init_pair(MAGENTA, COLOR_MAGENTA, COLOR_BLACK);
	init_pair(WHITE, COLOR_WHITE, COLOR_BLACK);
	init_pair(BLACK, COLOR_BLACK, COLOR_BLACK);
}

int Color(int color) {
	return COLOR_PAIR(color);
}
int BoldColor(int color) {
	return COLOR_PAIR(color) | A_BOLD;
}
unsigned int NextColor(unsigned int color) {
	return (color % 6) + 1;
}
