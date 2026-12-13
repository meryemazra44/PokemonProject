#include <stdlib.h>
#include "functions.h"

int main(void) {

    Type Types[TYPE_COUNT];

    Move *Moves = NULL;
    int moveCount = 0;

    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;

    Player Player1;
    Player Player2;

    // Önce oyunda kullanacağımız verileri hazırlıyoruz.
    initialize(Types, &Moves, &moveCount,
               &Pokemons, &pokemonCount,
               &Player1, &Player2);

    // Oyunu başlatıyoruz, biri kazanana kadar devam edecek.
    game(&Player1, &Player2);

    // Ayırdığımız belleği temizleyelim.
    freeMemory(Moves, Pokemons);

    return 0;
    }