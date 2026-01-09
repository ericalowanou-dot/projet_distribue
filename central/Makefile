CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lm

# Fichiers sources
CENTRAL_SRC = systeme_central.c
MAIN_SRC = main_central.c

# Fichiers objets
CENTRAL_OBJ = systeme_central.o
MAIN_OBJ = main_central.o

# Exécutable
TARGET = systeme_central

# Règle par défaut
all: $(TARGET)

# Compilation de l'exécutable
$(TARGET): $(CENTRAL_OBJ) $(MAIN_OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(CENTRAL_OBJ) $(MAIN_OBJ) $(LDFLAGS)

# Compilation des fichiers objets
systeme_central.o: systeme_central.c systeme_central.h
	$(CC) $(CFLAGS) -c systeme_central.c

main_central.o: main_central.c systeme_central.h
	$(CC) $(CFLAGS) -c main_central.c

# Nettoyage
clean:
	rm -f $(TARGET) *.o

# Installation (copie dans le dossier parent)
install: $(TARGET)
	cp $(TARGET) ..

.PHONY: all clean install
