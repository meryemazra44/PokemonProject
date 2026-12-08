#ifndef  POKEMON_H //tanımlı değilse aşağıyı oku karışıklık olmasın
#define POKEMON_H 



#define NAME_LEN 35 // en uzun ismin harfinden çok olsun diye 35 yaptım 
#define TYPE_COUNT 18 
#define EFFECT_COUNT 19 // type sayısına none ekledim
#define MOVE_PER_POKEMON 4 // hamle sayısı
#define POKEMON_PER_PLAYER 6 // her oyuncunun 6 pokemonu var
#define BOARD_SIZE 10
#define SUMMARY_LEN 200 // max karakter sayısı

typedef enum { // saldırı tiplerini typedefle yazdım strucla uğraşmamak için ayrıca enumla sayı döndürmek daha rahat olur
    PHYSICAL,
    SPECIAL,
} Category;

typedef struct { // bir tipin savunana karşı çarpanı
    char atkName[NAME_LEN];
    char defName[NAME_LEN];
    float multiplier; // hasar çarpanını burdan 
} TypeEffect;


typedef struct { // tipin tüm savunma tiplerine karşı çarpanları
    char name[NAME_LEN]; // adını gir
    TypeEffect effects[EFFECT_COUNT]; 
} Type;

typedef struct {
    char name[NAME_LEN];
    Type type;
    Category category;
    float power;
    int range;
} Move;

typedef struct { // tahtadaki bir hücrenin yeri 
    int x; // sütun 
    int y; // satır
} Position;


typedef struct { // iki tip can güçler ve 4 hamle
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


typedef struct { // Bir turun kısa kaydı savaş geçmişi için
    int roundNumber;
    char summary[SUMMARY_LEN];
} RoundLog;


#endif // bitirdim koşulu