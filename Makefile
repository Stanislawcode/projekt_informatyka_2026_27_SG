all: game

game: game.o ball.o paddle.o
	g++ game.o ball.o paddle.o -o game -Lsrc/lib -lsfml-graphics -lsfml-window -lsfml-system

game.o: game.cpp ball.h paddle.h
	g++ -Isrc/include -std=c++17 -c game.cpp

ball.o: ball.cpp ball.h
	g++ -Isrc/include -std=c++17 -c ball.cpp

paddle.o: paddle.cpp paddle.h
	g++ -Isrc/include -std=c++17 -c paddle.cpp