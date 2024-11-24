package org.example;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

/**
 * Die Hauptklasse PodRacer simuliert ein Podrennen mit mehreren Podracern.
 * Sie erstellt und startet die Podracer-Threads sowie einen Unfall-Thread.
 * Am Ende wird eine Ergebnisliste ausgegeben, falls das Rennen nicht abgebrochen wurde.
 */
public class PodRacer {

    /**
     * Die Hauptmethode, die das Rennen simuliert.
     *
     * @param args Kommandozeilenargumente (werden nicht verwendet).
     */
    public static void main(String[] args) {
        final int NUM_RACERS = 5; // Anzahl der Rennfahrer
        final int NUM_LAPS = 10;  // Anzahl der Runden

        List<Pod> racers = new ArrayList<>();
        RaceController controller = new RaceController();

        // Erzeuge und starte den Unfall-Thread
        Accident accident = new Accident(controller);
        accident.start();

        // Erzeuge und starte die Pod-Threads
        for (int i = 0; i < NUM_RACERS; i++) {
            Pod pod = new Pod(i, NUM_LAPS, controller);
            racers.add(pod);
            pod.start();
        }

        // Warte auf alle Threads, aber breche ab, falls ein Unfall passiert ist
        for (Pod pod : racers) {
            try {
                pod.join();
            } catch (InterruptedException e) {
                System.out.println("Warten auf Pod " + pod + " wurde unterbrochen.");
            }
        }

        // Ergebnis nur ausgeben, wenn das Rennen nicht abgebrochen wurde
        if (!controller.isRaceAborted()) {
            Collections.sort(racers, Comparator.comparingLong(Pod::getTotalTime));
            System.out.println("\n**** Endstand ****");
            int place = 1;
            for (Pod pod : racers) {
                System.out.println(place + ". Platz: " + pod);
                place++;
            }
        } else {
            System.out.println("Das Rennen wurde wegen eines Unfalls abgebrochen!");
        }
    }
}
