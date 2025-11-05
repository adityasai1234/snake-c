CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = snake
SOURCE = snake.c

)
HOMEBREW_PREFIX := $(shell brew --prefix 2>/dev/null || echo "")
ifeq ($(HOMEBREW_PREFIX),)

    SDL2_CFLAGS := $(shell test -d /opt/homebrew/include/SDL2 && echo "-I/opt/homebrew/include" || echo "")
    SDL2_LDFLAGS := $(shell test -d /opt/homebrew/include/SDL2 && echo "-L/opt/homebrew/lib -lSDL2" || echo "-lSDL2")
else
    SDL2_CFLAGS := -I$(HOMEBREW_PREFIX)/include
    SDL2_LDFLAGS := -L$(HOMEBREW_PREFIX)/lib -lSDL2
endif

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SDL2_CFLAGS) -o $(TARGET) $(SOURCE) $(SDL2_LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean

