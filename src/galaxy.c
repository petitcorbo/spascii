#include <math.h>
#include <ncurses.h>
#include <stdlib.h>
#include "colors.h"
#include "vector2.h"

#define DELTA_FRAME 20

typedef struct {
	Vector2 center;
	int ehr; // event horizon radius
	int adr; // accretion disk radius
	int rotation;
	int angle;
	chtype* glyphs;
} Galaxy;

Galaxy NewGalaxy() {
	Galaxy galaxy;

	galaxy.center = CenterPosition();
	galaxy.ehr = 10;
	galaxy.adr = 20;
	const int d = 2*galaxy.adr+1;
	galaxy.glyphs = calloc(sizeof(int), d*d);
	galaxy.rotation = 0;
	galaxy.angle = 0;

	return galaxy;
}

chtype GetPointInSpiralProbability(Vector2 p, int angle) {
	const double a = 0.3;
	const double v = 5*(sin(a*sqrt(p.x*p.x+p.y*p.y)+atan2(p.y, p.x)-((double)angle/100)) + 1);
	const int offsets[] = {-1, 0, 0, 1};
	const chtype glyphs[] = {' ', ' ', '.', ';', 'o', '*', '*', 'o', ';', '.', ' ', ' '};
	//return '0' + (int)v;
	return glyphs[(int)v+offsets[rand()%4]+1];
}

void FillGalaxy(Galaxy galaxy) {
	//attron(BoldColor(YELLOW));

	int idx = 0;
	for (int x=-galaxy.adr; x<=galaxy.adr; x++) {
		for (int y=-galaxy.adr; y<=galaxy.adr; y++) {
			const char glyph = GetPointInSpiralProbability((Vector2){x,y}, galaxy.angle);
			const double d = (double)(y*y + x*x) / (galaxy.adr*galaxy.adr);
			if (d >= 1) {
				galaxy.glyphs[idx] = 0;
				idx++;
				continue;
			}
			const int colors[] = {BoldColor(BLUE), Color(BLUE), BoldColor(MAGENTA), Color(MAGENTA)};
			const int color = (d>1)?Color(BLACK):colors[(int)(d*4)];
			galaxy.glyphs[idx] = glyph | color;
			idx++;
		}
	}

	//attroff(BoldColor(YELLOW));
}

void DrawGalaxy(Galaxy galaxy) {
	//attron(BoldColor(YELLOW));
	if (galaxy.adr == 0) return;

	int idx = 0;
	for (int x=-galaxy.adr; x<=galaxy.adr; x++) {
		for (int y=-galaxy.adr; y<=galaxy.adr; y++) {
			const chtype glyph = galaxy.glyphs[idx];
			if (glyph)
				mvaddch(galaxy.center.y + y, galaxy.center.x + x, glyph);
			idx++;
		}
	}
	mvaddch(galaxy.center.y, galaxy.center.x, '+'|Color(CYAN));

	//attroff(BoldColor(YELLOW));
}

void UpdateGalaxy(Galaxy* galaxy) {
	galaxy->angle += galaxy->rotation;
	if (galaxy->angle < 0) galaxy->angle += 360;
	else if (galaxy->angle > 359) galaxy->angle -= 360;
}

void RunGalaxy() {
	initscr();
	InitColors();

	cbreak(); // raw() (alternative where ^C does not kill the prog)
	noecho();
	curs_set(0);
	timeout(DELTA_FRAME); // getch stop blocking after DELTA_FRAME ms
	char input = 0;
	bool paused = false;

	Galaxy galaxy = NewGalaxy();
	FillGalaxy(galaxy);

	while (input != 'q') {
		if (input == '+') galaxy.rotation++;
		if (input == '-') galaxy.rotation--;
		if (input == 'r') FillGalaxy(galaxy);
		if (input == '7') galaxy.adr++;
		if (input == '9') galaxy.adr--;
		if (input == '1') galaxy.ehr++;
		if (input == '3') galaxy.ehr--;
		if (input == '6') galaxy.center.x++;
		if (input == '4') galaxy.center.x--;
		if (input == '2') galaxy.center.y++;
		if (input == '8') galaxy.center.y--;
		if (paused) {
			input = getch();
			continue;
		}

		UpdateGalaxy(&galaxy);
		
		erase(); // clear() (alternative but not smooth)
		
		DrawGalaxy(galaxy);
		mvprintw(0, 0, "r=%d", galaxy.rotation);
		for (int c=1; c <= 8; c++) {
			mvaddch(1, c, '#' | Color(c));
			mvaddch(2, c, '#' | BoldColor(c));
		}
	
		refresh();
		input = getch();
	}
	free(galaxy.glyphs);
	endwin();
}
