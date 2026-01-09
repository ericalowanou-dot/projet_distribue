#ifndef SYSTEME_CENTRAL_H
#define SYSTEME_CENTRAL_H

#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_PIECES 32
#define MAX_CLIENTS_UDP 16

/**
 * Structure pour stocker les informations d'une pièce
 */
typedef struct {
    char id[64];
    double temperature;
    int niveau_chauffage;
    int socket_thermometre;  // Socket TCP du thermomètre
    int socket_chauffage;   // Socket TCP du chauffage
    int actif;
} PieceInfo;

/**
 * Structure pour les clients UDP (consoles)
 */
typedef struct {
    struct sockaddr_in addr;
    int actif;
} ClientUDP;

/**
 * Structure principale du système central
 */
typedef struct {
    int port_tcp;           // Port TCP pour les pièces
    int port_udp;           // Port UDP pour les consoles
    int port_rmi;           // Port RMI (TCP) pour console de commande
    
    int socket_tcp;         // Socket TCP serveur
    int socket_udp;         // Socket UDP
    int socket_rmi;         // Socket RMI (TCP)
    
    PieceInfo pieces[MAX_PIECES];
    int nb_pieces;
    
    ClientUDP clients_udp[MAX_CLIENTS_UDP];
    int nb_clients_udp;
    
    int running;
} SystemeCentral;

/**
 * Initialise le système central
 */
void systeme_central_init(SystemeCentral *sc, int port_tcp, int port_udp, int port_rmi);

/**
 * Démarre le système central
 */
int systeme_central_demarrer(SystemeCentral *sc);

/**
 * Arrête le système central
 */
void systeme_central_arreter(SystemeCentral *sc);

/**
 * Boucle principale de traitement
 */
void systeme_central_boucle(SystemeCentral *sc);

/**
 * Traite les nouvelles connexions TCP
 */
void systeme_central_traiter_connexions_tcp(SystemeCentral *sc);

/**
 * Traite les messages TCP reçus
 */
void systeme_central_traiter_messages_tcp(SystemeCentral *sc);

/**
 * Traite les messages UDP reçus
 */
void systeme_central_traiter_messages_udp(SystemeCentral *sc);

/**
 * Envoie les données aux consoles UDP
 */
void systeme_central_envoyer_aux_consoles(SystemeCentral *sc);

/**
 * Traite les commandes RMI
 */
void systeme_central_traiter_rmi(SystemeCentral *sc);

#endif
