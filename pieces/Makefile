CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lm

# Fichiers sources
AIR_SRC = air.c
THERMO_SRC = thermometre.c
CHAUFFAGE_SRC = chauffage.c
PIECE_SRC = piece.c

# Fichiers objets
AIR_OBJ = air.o
THERMO_OBJ = thermometre.o
CHAUFFAGE_OBJ = chauffage.o
PIECE_OBJ = piece.o

# Exécutable
TARGET = piece

# Règle par défaut
all: $(TARGET)

# Compilation de l'exécutable
$(TARGET): $(AIR_OBJ) $(THERMO_OBJ) $(CHAUFFAGE_OBJ) $(PIECE_OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(AIR_OBJ) $(THERMO_OBJ) $(CHAUFFAGE_OBJ) $(PIECE_OBJ) $(LDFLAGS)

# Compilation des fichiers objets
air.o: air.c air.h
	$(CC) $(CFLAGS) -c air.c

thermometre.o: thermometre.c thermometre.h air.h
	$(CC) $(CFLAGS) -c thermometre.c

chauffage.o: chauffage.c chauffage.h air.h
	$(CC) $(CFLAGS) -c chauffage.c

piece.o: piece.c air.h thermometre.h chauffage.h
	$(CC) $(CFLAGS) -c piece.c

# Nettoyage
clean:
	rm -f $(TARGET) *.o

# Installation (copie dans le dossier parent)
install: $(TARGET)
	cp $(TARGET) ..

.PHONY: all clean install
