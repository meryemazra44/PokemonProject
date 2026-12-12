#include <stdio.h>
#include <stdlib.h> 
#include <string.h> // strcmp strcat strlen için

#include "functions.h" // prototipler ve structlar burda

typedef struct { // oyuncu bu tur ne yapıcak onu tutuyo
    int action; // 1 saldır 2 değiştir 3 yürü
    int index; // saldırıda hamle no, değiştirmede pokemon no
    Position target; // yürürse gidiceği yer
} Choice;


// hasarı hesaplayıp rakibin canından düşüyo kaç hasar verdiyse onu döndürüyo
int applyDamage(Pokemon *attacker, Pokemon *defender, Move *move) {
    float atk = attacker->attack; // önce fiziksel varsaydım
    float def = defender->defense;

    if (move->category == SPECIAL) { // özel hamleyse sp olanları kullan
        atk = attacker->spAtk;
        def = defender->spDef;
    }

    if (def <= 0) { // sıfıra bölmesin diye
        return 0;
    }

    float effect = 1.0f; // başta etkisiz yani 1

    // rakibin iki tipine karşı çarpanları burdan çarpıyorum
    for (int i = 0; i < EFFECT_COUNT; i++) {
        if (strcmp(move->type.effects[i].defName, defender->types[0].name) == 0) { // ilk tip
            effect = effect * move->type.effects[i].multiplier;
        }
        if (strcmp(move->type.effects[i].defName, defender->types[1].name) == 0) { // ikinci tip
            effect = effect * move->type.effects[i].multiplier;
        }
    }

    // kendi tipinden hamleyse 1.5 stab
    if (strcmp(move->type.name, attacker->types[0].name) == 0 ||
        strcmp(move->type.name, attacker->types[1].name) == 0) {
        effect = effect * 1.5f;
    }

    int damage = (int)(move->power * (atk / def) * effect); // formül, küsuratı attım

    if (damage < 0) { // eksi olmasın
        damage = 0;
    }
    if (damage > defender->currentHP) { // canından fazla gitmesin
        damage = defender->currentHP;
    }

    defender->currentHP = defender->currentHP - damage; // candan düş
    return damage;
}

int nextAlivePokemon(Player *player) { // bayılınca sıradaki canlıyı sahaya çıkar yoksa 0
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) { // 6sına da bak
        if (player->Pokemons[i].currentHP > 0) { // ilk canlıyı bulunca
            player->currentIndex = i +1; // sahaya bu geçti
            return 1;
        }
    }
    return 0; // hepsi bayılmış
}

int hasAlivePokemon(Player *player) { // canlı pokemonu kaldı mı
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
        if (player->Pokemons[i].currentHP > 0) { // biri bile canlıysa yeter
            return 1;
        }
    }
    return 0; // kimse kalmadı oyun biter
}


static int readNumber(int min, int max) { // doğru sayı girene kadar sor
    int number;

    while (1) { // doğru girene kadar dönüyo
        int result = scanf("%d", &number); // sayı okuduysa 1 döner

        if (result == EOF) { // ctrl+d basarsa çık
            exit(1);
        }
        if (result == 1 && number >= min && number <= max) { // aralıktaysa tamam
            return number;
        }

        // harf girerse satırı temizle yoksa sonsuz döngü
        int c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        printf("Invalid, enter a number between %d and %d: ", min, max);
    }
}


// oyuncuya bu tur ne yapcağını soruyo, cevabı secime yazıyo
static void askChoice(Player *me, Player *enemy, Choice *choice) {
    Pokemon *current = &me->Pokemons[me->currentIndex - 1]; // sahadaki pokemon

    // değiştirilebilecek kaç pokemon var say
    int count = 0;
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
        if (i != me->currentIndex - 1 && me->Pokemons[i].currentHP > 0) { // sahada değil ve canlı
            count++;
        }
    }

    printf("\n%s (%s) what will you do? 1 Attack  2 Switch  3 Walk: ", me->name, current->name);
    choice->action = readNumber(1, 3);

    while (choice->action == 2 && count == 0) { // değişcek kimse yoksa tekrar sor
        printf("No other pokemon to switch, choose again: ");
        choice->action = readNumber(1, 3);
    }

    if (choice->action == 1) { // saldırı, hamleleri göster
        for (int i = 0; i < MOVE_PER_POKEMON; i++) {
            printf("  %d) %s (power %.0f, range %d)\n", i + 1, current->moves[i].name,
                   current->moves[i].power, current->moves[i].range);
        }
        printf("Choose a move: ");
        choice->index = readNumber(1, MOVE_PER_POKEMON) - 1; // dizi 0dan başlıyo
    }
    else if (choice->action == 2) { // değiştirme, takımı göster
        // bayılmış pokemonlar listede gözükmesin
               for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
            if (me->Pokemons[i].currentHP > 0) { // sadece canlıları göster
                printf("  %d) %s HP %d/%d\n", i + 1, me->Pokemons[i].name,
                       me->Pokemons[i].currentHP, me->Pokemons[i].maxHP);
            
        }
        }
        printf("Choose a pokemon: ");
        int k = readNumber(1, POKEMON_PER_PLAYER) - 1; // yine 1 çıkardım
        while (k == me->currentIndex - 1|| me->Pokemons[k].currentHP <= 0) { // sahadaki ve bayılmış olmaz
            printf("You can't choose this pokemon, choose another: ");
            k = readNumber(1, POKEMON_PER_PLAYER) - 1;
        }
        choice->index = k; // seçtiğini kaydet
      
}
     else{ // yürü
        while (1) {
            printf("Target cell x y (0-9): ");
            choice->target.x = readNumber(0, BOARD_SIZE - 1); // sütun
            choice->target.y = readNumber(0, BOARD_SIZE - 1); // satır

            int distance = calculateDistance(me->position, choice->target); // kaç adım
            int enemyCell = (choice->target.x == enemy->position.x && choice->target.y == enemy->position.y); // rakibin yeriyse 1

            if (distance >= 1 && distance <= 3 && enemyCell == 0) { // 1-3 adım, rakibin yeri olmaz
                break;
            }
            printf("Not allowed: move 1-3 steps and not onto the enemy cell.\n");
        }
    }
}


static void addSummary(char summary[], char text[]) { // ekrana yaz özete de ekle
    printf("%s\n", text);

    if (strlen(summary) + strlen(text) + 3 < SUMMARY_LEN) { // 200ü geçerse taşar eklemiyorum
        if (strlen(summary) > 0) { // önceden bişey yazılıysa araya ; koy
            strcat(summary, "; ");
        }
        strcat(summary, text); // sona ekle
    }
}

// yürüme işi, hücre boşsa oraya taşıyo
static void doWalk(Player *me, Player *enemy, Choice *choice, char summary[]) {
    char text[100]; // ne olduğunu burda tutuyorum

    if (choice->target.x == enemy->position.x && choice->target.y == enemy->position.y) { // rakip önce oraya geldiyse
        sprintf(text, "%s could not move, cell is taken", me->name);
    } else {
        me->position = choice->target; // yeni yere geçti
        sprintf(text, "%s moved to (%d,%d)", me->name, me->position.x, me->position.y);
    }
    addSummary(summary, text);
}

// saldırı işi, basta sahada olan bayıldıysa saldıramaz
static void doAttack(Player *me, Player *enemy, Choice *choice, int startIndex, char summary[]) {
    char text[150];
    Pokemon *mine = &me->Pokemons[startIndex]; // saldıran
    Pokemon *target = &enemy->Pokemons[enemy->currentIndex - 1]; // yiyen
    Move *move = &mine->moves[choice->index]; // seçilen hamle

    if (me->currentIndex - 1 != startIndex || mine->currentHP <= 0) { // bu tur bayıldıysa
        sprintf(text, "%s fainted and could not attack", mine->name);
        addSummary(summary, text);
        return;
    }

    int distance = calculateDistance(me->position, enemy->position); // aradaki mesafe
    if (distance > move->range) { // menzil dışındaysa boşa gitti
        sprintf(text, "%s is out of range (distance %d, range %d)", move->name, distance, move->range);
        addSummary(summary, text);
        return;
    }

    int damage = applyDamage(mine, target, move); // vur
    sprintf(text, "%s used %s (%d damage)", mine->name, move->name, damage);

    if (target->currentHP == 0) { // bayıldı yenisi gelsin
        strcat(text, " - target fainted");
        nextAlivePokemon(enemy);
    }
    addSummary(summary, text);
}

void playRound(Player *p1, Player *p2, RoundLog *log, int roundNumber) { // sıra değiştir yürü saldır
    Choice c1; // 1. oyuncunun seçimi
    Choice c2; // 2. oyuncunun
    char text[100];

    log->roundNumber = roundNumber; // kaçıncı tur
    strcpy(log->summary, ""); // özet başta boş

    printf("\n===== ROUND %d =====\n", roundNumber);
    printBoard(p1, p2); // tahtayı göster

    askChoice(p1, p2, &c1); // önce ikisi de seçiyo sonra oynanıyo
    askChoice(p2, p1, &c2);

    printf("\n--- Round %d results ---\n", roundNumber);

    // değiştirmeler en önce
    if (c1.action == 2) {
        p1->currentIndex  = c1.index + 1;
        sprintf(text, "%s switched to %s", p1->name, p1->Pokemons[c1.index].name);
        addSummary(log->summary, text);
    }
    if (c2.action == 2) {
        p2->currentIndex  = c2.index + 1;
        sprintf(text, "%s switched to %s", p2->name, p2->Pokemons[c2.index].name);
        addSummary(log->summary, text);
    }

    int start1 = p1->currentIndex - 1; // saldırıdan önce kim sahadaydı
    int start2 = p2->currentIndex - 1;

    // hızlı olan önce, eşitse p1
    Player *first = p1; // önce p1 varsaydım
    Player *second = p2;
    Choice *firstChoice = &c1;
    Choice *secondChoice = &c2;
    int firstStart = start1;
    int secondStart = start2;

    if (p2->Pokemons[start2].speed > p1->Pokemons[start1].speed) { // p2 hızlıysa yer değiştir
        first = p2;
        second = p1;
        firstChoice = &c2;
        secondChoice = &c1;
        firstStart = start2;
        secondStart = start1;
    }

    if (firstChoice->action == 3) { // önce yürümeler
        doWalk(first, second, firstChoice, log->summary);
    }
    if (secondChoice->action == 3) {
        doWalk(second, first, secondChoice, log->summary);
    }
    if (firstChoice->action == 1) { // sonra saldırılar
        doAttack(first, second, firstChoice, firstStart, log->summary);
    }
    if (secondChoice->action == 1) {
        doAttack(second, first, secondChoice, secondStart, log->summary);
    }

    if (strlen(log->summary) == 0) { // kimse bişey yapmadıysa
        strcpy(log->summary, "Nothing happened");
    }
}
