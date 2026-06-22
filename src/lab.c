#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>
#include "colors.h"
#include "vector2.h"
#include "explosion.h"

#define DELTA_FRAME 20

#define FIGHTER_SPEED 2
#define SHOT_SPEED 4

static Vector2 bully;
static bool isBullyHere;
static Vector2 victim;
static bool isVictimGone;
static Vector2 shots[3];
static int nShotsFired;

void RandomFighters() {
	bully.x = 0;
	bully.y = rand() % LINES;
	isBullyHere = false;
	victim.x = 0;
	victim.y = bully.y;
	isVictimGone = false;
	nShotsFired = 0;
}

void DrawFighters() {
	int x, y;

	attron(Color(YELLOW));
	for (int i=0; i < nShotsFired; i++) {
		mvaddch(shots[i].y, shots[i].x, '-');
	}
	attroff(Color(YELLOW));

	if (isBullyHere) {
		attron(Color(BLUE));
		x = bully.x;
		y = bully.y;
		mvaddstr(y++, x, "=\\\\");
		mvaddstr(y++, x, " <->==-");
		mvaddstr(y++, x, "=//");
		attroff(Color(BLUE));
	}

	if (!isVictimGone) {
		attron(Color(RED));
		x = victim.x;
		y = victim.y;
		mvaddstr(y++, x, "=\\\\");
		mvaddstr(y++, x, " <->==-");
		mvaddstr(y++, x, "=//");
		/*
		mvaddstr(y++, x, "    //=");
		mvaddstr(y++, x, "-==<->");
		mvaddstr(y++, x, "    \\\\=");
		*/
		attroff(Color(RED));
	}
}

void UpdateFighters() {
	if (!isVictimGone) victim.x += FIGHTER_SPEED;
	else victim.x += FIGHTER_SPEED/2;

	if (!isBullyHere && victim.x > 40) isBullyHere = true;
	if (isBullyHere) {
		bully.x+=FIGHTER_SPEED;
		if (nShotsFired < 3 && bully.x > 20 && bully.x%10==0) {
			shots[nShotsFired++] = (Vector2) {bully.x + 7, bully.y + 1};
		}
	}
	
	for (int i=0; i < nShotsFired; i++) {
		shots[i].x += SHOT_SPEED;
		if (!isVictimGone && abs(shots[i].x - victim.x - 4) <= 1 && rand()%8==0) {
			NewExplosion(victim);
			isVictimGone = true;
		} else if (isVictimGone) {
			MoveExplosion(victim);
		}
	}
}

void RunLab() {
	initscr();
	InitColors();

	cbreak(); // raw() (alternative where ^C does not kill the prog)
	noecho();
	curs_set(0);
	timeout(DELTA_FRAME); // getch stop blocking after DELTA_FRAME ms
	char input = 0;

	InitExplosions();
	RandomFighters();

	while (input != 'q') {
		if (input == 'r') RandomFighters();
		UpdateFighters();
		UpdateExplosions();
		
		erase(); // clear() (alternative but not smooth)
		
		DrawFighters();
		DrawExplosions();
		for (int c=1; c <= 8; c++) {
			mvaddch(1, c, '#' | Color(c));
			mvaddch(2, c, '#' | BoldColor(c));
		}
	
		refresh();
		input = getch();
	}
	endwin();
		
	FreeExplosions();
}
