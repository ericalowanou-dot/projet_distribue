/**
 * Programme principal pour une pièce
 * Gère le thermomètre, le chauffage et l'air
 */

#define _POSIX_C_SOURCE 200809L

#include "air.h"
#include "thermometre.h"
#include "chauffage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

static int running = 1;

void signal_handler(int sig __attribute__((unused))) {
    running = 0;
}

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <id_piece> <ip_central> <port_central> <temp_exterieure>\n", argv[0]);
        fprintf(stderr, "Exemple: %s piece1 127.0.0.1 8080 15.0\n", argv[0]);
        return 1;
    }
    
    const char *id_piece = argv[1];
    const char *ip_central = argv[2];
    int port_central = atoi(argv[3]);
    double temp_exterieure = atof(argv[4]);
    
    // Gestion des signaux
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // Initialisation de l'air
    Air air;
    air_init(&air, temp_exterieure, temp_exterieure);
    
    // Initialisation du thermomètre
    Thermometre thermometre;
    thermometre_init(&thermometre, id_piece, &air, ip_central, port_central);
    
    // Initialisation du chauffage
    Chauffage chauffage;
    chauffage_init(&chauffage, id_piece, &air, ip_central, port_central);
    
    // Démarrage des composants
    thermometre_demarrer(&thermometre);
    chauffage_demarrer(&chauffage);
    
    printf("[Pièce %s] Démarrage...\n", id_piece);
    printf("[Pièce %s] Température extérieure: %.2f°C\n", id_piece, temp_exterieure);
    
    // Boucle principale
    time_t last_update = time(NULL);
    time_t last_measure = time(NULL);
    
    while (running) {
        time_t now = time(NULL);
        
        // Mise à jour de l'air toutes les secondes
        if (now - last_update >= 1) {
            air_evoluer(&air, 1.0);
            last_update = now;
        }
        
        // Envoi de la température toutes les 5 secondes
        if (now - last_measure >= 5) {
            thermometre_mesurer_et_envoyer(&thermometre);
            last_measure = now;
        }
        
        // Traitement des messages du chauffage
        chauffage_traiter_messages(&chauffage);
        
        // Délai de 100ms
        struct timespec delay = {0, 100000000}; // 100ms
        nanosleep(&delay, NULL);
    }
    
    // Arrêt propre
    printf("[Pièce %s] Arrêt...\n", id_piece);
    thermometre_arreter(&thermometre);
    chauffage_arreter(&chauffage);
    
    return 0;
}
