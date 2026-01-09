# Projet Système de Gestion de Température Distribué

## Description

Ce projet implémente un système distribué de gestion de température pour une maison. Le système est composé de plusieurs pièces (chacune avec un thermomètre et un chauffage), un système central de gestion, et des consoles de contrôle et de commande.

## Architecture

### Composants

1. **Pièces (C)** : Chaque pièce contient :
   - Un module Air qui simule l'évolution de la température
   - Un thermomètre qui mesure et envoie la température au système central via TCP
   - Un chauffage qui reçoit les commandes du système central via TCP

2. **Système Central (C)** : 
   - Gère les connexions TCP avec les pièces
   - Gère les connexions UDP avec les consoles de contrôle
   - Gère les connexions RMI (TCP) avec les consoles de commande
   - Coordonne toutes les communications

3. **Consoles (Java)** :
   - **Console de Contrôle** : Affiche les températures et permet de modifier les niveaux de chauffage via UDP
   - **Console de Commande** : Contrôle le système globalement via RMI

## Structure du Projet

```
projet_distribue/
├── pieces/              # Code C des pièces
│   ├── air.h/c          # Module Air
│   ├── thermometre.h/c  # Thermomètre
│   ├── chauffage.h/c    # Chauffage
│   ├── piece.c          # Programme principal d'une pièce
│   └── Makefile
├── central/             # Code C du système central
│   ├── systeme_central.h/c
│   ├── main_central.c
│   └── Makefile
├── java/                # Code Java
│   ├── Air.java
│   ├── MessageTemperature.java
│   ├── ConsoleControle.java
│   ├── ConsoleCommande.java
│   └── Makefile
├── scripts/             # Scripts de lancement
│   ├── lancer_central.sh
│   ├── lancer_piece.sh
│   ├── lancer_console_controle.sh
│   └── lancer_console_commande.sh
└── Makefile             # Makefile principal
```

## Compilation

### Compiler tout le projet

```bash
cd /home/eric/applications/projet_distribue
make
```

### Compiler séparément

```bash
# Compiler les pièces
cd pieces && make

# Compiler le système central
cd central && make

# Compiler le code Java
cd java && make
```

## Utilisation

### 1. Démarrer le système central

```bash
./scripts/lancer_central.sh [port_tcp] [port_udp] [port_rmi]
```

Par défaut :
- Port TCP (pièces) : 8080
- Port UDP (consoles) : 8081
- Port RMI (commande) : 8082

Exemple :
```bash
./scripts/lancer_central.sh
```

### 2. Démarrer une pièce

Dans un nouveau terminal :

```bash
./scripts/lancer_piece.sh <id_piece> <ip_central> <port_central> <temp_exterieure>
```

Exemple :
```bash
./scripts/lancer_piece.sh piece1 127.0.0.1 8080 15.0
./scripts/lancer_piece.sh piece2 127.0.0.1 8080 15.0
```

### 3. Démarrer la console de contrôle

Dans un nouveau terminal :

```bash
./scripts/lancer_console_controle.sh [ip_central] [port_udp]
```

Par défaut : `127.0.0.1 8081`

Exemple :
```bash
./scripts/lancer_console_controle.sh
```

**Commandes dans la console de contrôle :**
- `chauffage <id_piece> <niveau>` : Modifier le niveau de chauffage (0-100)
- `quit` : Quitter

### 4. Démarrer la console de commande

Dans un nouveau terminal :

```bash
./scripts/lancer_console_commande.sh [ip_central] [port_rmi]
```

Par défaut : `127.0.0.1 8082`

Exemple :
```bash
./scripts/lancer_console_commande.sh
```

**Commandes dans la console de commande :**
- `etat` : Afficher l'état du système
- `pieces` : Lister les pièces
- `quit` : Quitter

## Protocoles de Communication

### TCP (Pièces ↔ Système Central)

**Thermomètre → Central :**
```
TEMPERATURE:<id_piece>:<temperature>\n
```

**Chauffage → Central (connexion) :**
```
CHAUFFAGE:<id_piece>\n
```

**Central → Chauffage (commande) :**
```
CHAUFFAGE:<id_piece>:<niveau>\n
```

### UDP (Console de Contrôle ↔ Système Central)

**Console → Central (commande) :**
```
COMMANDE:<id_piece>:<niveau>\n
```

**Central → Console (état) :**
```
ETAT:<id_piece1>:<temp1>:<niveau1>;<id_piece2>:<temp2>:<niveau2>;...\n
```

### RMI (Console de Commande ↔ Système Central)

Communication TCP simple pour les commandes de gestion.

## Nettoyage

Pour nettoyer les fichiers compilés :

```bash
make clean
```

## Notes

- Le système central doit être démarré avant les pièces et les consoles
- Plusieurs pièces peuvent être démarrées simultanément
- La température évolue automatiquement en fonction de la température extérieure et du niveau de chauffage
- Les températures sont envoyées toutes les 5 secondes par les thermomètres
- Les consoles reçoivent les mises à jour toutes les 2 secondes

## Auteur

Projet réalisé dans le cadre d'un cours de systèmes distribués.
