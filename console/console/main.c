#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "card.h"

CARD cards_pool[MAX_CARDS_POOL];
CARD deck[MAX_DECK];

int cards_count = MAX_CARDS_POOL;
int deck_count = 0;

void init_cards_pool(CARD cards[])
{
    int i;

    for (i = 0; i < 100; i++)
    {
        sprintf_s(cards[i].name,
            sizeof(cards[i].name),
            "Card_%d",
            i + 1);

        if (i < 5)
            cards[i].grade = 'S';
        else if (i < 20)
            cards[i].grade = 'A';
        else if (i < 50)
            cards[i].grade = 'B';
        else
            cards[i].grade = 'C';

        cards[i].level = rand() % 100 + 1;
        cards[i].hp = rand() % 500 + 100;
        cards[i].attack = rand() % 200 + 50;
        cards[i].defence = rand() % 200 + 50;
        cards[i].exp = rand() % 1000;
        cards[i].speed = rand() % 100 + 1;
    }
}

CARD draw_card(void)
{
    CARD card;
    int index;
    int i;

    index = rand() % cards_count;

    card = cards_pool[index];

    for (i = index; i < cards_count - 1; i++)
    {
        cards_pool[i] = cards_pool[i + 1];
    }

    cards_count--;

    return card;
}

void draw_cards(int count)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (cards_count <= 0)
        {
            printf("카드 풀이 비었습니다.\n");
            return;
        }

        if (deck_count >= MAX_DECK)
        {
            printf("덱 최대 보유량(10장) 초과\n");
            return;
        }

        deck[deck_count] = draw_card();

        printf("%s (%c) 획득\n",
            deck[deck_count].name,
            deck[deck_count].grade);

        deck_count++;
    }
}

void print_deck(void)
{
    int i;

    printf("\n===== 내 덱 =====\n");

    if (deck_count == 0)
    {
        printf("보유 카드 없음\n");
        return;
    }

    for (i = 0; i < deck_count; i++)
    {
        printf("%2d. %-10s Grade:%c\n",
            i + 1,
            deck[i].name,
            deck[i].grade);
    }
}

void delete_card(int index)
{
    int i;

    if (index < 0 || index >= deck_count)
    {
        printf("잘못된 번호입니다.\n");
        return;
    }

    printf("%s 삭제 완료\n", deck[index].name);

    for (i = index; i < deck_count - 1; i++)
    {
        deck[i] = deck[i + 1];
    }

    deck_count--;
}

void print_card_info(CARD card)
{
    printf("\n========== 카드 정보 ==========\n");
    printf("이름     : %s\n", card.name);
    printf("등급     : %c\n", card.grade);
    printf("레벨     : %d\n", card.level);
    printf("HP       : %d\n", card.hp);
    printf("공격력   : %d\n", card.attack);
    printf("방어력   : %d\n", card.defence);
    printf("경험치   : %d\n", card.exp);
    printf("속도     : %d\n", card.speed);
}

void print_statistics(void)
{
    printf("\n남은 카드 수 : %d\n", cards_count);
}

void show_menu(void)
{
    printf("\n");
    printf("================================\n");
    printf("1. 카드 뽑기\n");
    printf("2. 덱 확인\n");
    printf("3. 카드 삭제\n");
    printf("4. 카드 상세 보기\n");
    printf("5. 남은 카드 수 확인\n");
    printf("6. 종료\n");
    printf("================================\n");
}

int main(void)
{
    int menu;

    srand((unsigned int)time(NULL));

    init_cards_pool(cards_pool);

    draw_cards(15);

    while (1)
    {
        show_menu();

        printf("선택 : ");
        scanf_s("%d", &menu);

        switch (menu)
        {
        case 1:
        {
            int draw_menu;

            printf("1. 1장 뽑기\n");
            printf("2. 5장 뽑기\n");
            printf("3. 15장 뽑기\n");
            printf("선택 : ");

            scanf_s("%d", &draw_menu);

            if (draw_menu == 1)
                draw_cards(1);
            else if (draw_menu == 2)
                draw_cards(5);
            else if (draw_menu == 3)
                draw_cards(15);

            break;
        }

        case 2:
            print_deck();
            break;

        case 3:
        {
            int index;

            print_deck();

            printf("삭제할 카드 번호 : ");
            scanf_s("%d", &index);

            delete_card(index - 1);

            break;
        }

        case 4:
        {
            int index;

            print_deck();

            printf("상세보기 카드 번호 : ");
            scanf_s("%d", &index);

            if (index >= 1 && index <= deck_count)
                print_card_info(deck[index - 1]);

            break;
        }

        case 5:
            print_statistics();
            break;

        case 6:
            return 0;

        default:
            printf("잘못된 입력입니다.\n");
        }
    }
}