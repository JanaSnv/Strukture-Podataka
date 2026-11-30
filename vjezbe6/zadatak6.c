#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100//max za duljinu naziva datoteka i artikala

typedef struct _artikl {
    char naziv[MAX];
    int kolicina;
    double cijena;
    struct _artikl* next;
} Artikl;

typedef struct _racun {
    char datum[11]; //YYYY-MM-DD +/0 --> 10+1 znak
    Artikl artikliHead; //head  za liste artikala (jer mi triba svaki cvor u racunima bit dalje lista artikala)
    struct _racun* next;
} Racun;

int dodajArtiklSortirano(Artikl* head, char* naziv, int kolicina, double cijena) {
    Artikl* novi = (Artikl*)malloc(sizeof(Artikl));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije\n");
        return -1;
    }
    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    //malloc + upisuje sta triba u cvor za artikl

    Artikl* p = head;
    while (p->next != NULL && strcmp(p->next->naziv, naziv) < 0) {
        p = p->next;
    }//dok ne dode do kraja liste ili dok nade abecedno di ide

    novi->next = p->next;
    p->next = novi;
    return 0;
}

void dodajRacunSortirano(Racun* head, Racun* novi) {
    Racun* p = head;
    while (p->next != NULL && strcmp(p->next->datum, novi->datum) < 0) {
        p = p->next;
    }//dok ne dode do kraja liste ili dok po datumu ne nade di ide 

    novi->next = p->next;
    p->next = novi;
}

int ucitajRacun(char* nazivDatoteke, Racun* head) {
    FILE* fp = fopen(nazivDatoteke, "r");
    if (fp == NULL) {
        printf("Greska pri otvaranju datoteke: %s\n", nazivDatoteke);
        return -1;
    }

    Racun* novi = (Racun*)malloc(sizeof(Racun));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije\n");
        fclose(fp);
        return -1;
    }

    novi->artikliHead.next = NULL;
    novi->next = NULL;

    if (fscanf(fp, "%10s", novi->datum) != 1) {
        printf("Greska pri citanju datuma iz datoteke: %s\n", nazivDatoteke);
        free(novi);
        fclose(fp);
        return -1;
    }//provjera da je ucita datum

    char naziv[MAX];
    int kolicina;
    double cijena;
	while (fscanf(fp, " %99[^,], %d, %lf", naziv, &kolicina, &cijena) == 3) { //%99[^,], da ne cita naziv samo jednu ric ako ih je vise(99 jer mi je MAX 100, odnosno jedan je /0)
        if (dodajArtiklSortirano(&novi->artikliHead, naziv, kolicina, cijena) != 0) {
            Artikl* a = novi->artikliHead.next;
            while (a != NULL) {
                Artikl* temp = a;
                a = a->next;
                free(temp);
            }
            free(novi);
            fclose(fp);
            return -1;
		}//ako ne uspije dodati artikl, oslobodi memoriju i vrati gresku
    }
    fclose(fp);
	dodajRacunSortirano(head, novi);//dodaje racun u listu racuna
    return 0;
}

int ucitajSveRacune(Racun* head) {
    FILE* fp = fopen("racuni.txt", "r");
    if (fp == NULL) {
        printf("Greska pri otvaranju racuni.txt\n");
        return -1;
    }

    char datoteka[MAX];
	while (fscanf(fp, "%99s", datoteka) == 1) {//ucitava ime datoteke iz racuni.txt
        if (ucitajRacun(datoteka, head) != 0) {
            fclose(fp);
            return -1;
		}//ako ne uspije ucitati racun, zatvori datoteku i vrati gresku
    }

    fclose(fp);
    return 0;
}

void pretrazi(Racun* head, char* trazeniArtikl, char* odDatum, char* doDatum) {
    int ukupnaKolicina = 0;
    double ukupnoPotroseno = 0.0;

	for (Racun* r = head->next; r != NULL; r = r->next) {//prolazi kroz sve racune
		if (strcmp(r->datum, odDatum) >= 0 && strcmp(r->datum, doDatum) <= 0) {//provjerava da li je datum racuna unutar trazenog raspona
			for (Artikl* a = r->artikliHead.next; a != NULL; a = a->next) {//prolazi kroz sve artikle u racunu
				if (strcmp(a->naziv, trazeniArtikl) == 0) {//provjerava da li je naziv artikla jednak trazenom artiklu
                    ukupnaKolicina += a->kolicina;
                    ukupnoPotroseno += a->kolicina * a->cijena;
                }
            }
        }
    }

    printf("\nUkupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f\n", ukupnoPotroseno);
}

void oslobodiSve(Racun* head) {
    Racun* r = head->next;
    while (r != NULL) {
        Racun* tempR = r;
        r = r->next;

        Artikl* a = tempR->artikliHead.next;
        while (a != NULL) {
            Artikl* tempA = a;
            a = a->next;
            free(tempA);
        }//prvo brisen artikle u racunu

		free(tempR);//onda brisen taj racun
    }
    head->next = NULL;
}

int main() {
    Racun head = {0};
    head.artikliHead.next = NULL;
    head.next = NULL;

    if (ucitajSveRacune(&head) != 0) {
        oslobodiSve(&head);
        return 1;
    }//ucitan sve racune + provjera

    char artikl[MAX];
    char odDatum[11], doDatum[11];

    printf("Unesi naziv artikla: ");
    if (scanf(" %99[^\n]", artikl) != 1) {
        printf("Greska pri unosu naziva artikla!\n");
        oslobodiSve(&head);
        return 1;
    }

    printf("Unesi pocetni datum (YYYY-MM-DD): ");
    if (scanf(" %s", odDatum) != 1) {
        printf("Greska pri unosu pocetnog datuma!\n");
        oslobodiSve(&head);
        return 1;
    }

    printf("Unesi zavrsni datum (YYYY-MM-DD): ");
    if (scanf(" %10s", doDatum) != 1) {//%10s mi cita 10 znakova i ignorira razmaka
        printf("Greska pri unosu zavrsnog datuma!\n");
        oslobodiSve(&head);
        return 1;
    }

    pretrazi(&head, artikl, odDatum, doDatum);
    oslobodiSve(&head);

    return 0;
}
