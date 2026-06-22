#include <ncurses.h>
#include <stdlib.h>
#include "colors.h"

#define DELTA_FRAME 20

void InitNoise(char* noise) {
	const int n = COLS * LINES;
	for (int i=0; i < n; i++) noise[i] = rand()%6;
}

char GetNoise(char* noise, int idx) {
	const int n = COLS * LINES;
	if (0 <= idx && idx < n) return noise[idx];
	return 0;
}

void SmoothNoise(char *noise) {
	const int n = COLS * LINES;
	char* tmp = calloc(sizeof(char), n);
	for (int i=0; i<n; i++) tmp[i] = noise[i];

	for (int i=0; i<n; i++) {
		char avg = GetNoise(tmp, i-1) + GetNoise(tmp,i) + GetNoise(tmp,i+1);
		avg += GetNoise(tmp,i-COLS-1) + GetNoise(tmp,i-COLS) + GetNoise(tmp,i-COLS+1);
		avg += GetNoise(tmp,i+COLS-1) + GetNoise(tmp,i+COLS) + GetNoise(tmp,i+COLS+1);
		noise[i] = avg / 8;
	}
}

void RunNoise() {
	initscr();
	InitColors();

	cbreak(); // raw() (alternative where ^C does not kill the prog)
	noecho();
	curs_set(0);
	timeout(DELTA_FRAME); // getch stop blocking after DELTA_FRAME ms
	char input = 0;

	char* gnoise = calloc(sizeof(char), LINES*COLS);
	char* cnoise = calloc(sizeof(char), LINES*COLS);
	char glyphs[] = {' ', '.', ';', 'o', 'O', '#'};
	int colors[] = {RED, YELLOW, GREEN, CYAN, BLUE, MAGENTA};
	int xo = COLS/2;
	int yo = LINES/2;
	int r = 20;

	InitNoise(gnoise);
	InitNoise(cnoise);

	while (input != 'q') {
		if (input == 's') SmoothNoise(gnoise);
		if (input == 'z') SmoothNoise(cnoise);
		if (input == '4') xo--;
		if (input == '6') xo++;
		if (input == '8') yo--;
		if (input == '2') yo++;
		if (input == '-') r--;
		if (input == '+') r++;

		erase(); // clear() (alternative but not smooth)
		
		for (int x=0; x < COLS; x++) {
			for (int y=0; y < LINES; y++) {
				int dx = xo - x;
				int dy = yo - y;
				if ((dx*dx + dy*dy) > (r*r)) continue;
				int g = gnoise[x+y*COLS];
				int c = cnoise[x+y*COLS];
				chtype ch = glyphs[g] + Color(colors[c]);
				mvaddch(y, x, ch);
			}
		}
	
		refresh();
		input = getch();
	}

	free(gnoise);
	free(cnoise);

	endwin();
}
