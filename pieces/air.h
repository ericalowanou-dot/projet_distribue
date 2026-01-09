#ifndef AIR_H
#define AIR_H

/**
 * Structure représentant l'air d'une pièce
 */
typedef struct {
    double temperature;              // Température actuelle
    double temperature_exterieure;   // Température extérieure
    int niveau_chauffage;            // Niveau de chauffage (0-100)
} Air;

/**
 * Initialise un objet Air
 * @param air Pointeur vers la structure Air
 * @param temp_initiale Température initiale
 * @param temp_exterieure Température extérieure
 */
void air_init(Air *air, double temp_initiale, double temp_exterieure);

/**
 * Fait évoluer la température dans le temps
 * @param air Pointeur vers la structure Air
 * @param delta_temps Temps écoulé en secondes
 */
void air_evoluer(Air *air, double delta_temps);

/**
 * Obtient la température actuelle
 */
double air_get_temperature(Air *air);

/**
 * Définit le niveau de chauffage
 * @param air Pointeur vers la structure Air
 * @param niveau Niveau de chauffage (0-100)
 */
void air_set_niveau_chauffage(Air *air, int niveau);

/**
 * Obtient le niveau de chauffage
 */
int air_get_niveau_chauffage(Air *air);

/**
 * Définit la température extérieure
 */
void air_set_temperature_exterieure(Air *air, double temp);

#endif
