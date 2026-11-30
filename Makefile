CC ?= cc
CFLAGS ?= -O2 -Wall
SOURCES := $(wildcard *.c TADs/*/*.c)
HEADERS := $(wildcard *.h TADs/*/*.h)

.PHONY: all clean
all: dispatch

dispatch: $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(SOURCES) -lm

clean:
	rm -f dispatch
