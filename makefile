build:
	gcc -o raytracing  raytracing.c `sdl2-config --cflags --libs` -lm -g
run:
	./raytracing