CC = gcc
CFLAGS = -Wall -g

SRCS = main.c student.c teacher.c utils.c
OBJS = $(SRCS:.c=.o)
TARGET = SchoolManagementSystem

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q $(OBJS) 2>nul || rm -f $(OBJS)
	del /Q $(TARGET).exe 2>nul || rm -f $(TARGET)

.PHONY: all clean
