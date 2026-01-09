#!/bin/bash

# Script pour lancer le système central

PORT_TCP=${1:-8080}
PORT_UDP=${2:-8081}
PORT_RMI=${3:-8082}

echo "=== Lancement du Système Central ==="
echo "Port TCP (pièces): $PORT_TCP"
echo "Port UDP (consoles): $PORT_UDP"
echo "Port RMI (commande): $PORT_RMI"
echo ""

cd "$(dirname "$0")/../central"

if [ ! -f "systeme_central" ]; then
    echo "Erreur: système_central non trouvé. Compilez d'abord avec 'make'"
    exit 1
fi

./systeme_central $PORT_TCP $PORT_UDP $PORT_RMI
