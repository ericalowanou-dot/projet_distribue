#ifndef CHAUFFAGE_H
#define CHAUFFAGE_H

#include "air.h"

/**
 * Structure du chauffage
 */
typedef struct {
    Air *air;                    // Référence à l'air de la pièce
    char id_piece[64];          // Identifiant de la pièce
    int socket_tcp;             // Socket TCP pour communiquer avec le central
    int port_central;            // Port du système central
    char ip_central[64];        // IP du système central
    int actif;                   // État actif/inactif
    int mode_auto;               // Mode automatique (1) ou manuel (0)
} Chauffage;

/**
 * Initialise un chauffage
 */
void chauffage_init(Chauffage *ch, const char *id_piece, Air *air,
                   const char *ip_central, int port_central);

/**
 * Démarre le chauffage (connexion TCP et écoute des commandes)
 */
void chauffage_demarrer(Chauffage *ch);

/**
 * Arrête le chauffage
 */
void chauffage_arreter(Chauffage *ch);

/**
 * Traite les messages reçus du système central
 */
void chauffage_traiter_messages(Chauffage *ch);

/**
 * Définit le niveau de chauffage
 */
void chauffage_set_niveau(Chauffage *ch, int niveau);

#endif
