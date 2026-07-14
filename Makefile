CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
SRC = main.c src/user.c src/destination.c src/recommendation.c src/hotel.c src/transport.c src/expense.c src/itinerary.c src/history.c src/weather.c src/common.c
OBJ = $(SRC:.c=.o)
TARGET = TravelGenie

# Platform detection
ifeq ($(OS),Windows_NT)
    TARGET = TravelGenie.exe
    CLEAN_CMD = del /Q $(TARGET) src\*.o *.o 2>nul
else
    CLEAN_CMD = rm -f $(TARGET) src/*.o *.o
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(CLEAN_CMD)
