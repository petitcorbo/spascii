#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>

#include "colors.h"
#include "explosion.h"
#include "vector2.h"
#include "stars.h"

#define DELTA_FRAME 40

typedef enum {LOW=0, MEDIUM=1, HIGH=2} Intensity;

typedef enum {
	NyanCat,
	UFO,
	ShootingStar,
	Asteroid
} EntityType;

typedef struct {
	Vector2 position;
	Vector2 direction;
	Vector2 inverseVelocity;
	Vector2 step;
	int frame;
	int frameMax;
	EntityType type;
} Entity;

EntityType RandomEntityType() {
	switch (rand()%4) {
		case 1:
			return NyanCat;
		case 2:
			return UFO;
		case 3:
			return Asteroid;
		default:
			return ShootingStar;
	}
}

Entity NewSideEntity(EntityType type) {
	Vector2 position = (Vector2) {COLS, rand() % LINES};
	Vector2 direction = (Vector2) {-1, 0};
	Vector2 inverseVelocity = {0,0};
	Vector2 step = {0,0};
	int frameMax = 0;
	if (type == UFO) frameMax = 5;
	else if (type == Asteroid) frameMax = 16;

	return (Entity) {position, direction, inverseVelocity, step, 0, frameMax, type};
}

void DrawNyanCat(Entity nc) {
	const int colors[] = {RED, YELLOW, GREEN, BLUE};
	int x = nc.position.x;
	const int y = nc.position.y;
	mvaddch(y, x++, 'o' | BoldColor(BLACK));
	mvaddch(y, x++, '[' | Color(MAGENTA));
	mvaddch(y, x++, ']' | Color(MAGENTA));
	for (int _=0; _<4; _++) mvaddch(y, x++, '~' | Color(colors[(x/3)%4]));
}

void DrawUFO(Entity ufo) {
	attron(BoldColor(BLACK));
	mvaddstr(ufo.position.y, ufo.position.x, "     .---.");
	mvaddstr(ufo.position.y+1, ufo.position.x, "   _/-----\\_");
	switch (ufo.frame) {
	 case 1:
		mvaddstr(ufo.position.y+2, ufo.position.x, "][-o-][-o-][-o-");
		break;
	 case 2:
		mvaddstr(ufo.position.y+2, ufo.position.x, "-][-o-][-o-][-o");
		break;
	 case 3:
		mvaddstr(ufo.position.y+2, ufo.position.x, "o-][-o-][-o-][-");
		break;
	 case 4:
		mvaddstr(ufo.position.y+2, ufo.position.x, "-o-][-o-][-o-][");
		break;
	default:
		mvaddstr(ufo.position.y+2, ufo.position.x, "[-o-][-o-][-o-]");
		break;
	}
	attroff(BoldColor(BLACK));
	for (int i=0; i<3; i++) 
		mvaddch(ufo.position.y+2, ufo.position.x+i*5+(ufo.frame+2)%5, 'o' | Color(YELLOW));
	attron(Color(CYAN));
	mvaddstr(ufo.position.y+3, ufo.position.x, "     ,,,,,");
	attroff(Color(CYAN));
}

void DrawAsteroid(Entity asteroid) {
	int x = asteroid.position.x;
	int y = asteroid.position.y;

	mvaddstr(y++, x, "   ___");
	mvaddstr(y++, x, " ,'   ',");
	if (asteroid.frame < asteroid.frameMax/2)
		mvaddstr(y, x+asteroid.frame, "()");
	mvaddch(y, x+8, '|');
	mvaddch(y++, x, '|');
	mvaddch(y, x+8, '|');
	mvaddch(y++, x, '|');
	mvaddstr(y++, x, " '.___.'");
}

Entity RandomShootingStar() {
	Vector2 position;
	Vector2 direction = RandomDirection();
	Vector2 inverseVelocity = {0,0};
	Vector2 step = {0,0};
	switch (rand() % 4) {
		case 0:
			position = (Vector2) {0, rand() % LINES};
			direction = (Vector2) {1,rand()%3-1};
			break;
		case 1:
			position = (Vector2) {COLS, rand() % LINES};
			direction = (Vector2) {-1,rand()%3-1};
			break;
		case 2:
			position = (Vector2) {rand() % COLS, 0};
			direction = (Vector2) {rand()%3-1,1};
			break;
		default:
			position = (Vector2) {rand() % COLS, LINES};
			direction = (Vector2) {rand()%3-1,-1};
			break;
	}

	return (Entity) {position, direction, inverseVelocity, step, 0, 0, ShootingStar};
}

char DirectionGlyph(Vector2 direction) {
	if (!direction.x && direction.y) return '|';
	if (direction.x && !direction.y) return '-';
	if (direction.x * direction.y < 0) return '/';
	else return '\\';
}

void DrawShootingStar(Entity shootingStar) {
	attron(BoldColor(YELLOW));
	mvaddch(shootingStar.position.y, shootingStar.position.x, '*');
	mvaddch(shootingStar.position.y-shootingStar.direction.y, shootingStar.position.x-shootingStar.direction.x, DirectionGlyph(shootingStar.direction));
	attroff(BoldColor(YELLOW));
}

Entity NewEntity(EntityType type) {
	if (type == ShootingStar) return RandomShootingStar();
	else return NewSideEntity(type);
}

void DrawEntity(Entity entity) {
	switch (entity.type) {
		case UFO:
			DrawUFO(entity);
			break;
		case ShootingStar:
			DrawShootingStar(entity);
			break;
		case NyanCat:
			DrawNyanCat(entity);
			break;
		case Asteroid:
			DrawAsteroid(entity);
			break;
	}
}

void UpdateEntity(Entity *entity) {
	if (entity->step.x >= entity->inverseVelocity.x) {
		entity->position.x += entity->direction.x;
		entity->step.x = 0;
	} else {
		entity->step.x++;
	}

	if (entity->step.y >= entity->inverseVelocity.y) {
		entity->position.y += entity->direction.y;
		entity->step.y = 0;
	} else {
		entity->step.y++;
	}
	if (entity->frameMax > 0 && entity->position.x % 4 == 0)
		entity->frame = (entity->frame + 1) % entity->frameMax;
}

bool IsOutOfBound(Entity entity) {
	return (0 > entity.position.x || entity.position.x >= COLS || 0 > entity.position.y || entity.position.y >= LINES);
}

void DrawInfo(Vector2 vector) {
	attron(Color(BLUE));
	mvprintw(1, 1, "%3d / %3d", vector.x, COLS);
	attroff(Color(BLUE));
	attron(COLOR_PAIR(BLUE));
	mvprintw(2, 1, "%3d / %3d", vector.y, LINES);
	attroff(COLOR_PAIR(BLUE));
}

chtype GetRandomFlame() {
	int r = rand() % 4;
	if (r == 0) return ((chtype)'\'') | BoldColor(YELLOW);
	if (r == 1) return ((chtype)'\'') | Color(YELLOW);
	if (r == 2) return ((chtype)'"') | BoldColor(YELLOW);
	else return ((chtype)'"') | Color(YELLOW);
}

chtype flames[3];
int lastUpdate = 10;
void DrawSpaceShip() {
	int x = COLS / 2;
	int y = LINES / 2 + 10;
	mvaddstr(y++, x+3, "_");
	mvaddstr(y++, x+2, "/ \\");
	mvaddstr(y++, x+2, "| |");
	mvaddstr(y++, x+1, "/| |\\");
	mvaddstr(y++, x, "/_|||_\\");
	if (lastUpdate >= 10) {
		for (int i = 0; i < 3; i++) flames[i] = GetRandomFlame();
		lastUpdate = 0;
	} else lastUpdate++;
	mvaddchnstr(y, x+2, flames, 3);
}

void RunSpascii() {
	InitExplosions();
	InitStars();

	initscr();
	InitColors();

	cbreak(); // raw() (alternative where ^C does not kill the prog)
	noecho();
	curs_set(0);
	timeout(DELTA_FRAME); // getch stop blocking after DELTA_FRAME ms
	char input = 0;
	bool paused = false;

	RandomStars();
	Entity entities[16];
	int nEntities = 0;
	entities[nEntities++] = NewEntity(RandomEntityType());
	//entities[nEntities++] = RandomShootingStar();
	//entities[nEntities++] = NewSideEntity(UFO);
	//entities[nEntities++] = NewSideEntity(NyanCat);
	//entities[nEntities++] = NewSideEntity(Asteroid);

	while (input != 'q') {
		if (input == 'r') {
			RandomStars();
			for (int e=0; e < nEntities; e++) entities[e] = NewEntity(RandomEntityType());
		} else if (input == 'p') {
			paused = !paused;
		} else if (input == 'e') {
			RandomExplosion();
		} else if (input == 'k') {
			KillExplosions();
		}
		if (paused) {
			input = getch();
			continue;
		}
		for (int e=0; e < nEntities; e++) {
			if (IsOutOfBound(entities[e]) && rand()%25==0) {
				entities[e] = NewEntity(RandomEntityType());
			}
		}
		//if (input != 'n') {input = getch(); continue;}
		erase(); // clear() (alternative but not smooth)
		
		//border(0, 0, 0, 0, 0, 0, 0, 0);
		DrawStars();

		for (int e=0; e < nEntities; e++) DrawEntity(entities[e]);
		DrawSpaceShip();
		DrawExplosions();

		DrawInfo((Vector2){0,0});
		//ExplosionDebug();
		refresh();
		for (int e=0; e < nEntities; e++) UpdateEntity(&entities[e]);
		UpdateExplosions();
		UpdateStars();
		input = getch();
	}

	endwin();

	FreeExplosions();
	FreeStars();
}
