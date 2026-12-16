.PHONY: all

all: compile

dependency:
	sudo apt install \
		build-essential \
		libgl1-mesa-dev \
		libglu1-mesa-dev \
		mesa-common-dev \
		libglfw3-dev \
		libglew-dev > /dev/null

	echo -n "\033[32m[ + ] Checking for FSL.....!\033[39m\n"
	ls /usr/lib/libfsl.a > /dev/null && echo -n "\033[32m[ + ] FSL Already Installed\033[39m\n" || \
		(echo -n "\033[32m[ + ] Downloading Alternative!\033[39m\n"; \
		wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/libfsl.a -O build/libfsl.a &> /dev/null; \
		wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/loader.o -O build/loader.o &> /dev/null; \
		echo -n "\033[32m[ + ] Downloaded\033[39m\n")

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