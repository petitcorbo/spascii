#ifndef VECTOR2_H
#define VECTOR2_H

typedef struct {
	int x;
	int y;
} Vector2;

Vector2 RandomPosition();
Vector2 RandomPositionInCircle(Vector2 center, int radius);
Vector2 RandomDirection();
Vector2 CenterPosition();

int V2Distance(Vector2 a, Vector2 b);
int V2DistanceSquared(Vector2 a, Vector2 b);

#endif // #ifndef VECTOR2_H
