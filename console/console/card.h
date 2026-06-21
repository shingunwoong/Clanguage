#pragma once
#ifndef CARD_H
#define CARD_H

#define MAX_CARDS_POOL 100
#define MAX_DECK 10

typedef struct
{
    char name[30];
    char grade;
    int level;
    int hp;
    int attack;
    int defence;
    int exp;
    int speed;
} CARD;

extern CARD cards_pool[MAX_CARDS_POOL];
extern CARD deck[MAX_DECK];

extern int cards_count;
extern int deck_count;

void init_cards_pool(CARD cards[]);
CARD draw_card(void);
void draw_cards(int count);
void print_deck(void);
void delete_card(int index);
void print_card_info(CARD card);
void print_statistics(void);
void show_menu(void);

#endif