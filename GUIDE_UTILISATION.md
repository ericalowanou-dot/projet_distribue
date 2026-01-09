# Guide d'Utilisation - Système de Gestion de Température

## 🚀 Démarrage Rapide

### Étape 1 : Vérifier la compilation

Assurez-vous que tout est compilé :

```bash
cd /home/eric/applications/projet_distribue
make
```

### Étape 2 : Démarrer le système central

Ouvrez un **premier terminal** et lancez :

```bash
cd /home/eric/applications/projet_distribue
./scripts/lancer_central.sh
```

Vous devriez voir :
```
=== Lancement du Système Central ===
Port TCP (pièces): 8080
Port UDP (consoles): 8081
Port RMI (commande): 8082

[Système Central] Démarrage réussi
[Système Central] TCP (pièces): port 8080
[Système Central] UDP (consoles): port 8081
[Système Central] RMI (commande): port 8082
[Système Central] En attente de connexions...
```

**⚠️ IMPORTANT :** Laissez ce terminal ouvert ! Le système central doit rester actif.

### Étape 3 : Démarrer des pièces

Ouvrez **d'autres terminaux** (un par pièce) et lancez :

**Terminal 2 - Pièce 1 :**
```bash
cd /home/eric/applications/projet_distribue
./scripts/lancer_piece.sh piece1 127.0.0.1 8080 15.0
```

**Terminal 3 - Pièce 2 :**
```bash
cd /home/eric/applications/projet_distribue
./scripts/lancer_piece.sh piece2 127.0.0.1 8080 15.0
```

**Terminal 4 - Pièce 3 (optionnel) :**
```bash
cd /home/eric/applications/projet_distribue
./scripts/lancer_piece.sh piece3 127.0.0.1 8080 20.0
```

**Explication des paramètres :**
- `piece1`, `piece2`, etc. : Identifiant unique de la pièce
- `127.0.0.1` : Adresse IP du système central (localhost)
- `8080` : Port TCP du système central
- `15.0` : Température extérieure en degrés Celsius

Vous devriez voir dans chaque terminal :
```
=== Lancement de la Pièce: piece1 ===
Système central: 127.0.0.1:8080
Température extérieure: 15.0°C

[Pièce piece1] Démarrage...
[Pièce piece1] Température extérieure: 15.00°C
[Thermomètre piece1] Connecté au système central (127.0.0.1:8080)
[Chauffage piece1] Connecté au système central (127.0.0.1:8080)
[Thermomètre piece1] Température envoyée: 15.00°C
```

### Étape 4 : Démarrer la console de contrôle

Ouvrez un **nouveau terminal** et lancez :

```bash
cd /home/eric/applications/projet_distribue
./scripts/lancer_console_controle.sh
```

Vous verrez :
```
=== Lancement de la Console de Contrôle ===
Système central: 127.0.0.1:8081

[Console Contrôle] Connectée au système central 127.0.0.1:8081

=== Console de Contrôle ===
Commandes:
  chauffage <id_piece> <niveau> - Modifier le chauffage (0-100)
  quit - Quitter

=== État des Pièces ===
Pièce           Température    Chauffage      
--------------------------------------------
piece1          15.00          0              
piece2          15.00          0              

> 
```

### Étape 5 : Utiliser la console de contrôle

Dans la console de contrôle, vous pouvez :

**Modifier le chauffage d'une pièce :**
```
> chauffage piece1 50
Commande envoyée: piece1 -> 50%
```

**Voir l'état mis à jour :**
Toutes les 2 secondes, l'état s'affiche automatiquement. Vous verrez la température augmenter progressivement.

**Quitter :**
```
> quit
```

### Étape 6 : Démarrer la console de commande (optionnel)

Ouvrez un **autre terminal** et lancez :

```bash
cd /home/eric/applications/projet_distribue
./scripts/lancer_console_commande.sh
```

Vous verrez :
```
=== Lancement de la Console de Commande ===
Système central: 127.0.0.1:8082

=== Console de Commande ===
Connectée au système central 127.0.0.1:8082
Commandes:
  etat - Afficher l'état du système
  pieces - Lister les pièces
  quit - Quitter

> 
```

**Commandes disponibles :**
```
> etat
> pieces
> quit
```

## 📋 Résumé des Commandes

### Console de Contrôle (UDP)

| Commande | Description | Exemple |
|----------|-------------|---------|
| `chauffage <id> <niveau>` | Modifier le chauffage (0-100) | `chauffage piece1 75` |
| `quit` ou `q` | Quitter | `quit` |

### Console de Commande (RMI)

| Commande | Description |
|----------|-------------|
| `etat` | Afficher l'état du système |
| `pieces` | Lister les pièces |
| `quit` ou `q` | Quitter |
| `help` ou `h` | Aide |

## 🎯 Scénario d'Utilisation Complet

### Scénario 1 : Chauffage manuel

1. Démarrer le système central
2. Démarrer 2 pièces (piece1 et piece2)
3. Démarrer la console de contrôle
4. Dans la console, taper : `chauffage piece1 80`
5. Observer la température de piece1 augmenter progressivement
6. Taper : `chauffage piece2 50`
7. Observer que piece2 chauffe moins vite que piece1

### Scénario 2 : Comparaison de températures

1. Démarrer le système central
2. Démarrer piece1 avec temp extérieure 10°C :
   ```bash
   ./scripts/lancer_piece.sh piece1 127.0.0.1 8080 10.0
   ```
3. Démarrer piece2 avec temp extérieure 20°C :
   ```bash
   ./scripts/lancer_piece.sh piece2 127.0.0.1 8080 20.0
   ```
4. Démarrer la console de contrôle
5. Observer que piece2 a une température de base plus élevée

## 🔧 Paramètres Avancés

### Changer les ports du système central

```bash
./scripts/lancer_central.sh 9000 9001 9002
```
- Port 9000 : TCP pour les pièces
- Port 9001 : UDP pour les consoles
- Port 9002 : RMI pour les commandes

Puis adaptez les autres commandes avec les nouveaux ports.

### Lancer plusieurs pièces avec différentes températures

```bash
# Pièce froide
./scripts/lancer_piece.sh piece_froide 127.0.0.1 8080 5.0

# Pièce chaude
./scripts/lancer_piece.sh piece_chaude 127.0.0.1 8080 25.0

# Pièce normale
./scripts/lancer_piece.sh piece_normale 127.0.0.1 8080 15.0
```

## ⚠️ Dépannage

### Le système central ne démarre pas

**Erreur : "Address already in use"**
- Un autre processus utilise déjà les ports
- Solution : Changez les ports ou tuez le processus :
  ```bash
  lsof -i :8080  # Voir quel processus utilise le port
  kill <PID>     # Tuer le processus
  ```

### Les pièces ne se connectent pas

**Vérifiez :**
1. Le système central est bien démarré
2. L'IP et le port sont corrects (127.0.0.1:8080 par défaut)
3. Aucun firewall ne bloque les connexions

### La console de contrôle n'affiche rien

**Vérifiez :**
1. Le système central est démarré
2. Au moins une pièce est connectée
3. Attendez quelques secondes (les mises à jour arrivent toutes les 2 secondes)

### Compilation Java échoue

Si `javac` n'est pas trouvé :
```bash
# Compiler manuellement
cd java
javac *.java
```

## 🛑 Arrêt du Système

Pour arrêter proprement :

1. Dans chaque terminal de pièce : `Ctrl+C`
2. Dans les consoles : `quit` ou `Ctrl+C`
3. Dans le système central : `Ctrl+C`

## 📊 Comportement Attendu

- **Température** : Évolue automatiquement selon la température extérieure et le niveau de chauffage
- **Envoi de température** : Toutes les 5 secondes par les thermomètres
- **Mise à jour console** : Toutes les 2 secondes
- **Réaction au chauffage** : La température augmente progressivement (pas instantanément)

## 💡 Astuces

1. **Lancez d'abord le système central** avant tout le reste
2. **Utilisez des terminaux séparés** pour chaque composant (plus facile à suivre)
3. **Attendez quelques secondes** après le démarrage pour voir les premières températures
4. **Testez avec 2-3 pièces** pour voir le système en action
5. **Modifiez le chauffage progressivement** (0 → 50 → 100) pour observer l'évolution

## 🎓 Compréhension du Système

- **Air** : Simule l'évolution de la température (refroidissement/chauffage)
- **Thermomètre** : Mesure et envoie la température au système central
- **Chauffage** : Reçoit les commandes et modifie le niveau de chauffage
- **Système Central** : Coordonne toutes les communications
- **Console de Contrôle** : Interface utilisateur pour voir et modifier
- **Console de Commande** : Interface d'administration

Bon test ! 🚀
