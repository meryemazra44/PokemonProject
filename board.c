
#include <stdio.h>

#include "functions.h"

// İki konum arasındaki yatay ve dikey mesafeyi topluyoruz.
int calculateDistance(Position a, Position b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;

    // Fark negatifse pozitife çeviriyoruz.
    if (dx < 0) {
        dx = -dx;
    }

    if (dy < 0) {
        dy = -dy;
    }

    return dx + dy;
}

// Tahtayı ve oyuncuların mevcut durumunu ekrana yazdırıyoruz.
void printBoard(Player *p1, Player *p2) {

    // Üst tarafa sütun numaralarını yazalım.
    printf("       0 1 2 3 4 5 6 7 8 9\n");

    // Y satırı, X sütunu gösteriyor.
    for (int y = 0; y < BOARD_SIZE; y++) {
        printf(" %d     ", y);

        for (int x = 0; x < BOARD_SIZE; x++) {
            if (p1->position.x == x && p1->position.y == y) {
                printf("1 ");
            } else if (p2->position.x == x && p2->position.y == y) {
                printf("2 ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }

    // Şu an sahada olan Pokémonları alıyoruz.
    Pokemon *c1 = &p1->Pokemons[p1->currentIndex - 1];
    Pokemon *c2 = &p2->Pokemons[p2->currentIndex - 1];

    printf("\n");
    printf("1: %-16s HP %d/%d    (%d,%d)\n",
           c1->name, c1->currentHP, c1->maxHP,
           p1->position.x, p1->position.y);

    printf("2: %-16s HP %d/%d    (%d,%d)\n",
           c2->name, c2->currentHP, c2->maxHP,
           p2->position.x, p2->position.y);

    printf("Distance: %d\n",
           calculateDistance(p1->position, p2->position));
}
