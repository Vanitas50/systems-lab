package org.example;

import java.util.Random;

/**
 * Die Klasse Pod repräsentiert einen Podracer, der in einem simulierten Rennen teilnimmt.
 * Jeder Podracer fährt eine festgelegte Anzahl von Runden, wobei die Zeit für jede Runde zufällig generiert wird.
 */
class Pod extends Thread {
    private final int id;           // ID des Rennfahrers
    private final int laps;         // Anzahl der Runden
    private long totalTime = 0;     // Gesamtlaufzeit
    private static final Random random = new Random();
    private final RaceController controller; // Referenz auf den Rennkontroller

    /**
     * Konstruktor für einen Podracer.
     *
     * @param id         Die ID des Pods.
     * @param laps       Die Anzahl der zu fahrenden Runden.
     * @param controller Der Rennkontroller, der den Status des Rennens überwacht.
     */
    public Pod(int id, int laps, RaceController controller) {
        this.id = id;
        this.laps = laps;
        this.controller = controller;
    }

    /**
     * Gibt die Gesamtlaufzeit des Pods zurück.
     *
     * @return Die Gesamtlaufzeit in Millisekunden.
     */
    public long getTotalTime() {
        return totalTime;
    }

    @Override
    public void run() {
        try {
            for (int i = 0; i < laps; i++) {
                // Überprüfen, ob das Rennen abgebrochen wurde
                if (controller.isRaceAborted()) {
                    System.out.println("Pod " + id + " stoppt wegen Unfall!");
                    return; // Beendet den Thread
                }

                int lapTime = random.nextInt(100); // Zufallszeit für eine Runde (0 bis 99 ms)
                totalTime += lapTime;

                Thread.sleep(lapTime); // Pod schläft für die Dauer der Runde
            }

            // Nur ausgeben, wenn das Rennen nicht abgebrochen wurde
            if (!controller.isRaceAborted()) {
                System.out.println("Pod " + id + " hat das Ziel erreicht! Zeit: " + totalTime);
            }
        } catch (InterruptedException e) {
            System.out.println("Pod " + id + " wurde während des Schlafens unterbrochen!");
        }
    }

    @Override
    public String toString() {
        return "Pod " + id + " Zeit: " + totalTime;
    }
}
