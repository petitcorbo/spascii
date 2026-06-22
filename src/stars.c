#include "stars.h"
#include "vector2.h"
#include "colors.h"
#include <stdbool.h>
#include <stdlib.h>
#include <ncurses.h>

typedef struct {
	Vector2 position;
	int intensity;
	char glyph;
	bool partOfPleiades;
} Star;

typedef struct {
	Vector2 center;
	int radius;
	bool isActive;
} Pleiades;

static Star *stars = NULL;
static unsigned int littleRedDot; // might not be a star but whatever
static Pleiades pleiades;

void InitStars() {
	if (stars) {
		// TODO: already init
	}
	stars = calloc(100, sizeof(Star));
	if (!stars) exit(2);
}

void UpdateStars() {
	// FIXME check stars
	for (int i = 0; i < 100; i++)
		if ((rand() % 10) == 0)
			stars[i].intensity = (stars[i].intensity + 1) % 4;
}

static Star RandomStar() {
	char glyph;
	switch (rand() % 3) {
		case 0:
			glyph = '*';
			break;
		case 1:
			glyph = '+';
			break;
		default:
			glyph = '.';
			break;
	}
	const Vector2 pos = RandomPosition();

	bool partOfPleiades = false;
	if (pleiades.isActive) {
		double d = V2DistanceSquared(pleiades.center, pos);
		//partOfPleiades = (rand() % 1000000) < (d * 1000000) / (pleiades.radius*pleiades.radius);
		partOfPleiades = d < (pleiades.radius*pleiades.radius);
	}
	return (Star) {pos, 0, glyph, partOfPleiades};
}

void RandomStars() {
	pleiades.isActive = !(rand()%3);
	if (pleiades.isActive) {
		pleiades.center = RandomPosition();
		pleiades.radius = 20;
	}

	// FIXME check stars
	for (int i = 0; i < 100; i++) stars[i] = RandomStar();
	littleRedDot = rand() % 100;
}

static int StarColor(Star star) {
	if (star.partOfPleiades) {
		if (star.intensity == 0) return BoldColor(CYAN);
		if (star.intensity == 2) return BoldColor(BLUE);
		return Color(CYAN);
	} else {
		if (star.intensity == 0) return BoldColor(WHITE);
		if (star.intensity == 2) return BoldColor(BLACK);
		return Color(WHITE);
	}
}

static void DrawStar(int iStar) {
	Star star = stars[iStar];

	int color = StarColor(star);
	if (iStar == littleRedDot) color = star.intensity <= 1 ? BoldColor(RED) : Color(RED);
	
	attron(color);
	mvaddch(star.position.y, star.position.x, star.glyph);
	attroff(color);
}

void DrawStars() {
	// FIXME check stars
	for (int i = 0; i < 100; i++) DrawStar(i);
}

void FreeStars() {
	free(stars);
}
