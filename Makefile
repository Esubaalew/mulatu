# Mulatu Numbers - Makefile

CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = -lm

TARGET = mulatu
SRCS = main.c mulatu.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean run demo test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c mulatu.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

demo: $(TARGET)
	./$(TARGET) 21

clean:
	rm -f $(OBJS) $(TARGET)

# Build and run tests
test: $(TARGET)
	@echo "Running verification tests..."
	@echo "21" | ./$(TARGET) | head -50
	@echo ""
	@echo "Tests completed!"
