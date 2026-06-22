#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "vector2.h"

#define MAX_NUMBER_EXPLOSION 10
#define EXPLOSION_RADIUS 2
#define EXPLOSION_DIAMETER (2 * EXPLOSION_RADIUS + 1)
#define NUMBER_PARTICLES_PER_EXPLOSION (EXPLOSION_DIAMETER * EXPLOSION_DIAMETER)
#define EXPLOSION_LIFETIME 20

typedef struct {
	Vector2 position;
	int particles[NUMBER_PARTICLES_PER_EXPLOSION];
} Explosion;

void InitExplosions();
void FreeExplosions();
void DrawExplosions();
void UpdateExplosions();
void RandomExplosion();
void NewExplosion(Vector2 position);
void KillExplosions();
void ExplosionDebug();
void MoveExplosion(Vector2 position);

#endif // #ifndef EXPLOSION_H
