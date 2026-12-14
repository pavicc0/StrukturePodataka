
#define _CRT_SECURE_NO_WARNINGS 

#include <stdio.h>  
#include <stdlib.h> 

// Struktura jednog čvora binarnog stabla
typedef struct Cvor {
    int broj;
    struct Cvor* lijevi;
    struct Cvor* desni;
} Cvor;

// Struktura elementa reda za level order ispis
typedef struct Red {
    Cvor* podatak;
    struct Red* sljedeci;
} Red;

// Funkcija za umetanje novog elementa u stablo
Cvor* umetni(Cvor* korijen, int broj) {
    if (korijen == NULL) {
        Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

        if (novi == NULL) return korijen;

        novi->broj = broj;
        novi->lijevi = NULL;
        novi->desni = NULL;

        return novi;
    }

    if (broj < korijen->broj)
        korijen->lijevi = umetni(korijen->lijevi, broj);

    else if (broj > korijen->broj)
        korijen->desni = umetni(korijen->desni, broj);

    else
        printf("Broj vec postoji u stablu!\n");

    return korijen;
}

// Funkcija za pronalazak elementa
Cvor* pronadi(Cvor* korijen, int broj) {
    if (korijen == NULL) return NULL;         // Ako je stablo prazno, broj ne postoji

    if (korijen->broj == broj) return korijen;

    if (broj < korijen->broj)
        return pronadi(korijen->lijevi, broj);

    return pronadi(korijen->desni, broj);
}

// Inorder ispis: lijevo, korijen, desno
int inorder(Cvor* korijen) {
    if (korijen == NULL) return 0;

    inorder(korijen->lijevi);
    printf("%d ", korijen->broj);
    inorder(korijen->desni);

    return 1;
}

// Preorder ispis: korijen, lijevo, desno
int preorder(Cvor* korijen) {
    if (korijen == NULL) return 0;

    printf("%d ", korijen->broj);
    preorder(korijen->lijevi);
    preorder(korijen->desni);

    return 1;
}

// Postorder ispis: lijevo, desno, korijen
int postorder(Cvor* korijen) {
    if (korijen == NULL) return 0;
    postorder(korijen->lijevi);
    postorder(korijen->desni);
    printf("%d ", korijen->broj);

    return 1;
}

// Dodavanje elementa u red za level order
int dodajURed(Red** prvi, Red** zadnji, Cvor* podatak) {
    Red* novi = (Red*)malloc(sizeof(Red));

    if (novi == NULL) return 0;

    novi->podatak = podatak;
    novi->sljedeci = NULL;

    if (*zadnji == NULL)
        *prvi = novi;
    else
        (*zadnji)->sljedeci = novi;

    *zadnji = novi;
    return 1;
}

// Uzimanje elementa s početka reda
Cvor* skiniIzReda(Red** prvi, Red** zadnji) {
    if (*prvi == NULL) return NULL;

    Red* pomocni = *prvi;
    Cvor* podatak = pomocni->podatak;

    *prvi = (*prvi)->sljedeci;

    if (*prvi == NULL)
        *zadnji = NULL;

    free(pomocni);

    return podatak;
}

// Level order ispis: po razinama, od vrha prema dolje
int levelOrder(Cvor* korijen) {
    if (korijen == NULL) return 0;
    Red* prvi = NULL;
    Red* zadnji = NULL;

    dodajURed(&prvi, &zadnji, korijen);

    while (prvi != NULL) {
        Cvor* trenutni = skiniIzReda(&prvi, &zadnji);

        printf("%d ", trenutni->broj);

        if (trenutni->lijevi != NULL)
            dodajURed(&prvi, &zadnji, trenutni->lijevi);

        if (trenutni->desni != NULL)
            dodajURed(&prvi, &zadnji, trenutni->desni);
    }

    return 1;
}

// Funkcija koja pronalazi najmanji element u stablu
Cvor* najmanji(Cvor* korijen) {
    while (korijen->lijevi != NULL)
        korijen = korijen->lijevi;

    return korijen;
}

// Funkcija za brisanje elementa iz stabla
Cvor* obrisi(Cvor* korijen, int broj) {
    if (korijen == NULL) return NULL;

    if (broj < korijen->broj)
        korijen->lijevi = obrisi(korijen->lijevi, broj);

    else if (broj > korijen->broj)
        korijen->desni = obrisi(korijen->desni, broj);

    else {

        if (korijen->lijevi == NULL) {
            Cvor* pomocni = korijen->desni;
            free(korijen);
            return pomocni;
        }

        else if (korijen->desni == NULL) {
            Cvor* pomocni = korijen->lijevi;
            free(korijen);
            return pomocni;
        }

        Cvor* pomocni = najmanji(korijen->desni);

        korijen->broj = pomocni->broj;        // Prepisujemo njegov broj

        korijen->desni = obrisi(korijen->desni, pomocni->broj); // Brišemo duplikat
    }

    return korijen;
}

// Funkcija za oslobađanje cijelog stabla
int oslobodi(Cvor* korijen) {
    if (korijen == NULL) return 0;

    oslobodi(korijen->lijevi);
    oslobodi(korijen->desni);

    free(korijen);                            // Oslobađamo trenutni čvor

    return 1;
}

// Glavni dio programa
int main() {
    Cvor* korijen = NULL;

    int izbor, broj;

    do {
        printf("\n1 - Unos elementa");
        printf("\n2 - Inorder ispis");
        printf("\n3 - Preorder ispis");
        printf("\n4 - Postorder ispis");
        printf("\n5 - Level order ispis");
        printf("\n6 - Pronadi element");
        printf("\n7 - Obrisi element");
        printf("\n0 - Izlaz");
        printf("\nOdabir: ");

        if (scanf("%d", &izbor) != 1) {        // Provjeravamo unos
            printf("Neispravan unos!\n");
            break;                            // Prekidamo program
        }

        switch (izbor) {                      // Izvršavamo odabranu opciju

        case 1:
            printf("Unesi broj: ");
            if (scanf("%d", &broj) != 1) break;
            korijen = umetni(korijen, broj);  // Umećemo novi broj
            break;

        case 2:
            printf("Inorder: ");
            inorder(korijen);                 // Pozivamo inorder ispis
            printf("\n");
            break;

        case 3:
            printf("Preorder: ");
            preorder(korijen);                // Pozivamo preorder ispis
            printf("\n");
            break;

        case 4:
            printf("Postorder: ");
            postorder(korijen);               // Pozivamo postorder ispis
            printf("\n");
            break;

        case 5:
            printf("Level order: ");
            levelOrder(korijen);              // Pozivamo level order ispis
            printf("\n");
            break;

        case 6:
            printf("Unesi broj za pretragu: ");
            if (scanf("%d", &broj) != 1) break;

            if (pronadi(korijen, broj) != NULL)
                printf("Broj postoji u stablu.\n");
            else
                printf("Broj ne postoji u stablu.\n");
            break;

        case 7:
            printf("Unesi broj za brisanje: ");
            if (scanf("%d", &broj) != 1) break;

            if (pronadi(korijen, broj) != NULL) {
                korijen = obrisi(korijen, broj);
            }
            else
                printf("Broj ne postoji u stablu.\n");
            break;

        case 0:
            printf("Kraj programa.\n");
            break;

        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 0);

    oslobodi(korijen);

    return 0;
}

