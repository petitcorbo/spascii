#include <stdio.h>
#include <string.h>
void RunSpascii();
void RunLab();
void RunNoise();
void RunBlackHole();
void RunGalaxy();
void RunNebula();

int main(int argc, char *argv[]) {
	if (argc == 1) {
		RunSpascii();
	} else if (argc == 2) {
		if (!strcmp(argv[1], "lab")) RunLab();
		else if (!strcmp(argv[1], "galaxy")) RunGalaxy();
		else if (!strcmp(argv[1], "blackhole")) RunBlackHole();
		else if (!strcmp(argv[1], "noise")) RunNoise();
		else if (!strcmp(argv[1], "nebula")) RunNebula();
		else {
			printf("/!\\ invalid argument.\n");
			return 1;
		}
	} else {
		printf("/!\\ too many arguments.\n");
		return 1;
	}
	return 0;
}
