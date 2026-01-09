#include "thermometre.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

void thermometre_init(Thermometre *th, const char *id_piece, Air *air,
                      const char *ip_central, int port_central) {
    strncpy(th->id_piece, id_piece, sizeof(th->id_piece) - 1);
    th->id_piece[sizeof(th->id_piece) - 1] = '\0';
    th->air = air;
    strncpy(th->ip_central, ip_central, sizeof(th->ip_central) - 1);
    th->ip_central[sizeof(th->ip_central) - 1] = '\0';
    th->port_central = port_central;
    th->socket_tcp = -1;
    th->actif = 0;
}

void thermometre_demarrer(Thermometre *th) {
    struct sockaddr_in addr_central;
    
    // Création du socket TCP
    th->socket_tcp = socket(AF_INET, SOCK_STREAM, 0);
    if (th->socket_tcp < 0) {
        perror("Erreur création socket thermomètre");
        return;
    }
    
    // Configuration de l'adresse du système central
    memset(&addr_central, 0, sizeof(addr_central));
    addr_central.sin_family = AF_INET;
    addr_central.sin_port = htons(th->port_central);
    
    if (inet_pton(AF_INET, th->ip_central, &addr_central.sin_addr) <= 0) {
        perror("Adresse IP invalide");
        close(th->socket_tcp);
        th->socket_tcp = -1;
        return;
    }
    
    // Connexion au système central
    if (connect(th->socket_tcp, (struct sockaddr *)&addr_central, sizeof(addr_central)) < 0) {
        perror("Erreur connexion au système central");
        close(th->socket_tcp);
        th->socket_tcp = -1;
        return;
    }
    
    printf("[Thermomètre %s] Connecté au système central (%s:%d)\n",
           th->id_piece, th->ip_central, th->port_central);
    
    th->actif = 1;
}

void thermometre_arreter(Thermometre *th) {
    th->actif = 0;
    if (th->socket_tcp >= 0) {
        close(th->socket_tcp);
        th->socket_tcp = -1;
    }
}

void thermometre_mesurer_et_envoyer(Thermometre *th) {
    if (!th->actif || th->socket_tcp < 0) {
        return;
    }
    
    double temperature = air_get_temperature(th->air);
    
    // Format du message: "TEMPERATURE:id_piece:temperature"
    char message[256];
    snprintf(message, sizeof(message), "TEMPERATURE:%s:%.2f\n", 
             th->id_piece, temperature);
    
    // Envoi du message
    ssize_t sent = send(th->socket_tcp, message, strlen(message), 0);
    if (sent < 0) {
        perror("Erreur envoi température");
        thermometre_arreter(th);
    } else {
        printf("[Thermomètre %s] Température envoyée: %.2f°C\n", 
               th->id_piece, temperature);
    }
}
