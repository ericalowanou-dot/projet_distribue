#include "chauffage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void chauffage_init(Chauffage *ch, const char *id_piece, Air *air,
                   const char *ip_central, int port_central) {
    strncpy(ch->id_piece, id_piece, sizeof(ch->id_piece) - 1);
    ch->id_piece[sizeof(ch->id_piece) - 1] = '\0';
    ch->air = air;
    strncpy(ch->ip_central, ip_central, sizeof(ch->ip_central) - 1);
    ch->ip_central[sizeof(ch->ip_central) - 1] = '\0';
    ch->port_central = port_central;
    ch->socket_tcp = -1;
    ch->actif = 0;
    ch->mode_auto = 0;
}

void chauffage_demarrer(Chauffage *ch) {
    struct sockaddr_in addr_central;
    
    // Création du socket TCP
    ch->socket_tcp = socket(AF_INET, SOCK_STREAM, 0);
    if (ch->socket_tcp < 0) {
        perror("Erreur création socket chauffage");
        return;
    }
    
    // Configuration de l'adresse du système central
    memset(&addr_central, 0, sizeof(addr_central));
    addr_central.sin_family = AF_INET;
    addr_central.sin_port = htons(ch->port_central);
    
    if (inet_pton(AF_INET, ch->ip_central, &addr_central.sin_addr) <= 0) {
        perror("Adresse IP invalide");
        close(ch->socket_tcp);
        ch->socket_tcp = -1;
        return;
    }
    
    // Connexion au système central
    if (connect(ch->socket_tcp, (struct sockaddr *)&addr_central, sizeof(addr_central)) < 0) {
        perror("Erreur connexion au système central");
        close(ch->socket_tcp);
        ch->socket_tcp = -1;
        return;
    }
    
    // Envoi de l'identité au système central
    char identite[128];
    snprintf(identite, sizeof(identite), "CHAUFFAGE:%s\n", ch->id_piece);
    send(ch->socket_tcp, identite, strlen(identite), 0);
    
    printf("[Chauffage %s] Connecté au système central (%s:%d)\n",
           ch->id_piece, ch->ip_central, ch->port_central);
    
    ch->actif = 1;
}

void chauffage_arreter(Chauffage *ch) {
    ch->actif = 0;
    if (ch->socket_tcp >= 0) {
        close(ch->socket_tcp);
        ch->socket_tcp = -1;
    }
}

void chauffage_set_niveau(Chauffage *ch, int niveau) {
    if (ch->air) {
        air_set_niveau_chauffage(ch->air, niveau);
        printf("[Chauffage %s] Niveau défini à %d%%\n", ch->id_piece, niveau);
    }
}

void chauffage_traiter_messages(Chauffage *ch) {
    if (!ch->actif || ch->socket_tcp < 0) {
        return;
    }
    
    char buffer[256];
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(ch->socket_tcp, &readfds);
    
    timeout.tv_sec = 0;
    timeout.tv_usec = 100000; // 100ms
    
    if (select(ch->socket_tcp + 1, &readfds, NULL, NULL, &timeout) > 0) {
        if (FD_ISSET(ch->socket_tcp, &readfds)) {
            ssize_t received = recv(ch->socket_tcp, buffer, sizeof(buffer) - 1, 0);
            if (received > 0) {
                buffer[received] = '\0';
                
                // Format attendu: "CHAUFFAGE:id_piece:niveau"
                char *token = strtok(buffer, ":");
                if (token && strcmp(token, "CHAUFFAGE") == 0) {
                    token = strtok(NULL, ":");
                    if (token && strcmp(token, ch->id_piece) == 0) {
                        token = strtok(NULL, "\n");
                        if (token) {
                            int niveau = atoi(token);
                            chauffage_set_niveau(ch, niveau);
                        }
                    }
                }
            } else if (received == 0) {
                printf("[Chauffage %s] Connexion fermée par le serveur\n", ch->id_piece);
                chauffage_arreter(ch);
            } else {
                perror("Erreur réception message");
            }
        }
    }
}
