all: game

game: game.o ball.o paddle.o brick.o
	g++ game.o ball.o paddle.o brick.o -o game -Lsrc/lib -lsfml-graphics -lsfml-window -lsfml-system

game.o: game.cpp ball.h paddle.h brick.h
	g++ -Isrc/include -std=c++17 -c game.cpp

ball.o: ball.cpp ball.h
	g++ -Isrc/include -std=c++17 -c ball.cpp

paddle.o: paddle.cpp paddle.h
	g++ -Isrc/include -std=c++17 -c paddle.cpp

brick.o: brick.cpp
	g++ -Isrc/include -std=c++17 -c brick.cpp