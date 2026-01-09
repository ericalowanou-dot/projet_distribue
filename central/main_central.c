/**
 * Programme principal du système central
 */

#include "systeme_central.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

static SystemeCentral *g_sc = NULL;

void signal_handler(int sig __attribute__((unused))) {
    if (g_sc) {
        printf("\n[Système Central] Arrêt demandé...\n");
        systeme_central_arreter(g_sc);
    }
}

int main(int argc, char *argv[]) {
    int port_tcp = 8080;
    int port_udp = 8081;
    int port_rmi = 8082;
    
    if (argc >= 2) {
        port_tcp = atoi(argv[1]);
    }
    if (argc >= 3) {
        port_udp = atoi(argv[2]);
    }
    if (argc >= 4) {
        port_rmi = atoi(argv[3]);
    }
    
    SystemeCentral sc;
    g_sc = &sc;
    
    // Gestion des signaux
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    systeme_central_init(&sc, port_tcp, port_udp, port_rmi);
    
    if (systeme_central_demarrer(&sc) < 0) {
        fprintf(stderr, "Erreur démarrage système central\n");
        return 1;
    }
    
    printf("[Système Central] En attente de connexions...\n");
    systeme_central_boucle(&sc);
    
    printf("[Système Central] Arrêté\n");
    return 0;
}
