import java.rmi.*;
import java.rmi.registry.*;
import java.rmi.server.*;
import java.util.*;

/**
 * Console de commande - Contrôle le système via RMI
 * Pour simplifier, on utilise un socket TCP direct au lieu de RMI complet
 */
public class ConsoleCommande {
    private String ipCentral;
    private int portRMI;
    private boolean running;
    
    /**
     * Constructeur
     * @param ipCentral IP du système central
     * @param portRMI Port RMI du système central
     */
    public ConsoleCommande(String ipCentral, int portRMI) {
        this.ipCentral = ipCentral;
        this.portRMI = portRMI;
        this.running = false;
    }
    
    /**
     * Démarre la console de commande
     */
    public void demarrer() {
        running = true;
        
        System.out.println("\n=== Console de Commande ===");
        System.out.println("Connectée au système central " + ipCentral + ":" + portRMI);
        System.out.println("Commandes:");
        System.out.println("  etat - Afficher l'état du système");
        System.out.println("  pieces - Lister les pièces");
        System.out.println("  quit - Quitter\n");
        
        Scanner scanner = new Scanner(System.in);
        
        while (running) {
            System.out.print("> ");
            String ligne = scanner.nextLine().trim();
            
            if (ligne.equals("quit") || ligne.equals("q")) {
                arreter();
                break;
            } else if (ligne.equals("etat")) {
                afficherEtat();
            } else if (ligne.equals("pieces")) {
                listerPieces();
            } else if (ligne.equals("help") || ligne.equals("h")) {
                System.out.println("Commandes disponibles:");
                System.out.println("  etat - Afficher l'état du système");
                System.out.println("  pieces - Lister les pièces");
                System.out.println("  quit - Quitter");
            } else if (!ligne.isEmpty()) {
                System.out.println("Commande inconnue: " + ligne);
                System.out.println("Tapez 'help' pour voir les commandes disponibles");
            }
        }
        
        scanner.close();
    }
    
    /**
     * Affiche l'état du système
     */
    private void afficherEtat() {
        // Pour simplifier, on utilise un socket TCP direct
        try {
            java.net.Socket socket = new java.net.Socket(ipCentral, portRMI);
            java.io.PrintWriter out = new java.io.PrintWriter(socket.getOutputStream(), true);
            java.io.BufferedReader in = new java.io.BufferedReader(
                new java.io.InputStreamReader(socket.getInputStream()));
            
            out.println("ETAT");
            
            String response = in.readLine();
            if (response != null) {
                System.out.println("État du système: " + response);
            }
            
            socket.close();
        } catch (Exception e) {
            System.out.println("Erreur communication avec le système central: " + e.getMessage());
        }
    }
    
    /**
     * Liste les pièces
     */
    private void listerPieces() {
        try {
            java.net.Socket socket = new java.net.Socket(ipCentral, portRMI);
            java.io.PrintWriter out = new java.io.PrintWriter(socket.getOutputStream(), true);
            java.io.BufferedReader in = new java.io.BufferedReader(
                new java.io.InputStreamReader(socket.getInputStream()));
            
            out.println("PIECES");
            
            String response = in.readLine();
            if (response != null) {
                System.out.println("Pièces: " + response);
            }
            
            socket.close();
        } catch (Exception e) {
            System.out.println("Erreur communication avec le système central: " + e.getMessage());
        }
    }
    
    /**
     * Arrête la console
     */
    public void arreter() {
        running = false;
        System.out.println("[Console Commande] Arrêtée");
    }
    
    /**
     * Point d'entrée principal
     */
    public static void main(String[] args) {
        if (args.length < 2) {
            System.out.println("Usage: java ConsoleCommande <ip_central> <port_rmi>");
            System.out.println("Exemple: java ConsoleCommande 127.0.0.1 8082");
            System.exit(1);
        }
        
        try {
            String ipCentral = args[0];
            int portRMI = Integer.parseInt(args[1]);
            
            ConsoleCommande console = new ConsoleCommande(ipCentral, portRMI);
            console.demarrer();
        } catch (Exception e) {
            System.err.println("Erreur: " + e.getMessage());
            e.printStackTrace();
            System.exit(1);
        }
    }
}
