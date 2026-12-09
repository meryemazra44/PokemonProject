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
