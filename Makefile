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

docu : ./doc/bataille_navale.doxy ./doc/html/index.html
	doxygen doc/bataille_navale.doxy
	firefox doc/html/index.html

clean :
	rm obj/*.o bin/*

veryclean: clean
	rm -rf bin/* obj/*.o

