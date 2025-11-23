CC = gcc
CFLAGS = -Wall -Wextra -std=c99

OBJ = main.o utils/utils.o tasks/tasks.o

TARGET = todo

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

# Компиляция main.c
main.o: main.c tasks/tasks.h utils/utils.h core.h
	$(CC) $(CFLAGS) -c main.c -o main.o

# Компиляция utils.c
utils/utils.o: utils/utils.c tasks/tasks.h utils/utils.h core.h
	$(CC) $(CFLAGS) -c utils/utils.c -o utils/utils.o

# Компиляция tasks.c
tasks/tasks.o: tasks/tasks.c tasks/tasks.h utils/utils.h core.h
	$(CC) $(CFLAGS) -c tasks/tasks.c -o tasks/tasks.o

# Удаление скомпилированных файлов
clean:
	rm -f $(OBJ) $(TARGET)
