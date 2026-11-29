// Elektronicky_index.cpp : Defines the entry point for the application.
//

#include "Elektronicky_index.h"
#include "funkce.h"

using namespace std;

int main()
{

	FILE* lektori;
	FILE* studenti;

	while(1){
		// prazdny retezec "" jako pojistka proti nahodnym datum v RAM (kdyz se prihlasi admin, id se nenacita)
		char jmeno[DELKA_RETEZCE] = "";
		char id[DELKA_RETEZCE] = "";
		
		printf("------------------------------\n");

		lektori = fopen("lektori.txt", "a+");
		studenti = fopen("studenti.txt", "a+");
		// kontrola otevreni souboru - kdyz chybi prava nebo misto na disku, fopen vrati NULL
		if (lektori == NULL || studenti == NULL) {
			printf("Chyba pri otevirani souboru\n");
			if (lektori != NULL) fclose(lektori);
			if (studenti != NULL) fclose(studenti);
			return 1;
		}
		// a+: cteni i zapis, kurzor cteni na zacatku, zapis skace na konec

		rewind(lektori);
		rewind(studenti);

		while (1) {																	//Overeni, zda uzivatel (lektor) existuje
			nactiText("Zadejte sve jmeno: ", jmeno);

			if (strcmp(jmeno, "admin") == 0) {
				admin(lektori);
				// admin uvnitr soubor zavre, tak ho musim znovu otevrit pro dalsi pruchod
				lektori = fopen("lektori.txt", "a+");
				continue;
			}

			nactiText("Zadejte sve ID: ", id);

			// posledni parametr (1) rika funkci, ze hledame v lektorech (0 je pro studenty)
			if (overeniJmena(jmeno, id, lektori, 1) == 1) {							//Vyhodnoceni, zda lektor existuje
				break;
			}
			else {
				printf("Zadali jste nespravne jmeno\n");
				printf("------------------------------\n");
				// rewind: vrati kurzor cteni v souboru na zacatek (bajt 0)
				rewind(lektori);
			}
		}

		char predmet[DELKA_RETEZCE];
		int pocetpredmetu = 0;
		char predmety[MAX_PREDMETU][DELKA_RETEZCE];
		// priznak: 0 = nacist predmety ze souboru do pole, 1 = uz jsou v pameti, soubor znovu nectu
		unsigned short predmetNacteny = 0;
		
		int akce = 0;
		// priznak rizeni vyberu predmetu (1 = musim vybrat predmet, 0 = uz je vybrany)
		unsigned short overeni = 1;

		while (1) {																		//Od tohto mista je uzivatel prihlasen

			while (overeni == 1) {														//Zjisteni opravneni na predmet
				nactiText("Zadejte predmet pro editaci (napr.: BPC-PC1T,MPC-KOM,...): ", predmet);
				// &pocetpredmetu: predani adresou (pointer), aby funkce menila hodnotu v main
				if (overeniPredmetu(predmet, &pocetpredmetu, predmety, predmetNacteny, lektori)) {	//Vyhodnoceni, zda ma lektor opravneni editovat predmet
					predmetNacteny = 1;
					break;
				}
				else {
					printf("Lektor nema pristup do predmetu\n");
					printf("------------------------------\n");
					printf("Dostupne predmety:\n");
					for (int i = 0; i < pocetpredmetu; i++) {										//Hledani predmetu v poli predmety
						printf("%s ", predmety[i]);
					}
					printf("\n\n");
				}
				predmetNacteny = 1;
			}
			
			while (1) {														//Zadani akce, kterou chceme provest
				printf("Dostupne akce:\n\n");
				printf("UKONCIT APLIKACI = 0\nBODY ZA CVICENI  = 1\nBODY ZA TESTY    = 2\nBODY ZA ZKOUSKU  = 3\nPRIDAT STUDENTA  = 4\nODEBRAT STUDENTA = 5\nZMENIT PREDMET   = 6\nODHLASIT SE      = 7\n\n");
				printf("Zadejte akci: ");
				char vstup[DELKA_RETEZCE];
				char* konec = nullptr;
				// nactu vstup jako text a prevedu pres strtol na cislo (ochrana proti zacykleni kdyz nekdo zada pismeno)
				scanf_s(DELKA_CTENI, vstup, (unsigned)sizeof(vstup));
				akce = (int)strtol(vstup, &konec, 10); // &konec = ukazatel na ukazatel, strtol tam ulozi prvni neciselny znak
				// kdyz za cislem neco zbylo (treba "1a"), konec neukazuje na konec retezce \0 -> spatny vstup
				if (*konec != '\0') {
					akce = -1; // vynuti prechod do vetve else
				}													//Nacteni akce

				if (akce == 0) {														//Zajisteni spravnosti nacteni akci
					fclose(lektori);
					fclose(studenti);
					return 0;
				}
				else if (akce >= 1 && akce <= 7) {										//Ukonceni cyklu pri zadani spravne akce
					overeni = 0;
					break;
				}
				else {
					printf("------------------------------\n");
					printf("Zadali jste spatnou akci\n");
					printf("------------------------------\n");
				}
			}

			if (akce == 6) {
				// zapnu overeni = 1 a continue skoci na zacatek cyklu, takze se znovu spusti vyber predmetu
				overeni = 1;
				printf("------------------------------\n");
				printf("Dostupne predmety:\n");
				for (int i = 0; i < pocetpredmetu; i++) {										//Hledani predmetu v poli predmety
					printf("%s ", predmety[i]);
				}
				printf("\n\n");
				continue;
			}
			
			if (akce == 7) {
				// fclose: zapise vyrovnavaci buffer na disk a uvolni souborovy pointer v OS
				fclose(lektori);
				fclose(studenti);
				system("cls"); // promaze konzoli pro dalsiho uzivatele
				break; // vyskoci do hlavniho while(1) na zacatek programu (nove prihlaseni)
			}

			int pocetpredmetuS = 0;
			char predmetyS[MAX_PREDMETU][DELKA_RETEZCE];

															//Overeni, zda student existuje
			printf("------------------------------\n");
			nactiText("Zadejte jmeno studenta: ", jmeno);
			nactiText("Zadejte ID studenta: ", id);
			// zleva doprava (short-circuit): kdyz 1. cast vrati 0, 2. funkce se ani nespusti
			// u overeniPredmetu posilam 0, aby se pro kazdeho studenta nacetly jeho predmety ze souboru znova
			if ((overeniJmena(jmeno, id, studenti, 0) && overeniPredmetu(predmet, &pocetpredmetuS, predmetyS, 0, studenti) == 1) && (akce >= 1 && akce <= 3)) {								//Vyhodnoceni, zda student existuje a jestli je zapsan v predmetu
				//printf("Zadali jste spravne jmeno\n");
				Body(predmet, jmeno, id, studenti, akce);
				// funkce uvnitr soubor zavira kvuli prepisu dat, tak ho musim znovu otevrit
				studenti = fopen("studenti.txt", "a+");
			}
			else if ((overeniJmena(jmeno, id, studenti, 0)) && (akce == 5)) {
				del(predmet, jmeno, id, studenti);
				studenti = fopen("studenti.txt", "a+");
			}
			else if (akce == 4) {
				// \n kvuli fgets v souboru (strcmp vyzaduje presnou shodu)
				if (jmeno[strlen(jmeno) - 1] != '\n') {			//tento blok je proto, ze fce overeniJmena nemuze byt v podmince else if pouzita, mohu totiz pridat i neexistujici studenty
					strcat(jmeno, "\n");
				}
				add(predmet, jmeno, id, studenti);
				studenti = fopen("studenti.txt", "a+");
			}
			else {
				printf("Student neexistuje nebo neni zapsan v tomto predmetu\n");
				printf("------------------------------\n");
				rewind(studenti);
			}
		}
	}
	return 0;
}
