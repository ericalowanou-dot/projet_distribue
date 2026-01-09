#!/bin/bash

# Script pour lancer la console de commande

IP_CENTRAL=${1:-127.0.0.1}
PORT_RMI=${2:-8082}

echo "=== Lancement de la Console de Commande ==="
echo "Système central: $IP_CENTRAL:$PORT_RMI"
echo ""

cd "$(dirname "$0")/../java"

if [ ! -f "ConsoleCommande.class" ]; then
    echo "Compilation de ConsoleCommande..."
    javac ConsoleCommande.java
    if [ $? -ne 0 ]; then
        echo "Erreur de compilation"
        exit 1
    fi
fi

java ConsoleCommande $IP_CENTRAL $PORT_RMI
