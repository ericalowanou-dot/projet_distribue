#!/bin/bash

# Script pour lancer la console de contrôle

IP_CENTRAL=${1:-127.0.0.1}
PORT_UDP=${2:-8081}

echo "=== Lancement de la Console de Contrôle ==="
echo "Système central: $IP_CENTRAL:$PORT_UDP"
echo ""

cd "$(dirname "$0")/../java"

if [ ! -f "ConsoleControle.class" ]; then
    echo "Compilation de ConsoleControle..."
    javac ConsoleControle.java
    if [ $? -ne 0 ]; then
        echo "Erreur de compilation"
        exit 1
    fi
fi

java ConsoleControle $IP_CENTRAL $PORT_UDP
