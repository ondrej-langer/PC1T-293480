#include "funkce.h"

int overeniJmena(char* jmeno, char* id, FILE* soubor, int jsouLektori) {							//Funkce pro overeni nacteneho jmena
	char radek[DELKA_RETEZCE];
	char heslo[DELKA_RETEZCE];

	rewind(soubor);

	if (jmeno[strlen(jmeno) - 1] != '\n') {															//Pridani enteru pro spravne porovnavani retezce
		strcat(jmeno, "\n");
	}
	if (id[strlen(id) - 1] != '\n') {
		strcat(id, "\n");
	}

	while (fgets(radek, DELKA_RETEZCE, soubor)) {
		if (strcmp(jmeno, radek) == 0) {
			fgets(radek, DELKA_RETEZCE, soubor);
			if ((jsouLektori == 1) && (strcmp(id, radek) == 0)) {
				fgets(radek, DELKA_RETEZCE, soubor);
				printf("Zadejte heslo: ");
				scanf_s(DELKA_CTENI, heslo, (unsigned)sizeof(heslo));
				strcat(heslo, "\n");
				printf("------------------------------\n");
				while (strcmp(heslo, radek) != 0) {
					printf("Zadali jste spatne heslo\n");
					printf("------------------------------\n");
					printf("Zadejte heslo: ");
					scanf_s(DELKA_CTENI, heslo, (unsigned)sizeof(heslo));
					strcat(heslo, "\n");
					printf("------------------------------\n");
				}
				printf("Uspesne prihlaseni\n");
				printf("------------------------------\n");

				printf("Dostupne predmety:\n");
				fgets(radek, DELKA_RETEZCE, soubor);
				printf("%s\n", radek);
				rewind(soubor);
				while (fgets(radek, DELKA_RETEZCE, soubor)) {
					if (strcmp(jmeno, radek) == 0) {
						fgets(radek, DELKA_RETEZCE, soubor);
						if (strcmp(id, radek) == 0) {
							fgets(radek, DELKA_RETEZCE, soubor);
							return 1;
						}
					}
				}
			}
			else if (strcmp(id, radek) == 0) {
				return 1;
			}
		}
	}
	return 0;
}

int overeniPredmetu(char* predmet, int* pocetpredmetu, char (*predmety)[DELKA_RETEZCE], unsigned short predmetNacteny, FILE* soubor) { //Funkce pro overeni prava na predemet
	char radek[DELKA_RETEZCE];
	char* tradek = nullptr;
	int i;

	if (predmetNacteny == 0) {																		//Nacteni radku s predmety lektora a pocatek deleni
		fgets(radek, DELKA_RETEZCE, soubor);
		tradek = strtok(radek, " \n");
	}
	else {
		tradek = nullptr;
	}

	while (tradek != NULL && *pocetpredmetu < MAX_PREDMETU) {										//Prepsani jednotlivých zkratek předmětů do pole
		strcpy(predmety[*pocetpredmetu], tradek);
		tradek = strtok(NULL, " \n");
		(*pocetpredmetu)++;
	}

	for (i = 0; i < *pocetpredmetu; i++) {															//Hledani predmetu v poli predmety
		if (strcmp(predmet, predmety[i]) == 0) {
			return 1;
		}
	}
	return 0;
}

void Body(char* predmet, char* jmeno, char* id, FILE* soubor, int akce) {							//Funkce k prideleni bodu
	char radek[DELKA_RETEZCE];
	char* tradek = nullptr;
	int body = 0;
	int bodyC, bodyT, bodyZ;
	int celkem;
	char predmet0[DELKA_RETEZCE];

	FILE* temp;
	temp = fopen("temp.txt", "w+");

	strcpy(predmet0, predmet);
	strcat(predmet0, "\n");
	rewind(soubor);																					//Rewind kvuli naslednemu kopirovani a vytvareni noveho "studenti.txt"

	while (fgets(radek, DELKA_RETEZCE, soubor)) {
		if (strcmp(radek, jmeno) == 0) {															//Hleda jmeno
			fprintf(temp, radek);
			fgets(radek, DELKA_RETEZCE, soubor);
			if (strcmp(radek, id) == 0) {															//Hleda ID
				fprintf(temp, radek);
				fgets(radek, DELKA_RETEZCE, soubor);
				fprintf(temp, radek);
				fgets(radek, DELKA_RETEZCE, soubor);

				while (strcmp(radek, predmet0) != 0) {								//Dokud nema predmet, kopiruje radky
					fprintf(temp, radek);
					fgets(radek, DELKA_RETEZCE, soubor);
				}

				fprintf(temp, radek);												//Ma predmet, nacte dalsi radek s body, nacte z klavesnice body, prideli
				fgets(radek, DELKA_RETEZCE, soubor);
				tradek = strtok(radek, " ");
				bodyC = strtol(radek, NULL, 10);
				bodyT = strtol(strtok(NULL, " "), NULL, 10);
				bodyZ = strtol(strtok(NULL, " "), NULL, 10);
				switch (akce) {
				case 1:printf("Zadejte pocet bodu k prideleni za cviceni: ");break;
				case 2:printf("Zadejte pocet bodu k prideleni za testy: ");break;
				case 3:printf("Zadejte pocet bodu k prideleni za zkousku: ");break;
				}
				
				char vstup[DELKA_RETEZCE];
				char* konec = nullptr;
				
				scanf_s(DELKA_CTENI, vstup, (unsigned)sizeof(vstup));
				body = (int)strtol(vstup, &konec, 10);
				celkem = body + bodyC + bodyT + bodyZ;
				if ((*konec != '\0') || ((akce == 1) && ((body + bodyC) < 0)) || ((akce == 2) && ((body + bodyT) < 0)) || ((akce == 3) && ((body + bodyZ) < 0))) {
					celkem = -1;
				}
				printf("------------------------------\n");

				while ((celkem < 0) || (celkem > 100)) {											//Jestli nepresahly body limit
					printf("Zadali celkove body presahly rozsah 0 - 100\n");
					printf("------------------------------\n");
					switch (akce) {
					case 1: printf("Zadejte jiny pocet bodu k prideleni za cviceni: ");break;
					case 2: printf("Zadejte jiny pocet bodu k prideleni za testy: ");break;
					case 3: printf("Zadejte jiny pocet bodu k prideleni za zkousku: ");break;
					}
					scanf_s(DELKA_CTENI, vstup, (unsigned)sizeof(vstup));
					body = (int)strtol(vstup, &konec, 10);
					celkem = body + bodyC + bodyT + bodyZ;
					if ((*konec != '\0') || ((akce == 1) && ((body + bodyC) < 0)) || ((akce == 2) && ((body + bodyT) < 0)) || ((akce == 3) && ((body + bodyZ) < 0))) {
						celkem = -1;
					}
					printf("------------------------------\n");
				}

				switch (akce) { 
				case 1: bodyC += body; break;
				case 2: bodyT += body; break;
				case 3: bodyZ += body; break;
				}
				sprintf(radek, "%d %d %d\n", bodyC, bodyT, bodyZ);									//Vytvori novy radek s body
				printf("\nBody za cviceni: %d\nBody za testy:   %d\nBody za zkousku: %d\n\n", bodyC, bodyT, bodyZ);

				fprintf(temp, radek);																//Vlozi do souboru
				printf("------------------------------\n");

				if (celkem >= 90) {
					printf("Vysledna znamka z predmetu: A\n");
					printf("------------------------------\n");
				}
				else if (celkem >= 80) {
					printf("Vysledna znamka z predmetu: B\n");
					printf("------------------------------\n");
				}
				else if (celkem >= 70) {
					printf("Vysledna znamka z predmetu: C\n");
					printf("------------------------------\n");
				}
				else if (celkem >= 60) {
					printf("Vysledna znamka z predmetu: D\n");
					printf("------------------------------\n");
				}
				else if (celkem >= 50) {
					printf("Vysledna znamka z predmetu: E\n");
					printf("------------------------------\n");
				}
				else {
					printf("Vysledna znamka z predmetu: F\n");
					printf("------------------------------\n");
				}
			}
			else {
				fprintf(temp, radek);
			}
		}
		else {
			fprintf(temp, radek);
		}

	}
	nahradSoubor(soubor, temp, "studenti.txt");
}

void add(char* predmet, char* jmeno, char* id, FILE* soubor) {										//Funkce k pridani studenta
	char radek[DELKA_RETEZCE];
	char pomocny_radek[DELKA_RETEZCE];
	char* tradek = nullptr;
	int pocetpredmetu = 0;
	unsigned short jeZapsan = 0;
	unsigned short studentExistuje = 0;
	char predmet0[DELKA_RETEZCE];

	FILE* temp;
	temp = fopen("temp.txt", "w+");

	rewind(soubor);

	while (fgets(radek, DELKA_RETEZCE, soubor)) {
		if (strcmp(radek, jmeno) == 0) {															//Overuje, zda je jmeno v seznamu
			fprintf(temp, radek);
			fgets(radek, DELKA_RETEZCE, soubor);
			if (strcmp(radek, id) == 0) {
				fprintf(temp, radek);
				fgets(radek, DELKA_RETEZCE, soubor);
				strcpy(pomocny_radek, radek);
				tradek = strtok(pomocny_radek, " \n");
				while (tradek != NULL) {															//Prohledava, jestli je student zapsan
					if (strcmp(tradek, predmet) == 0) {
						printf("Student je jiz zapsan v predmetu\n");
						printf("------------------------------\n");
						fprintf(temp, radek);
						jeZapsan = 1;
					}
					tradek = strtok(NULL, " \n");
					pocetpredmetu++;
				}
				if (jeZapsan == 0) {																//Pokud neni student zapsany, zapise se zde
					radek[strcspn(radek, "\n")] = ' ';
					strcat(radek, predmet);
					strcat(radek, "\n");
					fprintf(temp, radek);
					for (int i = 0; i < (pocetpredmetu * 2); i++) {
						fgets(radek, DELKA_RETEZCE, soubor);
						fprintf(temp, radek);
					}
					strcpy(predmet0, predmet);
					strcat(predmet0, "\n");
					fprintf(temp, predmet0);
					fprintf(temp, "0 0 0\n");
					printf("Student byl uspesne pridan do predmetu\n");
					printf("------------------------------\n");
				}
				studentExistuje = 1;
			}
			else {
				fprintf(temp, radek);
			}
		}
		else {																				//Kdyz neexistuje jmeno vubec, vytiskne vsechny radky
			fprintf(temp, radek);
		}
	}
	if (studentExistuje == 0) {																//Vytiskne do souboru nove jmeno a rovnou s predmetem
		fprintf(temp, jmeno);
		fprintf(temp, id);
		strcpy(predmet0, predmet);
		strcat(predmet0, "\n");
		fprintf(temp, predmet0);
		fprintf(temp, predmet0);
		fprintf(temp, "0 0 0\n");
		printf("Student byl uspesne vytvoren a pridan do predmetu\n");
		printf("------------------------------\n");
	}

	nahradSoubor(soubor, temp, "studenti.txt");
}

void del(char* predmet, char* jmeno, char* id, FILE* soubor) {										//Funkce k odstraneni studenta
	char radek[DELKA_RETEZCE];
	char pomocny_radek[DELKA_RETEZCE];
	strcpy(pomocny_radek, "");
	char* tradek = nullptr;
	int pocetpredmetu = 0;
	char predmet0[DELKA_RETEZCE];
	unsigned short jeZapsan = 0;

	FILE* temp;
	temp = fopen("temp.txt", "w+");

	rewind(soubor);

	while (fgets(radek, DELKA_RETEZCE, soubor)) {
		if (strcmp(radek, jmeno) == 0) {															//Hleda jmeno
			fgets(radek, DELKA_RETEZCE, soubor);
			if (strcmp(radek, id) == 0) {															//Hleda ID
				fgets(radek, DELKA_RETEZCE, soubor);	
				tradek = strtok(radek, " \n");
				while (tradek != NULL) {
					if (strcmp(tradek, predmet) == 0) {
						tradek = strtok(NULL, " \n");
						jeZapsan = 1;														//Zjisti, ze student je zapsan v predmetu
					}
					else {
						strcat(pomocny_radek, tradek);
						strcat(pomocny_radek, " ");
						tradek = strtok(NULL, " \n");
						pocetpredmetu++;
					}
				}
				if (pocetpredmetu > 0 && jeZapsan == 1) {
					fprintf(temp, jmeno);
					fprintf(temp, id);
					pomocny_radek[strlen(pomocny_radek) - 1] = '\n';
					fprintf(temp, pomocny_radek);
					fgets(radek, DELKA_RETEZCE, soubor);
					strcpy(predmet0, predmet);
					strcat(predmet0, "\n");
					while (strcmp(radek, predmet0) != 0) {									//Dokud nema predmet, kopiruje radky
						fprintf(temp, radek);
						fgets(radek, DELKA_RETEZCE, soubor);
					}
					fgets(radek, DELKA_RETEZCE, soubor);
					printf("Student byl uspesne vymazan\n");
					printf("------------------------------\n");
				}
				else if (pocetpredmetu == 0 && jeZapsan == 1) {
					fgets(radek, DELKA_RETEZCE, soubor);
					fgets(radek, DELKA_RETEZCE, soubor);
					printf("Student byl uspesne vymazan\n");
					printf("------------------------------\n");
				}
				else {
					fprintf(temp, jmeno);
					fprintf(temp, id);
					pomocny_radek[strlen(pomocny_radek) - 1] = '\n';
					fprintf(temp, pomocny_radek);
					printf("Student neni zapsan v predmetu\n");
					printf("------------------------------\n");
				}
			}
			else {
				fprintf(temp, jmeno);
				fprintf(temp, radek);
			}
		}
		else {
			fprintf(temp, radek);
		}
	}
	nahradSoubor(soubor, temp, "studenti.txt");
}

void admin(FILE* soubor) {																			//Funkce admin pro pridavani lektoru
	char radek[DELKA_RETEZCE];
	char pomocny_radek[DELKA_RETEZCE];
	char* tradek = nullptr;
	unsigned short prefixPlatny = 0;
	unsigned short predmetJizZapsan = 0;
	unsigned short lektorExistuje = 0;
	char jmeno[DELKA_RETEZCE];
	char heslo[DELKA_RETEZCE];
	char predmet[DELKA_RETEZCE];
	char prefix[DELKA_RETEZCE];
	char seznamprefixu[16][4] = { "BPC", "BPA", "BKC", "BKA", "MPC", "MPA", "MKC", "MKA", "DPC", "DPA", "DKC", "DKA", "XPC", "XPA", "XKC", "XKA" };
	char id[DELKA_RETEZCE];

	FILE* temp;
	temp = fopen("temp.txt", "w+");

	rewind(soubor);

	nactiText("Zadejte heslo: ", heslo);
	if (fgets(radek, DELKA_RETEZCE, soubor) == 0) {
		while (strcmp(heslo, "admin") != 0) {
			printf("Zadali jste spatne heslo\n");
			printf("------------------------------\n");
			nactiText("Zadejte heslo: ", heslo);
		}
		printf("Uspesne prihlaseni\n");
		printf("------------------------------\n");
		nactiText("Zadejte nove heslo pro admina: ", heslo);
		strcat(heslo, "\n");
		fprintf(temp, heslo);
		printf("Nove heslo uspesne nastaveno\n");
		printf("------------------------------\n");
		printf("Neexistuji zadni lektori\n");
		printf("------------------------------\n");
	}
	else {
		strcat(heslo, "\n");
		while (strcmp(heslo, radek) != 0) {
			printf("Zadali jste spatne heslo\n");
			printf("------------------------------\n");
			nactiText("Zadejte heslo: ", heslo);
			strcat(heslo, "\n");
		}
		printf("Uspesne prihlaseni\n");
		printf("------------------------------\n");
		printf("Lektori a jejich predmety: \n\n");
		while (fgets(radek, DELKA_RETEZCE, soubor)) {
			printf(radek);
			fgets(radek, DELKA_RETEZCE, soubor);
			printf(radek);
			fgets(radek, DELKA_RETEZCE, soubor);
			fgets(radek, DELKA_RETEZCE, soubor);
			printf(radek);
			printf("\n");
		}
		printf("------------------------------\n");
	}

	nactiText("Zadejte jmeno lektora pro pridani: ", jmeno);
	strcat(jmeno, "\n");

	nactiText("Zadejte ID lektora pro pridani: ", id);
	strcat(id, "\n");

	rewind(soubor);

	while (fgets(radek, DELKA_RETEZCE, soubor)) {
		if (strcmp(radek, jmeno) == 0) {										//Overuje, zda je jmeno v seznamu
			fprintf(temp, radek);
			fgets(radek, DELKA_RETEZCE, soubor);
			if (strcmp(radek, id) == 0) {
				fprintf(temp, radek);
				printf("Lektor je jiz pridan\n");
				printf("------------------------------\n\n");
				printf("Dostupne prefixy:\n");
				printf("BPC, BPA, BKC, BKA, MPC, MPA, MKC, MKA, DPC, DPA, DKC, DKA, XPC, XPA, XKC, XKA\n\n");
				nactiText("Zadejte prefix predmetu, do ktereho chcete lektora pridat: ", prefix);
				while (1) {
					for (int i = 0; i < 16; i++) {
						if (strcmp(prefix, seznamprefixu[i]) == 0) {
							prefixPlatny = 1;
							break;
						}
					}
					if (prefixPlatny == 1) {
						break;
					}
					else {
						printf("Zadali jste spatny prefix\n");
						printf("------------------------------\n");
						nactiText("Zadejte spravny prefix: ", prefix);
					}
				}
				strcat(prefix, "-");
				
				nactiText("Zadejte zkratku predmetu, do ktereho chcete lektora pridat (napr. PC1T, ZKR,...): ", predmet);

				strcat(prefix, predmet);
				strcpy(predmet, prefix);

				fgets(radek, DELKA_RETEZCE, soubor);
				fprintf(temp, radek);
				fgets(radek, DELKA_RETEZCE, soubor);
				strcpy(pomocny_radek, radek);
				tradek = strtok(pomocny_radek, " \n");
				while (tradek != NULL) {											//Prohledava, jestli je lektor zapsan
					if (strcmp(tradek, predmet) == 0) {
						printf("Lektor je jiz pridan do predmetu\n");
						printf("------------------------------\n");
						fprintf(temp, radek);
						predmetJizZapsan = 1;
						break;
					}
					tradek = strtok(NULL, " \n");
				}
				if (predmetJizZapsan == 0) {														//Pokud neni lektor zapsany, zapise se zde
					radek[strcspn(radek, "\n")] = ' ';
					strcat(radek, predmet);
					strcat(radek, "\n");
					fprintf(temp, radek);
					printf("Lektor byl uspesne pridan do predmetu\n");
					printf("------------------------------\n");
				}
				lektorExistuje = 1;
			}
			else {
				fprintf(temp, radek);
			}

		}
		else {																						//Kdyz neexistuje jmeno vubec, vytiskne vsechny radky
			fprintf(temp, radek);
		}
	}
	if (lektorExistuje == 0) {																//Vytiskne do souboru nove jmeno, id, heslo a rovnou s predmety
		nactiText("Zadejte nove heslo pro lektora: ", heslo);

		printf("Dostupne prefixy:\n");
		printf("BPC, BPA, BKC, BKA, MPC, MPA, MKC, MKA, DPC, DPA, DKC, DKA, XPC, XPA, XKC, XKA\n\n");
		
		nactiText("Zadejte prefix predmetu, do ktereho chcete lektora pridat: ", prefix);
		while (1) {
			for (int i = 0; i < 16; i++) {
				if (strcmp(prefix, seznamprefixu[i]) == 0) {
					prefixPlatny = 1;
					break;
				}
			}
			if (prefixPlatny == 1) {
				break;
			}
			else {
				printf("Zadali jste spatny prefix\n");
				printf("------------------------------\n");
				nactiText("Zadejte spravny prefix: ", prefix);
			}
		}
		strcat(prefix, "-");

		nactiText("Zadejte zkratku predmetu, do ktereho chcete lektora pridat (napr. PC1T, ZKR,...): ", predmet);
		strcat(prefix, predmet);
		strcpy(predmet, prefix);

		fprintf(temp, jmeno);
		fprintf(temp, id);
		strcat(heslo, "\n");
		fprintf(temp, heslo);
		strcat(predmet, "\n");
		fprintf(temp, predmet);
		printf("Lektor byl uspesne vytvoren a pridan do predmetu\n");
		printf("------------------------------\n");
	}
	
	nahradSoubor(soubor, temp, "lektori.txt");
}

//Pomocne funkce

void nahradSoubor(FILE* soubor, FILE* temp, const char* nazev) {
	fclose(soubor);
	fclose(temp);
	remove(nazev);
	rename("temp.txt", nazev);
}

void nactiText(const char* vyzva, char* cil) {
	printf("%s", vyzva);
	scanf_s(DELKA_CTENI, cil, (unsigned)DELKA_RETEZCE);
	printf("------------------------------\n");
}