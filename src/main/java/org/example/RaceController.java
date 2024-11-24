package org.example;

/**
 * Die Klasse RaceController verwaltet den Status des Rennens.
 * Sie ermöglicht es, das Rennen abzubrechen und den Rennstatus abzufragen.
 */
class RaceController {
    private volatile boolean raceAborted = false;

    /**
     * Signalisiert, dass das Rennen abgebrochen wurde.
     */
    public synchronized void abortRace() {
        raceAborted = true;
    }

    /**
     * Überprüft, ob das Rennen abgebrochen wurde.
     *
     * @return true, wenn das Rennen abgebrochen wurde, andernfalls false.
     */
    public synchronized boolean isRaceAborted() {
        return raceAborted;
    }
}
