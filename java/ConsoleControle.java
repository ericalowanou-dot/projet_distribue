import java.net.*;
import java.io.*;
import java.util.*;

/**
 * Console de contrôle - Affiche les températures et permet de modifier
 * les niveaux de chauffage via UDP
 */
public class ConsoleControle {
    private DatagramSocket socket;
    private InetAddress ipCentral;
    private int portCentral;
    private Map<String, PieceInfo> pieces;
    private boolean running;
    
    /**
     * Classe interne pour stocker les infos d'une pièce
     */
    private static class PieceInfo {
        String id;
        double temperature;
        int niveauChauffage;
        
        PieceInfo(String id) {
            this.id = id;
            this.temperature = 0.0;
            this.niveauChauffage = 0;
        }
    }
    
    /**
     * Constructeur
     * @param ipCentral IP du système central
     * @param portCentral Port UDP du système central
     */
    public ConsoleControle(String ipCentral, int portCentral) throws Exception {
        this.socket = new DatagramSocket();
        this.ipCentral = InetAddress.getByName(ipCentral);
        this.portCentral = portCentral;
        this.pieces = new HashMap<>();
        this.running = false;
        
        // Envoi d'un message initial pour s'enregistrer
        String message = "CONSOLE_CONTROLE\n";
        byte[] buffer = message.getBytes();
        DatagramPacket packet = new DatagramPacket(buffer, buffer.length, 
                                                   this.ipCentral, this.portCentral);
        socket.send(packet);
        
        System.out.println("[Console Contrôle] Connectée au système central " + 
                          ipCentral + ":" + portCentral);
    }
    
    /**
     * Démarre la console
     */
    public void demarrer() {
        running = true;
        
        // Thread pour recevoir les messages
        Thread receptionThread = new Thread(() -> {
            byte[] buffer = new byte[2048];
            while (running) {
                try {
                    DatagramPacket packet = new DatagramPacket(buffer, buffer.length);
                    socket.receive(packet);
                    
                    String message = new String(packet.getData(), 0, packet.getLength());
                    traiterMessage(message);
                } catch (IOException e) {
                    if (running) {
                        System.err.println("Erreur réception: " + e.getMessage());
                    }
                }
            }
        });
        receptionThread.start();
        
        // Thread pour afficher périodiquement
        Thread affichageThread = new Thread(() -> {
            while (running) {
                afficherEtat();
                try {
                    Thread.sleep(2000); // Toutes les 2 secondes
                } catch (InterruptedException e) {
                    break;
                }
            }
        });
        affichageThread.start();
        
        // Thread pour les commandes utilisateur
        Scanner scanner = new Scanner(System.in);
        System.out.println("\n=== Console de Contrôle ===");
        System.out.println("Commandes:");
        System.out.println("  chauffage <id_piece> <niveau> - Modifier le chauffage (0-100)");
        System.out.println("  quit - Quitter\n");
        
        while (running) {
            System.out.print("> ");
            String ligne = scanner.nextLine().trim();
            
            if (ligne.equals("quit") || ligne.equals("q")) {
                arreter();
                break;
            } else if (ligne.startsWith("chauffage ")) {
                String[] parts = ligne.split("\\s+");
                if (parts.length == 3) {
                    try {
                        String idPiece = parts[1];
                        int niveau = Integer.parseInt(parts[2]);
                        envoyerCommandeChauffage(idPiece, niveau);
                    } catch (NumberFormatException e) {
                        System.out.println("Erreur: niveau invalide");
                    }
                } else {
                    System.out.println("Usage: chauffage <id_piece> <niveau>");
                }
            } else if (!ligne.isEmpty()) {
                System.out.println("Commande inconnue: " + ligne);
            }
        }
        
        scanner.close();
    }
    
    /**
     * Traite un message reçu du système central
     */
    private void traiterMessage(String message) {
        // Format: "ETAT:id_piece1:temp1:niveau1;id_piece2:temp2:niveau2;..."
        if (message.startsWith("ETAT:")) {
            String etat = message.substring(5).trim();
            String[] pieces_data = etat.split(";");
            
            for (String piece_data : pieces_data) {
                if (piece_data.isEmpty()) continue;
                
                String[] parts = piece_data.split(":");
                if (parts.length == 3) {
                    String id = parts[0];
                    double temp = Double.parseDouble(parts[1]);
                    int niveau = Integer.parseInt(parts[2]);
                    
                    PieceInfo info = pieces.get(id);
                    if (info == null) {
                        info = new PieceInfo(id);
                        pieces.put(id, info);
                    }
                    info.temperature = temp;
                    info.niveauChauffage = niveau;
                }
            }
        }
    }
    
    /**
     * Affiche l'état actuel de toutes les pièces
     */
    private void afficherEtat() {
        System.out.println("\n=== État des Pièces ===");
        if (pieces.isEmpty()) {
            System.out.println("Aucune pièce enregistrée");
        } else {
            System.out.printf("%-15s %-15s %-15s%n", "Pièce", "Température", "Chauffage");
            System.out.println("--------------------------------------------");
            for (PieceInfo info : pieces.values()) {
                System.out.printf("%-15s %-15.2f %-15d%n", 
                                info.id, info.temperature, info.niveauChauffage);
            }
        }
        System.out.println();
    }
    
    /**
     * Envoie une commande de chauffage
     */
    private void envoyerCommandeChauffage(String idPiece, int niveau) {
        if (niveau < 0) niveau = 0;
        if (niveau > 100) niveau = 100;
        
        String message = String.format("COMMANDE:%s:%d\n", idPiece, niveau);
        byte[] buffer = message.getBytes();
        
        try {
            DatagramPacket packet = new DatagramPacket(buffer, buffer.length,
                                                      ipCentral, portCentral);
            socket.send(packet);
            System.out.println("Commande envoyée: " + idPiece + " -> " + niveau + "%");
        } catch (IOException e) {
            System.err.println("Erreur envoi commande: " + e.getMessage());
        }
    }
    
    /**
     * Arrête la console
     */
    public void arreter() {
        running = false;
        if (socket != null && !socket.isClosed()) {
            socket.close();
        }
        System.out.println("[Console Contrôle] Arrêtée");
    }
    
    /**
     * Point d'entrée principal
     */
    public static void main(String[] args) {
        if (args.length < 2) {
            System.out.println("Usage: java ConsoleControle <ip_central> <port_udp>");
            System.out.println("Exemple: java ConsoleControle 127.0.0.1 8081");
            System.exit(1);
        }
        
        try {
            String ipCentral = args[0];
            int portCentral = Integer.parseInt(args[1]);
            
            ConsoleControle console = new ConsoleControle(ipCentral, portCentral);
            console.demarrer();
        } catch (Exception e) {
            System.err.println("Erreur: " + e.getMessage());
            e.printStackTrace();
            System.exit(1);
        }
    }
}
