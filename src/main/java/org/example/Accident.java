package org.example;

import java.util.Random;

/**
 * Die Klasse Accident simuliert einen Unfall während des Rennens.
 * Der Unfall-Thread schläft für eine zufällige Zeit und signalisiert dann einen Rennabbruch.
 */
class Accident extends Thread {
    private final RaceController controller;
    private static final Random random = new Random();

    /**
     * Konstruktor für den Unfall-Thread.
     *
     * @param controller Der Rennkontroller, der den Status des Rennens überwacht.
     */
    public Accident(RaceController controller) {
        this.controller = controller;
    }

    @Override
    public void run() {
        try {
            // Warte eine zufällige Zeit zwischen 0 und 500 ms
            int accidentTime = random.nextInt(500);
            Thread.sleep(accidentTime);

            // Rennabbruch auslösen
            controller.abortRace();
            System.out.println("Ein Unfall ist passiert! Rennen wird abgebrochen!");
        } catch (InterruptedException e) {
            System.out.println("Unfall-Thread wurde unterbrochen.");
        }
    }
}
