all: bin/test obj/terrain.o obj/bateau.o obj/attaque.o obj/ordinateur.o obj/jeu_ordi.o obj/jeu_humain.o obj/affichage.o


bin/test : obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o obj/affichage.o
	g++ -g obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o obj/affichage.o -o bin/test

obj/test.o : src/test.cpp src/ordinateur.h src/attaque.h src/bateau.h src/terrain.h src/affichage.h
	g++ -g -c -Wall src/test.cpp -o obj/test.o

obj/ordinateur.o : src/ordinateur.h src/ordinateur.cpp src/attaque.h
	g++ -g -c -Wall src/ordinateur.cpp -o obj/ordinateur.o

obj/attaque.o : src/attaque.cpp src/attaque.h src/terrain.h
	g++ -g -c -Wall src/attaque.cpp -o obj/attaque.o

obj/bateau.o : src/bateau.h src/bateau.cpp src/terrain.h
	g++ -g -c -Wall src/bateau.cpp -o obj/bateau.o 

obj/terrain.o : src/terrain.h src/terrain.h src/bateau.h src/attaque.h
	g++ -g -c -Wall src/terrain.cpp -o obj/terrain.o

obj/jeu_ordi.o : src/jeu_ordi.h src/jeu_ordi.cpp src/bateau.h src/terrain.h
	g++ -g -c -Wall src/jeu_ordi.cpp -o obj/jeu_ordi.o
	
obj/jeu_humain.o : src/jeu_humain.h src/jeu_humain.cpp src/bateau.h src/terrain.h
	g++ -g -c -Wall src/jeu_humain.cpp -o obj/jeu_humain.o

obj/affichage.o : src/affichage.h src/affichage.cpp src/terrain.h src/bateau.h src/attaque.h
	g++ -g -c -Wall src/affichage.cpp -o obj/affichage.o


clean :
	rm obj/*.o bin/* src/*.gch