JAVAC = javac
JAVA = java

# Fichiers sources Java
JAVA_SOURCES = Air.java MessageTemperature.java ConsoleControle.java ConsoleCommande.java

# Fichiers compilés
JAVA_CLASSES = $(JAVA_SOURCES:.java=.class)

# Règle par défaut
all: $(JAVA_CLASSES)

# Compilation des fichiers Java
%.class: %.java
	$(JAVAC) $<

# Compilation de tous les fichiers
compile: $(JAVA_CLASSES)
	@echo "Compilation Java terminée"

# Nettoyage
clean:
	rm -f *.class

# Exécution de la console de contrôle
run-controle: ConsoleControle.class
	$(JAVA) ConsoleControle $(ARGS)

# Exécution de la console de commande
run-commande: ConsoleCommande.class
	$(JAVA) ConsoleCommande $(ARGS)

.PHONY: all compile clean run-controle run-commande
