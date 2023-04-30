/** \mainpage LIFAPCD PROJET : La bataille Navale

\section intro Introduction

Module Image_TD pour LIFAPCD
(Auteur : KARANFIL Alpay,TEKIN Emir,ENES GUEDJALI)

Code écrit en C++
Se compile avec g++

Remarque : Il existe 2 versions du jeux, la première pouvant se jouer en mode texte avec toutes les fonctionnalités tandis que la seconde version <br>
utilise SDL2 pour l'affichage. Ce qui nécissitent impérativement la bibliothèque SDL2.
<br> <br> <br>


\section compil Pour compiler
Tester sous Linux (Ubuntu).

Dépendances :
 - SDL2 : http://www.libsdl.org/

$ make pour compiler : <br>
txt : bin/Bataille_Navale_txt bin/test obj/terrain.o obj/bateau.o obj/attaque.o obj/ordinateur.o obj/jeu_ordi.o obj/jeu_humain.o obj/jeu_txt.o obj/affichage_texte.o obj/Bataille_Navale_txt.o

bin/Bataille_Navale_txt : obj/Bataille_Navale_txt.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o
	g++ -g obj/Bataille_Navale_txt.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o -o bin/Bataille_Navale_txt

bin/test : obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o
	g++ -g obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o  obj/jeu_txt.o obj/affichage_texte.o -o bin/test

obj/Bataille_Navale_txt.o : src/txt/Bataille_Navale_txt.cpp src/core/ordinateur.h src/core/attaque.h src/core/bateau.h src/core/terrain.h  src/core/jeu_humain.h src/core/jeu_ordi.h src/txt/jeu_txt.h
	g++ -g -c -Wall src/txt/Bataille_Navale_txt.cpp -o obj/Bataille_Navale_txt.o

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

doc: ./doc/bataille_navale.doxy ./doc/html/index.html
	doxygen doc/bataille_navale.doxy
	firefox doc/html/index.html

clean :
	rm obj/*.o bin/*

veryclean: clean
	rm -rf bin/* obj/*.o

<br><br>
veryclean: clean <br>
	rm -rf bin/*   obj/*
<br> <br> <br>

\section exec Pour éxecuter
$ ./bin/Bataille_Navale_txt (pour lancer le jeu en mode texte)<br>

$ ./bin/test (pour lancer les tests de regressions)<br>

<br> <br> 

\section doc Pour générer la documentation de code
 $ cd doc <br>
 $ doxygen doxyfile <br>
 Puis ouvrir doc/html/index.html avec firefox
 Aussi possible avec make docu;

 ATTENTION : (vide)

*/