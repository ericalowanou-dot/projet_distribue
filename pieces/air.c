#include "air.h"
#include <stdlib.h>

void air_init(Air *air, double temp_initiale, double temp_exterieure) {
    air->temperature = temp_initiale;
    air->temperature_exterieure = temp_exterieure;
    air->niveau_chauffage = 0;
}

void air_evoluer(Air *air, double delta_temps) {
    // Calcul de la température cible (équilibre)
    // Plus le chauffage est élevé, plus la température cible augmente
    double temperature_cible = air->temperature_exterieure + (air->niveau_chauffage * 0.3);
    
    // Évolution progressive vers la température cible
    double coefficient = 0.01; // Vitesse d'évolution
    
    double difference = temperature_cible - air->temperature;
    air->temperature += difference * coefficient * delta_temps;
    
    // Limites raisonnables
    if (air->temperature < air->temperature_exterieure) {
        air->temperature = air->temperature_exterieure;
    }
    if (air->temperature > 50.0) {
        air->temperature = 50.0;
    }
}

double air_get_temperature(Air *air) {
    return air->temperature;
}

void air_set_niveau_chauffage(Air *air, int niveau) {
    if (niveau < 0) niveau = 0;
    if (niveau > 100) niveau = 100;
    air->niveau_chauffage = niveau;
}

int air_get_niveau_chauffage(Air *air) {
    return air->niveau_chauffage;
}

void air_set_temperature_exterieure(Air *air, double temp) {
    air->temperature_exterieure = temp;
}
