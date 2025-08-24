files=main.cpp

glad=glad.c 
libs=-lm `sdl2-config --cflags --libs` -lSDL2_mixer `pkg-config --libs glfw3` -ldl -lm

build:
	g++ -g3 -O0 ${glad} $(files) $(libs) -o mainrun

clean:
	rm *.o mainrun
