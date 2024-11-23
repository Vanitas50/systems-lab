#include <stdio.h>   // Für printf (Ausgabe auf den Bildschirm)
#include <stdlib.h>  // Für getenv (Umgebungsvariablen)
#include <unistd.h>  // Für Systembefehle wie getcwd(), chdir(), fork(), execvp()
#include <sys/types.h> // Für Prozess-Typen wie pid_t
#include <sys/wait.h>  // Für das Warten auf Kindprozesse
#include <string.h>  // Für strtok und strcmp

#define MAX_INPUT 1024 // Maximale Länge der Benutzereingabe
#define MAX_ARGS 64    // Maximale Anzahl von Argumenten

// Funktion zur Ausführung von Befehlen
void execute_command(char *input) {
    char *args[MAX_ARGS]; // Speicherplatz für die Argumente
    int i = 0; // Zähler für die Argumente

    // Zerlege die Eingabe in Argumente (Tokens)
    char *token = strtok(input, " \t\n"); // Trenne an Leerzeichen, Tabs oder neuen Zeilen
    while (token != NULL && i < MAX_ARGS - 1) { // Solange Tokens vorhanden und Platz verfügbar
        args[i++] = token; // Füge das Token zu den Argumenten hinzu
        token = strtok(NULL, " \t\n"); // Nächstes Token
    }
    args[i] = NULL; // Letztes Argument auf NULL setzen (notwendig für execvp)

    // Überprüfe, ob ein Befehl eingegeben wurde
    if (args[0] == NULL) return;

    // Interner Befehl "quit"
    if (strcmp(args[0], "quit") == 0) {
        printf("... und tschüss!\n");
        exit(0); // Beendet die Shell
    }

    // Interner Befehl "version"
    if (strcmp(args[0], "version") == 0) {
        printf("HAW-Shell Version 1.0\nAutor: Mehrose Farooq\n");
        return; // Beende die Funktion
    }

    // Interner Befehl "help"
    if (strcmp(args[0], "help") == 0) {
        printf("Verfügbare Befehle:\n");
        printf("  quit      - Beenden der HAW-Shell\n");
        printf("  version   - Anzeige der Versionsnummer und des Autors\n");
        printf("  cd [Pfad] - Wechsel des Verzeichnisses (nur vollständige Pfade)\n");
        printf("  help      - Zeigt diese Hilfe an\n");
        return;
    }

    // Interner Befehl "cd" mit vollständigem Pfad
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) { // Kein Argument für `cd`
            fprintf(stderr, "hawsh: cd: fehlendes Argument\n");
        } else if (chdir(args[1]) != 0) { // Verzeichniswechsel fehlgeschlagen
            perror("hawsh: cd");
        } else {
            printf("Neues Arbeitsverzeichnis: %s\n", args[1]);
        }
        return; // Verlasse die Funktion
    }

    // Überprüfe auf "&" für Hintergrundprozesse
    int run_in_background = 0; // gibt an, ob der Prozess im Hintergrund laufen soll
    if (args[i - 1][0] == '&' && args[i - 1][1] == '\0') { // überprüfe ob "&" am Ende steht
        run_in_background = 1; // Prozess soll im Hintergrund laufen
        args[i - 1] = NULL;    // Entferne das "&" aus den Argumenten
    }

    // Externe Befehle
    pid_t pid = fork(); // Aufteilen des Prozesses in zwei Prozesse

    if (pid == 0) { 
        // Kindprozess
        if (execvp(args[0], args) == -1) { // Ausführung von externen Programmen
            perror("hawsh"); // Fehlermeldung, falls execvp fehlschlägt
        }
        exit(EXIT_FAILURE); // Beendet den Kindprozess bei einem Fehler
    } else if (pid < 0) { // Es konnte kein Kindprozess erstellt werden
        perror("hawsh: fork");
    } else {
        if (!run_in_background) {
            wait(NULL); // Warten, bis der Kindprozess fertig ist, falls nicht im Hintergrund
        }
    }
}

int main() {
    char input[MAX_INPUT]; // Speicherplatz für den Befehl, den der Benutzer eingibt
    char cwd[1024]; // Speicherplatz für das aktuelle Verzeichnis
    char *user = getenv("USER"); // Holt den Benutzernamen (z. B. "Admin")

    while (1) { // Endlosschleife für die Shell
        // Arbeitsverzeichnis abrufen
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("[%s:%s]$ ", user, cwd); // Prompt ausgeben
        } else {
            perror("getcwd() error"); // Fehlermeldung, falls getcwd fehlschlägt
            return 1;
        }

        // Benutzerinput einlesen
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n"); // Beendet die Shell bei Strg+D
            break;
        }

        // Führt den eingegebenen Befehl aus
        execute_command(input);
    }

    return 0;
}

// Kompilieren mit: gcc -o hawsh hawsh.c
// Ausführen mit: ./hawsh
// Beenden mit: quit

/* Testfälle:
1. Built-In-Befehle:
   - quit: Beendet die Shell.
   - version: Zeigt die Version und den Autor an.
   - help: Zeigt die Hilfe an.
   - cd /tmp: Wechselt zu einem neuen Verzeichnis (z. B. /tmp).

2. Externe Befehle:
   - date: Zeigt das aktuelle Datum und die Uhrzeit an.
   - ls: Zeigt Dateien im aktuellen Verzeichnis an.
   - env: Zeigt die aktuellen Umgebungsvariablen an.
   - echo "Hallo Welt": Gibt "Hallo Welt" aus.
   - sleep 5 &: Startet den Befehl im Hintergrund.

3. Fehlerfälle:
   - cd (ohne Argument): Zeigt eine Fehlermeldung.
   - cd /nicht/existierender/pfad: Zeigt eine Fehlermeldung.
   - ungueltigerBefehl: Zeigt eine Fehlermeldung an.

4. Vordergrund- und Hintergrundbefehle:
   - ls: Zeigt Dateien im aktuellen Verzeichnis (Vordergrund).
   - ls &: Zeigt Dateien im aktuellen Verzeichnis im Hintergrund.
   - date: Zeigt Datum und Uhrzeit (Vordergrund).
   - date &: Zeigt Datum und Uhrzeit im Hintergrund.
*/
