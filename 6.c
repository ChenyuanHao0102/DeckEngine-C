#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SUITS 4
#define RANKS 13
#define DECK_SIZE 52
#define PLAYERS 4
#define CARDS_PER_PLAYERS 13

typedef struct {
	int suit;
	int rank;
} Card;

const char* suitNames[] = { "Spades","Hearts","Diamonds","Clubs" };
const char* rankNames[] = { "3","4","5","6","7","8","9","10","J","Q","K","A","2" };

void printCard(Card c) {
	printf("%s %s", suitNames[c.suit], rankNames[c.rank]);
}

void initCard(Card deck[]) {
	int i = 0;
	for (int s = 0;s < SUITS;s++) {
		for (int r = 0;r < RANKS;r++) {
			deck[i].suit = s;
			deck[i].rank = r;
			i++;
		}
	}
}

void shuffDeck(Card deck[]) {
	srand((unsigned int)time(NULL));
	for (int i = DECK_SIZE - 1;i > 0;i--) {
		int j = rand() % (i + 1);
		Card temp = deck[i];
		deck[i] = deck[j];
		deck[j] = temp;
	}
}

void dealCards(Card deck[], Card players[PLAYERS][CARDS_PER_PLAYERS]) {
	int cardIndex = 0;
	for (int round = 0;round < CARDS_PER_PLAYERS;round++) {
		for (int p = 0;p < PLAYERS;p++) {
			players[p][round] = deck[cardIndex];
			cardIndex++;
		}
	}
}

int compareCards(Card c1, Card c2) {
	if (c1.rank > c2.rank) {
		return 1;
	}
	if (c1.rank < c2.rank) {
		return -1;
	}
	if (c1.suit < c2.suit) {
		return 1;
	}
	if (c1.suit > c2.suit) {
		return -1;
	}
	return 0;
}

void printPlayerHand(int playerNum, Card hand[]) {
	printf("Player %d's hand:\n", playerNum);
	for (int i = 0;i < CARDS_PER_PLAYERS;i++) {
		printCard(hand[i]);
		if (i < CARDS_PER_PLAYERS - 1) {
			printf(",");
		}
		printf("\n");
	}
	printf("\n");
}

int main() {
	Card deck[DECK_SIZE];
	Card players[PLAYERS][CARDS_PER_PLAYERS];
	initCard(deck);
	shuffDeck(deck);
	dealCards(deck, players);

	for (int i = 0;i < PLAYERS;i++) {
		printPlayerHand(i + 1, players[i]);
	}

	printf("\n--- Card Comparison Test (3 is lowest, 2 is highest) ---\n");

	Card card2 = { 0, 12 }; 
	Card cardA = { 1, 11 }; 
	Card card3 = { 0, 0 };  

	printf("Comparison 1: ");
	printCard(card2);
	printf(" vs ");
	printCard(cardA);
	if (compareCards(card2, cardA) > 0) {
		printf(" -> First card is larger (Correct, 2 > A)\n");
	}
	else {
		printf(" -> Second card is larger\n");
	}

	printf("Comparison 2: ");
	printCard(cardA);
	printf(" vs ");
	printCard(card3);
	if (compareCards(cardA, card3) > 0) {
		printf(" -> First card is larger (Correct, A > 3)\n");
	}
	else {
		printf(" -> Second card is larger\n");
	}
	system("pause");
	return 0;
}