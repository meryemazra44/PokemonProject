#ifndef  POKEMON_H //tanımlı değilse aşağıyı oku karışıklık olmasın
#define POKEMON_H 



#define NAME_LEN 35 
#define TYPE_COUNT 18
#define EFFECT_COUNT 19 
#define MOVE_PER_POKEMON 4 
#define POKEMON_PER_PLAYER 6 
#define BOARD_SIZE 10
#define SUMMARY_LEN 200 


typedef enum {
    PHYSICAL,
    SPECIAL,
} Category;

typedef struct { 
    char atkName[NAME_LEN];
    char defName[NAME_LEN];
    float multiplier; 
} TypeEffect;


typedef struct { 
    char name[NAME_LEN]; 
    TypeEffect effects[EFFECT_COUNT]; 
} Type;

typedef struct {
    char name[NAME_LEN];
    Type type;
    Category category;
    float power;
    int range;
} Move;

typedef struct { 
    int x; 
    int y; 
} Position;


typedef struct { 
    char name[NAME_LEN];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[MOVE_PER_POKEMON];
} Pokemon;

typedef struct {
    char name[NAME_LEN];
    Pokemon Pokemons[POKEMON_PER_PLAYER];
    int currentIndex;
    Position position;
} Player;


typedef struct { 
    int roundNumber;
    char summary[SUMMARY_LEN];
} RoundLog;


#endif // bitirdim koşulu