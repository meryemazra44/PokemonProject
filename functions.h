
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "pokemon.h"

// Oyundaki türleri hazırladım
void initializeTypes(Type types[]);

// Hamleleri dosyadan okuyup hazırladım
void initializeMoves(Move **moves, int *moveCount,
                     Type types[]);

// Pokémonları dosyadan okuyup hazırladım
void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Move moves[], int moveCount, Type types[]);

// Oyuncuya rastgele 6 Pokémon seçtim
void setupPlayer(Player *player, const char *name,
                 Pokemon pokemons[], int pokemonCount,
                 int x, int y);

// Oyunun başında gereken her şeyi burada hazırlıyoruz
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *p1, Player *p2);

// İki konum arasındaki mesafeyi hesaplıyoruz
int calculateDistance(Position a, Position b);

// Oyun tahtasını ekrana yazdırıyoruz.
void printBoard(Player *p1, Player *p2);

int applyDamage(Pokemon *attacker, Pokemon *defender, Move *move);
int nextAlivePokemon(Player *player);
int hasAlivePokemon(Player *player);
void playRound(Player *p1, Player *p2, RoundLog *log, int roundNumber);
void game(Player *p1, Player *p2);
void freeMemory(Move *moves, Pokemon *pokemons);

#endif


