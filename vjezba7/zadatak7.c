#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME 64

typedef struct Dir {
    char name[MAX_NAME];
	struct Dir* firstChild;//pok na prvi poddirektorij ("dijete")
	struct Dir* nextSibling;//pok na sljedeci direktorij iste razine ("brat")
} Dir;

Dir* createDir(const char* name) {
    Dir* newDir = malloc(sizeof(Dir));
    if (newDir == NULL) {
        printf("Greska pri alokaciji memorije\n");
        return NULL;
    }//provjera malloca!!
	strncpy(newDir->name, name, MAX_NAME - 1);//triba ostavit mista za null terminator
    newDir->name[MAX_NAME - 1] = '\0';//zadnji mora bit null ter (i ako je svih 63 upisano)
    newDir->firstChild = NULL;
    newDir->nextSibling = NULL;
    return newDir;
}//malloc + unos u cvor + pok na null

int md(Dir* current, const char* name) {
    Dir* temp = current->firstChild;//pok na na prvo dijete
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {//jer ne smidu bit dva ista imena na istoj razini
            printf("Direktorij '%s' vec postoji\n", name);
            return 0;
        }
        temp = temp->nextSibling;//prolazi kroz bracu
    }

    Dir* newDir = createDir(name);
    if (newDir == NULL) {
        return 1;
    }//stvori se novi cvor i provjera
	newDir->nextSibling = current->firstChild;//novi cvor postaje prvo dijete, a staro prvo dijete postaje sljedeci brat
	current->firstChild = newDir;//novi cvor postaje prvo dijete trenutnog direktorija
    printf("Kreiran direktorij '%s'.\n", name);
    return 0;
}//1 make dir

Dir* cdDir(Dir* current, const char* name) {
	Dir* temp = current->firstChild;//pok na prvo dijete
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
			return temp;//trazimo dir i vraca pok na njega
        }
        temp = temp->nextSibling;
    }//prolazi samo kroz bracu!!
    printf("Direktorij '%s' nije pronaden.\n", name);
    return current;
}//2 change dir

Dir* findParent(Dir* node, Dir* target) {//node je trenutni dir, target je dir kojen trazin roditelja
    if (node == NULL || node == target) {
        return NULL;
    }

	Dir* child = node->firstChild;//krecen od prvog djeteta od node
    while (child != NULL) {
        if (child == target) {
			return node;//ako je child target, onda je node roditelj
        }
        Dir* found = findParent(child, target);//rekurzija (pretraživanje u podstablu)
        if (found != NULL) {
            return found;
        }
		child = child->nextSibling;//f-ja prvo ide u dubinu, pa tek onda ide na bracu
    }
    return NULL;
}

Dir* cdUp(Dir* root, Dir* current) {
    if (current == root) {//provjera jesmo vec na vrhu
        printf("Vec ste u korijenskom (root) direktoriju\n");
        return current;
    }

    Dir* parent = findParent(root, current);
    if (parent != NULL) {
        return parent;
    }//trazi roditelja + vraca pok na njega
    return current;
}//3 roditelj

void listDir(Dir* current) {
    printf("\nSadrzaj direktorija [%s]:\n", current->name);
    Dir* temp = current->firstChild;
    if (temp == NULL) {
        printf("  (prazno)\n");
        return;
    }
    while (temp != NULL) {
        printf("  <DIR>  %s\n", temp->name);
		temp = temp->nextSibling;//prolazi kroz dir iste razine
    }
}//4 ispis svih podirektorija

void freeTree(Dir* root) {
    if (root == NULL) return;
    freeTree(root->firstChild);//brisemo sa dna
	freeTree(root->nextSibling);//onda bracu
    free(root);
}//5 oslobadanje memorije

int main(void) {
    Dir* root = createDir("root");
    if (root == NULL) {
        return 1;
	}//stvorin pocetni direktorij

    Dir* current = root;
    int choice;//za odabrat f-ju
    char name[MAX_NAME];

    while (1) {
        printf("\nTrenutni direktorij: %s\n", current->name);
        printf("1 - md (stvori direktorij)\n");
        printf("2 - cd dir (udi u direktorij)\n");
        printf("3 - cd.. (vrati se u prethodni direktorij)\n");
        printf("4 - dir (ispisi sadrzaj)\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
        case 1:
            printf("Unesite ime novog direktorija: ");
            if (fgets(name, MAX_NAME, stdin) != NULL) {
				name[strcspn(name, "\n")] = '\0';//uklanjanje novog reda
				if (strlen(name) > 0) {//provjera da ime nije prazno
                    if (md(current, name) != 0) {
                        freeTree(root);
                        return 1;
                    }
                }
                else {
                    printf("Ime ne moze biti prazno\n");
                }
            }
            break;

        case 2:
            printf("Unesite ime direktorija u koji zelite uci: ");
			if (fgets(name, MAX_NAME, stdin) != NULL) {//provjera da ime nije prazno
				name[strcspn(name, "\n")] = '\0';//uklanjanje novog reda
                current = cdDir(current, name);
            }
            break;

        case 3:
            current = cdUp(root, current);
            break;

        case 4:
            listDir(current);
            break;

        case 5:
            freeTree(root);
            printf("Izlaz iz programa\n");
            return 0;

        default:
            printf("Nepoznata opcija, pokusajte ponovno\n");
            break;
        }
    }
}
