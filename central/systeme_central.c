#define _POSIX_C_SOURCE 200809L

#include "systeme_central.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <errno.h>

void systeme_central_init(SystemeCentral *sc, int port_tcp, int port_udp, int port_rmi) {
    sc->port_tcp = port_tcp;
    sc->port_udp = port_udp;
    sc->port_rmi = port_rmi;
    sc->socket_tcp = -1;
    sc->socket_udp = -1;
    sc->socket_rmi = -1;
    sc->nb_pieces = 0;
    sc->nb_clients_udp = 0;
    sc->running = 0;
    
    // Initialisation des pièces
    for (int i = 0; i < MAX_PIECES; i++) {
        sc->pieces[i].socket_thermometre = -1;
        sc->pieces[i].socket_chauffage = -1;
        sc->pieces[i].actif = 0;
        sc->pieces[i].temperature = 0.0;
        sc->pieces[i].niveau_chauffage = 0;
    }
    
    // Initialisation des clients UDP
    for (int i = 0; i < MAX_CLIENTS_UDP; i++) {
        sc->clients_udp[i].actif = 0;
    }
}

int systeme_central_demarrer(SystemeCentral *sc) {
    struct sockaddr_in addr;
    int opt = 1;
    
    // Création du socket TCP pour les pièces
    sc->socket_tcp = socket(AF_INET, SOCK_STREAM, 0);
    if (sc->socket_tcp < 0) {
        perror("Erreur création socket TCP");
        return -1;
    }
    
    setsockopt(sc->socket_tcp, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(sc->port_tcp);
    
    if (bind(sc->socket_tcp, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Erreur bind TCP");
        close(sc->socket_tcp);
        return -1;
    }
    
    if (listen(sc->socket_tcp, 10) < 0) {
        perror("Erreur listen TCP");
        close(sc->socket_tcp);
        return -1;
    }
    
    // Création du socket UDP pour les consoles
    sc->socket_udp = socket(AF_INET, SOCK_DGRAM, 0);
    if (sc->socket_udp < 0) {
        perror("Erreur création socket UDP");
        close(sc->socket_tcp);
        return -1;
    }
    
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(sc->port_udp);
    
    if (bind(sc->socket_udp, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Erreur bind UDP");
        close(sc->socket_tcp);
        close(sc->socket_udp);
        return -1;
    }
    
    // Création du socket RMI (TCP) pour console de commande
    sc->socket_rmi = socket(AF_INET, SOCK_STREAM, 0);
    if (sc->socket_rmi < 0) {
        perror("Erreur création socket RMI");
        close(sc->socket_tcp);
        close(sc->socket_udp);
        return -1;
    }
    
    setsockopt(sc->socket_rmi, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(sc->port_rmi);
    
    if (bind(sc->socket_rmi, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Erreur bind RMI");
        close(sc->socket_tcp);
        close(sc->socket_udp);
        close(sc->socket_rmi);
        return -1;
    }
    
    if (listen(sc->socket_rmi, 5) < 0) {
        perror("Erreur listen RMI");
        close(sc->socket_tcp);
        close(sc->socket_udp);
        close(sc->socket_rmi);
        return -1;
    }
    
    printf("[Système Central] Démarrage réussi\n");
    printf("[Système Central] TCP (pièces): port %d\n", sc->port_tcp);
    printf("[Système Central] UDP (consoles): port %d\n", sc->port_udp);
    printf("[Système Central] RMI (commande): port %d\n", sc->port_rmi);
    
    sc->running = 1;
    return 0;
}

void systeme_central_arreter(SystemeCentral *sc) {
    sc->running = 0;
    
    if (sc->socket_tcp >= 0) {
        close(sc->socket_tcp);
    }
    if (sc->socket_udp >= 0) {
        close(sc->socket_udp);
    }
    if (sc->socket_rmi >= 0) {
        close(sc->socket_rmi);
    }
    
    // Fermeture des connexions des pièces
    for (int i = 0; i < sc->nb_pieces; i++) {
        if (sc->pieces[i].socket_thermometre >= 0) {
            close(sc->pieces[i].socket_thermometre);
        }
        if (sc->pieces[i].socket_chauffage >= 0) {
            close(sc->pieces[i].socket_chauffage);
        }
    }
}

int trouver_piece(SystemeCentral *sc, const char *id) {
    for (int i = 0; i < sc->nb_pieces; i++) {
        if (strcmp(sc->pieces[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int ajouter_piece(SystemeCentral *sc, const char *id) {
    int idx = trouver_piece(sc, id);
    if (idx >= 0) {
        return idx;
    }
    
    if (sc->nb_pieces >= MAX_PIECES) {
        return -1;
    }
    
    idx = sc->nb_pieces++;
    strncpy(sc->pieces[idx].id, id, sizeof(sc->pieces[idx].id) - 1);
    sc->pieces[idx].id[sizeof(sc->pieces[idx].id) - 1] = '\0';
    sc->pieces[idx].actif = 1;
    sc->pieces[idx].temperature = 0.0;
    sc->pieces[idx].niveau_chauffage = 0;
    
    printf("[Système Central] Nouvelle pièce enregistrée: %s\n", id);
    return idx;
}

void systeme_central_traiter_connexions_tcp(SystemeCentral *sc) {
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(sc->socket_tcp, &readfds);
    
    timeout.tv_sec = 0;
    timeout.tv_usec = 100000; // 100ms
    
    if (select(sc->socket_tcp + 1, &readfds, NULL, NULL, &timeout) > 0) {
        if (FD_ISSET(sc->socket_tcp, &readfds)) {
            struct sockaddr_in client_addr;
            socklen_t addr_len = sizeof(client_addr);
            int client_socket = accept(sc->socket_tcp, (struct sockaddr *)&client_addr, &addr_len);
            
            if (client_socket >= 0) {
                // Lecture de l'identité du client
                char buffer[256];
                ssize_t received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
                if (received > 0) {
                    buffer[received] = '\0';
                    
                    // Format: "CHAUFFAGE:id_piece" ou "TEMPERATURE:id_piece:temp"
                    char *token = strtok(buffer, ":");
                    if (token) {
                        if (strcmp(token, "CHAUFFAGE") == 0) {
                            token = strtok(NULL, "\n");
                            if (token) {
                                int idx = ajouter_piece(sc, token);
                                if (idx >= 0) {
                                    sc->pieces[idx].socket_chauffage = client_socket;
                                    printf("[Système Central] Chauffage connecté: %s\n", token);
                                }
                            }
                        } else if (strcmp(token, "TEMPERATURE") == 0) {
                            token = strtok(NULL, ":");
                            if (token) {
                                int idx = ajouter_piece(sc, token);
                                if (idx >= 0) {
                                    sc->pieces[idx].socket_thermometre = client_socket;
                                    printf("[Système Central] Thermomètre connecté: %s\n", token);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void systeme_central_traiter_messages_tcp(SystemeCentral *sc) {
    for (int i = 0; i < sc->nb_pieces; i++) {
        if (sc->pieces[i].socket_thermometre >= 0) {
            char buffer[256];
            fd_set readfds;
            struct timeval timeout;
            
            FD_ZERO(&readfds);
            FD_SET(sc->pieces[i].socket_thermometre, &readfds);
            
            timeout.tv_sec = 0;
            timeout.tv_usec = 0;
            
            if (select(sc->pieces[i].socket_thermometre + 1, &readfds, NULL, NULL, &timeout) > 0) {
                if (FD_ISSET(sc->pieces[i].socket_thermometre, &readfds)) {
                    ssize_t received = recv(sc->pieces[i].socket_thermometre, buffer, sizeof(buffer) - 1, 0);
                    if (received > 0) {
                        buffer[received] = '\0';
                        
                        // Format: "TEMPERATURE:id_piece:temp"
                        char *token = strtok(buffer, ":");
                        if (token && strcmp(token, "TEMPERATURE") == 0) {
                            token = strtok(NULL, ":");
                            if (token) {
                                token = strtok(NULL, "\n");
                                if (token) {
                                    sc->pieces[i].temperature = atof(token);
                                }
                            }
                        }
                    } else if (received == 0) {
                        printf("[Système Central] Thermomètre déconnecté: %s\n", sc->pieces[i].id);
                        close(sc->pieces[i].socket_thermometre);
                        sc->pieces[i].socket_thermometre = -1;
                    }
                }
            }
        }
    }
}

void systeme_central_traiter_messages_udp(SystemeCentral *sc) {
    char buffer[256];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(sc->socket_udp, &readfds);
    
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    
    if (select(sc->socket_udp + 1, &readfds, NULL, NULL, &timeout) > 0) {
        if (FD_ISSET(sc->socket_udp, &readfds)) {
            ssize_t received = recvfrom(sc->socket_udp, buffer, sizeof(buffer) - 1, 0,
                                       (struct sockaddr *)&client_addr, &addr_len);
            if (received > 0) {
                buffer[received] = '\0';
                
                // Enregistrer le client UDP
                int client_idx = -1;
                for (int i = 0; i < sc->nb_clients_udp; i++) {
                    if (sc->clients_udp[i].actif &&
                        memcmp(&sc->clients_udp[i].addr, &client_addr, sizeof(client_addr)) == 0) {
                        client_idx = i;
                        break;
                    }
                }
                
                if (client_idx < 0 && sc->nb_clients_udp < MAX_CLIENTS_UDP) {
                    client_idx = sc->nb_clients_udp++;
                    sc->clients_udp[client_idx].addr = client_addr;
                    sc->clients_udp[client_idx].actif = 1;
                    printf("[Système Central] Nouvelle console UDP connectée\n");
                }
                
                // Traiter les commandes (format: "COMMANDE:id_piece:niveau")
                char *token = strtok(buffer, ":");
                if (token && strcmp(token, "COMMANDE") == 0) {
                    token = strtok(NULL, ":");
                    if (token) {
                        int idx = trouver_piece(sc, token);
                        if (idx >= 0) {
                            token = strtok(NULL, "\n");
                            if (token) {
                                int niveau = atoi(token);
                                sc->pieces[idx].niveau_chauffage = niveau;
                                
                                // Envoyer la commande au chauffage
                                if (sc->pieces[idx].socket_chauffage >= 0) {
                                    char cmd[128];
                                    snprintf(cmd, sizeof(cmd), "CHAUFFAGE:%s:%d\n",
                                            sc->pieces[idx].id, niveau);
                                    send(sc->pieces[idx].socket_chauffage, cmd, strlen(cmd), 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void systeme_central_envoyer_aux_consoles(SystemeCentral *sc) {
    static time_t last_send = 0;
    time_t now = time(NULL);
    
    // Envoyer toutes les 2 secondes
    if (now - last_send < 2) {
        return;
    }
    last_send = now;
    
    // Construire le message avec toutes les températures
    char message[2048];
    strcpy(message, "ETAT:");
    
    for (int i = 0; i < sc->nb_pieces; i++) {
        if (sc->pieces[i].actif) {
            char piece_info[128];
            snprintf(piece_info, sizeof(piece_info), "%s:%.2f:%d;",
                    sc->pieces[i].id, sc->pieces[i].temperature, 
                    sc->pieces[i].niveau_chauffage);
            strcat(message, piece_info);
        }
    }
    strcat(message, "\n");
    
    // Envoyer à tous les clients UDP
    for (int i = 0; i < sc->nb_clients_udp; i++) {
        if (sc->clients_udp[i].actif) {
            sendto(sc->socket_udp, message, strlen(message), 0,
                  (struct sockaddr *)&sc->clients_udp[i].addr,
                  sizeof(sc->clients_udp[i].addr));
        }
    }
}

void systeme_central_traiter_rmi(SystemeCentral *sc) {
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(sc->socket_rmi, &readfds);
    
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    
    if (select(sc->socket_rmi + 1, &readfds, NULL, NULL, &timeout) > 0) {
        if (FD_ISSET(sc->socket_rmi, &readfds)) {
            struct sockaddr_in client_addr;
            socklen_t addr_len = sizeof(client_addr);
            int client_socket = accept(sc->socket_rmi, (struct sockaddr *)&client_addr, &addr_len);
            
            if (client_socket >= 0) {
                printf("[Système Central] Console de commande RMI connectée\n");
                // Pour simplifier, on ferme après traitement
                // Dans une vraie implémentation, on garderait la connexion ouverte
                close(client_socket);
            }
        }
    }
}

void systeme_central_boucle(SystemeCentral *sc) {
    while (sc->running) {
        systeme_central_traiter_connexions_tcp(sc);
        systeme_central_traiter_messages_tcp(sc);
        systeme_central_traiter_messages_udp(sc);
        systeme_central_envoyer_aux_consoles(sc);
        systeme_central_traiter_rmi(sc);
        
        // Délai de 50ms
        struct timespec delay = {0, 50000000}; // 50ms
        nanosleep(&delay, NULL);
    }
}
