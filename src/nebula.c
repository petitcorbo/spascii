#include <ncurses.h>
#include <stdlib.h>
#include "colors.h"
#include "vector2.h"

#define DELTA_FRAME 20

typedef struct {
	Vector2 center;
	int size;
	chtype* glyphs;
} Nebula;

Nebula NewNebula() {
	Nebula nebula;

	nebula.center = CenterPosition();
	nebula.size = 40;
	nebula.glyphs = calloc(sizeof(int), nebula.size);

	return nebula;
}

void FillNebula(Nebula nebula) {
	for (int x=0; x < nebula.size; x++) {
		for (int y=0; y<nebula.size; y++) {
		}
	}
}

void DrawNebula(Nebula nebula) {
	//attron(BoldColor(YELLOW));

	int idx = 0;
	for (int x=0; x < nebula.size; x++) {
		for (int y=0; y<nebula.size; y++) {
			const char glyph = nebula.glyphs[idx];
			const double d = (double)(y*y + x*x) / (nebula.size);
			if (d >= 1) {idx++; continue;}
			const int colors[] = {BoldColor(BLUE), Color(BLUE), BoldColor(MAGENTA), Color(MAGENTA)};
			const int color = (d>1)?Color(BLACK):colors[(int)(d*4)];
			mvaddch(nebula.center.y + y, nebula.center.x + x, glyph|color);
			idx++;
		}
	}
	mvaddch(nebula.center.y, nebula.center.x, '+'|Color(CYAN));

	//attroff(BoldColor(YELLOW));
}

void UpdateNebula(Nebula* nebula) {
}

void RunNebula() {
	initscr();
	InitColors();

	cbreak(); // raw() (alternative where ^C does not kill the prog)
	noecho();
	curs_set(0);
	timeout(DELTA_FRAME); // getch stop blocking after DELTA_FRAME ms
	char input = 0;
	bool paused = false;

	Nebula nebula = NewNebula();
	FillNebula(nebula);

	while (input != 'q') {
		if (input == '+') nebula.size++;
		if (input == '-') nebula.size--;
		if (input == 'r') FillNebula(nebula);
		if (input == '6') nebula.center.x++;
		if (input == '4') nebula.center.x--;
		if (input == '2') nebula.center.y++;
		if (input == '8') nebula.center.y--;
		if (paused) {
			input = getch();
			continue;
		}

		UpdateNebula(&nebula);
		
		erase(); // clear() (alternative but not smooth)
		
		
		DrawNebula(nebula);
		mvaddch(0, 0, 'a' | COLOR_PAIR(1));
		const chtype ch = 'a' | COLOR_PAIR(1);
		mvaddch(0, 2, ch);
		for (int c=1; c <= 8; c++) {
			mvaddch(1, c, '#' | Color(c));
			mvaddch(2, c, '#' | BoldColor(c));
		}
	
		refresh();
		input = getch();
	}
	free(nebula.glyphs);
	endwin();
		
	printf("sizeof(chtype) = %zu\n", sizeof(chtype));
	printf("sizeof('a' | COLOR_PAIR(1)) = %zu\n", sizeof('a' | COLOR_PAIR(1)));
}
