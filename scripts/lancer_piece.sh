#!/bin/bash

# Script pour lancer une pièce

if [ $# -lt 4 ]; then
    echo "Usage: $0 <id_piece> <ip_central> <port_central> <temp_exterieure>"
    echo "Exemple: $0 piece1 127.0.0.1 8080 15.0"
    exit 1
fi

ID_PIECE=$1
IP_CENTRAL=$2
PORT_CENTRAL=$3
TEMP_EXT=$4

echo "=== Lancement de la Pièce: $ID_PIECE ==="
echo "Système central: $IP_CENTRAL:$PORT_CENTRAL"
echo "Température extérieure: ${TEMP_EXT}°C"
echo ""

cd "$(dirname "$0")/../pieces"

if [ ! -f "piece" ]; then
    echo "Erreur: piece non trouvé. Compilez d'abord avec 'make'"
    exit 1
fi

./piece $ID_PIECE $IP_CENTRAL $PORT_CENTRAL $TEMP_EXT
