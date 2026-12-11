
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

    // Şimdilik tahtanın doğru çalıştığına bakalım.
    printBoard(&Player1, &Player2);

    // Ayırdığımız belleği temizleyelim.
    free(Moves);
    free(Pokemons);

    return 0;
}
