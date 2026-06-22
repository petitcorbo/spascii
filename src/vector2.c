#include "vector2.h"
#include "ncurses.h"
#include "stdlib.h"
#include <math.h>

Vector2 RandomPosition() {
	return (Vector2) {rand() % COLS, rand() % LINES};
}

bool IsInCircle(Vector2 position, Vector2 center, int radius) {
	const int x = (center.x - position.x);
	const int y = (center.y - position.y);
	const int r = radius;
	return (x*x + y*y) < (r*r);
}

Vector2 RandomPositionInCircle(Vector2 center, int radius) {
	Vector2 position;
	const int d = 2 * radius;
	
	do {
		position = (Vector2) {(rand()%d) + center.x - radius, (rand()%d) + center.y - radius};
	} while (!IsInCircle(position, center, radius));

	return position;
}

Vector2 RandomDirection() {
	return (Vector2) {rand()%3-1, rand()%3-1};
}

Vector2 CenterPosition() {
	return (Vector2) {COLS / 2, LINES / 2};
}

int V2Distance(Vector2 a, Vector2 b) {
	return sqrt(V2DistanceSquared(a, b));
}

int V2DistanceSquared(Vector2 a, Vector2 b) {
	const int x = b.x - a.x;
	const int y = b.y - a.y;

	return x*x + y*y;
}
