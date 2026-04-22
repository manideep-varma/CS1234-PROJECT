# Compiler
CC = gcc

# Output
TARGET = game
SRC = project.c

# Detect OS
UNAME_S := $(shell uname)

# macOS (Homebrew)
ifeq ($(UNAME_S),Darwin)
    CFLAGS = -I/opt/homebrew/include
    LIBS   = -L/opt/homebrew/lib -lSDL2
else
# Linux (apt install libsdl2-dev)
    CFLAGS = $(shell sdl2-config --cflags)
    LIBS   = $(shell sdl2-config --libs)
endif

# Compile
$(TARGET): $(SRC)
	$(CC) $(SRC) $(CFLAGS) $(LIBS) -o $(TARGET)

# Run directly
run: $(TARGET)
	./$(TARGET)

# Clean
clean:
	rm -f $(TARGET)
