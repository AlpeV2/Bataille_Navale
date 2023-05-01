/** \mainpage LIFAPCD PROJET : La bataille Navale

\section intro Introduction

Projet La Bataille Navale pour LIFAPCD
(Auteur : KARANFIL Alpay,TEKIN Emir,ENES GUEDJALI)

Code écrit en C++
Se compile avec g++

Remarque : Il existe 2 versions du jeux, la première pouvant se jouer en mode texte avec toutes les fonctionnalités tandis que la seconde version. <br>
utilise SDL2 pour l'affichage. Ce qui nécissitent impérativement la bibliothèque SDL2.
<br> <br> <br>


\section compil Pour compiler
Le code a été écrit et testé sous Linux (Unbuntu/Fedora 36). <br>
ATTENTION : (Il est possible que le jeu ne puisse être executé sous Windows ou bien MAC).<br>
Le makefile permet de compiler le code : soit en mode texte, mode graphique et pour génerer la documentation. <br>
$ ./make, permet de compiler et de créer l'executable pour le jeu en mode texte et l'excutable pour les tests de regression.

Dépendances :
 - SDL2 : http://www.libsdl.org/

$ make pour compiler : <br>
all :   bin/test obj/terrain.o obj/bateau.o obj/attaque.o obj/ordinateur.o obj/jeu_ordi.o obj/jeu_humain.o bin/Bataille_Navale_txt obj/jeu_txt.o obj/affichage_texte.o obj/Bataille_Navale_txt.o 
 
sdl : bin/Bataille_Navale_sdl obj/jeu_sdl.o obj/Bataille_Navale_sdl.o

bin/Bataille_Navale_sdl : obj/Bataille_Navale_sdl.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_sdl.o
	g++ -g obj/Bataille_Navale_sdl.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_sdl.o -o bin/Bataille_Navale_sdl -lSDL2 -lSDL2_image -lSDL2_mixer

bin/Bataille_Navale_txt : obj/Bataille_Navale_txt.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o
	g++ -g obj/Bataille_Navale_txt.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o -o bin/Bataille_Navale_txt

bin/test : obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o
	g++ -g obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o -o bin/test

obj/Bataille_Navale_sdl.o : src/sdl/Bataille_Navale_sdl.cpp src/core/ordinateur.h src/core/attaque.h src/core/bateau.h src/core/terrain.h  src/core/jeu_humain.h src/core/jeu_ordi.h src/sdl/jeu_sdl.h
	g++ -g -c -Wall src/sdl/Bataille_Navale_sdl.cpp -o obj/Bataille_Navale_sdl.o

obj/Bataille_Navale_txt.o : src/txt/Bataille_Navale_txt.cpp src/core/ordinateur.h src/core/attaque.h src/core/bateau.h src/core/terrain.h  src/core/jeu_humain.h src/core/jeu_ordi.h src/txt/jeu_txt.h
	g++ -g -c -Wall src/txt/Bataille_Navale_txt.cpp -o obj/Bataille_Navale_txt.o

obj/jeu_sdl.o : src/core/jeu_ordi.h src/core/jeu_humain.h src/core/bateau.h
	g++ -g -c -Wall src/sdl/jeu_sdl.cpp -o obj/jeu_sdl.o

obj/test.o : src/core/ordinateur.h src/core/attaque.h src/core/bateau.h src/core/terrain.h src/txt/affichage_texte.h
	g++ -g -c -Wall src/core/test.cpp -o obj/test.o

obj/ordinateur.o : src/core/attaque.h
	g++ -g -c -Wall src/core/ordinateur.cpp -o obj/ordinateur.o

obj/attaque.o : src/core/attaque.h src/core/terrain.h
	g++ -g -c -Wall src/core/attaque.cpp -o obj/attaque.o

obj/bateau.o : src/core/terrain.h
	g++ -g -c -Wall src/core/bateau.cpp -o obj/bateau.o 

obj/terrain.o : src/core/bateau.h src/core/attaque.h
	g++ -g -c -Wall src/core/terrain.cpp -o obj/terrain.o

obj/jeu_ordi.o : src/core/bateau.h src/core/terrain.h src/core/jeu_humain.h
	g++ -g -c -Wall src/core/jeu_ordi.cpp -o obj/jeu_ordi.o
	
obj/jeu_humain.o : src/core/bateau.h src/core/terrain.h src/core/jeu_ordi.h
	g++ -g -c -Wall src/core/jeu_humain.cpp -o obj/jeu_humain.o

obj/jeu_txt.o : src/core/jeu_ordi.h src/core/jeu_humain.h src/core/bateau.h src/txt/affichage_texte.h
	g++ -g -c -Wall src/txt/jeu_txt.cpp -o obj/jeu_txt.o

obj/affichage_texte.o : src/core/terrain.h
	g++ -g -c -Wall src/txt/affichage_texte.cpp -o obj/affichage_texte.o

docu :  ./doc/bataille_navale.doxy ./doc/html/index.html <br>
	doxygen doc/bataille_navale.doxy &&	firefox doc/html/index.html
<br>
clean :
	rm obj/*.o bin/*
<br>
veryclean: clean
	rm -rf bin/* obj/*.o
<br><br>

\section exec Pour éxecuter
$ ./bin/Bataille_Navale_txt, pour lancer le jeu en mode texte (aucun pré-requis).<br>
$ ./bin/Bataille_Navale_sdl, pour lancer le jeu en mode graphique (avoir la bibliothèque SDL2).<br>
$ ./bin/test, pour pouvoir les tests de regressions, possibilité de tous les executer ou de choisir le test voulu (aucun pré-requis).<br>

<br> <br> 

\section doc Pour générer la documentation de code
 $ cd doc <br>
 $ doxygen doxyfile <br>
 Puis ouvrir doc/html/index.html avec firefox <br>
 Aussi possible d'ouvrir la documentation via le makefile, en faisant ./make docu;

*/