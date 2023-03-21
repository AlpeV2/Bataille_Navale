all: bin/Bataille_Navale bin/test obj/terrain.o obj/bateau.o obj/attaque.o obj/ordinateur.o obj/jeu_ordi.o obj/jeu_humain.o obj/affichage.o obj/jeu.o obj/Bataille_Navale.o

bin/Bataille_Navale : obj/Bataille_Navale.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o obj/affichage.o obj/jeu.o
	g++ -g obj/Bataille_Navale.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o obj/affichage.o obj/jeu.o -o bin/Bataille_Navale

bin/test : obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o obj/affichage.o obj/jeu.o
	g++ -g obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o obj/jeu_humain.o obj/jeu_ordi.o obj/affichage.o obj/jeu.o -o bin/test

obj/Bataille_Navale.o : src/Bataille_Navale.cpp src/ordinateur.h src/attaque.h src/bateau.h src/terrain.h src/affichage.h src/jeu_humain.h src/jeu_ordi.h src/jeu.h
	g++ -g -c -Wall src/Bataille_Navale.cpp -o obj/Bataille_Navale.o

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

obj/jeu.o : src/jeu_ordi.h src/jeu_ordi.cpp src/jeu_humain.h src/jeu_humain.cpp src/bateau.h src/bateau.cpp
	g++ -g -c -Wall src/jeu.cpp -o obj/jeu.o

clean :
	rm obj/*.o bin/* src/*.gch