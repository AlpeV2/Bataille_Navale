all: bin/test obj/terrain.o obj/bateau.o obj/attaque.o obj/ordinateur.o


bin/test : obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o
	g++ obj/test.o obj/ordinateur.o obj/attaque.o obj/bateau.o obj/terrain.o -o bin/test

obj/test.o : src/test.cpp src/ordinateur.h src/attaque.h src/bateau.h src/terrain.h src/tour.h
	g++ -c -Wall src/test.cpp -o obj/test.o

obj/ordinateur.o : src/ordinateur.h src/ordinateur.cpp src/attaque.h src/tour.h
	g++ -c -Wall src/ordinateur.cpp -o obj/ordinateur.o

obj/attaque.o : src/attaque.cpp src/attaque.h src/terrain.h
	g++ -c -Wall src/attaque.cpp -o obj/attaque.o

obj/bateau.o : src/bateau.h src/bateau.cpp src/terrain.h
	g++ -c -Wall src/bateau.cpp -o obj/bateau.o 

obj/terrain.o : src/terrain.h src/terrain.h src/bateau.h src/attaque.h
	g++ -c -Wall src/terrain.cpp -o obj/terrain.o

clean :
	rm obj/*.o bin/*