#include <stdio.h>
#include <stdlib.h>
#include "functions.h"

// iki oyuncudan birinin canlı pokemonu kalmayana kadar tur oynatır
void game(Player *p1, Player *p2) {
    RoundLog *history = NULL;   // tur geçmişi, başta boş
    int roundCount = 0;

    while (hasAlivePokemon(p1) && hasAlivePokemon(p2)) {
        // her turdan önce diziyi 1 eleman büyüt
        RoundLog *tmp = realloc(history, (roundCount + 1) * sizeof(RoundLog));
        if (tmp == NULL) {
            printf("Memory allocation failed\n");
            free(history);          // eski dizi hâlâ duruyor, onu geri ver
            exit(1);
        }
        history = tmp;
        roundCount++;

        playRound(p1, p2, &history[roundCount - 1], roundCount);
    }

    printf("\n========== GAME OVER ==========\n");
    if (hasAlivePokemon(p1)) {
        printf("Winner: %s\n", p1->name);
    } else {
        printf("Winner: %s\n", p2->name);
    }

    printf("\n--- Battle history ---\n");
    for (int i = 0; i < roundCount; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);   // realloc ile alınanı geri ver
}