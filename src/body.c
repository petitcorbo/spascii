#include <ncurses.h>
#include <stdlib.h>
#include <threads.h>
#include "colors.h"
#include "vector2.h"

#define DELTA_FRAME 20
#define ABS(x) (x) < 0 ? -(x) : x
#define SIGN(x) (x) < 0 ? -1 : 1
unsigned int color = 1;

typedef struct {
	Vector2 position;
	Vector2 direction;
	bool hidden;
	int step;
	char glyph;
	bool backIn;
} Feature;

typedef struct {
	Vector2 center;
	int radius;	
	Vector2 rotation;
	Feature *features;
	int nFeatures;
} Body;

Feature RandomFeature(const Body body) {
	Feature feature;

	feature.position = RandomPositionInCircle((Vector2){0,0}, body.radius);
	feature.step = 0;
	feature.glyph = rand()%2?'O':'o';
	feature.hidden = rand()%2==0;
	if (feature.hidden) {
		feature.direction.x = -body.rotation.x;
		feature.direction.y = -body.rotation.y;
	}
	else feature.direction = body.rotation;
	feature.backIn = true;

	return feature;
}

Body RandomBody() {
	Body body;

	body.center = RandomPosition();
	body.radius = rand()%10+10;
	body.rotation = RandomDirection();
	body.nFeatures = body.radius / 2;
	body.features = calloc(sizeof(Feature), body.nFeatures);
	for (int f=0; f < body.nFeatures; f++) body.features[f] = RandomFeature(body);

	return body;
}

void FreeBody(Body body) {
	free(body.features);
}

bool IsInBody(Body body, Vector2 position, bool isRelative) {
	const int r = body.radius;
	if (isRelative) {
		return (position.x*position.x + position.y*position.y) < (r*r);
	} else {
		const int x = (body.center.x - position.x);
		const int y = (body.center.y - position.y);
		return (x*x + y*y) < (r*r);
	}
}

bool IsBodyInBody(Body b1, Body b2) {
	// Is b1 in b2 ?
	const int x = b1.center.x - b2.center.x;
	const int y = b1.center.y - b2.center.y;
	const int r = b1.radius - b2.radius;
	return (x*x + y*y) < (r*r);
}

void DrawLine(Vector2 a, Vector2 b) {
	int x = a.x, y = a.y;
	int dx = abs(b.x-a.x), sx = a.x<b.x ? 1:-1;
	int dy = abs(b.y-a.y), sy = a.y<b.y ? 1:-1;
	int err = (dx>dy ? dx:-dy)/2, e2;

	while (true) {
		mvaddch(y, x, '*' | Color(BLUE));
		if (x == b.x && y == b.y) break;
		e2 = err;
		if (e2 >-dx) { err -= dy; x += sx; }
		if (e2 < dy) { err += dx; y += sy; }
	}
}

void DrawBody(Body body) {
	const int x0 = body.center.x;
	const int y0 = body.center.y;
	const int r = body.radius;
	int f = 1 - r;
	int ddF_x = 0;
	int ddF_y = -2 * r;
	int x = 0;
	int y = r;

	attron(BoldColor(color));

	mvaddch(y0, x0 + r, '|');
	mvaddch(y0, x0 - r, '|');
	mvaddch(y0 + r, x0, '-');
	mvaddch(y0 - r, x0, '_');

	while (x < y) {
		bool g = false;
		if (f >= 0) {
			g = true;
			y--;
			ddF_y += 2;
			f += ddF_y;
		}
		x++;
		ddF_x += 2;
		f += ddF_x + 1;
		mvaddch(y0 + x, x0 + y, g?'/':'|');
		mvaddch(y0 + x, x0 - y, g?'\\':'|');
		mvaddch(y0 - x, x0 + y, g?'\\':'|');
		mvaddch(y0 - x, x0 - y, g?'/':'|');
		mvaddch(y0 + y, x0 + x, g?'/':'-');
		mvaddch(y0 + y, x0 - x, g?'\\':'-');
		mvaddch(y0 - y, x0 + x, g?'\\':'_');
		mvaddch(y0 - y, x0 - x, g?'/':'_');
	}

	for (int f=0; f<body.nFeatures; f++) {
		Feature feature = body.features[f];
		if (!feature.hidden && feature.backIn)
			mvaddch(body.center.y + feature.position.y, body.center.x + feature.position.x, feature.glyph);
	}
	
	attroff(BoldColor(color));
}

static int sign(int x) {
	if (x > 0) return 1;
	if (x < 0) return -1;
	return 0;
}

void UpdateBody(Body *body) {
	for (int f=0; f<body->nFeatures; f++) {
		Feature* fptr = body->features + f;
	
		fptr->step = (fptr->step + 1) % 4;
		if (fptr->step != 0) continue;
	
		fptr->position.x += fptr->direction.x;
		fptr->position.y += fptr->direction.y;
		bool inBody = IsInBody(*body, fptr->position, true);
		if (fptr->backIn && !inBody) {
			fptr->hidden = !fptr->hidden;
			fptr->direction.x *= -1;
			fptr->direction.y *= -1;
			fptr->backIn = false;
		} else if (!fptr->backIn && inBody) {
			fptr->backIn = true;
		}
	}
}
