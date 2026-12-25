CC = cc
CFLAGS = -Wall

OBJ = main.o include_header_file.o comment_removal.o macro_replacment.o

all: mypreprocessor

mypreprocessor: $(OBJ)
	$(CC) $(CFLAGS) -o mypreprocessor $(OBJ)

main.o: main.c header.h
	$(CC) $(CFLAGS) -c main.c

include_header_file.o: include_header_file.c header.h
	$(CC) $(CFLAGS) -c include_header_file.c

comment_removal.o: comment_removal.c header.h
	$(CC) $(CFLAGS) -c comment_removal.c

macro_replacment.o: macro_replacment.c header.h
	$(CC) $(CFLAGS) -c macro_replacment.c

clean:
	rm -f *.o mypreprocessor
