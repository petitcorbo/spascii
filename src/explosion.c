#include "explosion.h"
#include "colors.h"
#include <ncurses.h>
#include "vector2.h"
#include <stdbool.h>
#include <stdlib.h>

Explosion *explosions = 0;
int numberExplosions = 0;

void InitExplosions() {
	explosions = calloc(100, sizeof(Explosion));
}

void FreeExplosions() {
	free(explosions);
	explosions = 0;
}

void DrawExplosions() {
	for (int e = 0; e < numberExplosions; e++) {
		Explosion exp = explosions[e];
		Vector2 position = exp.position;
		for (int p = 0; p < NUMBER_PARTICLES_PER_EXPLOSION; p++) {
			if (exp.particles[p] <= 0) continue;
			int i = (p / EXPLOSION_DIAMETER) - EXPLOSION_RADIUS;
			int j = (p % EXPLOSION_DIAMETER) - EXPLOSION_RADIUS;
			int level = exp.particles[p] / 7;
			char glyph;
			if (level == 0) glyph = '.';
			else if (level == 1) glyph = 'o';
			else glyph = '@';
			int color;
			if (level <= 0) color = Color(WHITE);
			else if (level == 1) color = Color(YELLOW);
			else color = BoldColor(YELLOW);
			//if (p == (NUMBER_PARTICLES_PER_EXPLOSION/2)) color = BoldColor(GREEN);
			attron(color);
			mvaddch(position.y+j, position.x+i, glyph);
			//mvprintw(position.y+j, position.x+i, "%d", j);
			attroff(color);
		}
	}
}

void KillExplosions() {
	numberExplosions = 0;
}

static bool UpdateExplosion(Explosion *exp) {
	bool explosionStillGoing = false;
	int nextParticles[NUMBER_PARTICLES_PER_EXPLOSION];
	for (int p = 0; p < NUMBER_PARTICLES_PER_EXPLOSION; p++) nextParticles[p] = (exp->particles[p] > 0) ? exp->particles[p]-1 : 0;
	for (int p = 0; p < NUMBER_PARTICLES_PER_EXPLOSION; p++) {
		if (exp->particles[p] <= 0) continue;
		exp->particles[p]--;
		explosionStillGoing = true;
		int i = p / EXPLOSION_DIAMETER - EXPLOSION_RADIUS;
		int j = p % EXPLOSION_DIAMETER - EXPLOSION_RADIUS;
		int level = exp->particles[p] / 7;
		if (rand()%10 < level) {
			Vector2 directions[4] = {{1,0},{-1,0},{0,1},{0,-1}};
			for (int d = 0; d < 4; d++) {
				Vector2 dir = directions[d];
				if ((dir.x*i) >= 0 && (dir.y*j) >= 0) {
					int p2 = (i+dir.x+EXPLOSION_RADIUS)*EXPLOSION_DIAMETER+(j+dir.y+EXPLOSION_RADIUS);
					if (0 <= p2 && p2 < NUMBER_PARTICLES_PER_EXPLOSION) {
						if (nextParticles[p2] > 0) nextParticles[p2]++;
						else nextParticles[p2] = exp->particles[p];
					}
				}
			}
		}
	}
	for (int p = 0; p < NUMBER_PARTICLES_PER_EXPLOSION; p++) exp->particles[p] = nextParticles[p];
	return explosionStillGoing;
}

void UpdateExplosions() {
	int e = 0;
	while (e < numberExplosions) {
		if (!UpdateExplosion(explosions+e)) {
			numberExplosions--;
			explosions[e] = explosions[numberExplosions];
		} else {
			e++;
		}
	}
}

void ExplosionDebug() {
	Explosion exp = explosions[0];
	for (int p = 0; p < NUMBER_PARTICLES_PER_EXPLOSION; p++) {
		int i = (p / EXPLOSION_DIAMETER) - EXPLOSION_RADIUS;
		int j = (p % EXPLOSION_DIAMETER) - EXPLOSION_RADIUS;
		mvprintw(10+j*3, 10+i*3, "%d", exp.particles[p]);
	}
	
}

void RandomExplosion() {
	if (numberExplosions >= 100) return;
	//explosionParticles[numberExplosionParticles] = (Explosion) {RandomPosition(), (Vector2) {0,0}, EXPLOSION_LIFETIME};
	Explosion explosion;
	explosion.position = CenterPosition();
	for (int i = 0; i < NUMBER_PARTICLES_PER_EXPLOSION; i++) explosion.particles[i] = 0;
	explosion.particles[NUMBER_PARTICLES_PER_EXPLOSION/2] = EXPLOSION_LIFETIME;
	explosions[numberExplosions] = explosion;
	numberExplosions++;
}

void NewExplosion(Vector2 position) {
	if (numberExplosions >= 100) return;
	//explosionParticles[numberExplosionParticles] = (Explosion) {RandomPosition(), (Vector2) {0,0}, EXPLOSION_LIFETIME};
	Explosion explosion;
	explosion.position = position;
	for (int i = 0; i < NUMBER_PARTICLES_PER_EXPLOSION; i++) explosion.particles[i] = 0;
	explosion.particles[NUMBER_PARTICLES_PER_EXPLOSION/2] = EXPLOSION_LIFETIME;
	explosions[numberExplosions] = explosion;
	numberExplosions++;
}

void MoveExplosion(Vector2 position) {
	explosions[0].position = position;
}
