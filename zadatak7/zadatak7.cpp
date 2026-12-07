
#define _CRT_SECURE_NO_WARNINGS 

#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 

// Definicija strukture koja predstavlja jedan direktorij.
typedef struct Direktorij {
    char naziv[50]; 
    struct Direktorij* child; 
    struct Direktorij* sibling; 
    struct Direktorij* parent; 
} Direktorij; 

// Funkcija koja stvara novi direktorij.
int md(Direktorij* trenutni) {
    char naziv[50];
    Direktorij* novi; 
    Direktorij* p; 

    printf("Unesi naziv direktorija: "); 
    scanf("%49s", naziv); 

    p = trenutni->child; // Dolazi do prvog poddirektorija.

    while (p != NULL) { // Prolazi kroz sve postojeće poddirektorije.
        if (strcmp(p->naziv, naziv) == 0) { 
            printf("Direktorij vec postoji!\n"); 
            return 0; 
        }
        p = p->sibling; // Prelazi na sljedeći direktorij.
    }

    novi = (Direktorij*)malloc(sizeof(Direktorij)); 

    if (novi == NULL) { 
        printf("Greska pri zauzimanju memorije!\n"); 
        return 0; 
    }

    strcpy(novi->naziv, naziv); 
    novi->child = NULL; 
    novi->sibling = NULL; 
    novi->parent = trenutni; 

    if (trenutni->child == NULL) { 
        trenutni->child = novi; 
    }
    else { 
        p = trenutni->child; 

        while (p->sibling != NULL) { 
            p = p->sibling; 
        }

        p->sibling = novi; 
    }

    printf("Direktorij je uspjesno stvoren!\n"); 

    return 1; 
}

// Funkcija koja ulazi u odabrani poddirektorij.
Direktorij* cd(Direktorij* trenutni) {
    char naziv[50]; 
    Direktorij* p; 

    printf("Unesi naziv direktorija: "); 
    scanf("%49s", naziv); 

    p = trenutni->child; 

    while (p != NULL) { // Pretražuje sve poddirektorije.
        if (strcmp(p->naziv, naziv) == 0) { 
            printf("Usao si u direktorij %s\n", naziv); 
            return p; 
        }

        p = p->sibling; 
    }

    printf("Direktorij ne postoji!\n"); 
    return trenutni; 
}

// Funkcija koja se vraća u roditeljski direktorij.
Direktorij* cdNazad(Direktorij* trenutni) {
    if (trenutni->parent != NULL) { 
        return trenutni->parent; 
    }

    printf("Vec si u glavnom direktoriju!\n"); 
    return trenutni; 
}

// Funkcija koja ispisuje sadržaj trenutnog direktorija.
int dir(Direktorij* trenutni) {
    Direktorij* p; 

    p = trenutni->child; 

    printf("\nSadrzaj direktorija:\n"); 

    if (p == NULL) { 
        printf("Direktorij je prazan.\n"); 
        return 1; 
    }

    while (p != NULL) { 
        printf("%s\n", p->naziv); 
        p = p->sibling; 
    }

    return 1; 
}

// Funkcija koja ispisuje cijeli put do trenutnog direktorija.
int ispisPuta(Direktorij* trenutni) {
    if (trenutni->parent != NULL) { 
        ispisPuta(trenutni->parent); 
    }

    printf("%s/", trenutni->naziv); 
    return 1; 
}

// Funkcija koja oslobađa svu memoriju zauzetu stablom.
int oslobodi(Direktorij* d) {
    Direktorij* p; 
    Direktorij* sljedeci; 

    if (d == NULL) { 
        return 1; 
    }

    p = d->child; 

    while (p != NULL) { 
        sljedeci = p->sibling; 
        oslobodi(p); 
        p = sljedeci; 
    }

    free(d); // Oslobađa memoriju trenutnog direktorija.
    return 1; 
}


int main() {
    Direktorij* korijen; 
    Direktorij* trenutni; 
    int izbor; 

    korijen = (Direktorij*)malloc(sizeof(Direktorij)); 

    if (korijen == NULL) { 
        printf("Greska pri zauzimanju memorije!\n"); 
        return 1; 
    }

    strcpy(korijen->naziv, "C:"); // Postavlja naziv glavnog direktorija.
    korijen->child = NULL; 
    korijen->sibling = NULL; 
    korijen->parent = NULL; 

    trenutni = korijen; // Na početku se nalazimo u glavnom direktoriju.

    do { // Ponavlja izbornik dok korisnik ne odabere izlaz.
        printf("\n\n----- DOS IZBORNIK -----\n"); 
        printf("Trenutni direktorij: "); 
        ispisPuta(trenutni); 
        printf("\n"); 

        printf("\n1 - md (novi direktorij)\n"); 
        printf("2 - cd dir (ulazak u direktorij)\n"); 
        printf("3 - cd.. (povratak)\n"); 
        printf("4 - dir (ispis sadrzaja)\n"); 
        printf("5 - Izlaz\n"); 

        printf("\nOdaberi naredbu: "); 
        scanf("%d", &izbor); 

        switch (izbor) { // Provjerava koju je naredbu korisnik odabrao.
        case 1: // Ako je odabrana naredba md.
            md(trenutni); // Stvara novi poddirektorij.
            break; 

        case 2: // Ako je odabrana naredba cd dir.
            trenutni = cd(trenutni); // Ulazi u odabrani poddirektorij.
            break; 

        case 3: // Ako je odabrana naredba cd..
            trenutni = cdNazad(trenutni); // Vraća se u roditeljski direktorij.
            break; 

        case 4: // Ako je odabrana naredba dir.
            dir(trenutni); // Ispisuje sadržaj trenutnog direktorija.
            break; 

        case 5: // Ako je odabran izlaz.
            printf("Izlaz iz programa!\n"); 
            break; 

        default: // Ako korisnik unese broj koji nije ponuđen.
            printf("Neispravan odabir!\n"); 
        }

    } while (izbor != 5); 

    oslobodi(korijen); 

    return 0; 
}
