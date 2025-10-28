CC=gcc
CFLAGS=-Wall -Wextra -std=c11
TARGET=student_mgmt
SRC=student_mgmt.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) *.o students.dat
