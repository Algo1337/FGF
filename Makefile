.PHONY: all

all: compile

compile:
	gcc src/*.c src/elements/*.c -c
	ar rcs libfgf.a *.o
	rm *.o
	mv libfgf.a build/
	cp build/libfgf.a /usr/lib
	cp assets/third_party_libs/fsl_glfw.so /usr/lib/libfsl_glfw.so 
	cp src/fslgui.h /usr/include/

compile_examples:
	gcc main.c -lfgf -lfsl assets/third_party_libs/fsl_glfw.so -lGL -lm -w