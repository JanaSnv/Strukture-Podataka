#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node* left;//livo su manji od value
	struct Node* right;//desno su veci od value
} Node;

Node* createNode(int value) {
    Node* newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Greska pri alokaciji memorije\n");
        return NULL;
    }
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}//malloc + unos u cvor

int insertNode(Node** root, int value) {
    if (*root == NULL) {//stablo je prazno, ubacin novi cvor
		*root = createNode(value);
        if (*root == NULL) {
            return 1;
        }
        return 0;
    }

	if (value < (*root)->value) {//ako je value manji od vrijednosti u rootu, ide lijevo
		return insertNode(&(*root)->left, value);//rekurzivno ide lijevo, trazi null
    }
	else if (value > (*root)->value) {//ako je value veci od vrijednosti u rootu, ide desno
        return insertNode(&(*root)->right, value);//-||- desno trazi null
    }
    else {
        printf("Element %d vec postoji u stablu\n", value);
        return 0;
    }
}

Node* findNode(Node* root, int value) {
    if (root == NULL || root->value == value) {
        return root;
    }//prazno stablo ili je root odgovor
    if (value < root->value) {
        return findNode(root->left, value);
    }//ako trazimo manji idemo livo, inace desno
    return findNode(root->right, value);
}

Node* findMin(Node* node) {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }//trazin zadnji livi (najmanji) da mogu krenit brisat od tamo
    return node;
}

int deleteNode(Node** root, int value) {
    if (*root == NULL) {
        return 1;
    }//vec prazno ili nema tog elementa

    if (value < (*root)->value) {
        return deleteNode(&(*root)->left, value);
    }//ako je manji od trenutnog iden rekurzivno na livu stranu
    else if (value > (*root)->value) {
        return deleteNode(&(*root)->right, value);
    }//-||- desnu stranu

    else {//jedina druga opcija je da san nasla cvor koji ocu obrisat

        if ((*root)->left == NULL && (*root)->right == NULL) {
            free(*root);
            *root = NULL;
            return 0;
        }//nema nista livo i desno, brisen ga

        if ((*root)->left == NULL) {//samo je livo prazno
			Node* temp = (*root)->right;//zapantin pok na desno dijete
            free(*root);
			*root = temp;//desno dijete stavljan na mjesto obrisanog cvora
            return 0;
        }
        if ((*root)->right == NULL) {//samo je desno prazno ...
            Node* temp = (*root)->left;
            free(*root);
            *root = temp;
            return 0;
        }

        Node* successor = findMin((*root)->right);//ima oba djetetea, trazin desni najmanji (moran ga zaminit sa vecin da liva i desna strana budu tocne)
		(*root)->value = successor->value;//upisujen desni najmanji u cvor koji brisen
		return deleteNode(&(*root)->right, successor->value);
    }//brisen desni najmin (duplikat), al ga krecen trazit od desne strane!!
}


void inorder(Node* root) {//livo, root, desno
    if (root == NULL) return;//return me u rekuziji vrati korak unazad
    inorder(root->left);//ide skroz livo na dno
    printf("%d ", root->value);
    inorder(root->right);
}

void preorder(Node* root) {//root, livo, desno
    if (root == NULL) return;
    printf("%d ", root->value);//prvo ispise root
	preorder(root->left);//livo sa dna
	preorder(root->right);//desno sa dna
}

void postorder(Node* root) {//livo, desno, root
    if (root == NULL) return;
    postorder(root->left);//livo sa dna
	postorder(root->right);//desno sa dna
    printf("%d ", root->value);//root
}

int treeHeight(Node* root) {
	if (root == NULL) return 0;//prazno stablo ima visinu 0
    int leftH = treeHeight(root->left);//racuna livu
    int rightH = treeHeight(root->right);//racuna desnu
    return (leftH > rightH ? leftH : rightH) + 1;//vraca vecu visinu +1 za root
}

void printGivenLevel(Node* root, int level) {
    if (root == NULL) return;
	if (level == 1) {//ako je na trazenoj razini, ispise vrijednost
        printf("%d ", root->value);
    }
    else {
        printGivenLevel(root->left, level - 1);//-1 jer "odbrojavan" od razine 1 do razine level (i u level order)
        printGivenLevel(root->right, level - 1);
    }//trazi na nizoj razini livo i desno
}

void levelOrder(Node* root) {
    int h = treeHeight(root);//odredin visinu stabla
    for (int i = 1; i <= h; i++) {//prolazi kroz visine
        printGivenLevel(root, i);//i mi je "udaljenost" od razine 1
    }
}

void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}//oslobada livo podstablo pa desno pa root

int main(void) {
    Node* root = NULL;
    int choice, value;

    while (1) {
        printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
        printf("1 - Unos novog elementa\n");
        printf("2 - Ispis\n");
        printf("3 - Brisanje elementa\n");
        printf("4 - Pronalazenje elementa\n");
        printf("5 - Izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");
			while (getchar() != '\n');//cisti buffer
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
        case 1:
            printf("Unesite vrijednost za unos: ");
            if (scanf("%d", &value) != 1) {
                printf("Neispravan unos!\n");
                while (getchar() != '\n');
                break;
            }
            while (getchar() != '\n');

            if (insertNode(&root, value) != 0) {
                freeTree(root);
                return 1;
            }
            break;

        case 2: {
            if (root == NULL) {
                printf("Stablo je prazno.\n");
                break;
            }

            int printChoice;
            int backToMenu = 0;

            while (!backToMenu) {
                printf("\n--- ODABIR VRSTE ISPISA ---\n");
                printf("1 - Inorder\n");
                printf("2 - Preorder\n");
                printf("3 - Postorder\n");
                printf("4 - Level order\n");
                printf("5 - Povratak na glavni izbornik\n");
                printf("Odabir: ");

                if (scanf("%d", &printChoice) != 1) {
                    printf("Neispravan unos!\n");
                    while (getchar() != '\n');
                    continue;
                }
                while (getchar() != '\n');

                switch (printChoice) {
                case 1:
                    printf("Inorder:     ");
                    inorder(root);
                    printf("\n");
                    break;
                case 2:
                    printf("Preorder:    ");
                    preorder(root);
                    printf("\n");
                    break;
                case 3:
                    printf("Postorder:   ");
                    postorder(root);
                    printf("\n");
                    break;
                case 4:
                    printf("Level order: ");
                    levelOrder(root);
                    printf("\n");
                    break;
                case 5:
                    backToMenu = 1;
                    break;
                default:
                    printf("Nepoznata opcija, pokusajte ponovno\n");
                    break;
                }
            }
            break;
        }

        case 3:
            printf("Unesite vrijednost za brisanje: ");
            if (scanf("%d", &value) != 1) {
                printf("Neispravan unos\n");
                while (getchar() != '\n');
                break;
            }
            while (getchar() != '\n');

            if (deleteNode(&root, value) == 0) {
                printf("Element %d je obrisan\n", value);
            }
            else {
                printf("Element %d nije pronaden u stablu\n", value);
            }
            break;

        case 4:
            printf("Unesite vrijednost za pretragu: ");
            if (scanf("%d", &value) != 1) {
                printf("Neispravan unos\n");
                while (getchar() != '\n');
                break;
            }
            while (getchar() != '\n');

            if (findNode(root, value) != NULL) {
                printf("Element %d JE pronaden u stablu\n", value);
            }
            else {
                printf("Element %d NIJE pronaden u stablu\n", value);
            }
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

