// ******************************************************************************************
// * p10_Medianwert
// *
// * Autor: Finn Schubert
// * Datei: main.cpp
// * Datum: 13.12.2026
// *
// * Aufgabe:
// * Entwickeln Sie ein Programm p10, das den Medianwert eines 1D - Feldes aus int - Werten bestimmt.
// * Der Medianwert wird wie folgt beschrieben :
// * Der Medianwert einer n - elementigen Zahlenreihe ist bei ungeradem n der Wert, der sich nach der Größe sortiert(ob aufsteigend oder absteigend is irrelevant)
// * genau in der Mitte befindet.Bei einer geraden Anzahl an Elementen ist es das arithmetische Mittel der beiden mittleren Werte.
// * Nach dem Programmstart soll der Nutzer zunächst die Anzahl der zu berücksichtigen Feldelemente eingeben.
// * Fehleingaben von Zahlen kleiner gleich Null sind abzufangen und zu behandeln.Der benötigte Speicherplatz ist daraufhin dynamisch während der Laufzeit in main zu reservieren.
// * Sowohl die Eingabe der Anzahl, das Einlesen der Werte von der Tastatur, die Sortierung sowie die Bestimmung des Medianwertes müssen jeweils in separaten Funktionen 
// * erfolgen(mind.vier Funktionen).Benutzen Sie hier für die Parameterübergabe von Feldern call - by - pointer.
// * Die Ausgabe des berechneten Medianwertes erfolgt in main.
// * Das Programm soll wiederum mehrfach – ohne Neustart – zu durchlaufen sein.
// *******************************************************************************************

#include "fhswf_service.h"
#include <stdlib.h>
void werte_sortieren_bubblesort(int*, int);
int eingabe();
void einlesen(int*, int);
void bestimmung(int*, int, double*);

int main() {
	char wiederholen = 'j';

	while (wiederholen == 'j' || wiederholen == 'J')
	{
		int anzahl_zahlen = eingabe();
		double medianwert = 0.0;

		// Dynamische Speicherreservierung in main (laut Aufgabenstellung)
		int* feld_zahlen = (int*)malloc(anzahl_zahlen * sizeof(int));
		if (feld_zahlen == NULL)
		{
			printf("Fehler: Speicher konnte nicht reserviert werden!\n");
			return 1;
		}

		einlesen(feld_zahlen, anzahl_zahlen);
		werte_sortieren_bubblesort(feld_zahlen, anzahl_zahlen);
		bestimmung(feld_zahlen, anzahl_zahlen, &medianwert);

		// Ausgabe des Medianwertes in main
		printf("Der Medianwert betraegt: %.2f\n", medianwert);

		// Reservierten Speicher vor dem nächsten Durchlauf wieder freigeben
		free(feld_zahlen);
		feld_zahlen = NULL;

		// Abfrage, ob das Programm erneut ausgeführt werden soll
		printf("Moechten Sie das Programm erneut ausfuehren? (j/n): ");
		scanf(" %c", &wiederholen);
	}

	return 0;
}

int eingabe()
{
	int anzahl = 0;
	int eingabe_ok = 0;

	do
	{
		printf("Bitte geben Sie die Anzahl der zu beruecksichtigenden Feldelemente ein (groesser als 0): ");
		eingabe_ok = scanf("%d", &anzahl);
		tastaturpuffer_leeren();

		if (eingabe_ok != 1 || anzahl <= 0)
		{
			printf("Fehler: Die Anzahl muss eine ganze Zahl groesser als 0 sein. Bitte erneut versuchen.\n");
			anzahl = 0;
		}
	} while (anzahl <= 0);

	return anzahl;
}

void einlesen(int* feld_zahlen, int anzahl_zahlen)
{
	for (int i = 0; i < anzahl_zahlen; i++)
	{
		printf("Bitte geben Sie den Wert für Feld[%d] ein: ", i);
		while (scanf("%d", &feld_zahlen[i]) != 1)
		{
			tastaturpuffer_leeren();
			printf("Ungueltige Eingabe! Bitte eine ganze Zahl für Feld[%d] eingeben: ", i);
		}
		tastaturpuffer_leeren();
	}
}

void bestimmung(int* feld_zahlen, int anzahl_zahlen, double* medianwert)
{
	if (anzahl_zahlen % 2 == 1) // ungerade Anzahl
	{
		*medianwert = feld_zahlen[anzahl_zahlen / 2];
	}
	else // gerade Anzahl
	{
		*medianwert = (feld_zahlen[anzahl_zahlen / 2 - 1] + feld_zahlen[anzahl_zahlen / 2]) / 2.0;
	}
}

void werte_sortieren_bubblesort(int* feld_zahlen, int anzahl_zahlen)
{
	int index_aussen, index_innen, zwischenspeicher_int;

	for (index_aussen = 0; index_aussen < anzahl_zahlen - 1; index_aussen++)
	{
		for (index_innen = 0; index_innen < anzahl_zahlen - 1 - index_aussen; index_innen++)
		{
			if (feld_zahlen[index_innen] > feld_zahlen[index_innen + 1])
			{
				zwischenspeicher_int = feld_zahlen[index_innen];
				feld_zahlen[index_innen] = feld_zahlen[index_innen + 1];
				feld_zahlen[index_innen + 1] = zwischenspeicher_int;
			}
		}
	}
}
