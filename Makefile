# Makefile principal pour compiler tout le projet

.PHONY: all pieces central java clean install

all: pieces central java

# Compilation des pièces
pieces:
	@echo "=== Compilation des pièces ==="
	cd pieces && $(MAKE)

# Compilation du système central
central:
	@echo "=== Compilation du système central ==="
	cd central && $(MAKE)

# Compilation Java
java:
	@echo "=== Compilation Java ==="
	cd java && $(MAKE)

# Nettoyage
clean:
	cd pieces && $(MAKE) clean
	cd central && $(MAKE) clean
	cd java && $(MAKE) clean

# Installation
install: all
	cd pieces && $(MAKE) install
	cd central && $(MAKE) install
