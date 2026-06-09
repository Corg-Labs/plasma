CC     = gcc
CFLAGS = -O3 -Wall
LDLIBS = -lm
SDL    = $(shell sdl2-config --cflags --libs)

plasma: plasma.c
	$(CC) $(CFLAGS) plasma.c -o plasma $(SDL) $(LDLIBS)

run: plasma
	./plasma

clean:
	rm -f plasma

.PHONY: run clean
