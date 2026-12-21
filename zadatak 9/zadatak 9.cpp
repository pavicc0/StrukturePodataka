
#define _CRT_SECURE_NO_WARNINGS // Omogućuje korištenje scanf funkcije u Visual Studiju

#include <stdio.h> // Biblioteka za unos i ispis podataka
#include <stdlib.h> // Biblioteka za malloc, free, rand i srand
#include <time.h> // Biblioteka za funkciju time

typedef struct Cvor { // Definicija strukture čvora
    int broj; // Vrijednost čvora
    struct Cvor* lijevi; // Pokazivač na lijevo dijete
    struct Cvor* desni; // Pokazivač na desno dijete
} Cvor; // Naziv strukture

Cvor* insert(Cvor* korijen, int broj) { // Funkcija za umetanje novog elementa

    if (korijen == NULL) { // Ako je stablo prazno

        Cvor* novi = (Cvor*)malloc(sizeof(Cvor)); // Zauzimamo memoriju za novi čvor

        if (novi == NULL) { // Provjera je li memorija zauzeta
            printf("Greska pri alokaciji memorije!\n"); // Ispis pogreške
            return NULL; // Vraćamo NULL
        }

        novi->broj = broj; // Spremamo broj u novi čvor
        novi->lijevi = NULL; // Lijevo dijete postavljamo na NULL
        novi->desni = NULL; // Desno dijete postavljamo na NULL

        return novi; // Vraćamo novi čvor
    }

    if (broj >= korijen->broj) { // Veći i jednaki brojevi idu lijevo
        korijen->lijevi = insert(korijen->lijevi, broj); // Umećemo broj lijevo
    }
    else { // Ako je broj manji
        korijen->desni = insert(korijen->desni, broj); // Umećemo broj desno
    }

    return korijen; // Vraćamo korijen stabla
}

int replace(Cvor* korijen) { // Funkcija zamjenjuje čvor zbrojem njegovih potomaka

    if (korijen == NULL) { // Ako je čvor prazan
        return 0; // Vraćamo nulu
    }

    int stariBroj = korijen->broj; // Pamtimo staru vrijednost čvora

    int lijeviZbroj = replace(korijen->lijevi); // Zbrajamo vrijednosti lijevog podstabla

    int desniZbroj = replace(korijen->desni); // Zbrajamo vrijednosti desnog podstabla

    korijen->broj = lijeviZbroj + desniZbroj; // Vrijednost čvora postaje zbroj potomaka

    return stariBroj + lijeviZbroj + desniZbroj; // Vraćamo zbroj prije zamjene
}

int inorder(Cvor* korijen, FILE* datoteka) { // Funkcija inorder obilaska stabla

    if (korijen == NULL) { // Ako je čvor prazan
        return 0; // Vraćamo nulu
    }

    int brojElemenata = inorder(korijen->lijevi, datoteka); // Prvo obilazimo lijevo podstablo

    printf("%d ", korijen->broj); // Ispisujemo vrijednost čvora

    if (datoteka != NULL) { // Provjeravamo je li datoteka otvorena
        fprintf(datoteka, "%d ", korijen->broj); // Zapisujemo broj u datoteku
    }

    brojElemenata++; // Povećavamo broj obrađenih čvorova

    brojElemenata += inorder(korijen->desni, datoteka); // Obilazimo desno podstablo

    return brojElemenata; // Vraćamo broj obrađenih čvorova
}

int oslobodi(Cvor* korijen) { // Funkcija za oslobađanje memorije

    if (korijen == NULL) { // Ako čvor ne postoji
        return 0; // Nema memorije za oslobađanje
    }

    int lijevi = oslobodi(korijen->lijevi); // Oslobađamo lijevo podstablo

    int desni = oslobodi(korijen->desni); // Oslobađamo desno podstablo

    free(korijen); // Oslobađamo memoriju trenutnog čvora

    return lijevi + desni + 1; // Vraćamo broj oslobođenih čvorova
}

int main() { // Glavna funkcija programa

    int niz[] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7}; // Zadani niz brojeva

    int n = sizeof(niz) / sizeof(niz[0]); // Izračunavamo broj elemenata niza

    Cvor* korijen = NULL; // Na početku je stablo prazno

    for (int i = 0; i < n; i++) { // Prolazimo kroz sve elemente niza
        korijen = insert(korijen, niz[i]); // Umećemo svaki broj u stablo
        if (korijen == NULL) { // Provjera pogreške pri alokaciji korijena
            return 1; // Prekidamo program
        }
    }

    printf("Izvorno stablo:\n"); // Ispisujemo naslov
    inorder(korijen, NULL); // Ispisujemo stablo inorder prolaskom

    printf("\n"); // Prelazimo u novi red

    replace(korijen); // Zamjenjujemo vrijednosti zbrojem potomaka

    printf("\nStablo nakon replace:\n"); // Ispisujemo naslov
    inorder(korijen, NULL); // Ispisujemo promijenjeno stablo

    oslobodi(korijen); // Oslobađamo memoriju prvog stabla
    korijen = NULL; // Pokazivač postavljamo na NULL

    srand((unsigned int)time(NULL)); // Pokrećemo generator slučajnih brojeva

    int broj; // Varijabla za broj slučajnih elemenata

    printf("\n\nKoliko slucajnih brojeva zelite generirati? "); // Tražimo unos
    if (scanf("%d", &broj) != 1 || broj <= 0) { // Provjeravamo ispravnost unosa
        printf("Neispravan unos!\n"); // Ispisujemo poruku
        return 1; // Završavamo program
    }

    for (int i = 0; i < broj; i++) { // Ponavljamo unos slučajnih brojeva

        int slucajni = 10 + rand() % 81; // Generiramo broj od 10 do 90

        Cvor* noviKorijen = insert(korijen, slucajni); // Umećemo slučajni broj

        if (noviKorijen == NULL) { // Provjeravamo je li došlo do pogreške
            oslobodi(korijen); // Oslobađamo postojeće stablo
            return 1; // Završavamo program
        }

        korijen = noviKorijen; // Ažuriramo korijen stabla
    }

    FILE* datoteka = fopen("inorder.txt", "w"); // Otvaramo datoteku za pisanje

    if (datoteka == NULL) { // Provjeravamo je li datoteka otvorena
        printf("Greska pri otvaranju datoteke!\n"); // Ispisujemo pogrešku
        oslobodi(korijen); // Oslobađamo memoriju stabla
        return 1; // Završavamo program
    }

    printf("\nSlucajno generirano stablo:\n"); // Ispisujemo naslov
    inorder(korijen, NULL); // Ispisujemo slučajno stablo

    fprintf(datoteka, "Stablo prije replace:\n"); // Zapisujemo naslov u datoteku
    inorder(korijen, datoteka); // Zapisujemo brojeve inorder prolaskom

    fprintf(datoteka, "\n\nStablo nakon replace:\n"); // Zapisujemo novi naslov

    replace(korijen); // Zamjenjujemo vrijednosti čvorova zbrojem potomaka

    printf("\n\nSlucajno stablo nakon replace:\n"); // Ispisujemo naslov
    inorder(korijen, NULL); // Ispisujemo promijenjeno stablo

    inorder(korijen, datoteka); // Zapisujemo promijenjeno stablo u datoteku

    fclose(datoteka); // Zatvaramo datoteku

    oslobodi(korijen); // Oslobađamo svu memoriju stabla

    return 0; // Završetak programa
}
