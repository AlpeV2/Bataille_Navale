#include <iostream>
#include "jeu_sdl.h"

int main (int argc, char** argv) {

	Jeu_sdl j(800,600);
	j.boucle_jeu();
	return 0;
}
