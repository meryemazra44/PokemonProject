#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

/* bu fonksiyon da types.txt dosyasındaki 18 tipin birbirine karşı etkilerini
 types dizisine yüklemek
   types[i] = i. tip  types[i].effects[j] = o tipin j. tipe karşı etkisi */


void initializeTypes(Type types[]) {
    FILE *f = fopen("types.txt", "r");// dosya okumak için aç
    if (f == NULL) {
        printf("Dosya acilamadi \n"); //dosya açılamazsa NULL döner, devam edersek program çöker
        exit(1);
    }

    for (int i = 0; i < TYPE_COUNT; i++) { // tipleri döndür
        fscanf(f, "%s", types[i].name); // tip adı al dizi olduğundan adreslemedim

        // yukardaki döngünün 18 savunan tipe karşı etkisi
        for (int j = 0; j < TYPE_COUNT; j++) {
           // her satırda savunan tipinin adı ve etkisi var çarpan float olduğu için & adresleme yaptım fscanf ile için yazdık
            fscanf(f, "%s %f", types[i].effects[j].defName, &types[i].effects[j].multiplier);
            strcpy(types[i].effects[j].atkName, types[i].name); //  strcpy ile kopyaladım
        }
       // ikinci tipi olmayan pokemon için etkiyi değiştirmez 
        strcpy(types[i].effects[TYPE_COUNT].atkName, types[i].name);
        strcpy(types[i].effects[TYPE_COUNT].defName, "None");
        types[i].effects[TYPE_COUNT].multiplier = 1;
    }

    fclose(f);
}
// deneme 
int main(void) {
    Type Types[TYPE_COUNT];
    initializeTypes(Types);

    printf("%s -> %s: %.1f\n", Types[1].name,
           Types[1].effects[2].defName, Types[1].effects[2].multiplier);
    return 0;
}

/* 
initializeMoves moves dosyasındaki tüm hamleleri hazfızaya yüklemek için 
hamle sayısını sabit yazmıcam dosyadaki satırları
 sayıp o kadar mallocla istiyeceğim

*/
// moves.txt'deki bütün hamleleri malloc ile ayrılan diziye yükler 
void initializeMoves(Move **moves, int *moveCount, Type types[]) {
    FILE *f = fopen("moves.txt", "r");
    if (f == NULL) {
        printf("moves.txt acilamadi\n");
        exit(1);
    }

    // Satırları say 
    char line[200];
    int count = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
        count++;
    }
    *moveCount = count;

    // Tam o kadar yer ayır null kontrolü yap 
    *moves = malloc(count * sizeof(Move));
    if (*moves == NULL) {
        printf("Bellek ayrilamadi \n");
        fclose(f);
        exit(1);
    }

    // sayarken sona geldik okumak için başa dön 
    rewind(f);

    for (int i = 0; i < count; i++) {
        char typeName[NAME_LEN];   // fire gibi tip yazısı 
        char catName[NAME_LEN];    // physical ya da special

        fscanf(f, "%s %s %s %f", (*moves)[i].name, typeName, catName,
               &(*moves)[i].power);

        // tip yazısını gerçek Type bilgisine çevir 
        const Type *t = findType(types, typeName);
        if (t == NULL) {
            printf("Bilinmeyen tip: %s\n", typeName);
            fclose(f);
            exit(1);
        }
        (*moves)[i].type = *t;

        // Kategori yazısını enuma çevir menzili ver 
        if (strcmp(catName, "Physical") == 0) {
            (*moves)[i].category = PHYSICAL;
            (*moves)[i].range = 2;
        } else {
            (*moves)[i].category = SPECIAL;
            (*moves)[i].range = 4;
        }
    }

    fclose(f);
}
   



