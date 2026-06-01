CC = clang
CFLAGS = -c -std=c99 -Wall -Wextra -Wpedantic
TFLAGS = -Isnow -DSNOW_ENABLED -g -lSDL2 -lSDL2_ttf
SAN = -fsanitize=address -g -lSDL2 -lSDL2_ttf
SRC = src/carcassonne.c src/jeu.c src/joueur.c src/meeple.c src/tuile.c src/liste_tuiles.c src/graphismes.c src/controleur.c # src/zone_type.c
OBJ = $(SRC:src/%.c=build/%.o)
SRC_TEST = src/joueur.c src/tuile.c src/meeple.c src/jeu.c src/liste_tuiles.c src/graphismes.c
OBJ_TEST = $(SRC_TEST:src/%.c=build/%.o)

MAIN = carcassonne
TEST_MAIN = test_main

build/%.o: src/%.c
	mkdir -p build 
	$(CC) $(CFLAGS) $< -o $@

default: $(OBJ)
	$(CC) $(SAN) -o $(MAIN) $(OBJ)

sdl: default
	./$(MAIN)

test: $(OBJ_TEST)
	$(CC) $(TFLAGS) -o $(TEST_MAIN) $@/$@.c $(OBJ_TEST)
	./$(TEST_MAIN)

clean:
	rm -f build/*.o test/*.o
	mkdir -p build
	rmdir build
	rm -r -f latex/* html/*
	mkdir -p latex
	mkdir -p html
	rmdir latex
	rmdir html
	rm -f $(MAIN)
	rm -f $(TEST_MAIN)

req:
	sudo apt-get install libsdl2-dev
	sudo apt-get install libsdl2-ttf-dev
	sudo apt-get install doxygen

doc: default
	doxygen Doxyfile
	make -C latex

# reset: