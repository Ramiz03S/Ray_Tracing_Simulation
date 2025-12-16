build:
	gcc -o $(exe)  $(exe).c `sdl2-config --cflags --libs` -lm -g
run:
	./$(exe)

br:
	gcc -o $(exe)  $(exe).c `sdl2-config --cflags --libs` -lm -g && ./$(exe)