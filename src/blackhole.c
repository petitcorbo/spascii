#include <math.h>
#include <ncurses.h>
#include "colors.h"
#include "vector2.h"
#include "blackhole2.h"

#define DELTA_FRAME 20
int distortion = 2;

typedef struct {
	Vector2 center;
	int ehr; // event horizon radius
	int adr; // accretion disk radius
	int rotation;
	int angle;
} BlackHole;

BlackHole NewBlackHole() {
	BlackHole bh;

	bh.center = CenterPosition();
	bh.ehr = 10;
	bh.adr = 20;
	bh.rotation = 0;
	bh.angle = 0;

	return bh;
}

bool IsPointInCircle(Vector2 p, Vector2 o, int r, bool relative) {
	int x, y;

	if (relative) {
		x = p.x;
		y = p.y;
	} else {
		x = p.x - o.x;
		y = p.y - o.y;
	}

	return (x*x) + (y*y) <= (r*r);
}

bool IsPointInDisk(Vector2 p, Vector2 o, int ir, int or, bool relative) {
	return IsPointInCircle(p, o, or, relative) && !IsPointInCircle(p, o, ir, relative);
}

void DrawBlackHole(BlackHole bh) {
	//attron(BoldColor(YELLOW));

	for (int x=-bh.adr; x<=bh.adr; x++) {
		for (int y=-bh.adr; y<=bh.adr; y++) {
			double angle = (atan2(y, x) * 57.2958) - bh.angle + 180.;
			if (angle < 0) angle += 360.;
			if (angle >= 360) angle -= 360.;
			const char glyph = (int)(angle/13.84615384615385)+'A';
			const int xd = x>0?x/distortion:0;
			if (IsPointInDisk((Vector2){x, y}, bh.center, bh.ehr, bh.adr, true))
				mvaddch(bh.center.y + y, bh.center.x + x - xd, (glyph + (y>0?32:0)) | (glyph=='Z'?Color(RED):BoldColor(YELLOW)));
		}
	}
	mvaddch(bh.center.y, bh.center.x, '+');

	//attroff(BoldColor(YELLOW));
}

void DrawBlackHole2(BlackHole bh) {
	const int n = 50;
	for (int x=0; x < n; x++) {
		for (int y=0; y < n; y++) {
			int dangle = DISTORTION[x+y*n];
			if (dangle == -1) continue;
			double angle = dangle - bh.angle;
			if (angle < 0) angle += 360.;
			if (angle >= 360) angle -= 360.;
			chtype glyph = (int)(angle/13.84615384615385)+'A';
			int color = (glyph=='Z') ? BoldColor(RED) : BoldColor(WHITE);
			if (x>25 && bh.rotation>0) {
				glyph += 32;
				color &= ~A_BOLD;
			}
			mvaddch(bh.center.y + y - 25, bh.center.x + x - 25, glyph | color);
		}
	}
}

void UpdateBlackHole(BlackHole* bh) {
	bh->angle += bh->rotation;
	if (bh->angle < 0) bh->angle += 360;
	else if (bh->angle > 359) bh->angle -= 360;
}

void RunBlackHole() {
	initscr();
	InitColors();

	cbreak(); // raw() (alternative where ^C does not kill the prog)
	noecho();
	curs_set(0);
	timeout(DELTA_FRAME); // getch stop blocking after DELTA_FRAME ms
	char input = 0;
	bool paused = false;

	BlackHole bh = NewBlackHole();

	while (input != 'q') {
		if (input == '5') distortion--;
		if (distortion < 1) distortion = 20;
		if (input == '+') bh.rotation++;
		if (input == '-') bh.rotation--;
		if (input == '7') bh.adr++;
		if (input == '9') bh.adr--;
		if (input == '1') bh.ehr++;
		if (input == '3') bh.ehr--;
		if (input == '6') bh.center.x++;
		if (input == '4') bh.center.x--;
		if (input == '2') bh.center.y++;
		if (input == '8') bh.center.y--;
		if (paused) {
			input = getch();
			continue;
		}

		UpdateBlackHole(&bh);
		
		erase(); // clear() (alternative but not smooth)
		
		DrawBlackHole2(bh);
		mvprintw(0, 0, "r=%d", bh.rotation);
		for (int c=1; c <= 8; c++) {
			mvaddch(1, c, '#' | Color(c));
			mvaddch(2, c, '#' | BoldColor(c));
		}
	
		refresh();
		input = getch();
	}

	endwin();
}
