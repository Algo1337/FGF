.PHONY: all

all: compile

dependency:
	sudo apt install \
		build-essential \
		libgl1-mesa-dev \
		libglu1-mesa-dev \
		mesa-common-dev \
		libglfw3-dev \
		libglew-dev

compile:
	gcc src/*.c src/elements/*.c -c
	ar rcs libfgf.a *.o
	rm *.o
	mv libfgf.a build/
	cp build/libfgf.a /usr/lib
	cp src/fslgui.h /usr/include/

compile_examples:
	gcc main.c -lfgf -lfsl -lglfw -lGL -lm -w
	gcc t.c -lfgf -lfsl -lglfw -lGL -lm -w