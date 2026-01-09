import java.io.Serializable;

/**
 * Classe MessageTemperature - Message pour la communication
 * entre les différents composants du système
 */
public class MessageTemperature implements Serializable {
    private static final long serialVersionUID = 1L;
    
    public enum TypeMessage {
        TEMPERATURE,        // Message contenant une température
        COMMANDE_CHAUFFAGE, // Commande pour modifier le chauffage
        ETAT,              // État d'un composant
        REQUETE            // Requête d'information
    }
    
    private TypeMessage type;
    private String idPiece;        // Identifiant de la pièce
    private double temperature;    // Température mesurée
    private int niveauChauffage;   // Niveau de chauffage
    private String message;        // Message texte optionnel
    
    /**
     * Constructeur pour message de température
     */
    public MessageTemperature(String idPiece, double temperature) {
        this.type = TypeMessage.TEMPERATURE;
        this.idPiece = idPiece;
        this.temperature = temperature;
        this.niveauChauffage = 0;
        this.message = null;
    }
    
    /**
     * Constructeur pour commande de chauffage
     */
    public MessageTemperature(String idPiece, int niveauChauffage, TypeMessage type) {
        this.type = type;
        this.idPiece = idPiece;
        this.temperature = 0.0;
        this.niveauChauffage = niveauChauffage;
        this.message = null;
    }
    
    /**
     * Constructeur complet
     */
    public MessageTemperature(TypeMessage type, String idPiece, 
                             double temperature, int niveauChauffage, String message) {
        this.type = type;
        this.idPiece = idPiece;
        this.temperature = temperature;
        this.niveauChauffage = niveauChauffage;
        this.message = message;
    }
    
    // Getters et Setters
    public TypeMessage getType() {
        return type;
    }
    
    public void setType(TypeMessage type) {
        this.type = type;
    }
    
    public String getIdPiece() {
        return idPiece;
    }
    
    public void setIdPiece(String idPiece) {
        this.idPiece = idPiece;
    }
    
    public double getTemperature() {
        return temperature;
    }
    
    public void setTemperature(double temperature) {
        this.temperature = temperature;
    }
    
    public int getNiveauChauffage() {
        return niveauChauffage;
    }
    
    public void setNiveauChauffage(int niveauChauffage) {
        this.niveauChauffage = niveauChauffage;
    }
    
    public String getMessage() {
        return message;
    }
    
    public void setMessage(String message) {
        this.message = message;
    }
    
    @Override
    public String toString() {
        return String.format("Message[type=%s, piece=%s, temp=%.2f, chauffage=%d]",
                           type, idPiece, temperature, niveauChauffage);
    }
}
