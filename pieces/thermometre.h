#ifndef THERMOMETRE_H
#define THERMOMETRE_H

#include "air.h"

/**
 * Structure du thermomètre
 */
typedef struct {
    Air *air;                    // Référence à l'air de la pièce
    char id_piece[64];          // Identifiant de la pièce
    int socket_tcp;             // Socket TCP pour communiquer avec le central
    int port_central;            // Port du système central
    char ip_central[64];        // IP du système central
    int actif;                   // État actif/inactif
} Thermometre;

/**
 * Initialise un thermomètre
 * @param th Pointeur vers le thermomètre
 * @param id_piece Identifiant de la pièce
 * @param air Pointeur vers l'air de la pièce
 * @param ip_central IP du système central
 * @param port_central Port du système central
 */
void thermometre_init(Thermometre *th, const char *id_piece, Air *air,
                      const char *ip_central, int port_central);

/**
 * Démarre le thermomètre (connexion TCP et envoi périodique)
 */
void thermometre_demarrer(Thermometre *th);

/**
 * Arrête le thermomètre
 */
void thermometre_arreter(Thermometre *th);

/**
 * Mesure et envoie la température
 */
void thermometre_mesurer_et_envoyer(Thermometre *th);

#endif
