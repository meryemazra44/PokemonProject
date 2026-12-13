
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "functions.h"

// İsmi verilen türü bulup adresini döndürüyoruz.
static const Type *findType(const Type types[], const char *name) {
    for (int i = 0; i < TYPE_COUNT; i++) {
        if (strcmp(types[i].name, name) == 0) {
            return &types[i];
        }
    }

    // Bulamazsak NULL dönecek.
    return NULL;
}

// Türlerin birbirine karşı etkilerini dosyadan okuyoruz.
void initializeTypes(Type types[]) {
    FILE *f = fopen("types.txt", "r");

    if (f == NULL) {
        printf("Dosya acilamadi\n");
        exit(1);
    }

    for (int i = 0; i < TYPE_COUNT; i++) {
        fscanf(f, "%34s", types[i].name);

        // Her türün diğer türlere karşı etkisini alıyoruz.
        for (int j = 0; j < TYPE_COUNT; j++) {
            fscanf(f, "%34s %f",
                   types[i].effects[j].defName,
                   &types[i].effects[j].multiplier);

            strcpy(types[i].effects[j].atkName, types[i].name);
        }

        // İkinci tipi olmayan Pokémonlar için None ekliyoruz.
        strcpy(types[i].effects[TYPE_COUNT].atkName, types[i].name);
        strcpy(types[i].effects[TYPE_COUNT].defName, "None");
        types[i].effects[TYPE_COUNT].multiplier = 1;
    }

    fclose(f);
}

// moves.txt içindeki hamleleri belleğe yüklüyoruz.
void initializeMoves(Move **moves, int *moveCount, Type types[]) {
    FILE *f = fopen("moves.txt", "r");

    if (f == NULL) {
        printf("moves.txt acilamadi\n");
        exit(1);
    }

    // Önce dosyada kaç satır var bir sayalım.
    char line[200];
    int count = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        count++;
    }

    *moveCount = count;

    // Bulduğumuz hamle sayısı kadar yer ayırıyoruz.
    *moves = malloc(count * sizeof(Move));

    if (*moves == NULL) {
        printf("Bellek ayrilamadi\n");
        fclose(f);
        exit(1);
    }

    // Dosyanın sonuna gelmiştik, tekrar başa dönelim.
    rewind(f);

    for (int i = 0; i < count; i++) {
        char typeName[NAME_LEN];
        char catName[NAME_LEN];

        fscanf(f, "%34s %34s %34s %f",
               (*moves)[i].name, typeName, catName,
               &(*moves)[i].power);

        // Dosyadaki tür adını gerçek Type bilgisine çeviriyoruz.
        const Type *t = findType(types, typeName);

        if (t == NULL) {
            printf("Bilinmeyen tip: %s\n", typeName);
            fclose(f);
            free(*moves);
            *moves = NULL;
            exit(1);
        }

        (*moves)[i].type = *t;

        // Hamlenin kategorisine göre menzilini belirliyoruz.
        if (strcmp(catName, "Physical") == 0) {
            (*moves)[i].category = PHYSICAL;
            (*moves)[i].range = 2;
        } else if (strcmp(catName, "Special") == 0) {
            (*moves)[i].category = SPECIAL;
            (*moves)[i].range = 4;
        } else {
            printf("Bilinmeyen hamle kategorisi: %s\n", catName);
            fclose(f);
            free(*moves);
            *moves = NULL;
            exit(1);
        }
    }

    fclose(f);
}

// Pokémonları dosyadan okuyup her birine 4 farklı hamle veriyoruz.
void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Move moves[], int moveCount, Type types[]) {
    FILE *f = fopen("pokemon.txt", "r");

    if (f == NULL) {
        printf("pokemon.txt acilamadi\n");
        exit(1);
    }

    // Önce Pokémon sayısını bulalım.
    char line[200];
    int count = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        count++;
    }

    *pokemonCount = count;

    // Her Pokémon için bellekte yer ayırıyoruz.
    *pokemons = malloc(count * sizeof(Pokemon));

    if (*pokemons == NULL) {
        printf("Bellek ayrilamadi\n");
        fclose(f);
        exit(1);
    }

    // İkinci tipi olmayan Pokémonlar için None türü hazırlıyoruz.
    Type none;
    strcpy(none.name, "None");

    for (int j = 0; j < EFFECT_COUNT; j++) {
        strcpy(none.effects[j].atkName, "None");
        strcpy(none.effects[j].defName, types[0].effects[j].defName);
        none.effects[j].multiplier = 1;
    }

    rewind(f);

    for (int i = 0; i < count; i++) {
        char type1[NAME_LEN];
        char type2[NAME_LEN];

        fscanf(f, "%34s %34s %34s %d %d %d %d %d %d",
               (*pokemons)[i].name, type1, type2,
               &(*pokemons)[i].maxHP, &(*pokemons)[i].attack,
               &(*pokemons)[i].defense, &(*pokemons)[i].spAtk,
               &(*pokemons)[i].spDef, &(*pokemons)[i].speed);

        // Pokémonun canı başlangıçta tamamen dolu.
        (*pokemons)[i].currentHP = (*pokemons)[i].maxHP;

        // İlk türünü bulup Pokémonun içine kopyalıyoruz.
        const Type *t1 = findType(types, type1);

        if (t1 == NULL) {
            printf("Bilinmeyen Pokemon tipi: %s\n", type1);
            fclose(f);
            free(*pokemons);
            *pokemons = NULL;
            exit(1);
        }

        (*pokemons)[i].types[0] = *t1;

        // İkinci türü yoksa None kullanıyoruz.
        if (strcmp(type2, "-") == 0) {
            (*pokemons)[i].types[1] = none;
        } else {
            const Type *t2 = findType(types, type2);

            if (t2 == NULL) {
                printf("Bilinmeyen Pokemon tipi: %s\n", type2);
                fclose(f);
                free(*pokemons);
                *pokemons = NULL;
                exit(1);
            }

            (*pokemons)[i].types[1] = *t2;
        }

        // Her Pokémona birbirinden farklı 4 hamle seçiyoruz.
        int secilen[MOVE_PER_POKEMON];
        int sayac = 0;

        while (sayac < MOVE_PER_POKEMON) {
            int r = rand() % moveCount;
            int ayniVar = 0;

            for (int k = 0; k < sayac; k++) {
                if (secilen[k] == r) {
                    ayniVar = 1;
                }
            }

            if (ayniVar == 0) {
                secilen[sayac] = r;
                (*pokemons)[i].moves[sayac] = moves[r];
                sayac++;
            }
        }
    }

    fclose(f);
}

// Oyuncunun adını, Pokémonlarını ve başlangıç konumunu ayarlıyoruz.
void setupPlayer(Player *player, const char *name, Pokemon pokemons[],
                 int pokemonCount, int x, int y) {

    strcpy(player->name, name);

    // Oyuncuya 6 farklı Pokémon seçiyoruz.
    int secilen[POKEMON_PER_PLAYER];
    int sayac = 0;

    while (sayac < POKEMON_PER_PLAYER) {
        int r = rand() % pokemonCount;
        int ayniVar = 0;

        // Seçtiğimiz Pokémon daha önce gelmiş mi diye bakıyoruz.
        for (int k = 0; k < sayac; k++) {
            if (secilen[k] == r) {
                ayniVar = 1;
            }
        }

        if (ayniVar == 0) {
            secilen[sayac] = r;
            player->Pokemons[sayac] = pokemons[r];
            sayac++;
        }
    }

 
    player->currentIndex = 1;

    player->position.x = x;
    player->position.y = y;
}

// Dosyaları yükleyip iki oyuncuyu da hazırlıyoruz.
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *p1, Player *p2) {

    // Her çalıştırmada rastgele seçimler değişsin.
    srand((unsigned int)time(NULL));

    initializeTypes(types);
    initializeMoves(moves, moveCount, types);
    initializePokemons(pokemons, pokemonCount,
                       *moves, *moveCount, types);

    // Oyuncuların isimlerini ve başlangıç yerlerini belirliyoruz.
    setupPlayer(p1, "meryem", *pokemons, *pokemonCount, 0, 4);
    setupPlayer(p2, "azra", *pokemons, *pokemonCount, 9, 4);
}
// malloc ile alınan iki diziyi geri veriyoruz.
void freeMemory(Move *moves, Pokemon *pokemons) {
    free(moves);
    free(pokemons);
}