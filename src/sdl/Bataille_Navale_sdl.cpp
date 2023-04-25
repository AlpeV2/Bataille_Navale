#include <iostream>
#include "jeu_sdl.h"

int main (int argc, char** argv) {

	Jeu_sdl j(1080,720);
	j.boucle_jeu();
	return 0;
}
