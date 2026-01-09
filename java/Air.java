/**
 * Classe Air - Gère l'évolution de la température d'une pièce
 * La température évolue en fonction de la température extérieure
 * et du niveau de chauffage
 */
public class Air {
    private double temperature;        // Température actuelle de la pièce
    private double temperatureExterieure; // Température extérieure
    private int niveauChauffage;       // Niveau de chauffage (0-100)
    
    /**
     * Constructeur
     * @param tempInitiale Température initiale de la pièce
     * @param tempExterieure Température extérieure
     */
    public Air(double tempInitiale, double tempExterieure) {
        this.temperature = tempInitiale;
        this.temperatureExterieure = tempExterieure;
        this.niveauChauffage = 0;
    }
    
    /**
     * Met à jour la température en fonction du temps écoulé
     * La température évolue vers un équilibre entre température extérieure
     * et l'effet du chauffage
     * @param deltaTemps Temps écoulé en secondes
     */
    public void evoluer(double deltaTemps) {
        // Calcul de la température cible (équilibre)
        // Plus le chauffage est élevé, plus la température cible augmente
        double temperatureCible = temperatureExterieure + (niveauChauffage * 0.3);
        
        // Évolution progressive vers la température cible
        // Coefficient de refroidissement/chauffage
        double coefficient = 0.01; // Vitesse d'évolution
        
        double difference = temperatureCible - temperature;
        temperature += difference * coefficient * deltaTemps;
        
        // Limites raisonnables
        if (temperature < temperatureExterieure) {
            temperature = temperatureExterieure;
        }
        if (temperature > 50.0) {
            temperature = 50.0;
        }
    }
    
    /**
     * Obtient la température actuelle
     * @return Température actuelle
     */
    public double getTemperature() {
        return temperature;
    }
    
    /**
     * Définit le niveau de chauffage
     * @param niveau Niveau de chauffage (0-100)
     */
    public void setNiveauChauffage(int niveau) {
        if (niveau < 0) niveau = 0;
        if (niveau > 100) niveau = 100;
        this.niveauChauffage = niveau;
    }
    
    /**
     * Obtient le niveau de chauffage actuel
     * @return Niveau de chauffage (0-100)
     */
    public int getNiveauChauffage() {
        return niveauChauffage;
    }
    
    /**
     * Définit la température extérieure
     * @param temp Température extérieure
     */
    public void setTemperatureExterieure(double temp) {
        this.temperatureExterieure = temp;
    }
    
    /**
     * Obtient la température extérieure
     * @return Température extérieure
     */
    public double getTemperatureExterieure() {
        return temperatureExterieure;
    }
}
