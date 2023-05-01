#include <iostream>
#include "jeu_sdl.h"
#include <time.h>


int main (int argc, char** argv) {

	srand(time(NULL));
	Jeu_sdl j(1080,720);
	j.boucle_jeu();
	return 0;
}
