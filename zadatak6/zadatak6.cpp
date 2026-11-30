
#define _CRT_SECURE_NO_WARNINGS 

#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <ctype.h> 

// Struktura za jedan artikl
typedef struct Artikl {
    char naziv[100]; 
    int kolicina; 
    double cijena; 
    struct Artikl* next; 
} Artikl;

// Struktura za jedan račun
typedef struct Racun {
    char datum[11]; 
    Artikl* artikli; 
    struct Racun* next; 
} Racun;

// Funkcija koja uklanja nepotrebne razmake iz teksta
int trim(char* tekst) {
    int poc = 0; 
    int kraj = (int)strlen(tekst) - 1; 

    while (poc <= kraj && isspace((unsigned char)tekst[poc])) poc++; 
    while (kraj >= poc && isspace((unsigned char)tekst[kraj])) kraj--; 

    if (poc > kraj) { 
        tekst[0] = '\0'; 
        return 1; 
    }

    memmove(tekst, tekst + poc, (size_t)(kraj - poc + 1)); // Mičemo nepotrebne razmake
    tekst[kraj - poc + 1] = '\0';
    return 1; 
}

// Funkcija koja dodaje artikl na listu sortiranu po nazivu
int dodajArtikl(Artikl** lista, char* naziv, int kolicina, double cijena) {
    Artikl* novi = (Artikl*)malloc(sizeof(Artikl)); // Stvaramo novi artikl u memoriji

    if (novi == NULL) return 0; 

    strcpy(novi->naziv, naziv); 
    novi->kolicina = kolicina; 
    novi->cijena = cijena; 
    novi->next = NULL; 

    if (*lista == NULL || strcmp((*lista)->naziv, naziv) > 0) { 
        novi->next = *lista; 
        *lista = novi; 
    }
    else { 
        Artikl* tek = *lista; 

        while (tek->next != NULL && strcmp(tek->next->naziv, naziv) <= 0) { 
            tek = tek->next; 
        }

        novi->next = tek->next; 
        tek->next = novi; 
    }

    return 1; 
}

// Funkcija koja dodaje račun na listu sortiranu po datumu
Racun* dodajRacun(Racun** lista, char* datum) {
    Racun* novi = (Racun*)malloc(sizeof(Racun)); 

    if (novi == NULL) return NULL; 

    strcpy(novi->datum, datum);
    novi->artikli = NULL; 
    novi->next = NULL; 

    if (*lista == NULL || strcmp((*lista)->datum, datum) > 0) { 
        novi->next = *lista; 
        *lista = novi; 
    }
    else { 
        Racun* tek = *lista; 

        while (tek->next != NULL && strcmp(tek->next->datum, datum) <= 0) { 
            tek = tek->next; 
        }

        novi->next = tek->next; 
        tek->next = novi; 
    }

    return novi; 
}

// Funkcija koja čita jedan račun iz datoteke
int ucitajRacun(Racun** lista, char* ime) {
    FILE* dat; 
    char redak[256]; 
    char datum[11]; 
    char naziv[100]; 
    int kolicina; 
    double cijena; 
    Racun* novi; 

    dat = fopen(ime, "r"); 

    if (dat == NULL) { 
        printf("Ne mogu otvoriti datoteku %s\n", ime); 
        return 0; 
    }

    if (fgets(redak, sizeof(redak), dat) == NULL) { 
        fclose(dat); 
        return 0; 
    }

    trim(redak); 
    if (strlen(redak) != 10) { 
        fclose(dat);
        return 0; 
    }

    strcpy(datum, redak); // Kopiramo datum u varijablu

    novi = dodajRacun(lista, datum); // Dodajemo račun na listu prema datumu

    if (novi == NULL) { 
        fclose(dat); 
        return 0; 
    }

    while (fgets(redak, sizeof(redak), dat) != NULL) { 
        trim(redak); 

        if (strlen(redak) == 0) continue; 

        if (sscanf(redak, " %99[^,], %d, %lf", naziv, &kolicina, &cijena) != 3) { 
            printf("Neispravan redak u datoteci %s\n", ime); 
            continue; 
        }

        trim(naziv); 

        if (!dodajArtikl(&novi->artikli, naziv, kolicina, cijena)) { 
            fclose(dat); 
            return 0; 
        }
    }

    fclose(dat); 
    return 1; 
}

// Funkcija koja traži artikl i računa ukupnu potrošnju
int upit(Racun* lista, char* naziv, char* od, char* doDat, double* ukupno, int* kol) {
    int pronaden = 0; 

    *ukupno = 0; 
    *kol = 0; 

    while (lista != NULL) { 

        if (strcmp(lista->datum, od) >= 0 && strcmp(lista->datum, doDat) <= 0) { 

            Artikl* tek = lista->artikli; 

            while (tek != NULL) { 

                if (strcmp(tek->naziv, naziv) == 0) { 
                    *ukupno += tek->kolicina * tek->cijena; 
                    *kol += tek->kolicina; 
                    pronaden = 1;
                }

                tek = tek->next; 
            }
        }

        lista = lista->next; 
    }

    return pronaden; 
}

// Funkcija koja oslobađa svu zauzetu memoriju
int oslobodi(Racun** lista) {
    Racun* r; 
    Artikl* a; 

    while (*lista != NULL) { 
        r = *lista; 
        *lista = r->next; 

        while (r->artikli != NULL) { 
            a = r->artikli; 
            r->artikli = a->next; 
            free(a); 
        }

        free(r); 
    }

    return 1; 
}

// Glavni dio programa
int main() {
    FILE* dat; 
    Racun* lista = NULL; 
    char ime[100]; 
    char naziv[100]; 
    char od[11]; 
    char doDat[11]; 
    double ukupno; 
    int kol; 

    dat = fopen("racuni.txt", "r"); 

    if (dat == NULL) { 
        printf("Ne mogu otvoriti racuni.txt"); 
        return 1; 
    }

    while (fgets(ime, sizeof(ime), dat) != NULL) { 
        trim(ime); 

        if (strlen(ime) > 0) { 
            ucitajRacun(&lista, ime); 
        }
    }

    fclose(dat); 

    printf("Unesi naziv artikla: "); 
    fgets(naziv, sizeof(naziv), stdin); 
    trim(naziv); 

    printf("Unesi pocetni datum (YYYY-MM-DD): "); 
    scanf("%10s", od); 

    printf("Unesi zavrsni datum (YYYY-MM-DD): "); 
    scanf("%10s", doDat); 

    if (strcmp(od, doDat) > 0) { // Provjeravamo je li početni datum nakon završnog
        printf("Neispravno vremensko razdoblje!"); 
    }
    else if (upit(lista, naziv, od, doDat, &ukupno, &kol)) { // Tražimo artikl i računamo potrošnju
        printf("\nUkupna kolicina: %d", kol); 
        printf("\nUkupno potroseno: %.2f EUR\n", ukupno); 
    }
    else { 
        printf("\nArtikl nije pronaden u zadanom razdoblju."); 
    }

    oslobodi(&lista); 

    return 0; 
}

