#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"
#include <time.h>

// Yazı olarak gelen tipi  types dizisinde bulup adresini verir 
static const Type *findType(const Type types[], const char *name) {
    for (int i = 0; i < TYPE_COUNT; i++) {
        if (strcmp(types[i].name, name) == 0) {
            return &types[i];   // bulundu
        }
    }
    return NULL;                // bulunamadı
}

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


/* 
initializeMoves moves dosyasındaki tüm hamleleri hazfızaya yüklemek için 
hamle sayısını sabit yazmıcam dosyadaki satırları
 sayıp o kadar mallocla istiyeceğim

*/
// moves.txtdeki bütün hamleleri malloc ile ayrılan diziye yükler 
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

        // tip yazısını gerçek type bilgisine çevir 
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
  // pokemon.txtdeki tüm pokemonları yükler her birine rastgele 4 farklı hamle verir
void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Move moves[], int moveCount, Type types[]) {
    FILE *f = fopen("pokemon.txt", "r");
    if (f == NULL) {
        printf("pokemon.txt acilamadi\n");
        exit(1);
    }

    // satırları say
    char line[200];
    int count = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
        count++;
    }
    *pokemonCount = count;

    // o kadar yer ayır
    *pokemons = malloc(count * sizeof(Pokemon));
    if (*pokemons == NULL) {
        printf("Bellek ayrilamadi\n");
        fclose(f);
        exit(1);
    }

    // ikinci tipi olmayanlar için None tipi etkisi hep 1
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

        fscanf(f, "%s %s %s %d %d %d %d %d %d",
               (*pokemons)[i].name, type1, type2,
               &(*pokemons)[i].maxHP, &(*pokemons)[i].attack,
               &(*pokemons)[i].defense, &(*pokemons)[i].spAtk,
               &(*pokemons)[i].spDef, &(*pokemons)[i].speed);

        // can başta dolu
        (*pokemons)[i].currentHP = (*pokemons)[i].maxHP;

        // tipler
        (*pokemons)[i].types[0] = *findType(types, type1);
        if (strcmp(type2, "-") == 0) {
            (*pokemons)[i].types[1] = none;
        } else {
            (*pokemons)[i].types[1] = *findType(types, type2);
        }

        // 4 farklı rastgele hamle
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

// bir oyuncuyu kurar adı rastgele 6 farklı pokemon yeri
    void setupPlayer(Player *player, const char *name, Pokemon pokemons[],
    int pokemonCount, int x, int y) {
        // oyuncunun adını kopyala
    strcpy(player->name, name);
// 6 farklı rastgele pokemon seç
    int secilen[POKEMON_PER_PLAYER];
    int sayac = 0;
    // 6 tane seçilene kadar devam et
while (sayac < POKEMON_PER_PLAYER) {
    int r = rand() % pokemonCount;
    int ayniVar = 0;
      // aynısı var mı diye bak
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
    player->currentIndex = 0; //başta  ilk pokemon sahada 
    player->position.x = x; //sutun
    player->position.y = y; //satır

    }
    // önce dosyaları yükle sonra iki oyuncuyu ile kur
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *p1, Player *p2){
                    //rastgele sayılar her geliştirmede farklı olsun
    srand((unsigned int)time(NULL));   

    initializeTypes(types);
    initializeMoves(moves, moveCount, types);
    initializePokemons(pokemons, pokemonCount, *moves, *moveCount, types);
// ad 6 pokemon ve başlangıç yerleri
    setupPlayer(p1, "meryem", *pokemons, *pokemonCount, 0, 4);
    setupPlayer(p2, "azra", *pokemons, *pokemonCount, 9, 4);
}


// iki yerin arasındaki mesafeyi verir çapraz yok sadece yatay dikey adım
// mesafe = |x1 - x2| + |y1 - y2|
int calculateDistance(Position a, Position b) {
    int dx = a.x - b.x;   // yatay fark
    int dy = a.y - b.y;   // dikey fark

    // fark eksi çıktıysa artıya çevir mutlak değer
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }

    return dx + dy;
}

// tahtayı ve iki oyuncunun durumunu ekrana yazar
void printBoard(Player *p1, Player *p2) {
    // üst satır sütun numaraları
    printf("       0 1 2 3 4 5 6 7 8 9\n");

    // y = satır x = sütun
    for (int y = 0; y < BOARD_SIZE; y++) {
        printf(" %d     ", y);   // satır numarası

        for (int x = 0; x < BOARD_SIZE; x++) {
            if (p1->position.x == x && p1->position.y == y) {
                printf("1 ");           // oyuncu 1 burada
            } else if (p2->position.x == x && p2->position.y == y) {
                printf("2 ");           // oyuncu 2 burada
            } else {
                printf(". ");           // boş hücre
            }
        }
        printf("\n");   // satır bitti alt satıra geç
    }

    // şu an sahada olan pokemonlar
    Pokemon *c1 = &p1->Pokemons[p1->currentIndex];
    Pokemon *c2 = &p2->Pokemons[p2->currentIndex];

    printf("\n");
    printf("1: %-16s HP %d/%d    (%d,%d)\n", c1->name, c1->currentHP,
           c1->maxHP, p1->position.x, p1->position.y);
    printf("2: %-16s HP %d/%d    (%d,%d)\n", c2->name, c2->currentHP,
           c2->maxHP, p2->position.x, p2->position.y);
    printf("Distance: %d\n", calculateDistance(p1->position, p2->position));
}


// deneme sil unutma
int main(void) {
    Type Types[TYPE_COUNT];
    Move *Moves = NULL;
    int moveCount = 0;
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;
    Player Player1, Player2;

    initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount,
               &Player1, &Player2);

    printBoard(&Player1, &Player2);

    free(Moves);
    free(Pokemons);
    return 0;
}