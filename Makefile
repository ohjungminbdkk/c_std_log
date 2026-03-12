CC=gcc
CFLAGS=-Wall

all: logger_app

logger_app: main.o logger.o
	$(CC) $(CFLAGS) -o logger_app main.o logger.o

main.o: main.c logger.h
	$(CC) $(CFLAGS) -c main.c

logger.o: logger.c logger.h
	$(CC) $(CFLAGS) -c logger.c

clean:
	rm -f *.o logger_app app.loG
