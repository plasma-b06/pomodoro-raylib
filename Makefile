CC      = gcc
TARGET  = pomodoro
SRC     = pomodoro.c


CFLAGS  = -O2 -Wall -Wextra -std=c99
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)
	@echo "Build successful → ./$(TARGET)"

clean:
	rm -f $(TARGET) sessions.dat

run: $(TARGET)
	./$(TARGET)
