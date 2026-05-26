#pragma once
#include <iostream>
#include <windows.h> // Добавлено для управления цветом консоли

using namespace std;

int languageChoice = 1; // 1 - English, 2 - Ukrainian

enum GameOption
{
	STOPGAME,
	STARTNEWGAME,
	CHANGELANGUAGE,
	CHANGECOLOR // Новый пункт меню
};

enum ConsoleColor
{
	COLOR_DEFAULT = 7,
	COLOR_BLUE = 9,
	COLOR_GREEN = 10,
	COLOR_CYAN = 11,
	COLOR_RED = 12,
	COLOR_YELLOW = 14,
	COLOR_WHITE = 15
};

struct Card
{
	unsigned int value; // значение карты
	unsigned int suit; // масть
};

// Глобальные константы для отображения карт
const char SUITS[] = { 3, 4, 5, 6 };  // Масть
const char* VALUES[] = { "", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" }; // Значение карты

// Функция смены цвета текста
void setColor(int colorCode)
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, colorCode);
}

int showMenu(int langChoice)
{
	int gameOption = -1;
	if (langChoice == 2)
	{
		cout << "--- Ласкаво просимо в Blackjack! ---" << endl;
		cout << "1 - Почати нову гру" << endl;
		cout << "2 - Змінити мову" << endl;
		cout << "3 - Змінити колір тексту" << endl;
		cout << "0 - Вихід" << endl;
		cout << "Ваш вибір: ";
	}
	else
	{
		cout << "--- Welcome to Blackjack! ---" << endl;
		cout << "1 - Start New Game" << endl;
		cout << "2 - Change Language" << endl;
		cout << "3 - Change Text Color" << endl;
		cout << "0 - Exit" << endl;
		cout << "Your choice: ";
	}
	cin >> gameOption;
	return gameOption;
}

// Функция выбора цвета
void chooseColorMenu(int langChoice)
{
	if (langChoice == 2) {
		cout << "Оберіть колір:" << endl;
		cout << "1 - Стандартний" << endl;
		cout << "2 - Зелений" << endl;
		cout << "3 - Блакитний" << endl;
		cout << "4 - Жовтий" << endl;
		cout << "5 - Червоний" << endl;
		cout << ">> ";
	}
	else {
		cout << "Select color:" << endl;
		cout << "1 - Default" << endl;
		cout << "2 - Green" << endl;
		cout << "3 - Cyan" << endl;
		cout << "4 - Yellow" << endl;
		cout << "5 - Red" << endl;
		cout << ">> ";
	}

	int choice;
	cin >> choice;

	switch (choice) {
	case 1: setColor(COLOR_DEFAULT); break;
	case 2: setColor(COLOR_GREEN); break;
	case 3: setColor(COLOR_CYAN); break;
	case 4: setColor(COLOR_YELLOW); break;
	case 5: setColor(COLOR_RED); break;
	default: break;
	}
}

// \/\/\/\/\/ Отображение игры \/\/\/\/\/
void createTemplateCard(char card[7][13])
{
	const char templateCard[7][13] = {
		"+---------+",
		"|         |",
		"|         |",
		"|         |",
		"|         |",
		"|         |",
		"+---------+"
	};

	for (int i = 0; i < 7; i++)
	{
		for (int j = 0; j < 13; j++)
		{
			card[i][j] = templateCard[i][j];
		}
	}
}

void buildCard(char card[7][13], const Card& c, bool hiddenCard)
{
	char suitChar = SUITS[c.suit];
	const char* valueStr = VALUES[c.value];

	if (hiddenCard)
	{
		card[3][5] = '?';
	}
	else if (strlen(valueStr) == 2)
	{
		card[1][1] = valueStr[0];
		card[1][2] = valueStr[1];
		card[5][8] = valueStr[0];
		card[5][9] = valueStr[1];
		card[3][5] = suitChar;
	}
	else
	{
		card[1][1] = valueStr[0];
		card[5][9] = valueStr[0];
		card[3][5] = suitChar;
	}
}

void printHand(const Card hand[], int handSize, bool hideCard)
{
	char card[7][13];
	for (int row = 0; row < 7; row++)
	{
		for (int i = 0; i < handSize; i++)
		{
			createTemplateCard(card);
			if (i == 1 && hideCard)
			{
				buildCard(card, hand[i], true);
			}
			else
			{
				buildCard(card, hand[i], false);
			}
			cout << card[row] << " ";
		}
		cout << endl;
	}
}

void createDeck(Card deck[], int DECKSIZE)
{
	for (int i = 0; i < DECKSIZE; i++)
	{
		deck[i].value = (i % 13) + 1;
		deck[i].suit = i / 13;
	}
}

void mixDeck(Card deck[])
{
	for (int i = 0; i < 52; i++)
	{
		int j = rand() % 52;
		swap(deck[i], deck[j]);
	}
}

void hit(Card hand[], Card deck[], int& handSize, int& deckIndex)
{
	hand[handSize] = deck[deckIndex];
	handSize++;
	deckIndex++;
}

void countScore(const Card hand[], int handSize, int& score)
{
	score = 0;
	int aceCount = 0;
	for (int i = 0; i < handSize; i++)
	{
		if (hand[i].value >= 10)
			score += 10;
		else if (hand[i].value == 1)
		{
			score += 11;
			aceCount++;
		}
		else
			score += hand[i].value;
	}
	while (score > 21 && aceCount > 0)
	{
		score -= 10;
		aceCount--;
	}
}

void dealerPlay(Card dealerHand[], int& dealerHandSize, Card deck[], int& deckIndex)
{
	while (true)
	{
		int dealerScore;
		countScore(dealerHand, dealerHandSize, dealerScore);
		if (dealerScore >= 17)
			break;

		hit(dealerHand, deck, dealerHandSize, deckIndex);
	}
}

void playerTurn(Card playerHand[], int& playerHandSize, Card deck[], int& deckIndex, int languagechoice)
{
	while (true)
	{
		int playerScore;
		countScore(playerHand, playerHandSize, playerScore);

		if (languagechoice == 2) {
			cout << "Карт у колодi залишилось: " << (52 - deckIndex) << endl;
			cout << "Рахунок: " << playerScore << endl;
		}
		else {
			cout << "Cards left in deck: " << (52 - deckIndex) << endl;
			cout << "Score: " << playerScore << endl;
		}

		if (playerScore > 21)
		{
			if (languagechoice == 2) {
				cout << "Ви програли!\n";
			}
			else {
				cout << "You Lose!\n";
			}
			break;
		}

		if (languagechoice == 2) {
			cout << "Взяти карту чи залишити? (1 - Взяти, 0 - Залишити): ";
		}
		else {
			cout << "Hit Or Stand? (1 - Hit, 0 - Stand): ";
		}

		int choice;
		cin >> choice;
		if (choice == 1)
		{
			hit(playerHand, deck, playerHandSize, deckIndex);
			printHand(playerHand, playerHandSize, false);
		}
		else
		{
			break;
		}
	}
}

void checkWinner(const Card playerHand[], int playerHandSize, const Card dealerHand[], int dealerHandSize, int languagechoice)
{
	int playerScore, dealerScore;
	countScore(playerHand, playerHandSize, playerScore);
	countScore(dealerHand, dealerHandSize, dealerScore);

	if (languagechoice == 2) {
		cout << "Рахунок гравця: " << playerScore << endl;
		cout << "Рахунок дилера: " << dealerScore << endl;

		if (playerScore > 21)
			cout << "Гравець перебрав! Дилер перемагає." << endl;
		else if (dealerScore > 21)
			cout << "Дилер перебрав! Гравець перемагає." << endl;
		else if (playerScore > dealerScore)
			cout << "Гравець перемагає!" << endl;
		else if (dealerScore > playerScore)
			cout << "Дилер перемагає!" << endl;
		else
			cout << "Нічия!" << endl;
	}
	else {
		cout << "Player's score: " << playerScore << endl;
		cout << "Dealer's score: " << dealerScore << endl;

		if (playerScore > 21)
			cout << "Player busts! Dealer wins." << endl;
		else if (dealerScore > 21)
			cout << "Dealer busts! Player wins." << endl;
		else if (playerScore > dealerScore)
			cout << "Player wins!" << endl;
		else if (dealerScore > playerScore)
			cout << "Dealer wins!" << endl;
		else
			cout << "It's a tie!" << endl;
	}
}

void startNewGame(Card deck[], int DECKSIZE, Card playerHand[], int& playerHandSize, Card dealerHand[], int& dealerHandSize, int& deckIndex)
{
	createDeck(deck, DECKSIZE);
	mixDeck(deck);
	deckIndex = 0;
	playerHandSize = 0;
	dealerHandSize = 0;

	hit(playerHand, deck, playerHandSize, deckIndex);
	hit(dealerHand, deck, dealerHandSize, deckIndex);
	hit(playerHand, deck, playerHandSize, deckIndex);
	hit(dealerHand, deck, dealerHandSize, deckIndex);
}

void playRound(Card deck[], int DECKSIZE, Card playerHand[], int& playerHandSize, Card dealerHand[], int& dealerHandSize, int& deckIndex)
{
	playerTurn(playerHand, playerHandSize, deck, deckIndex, languageChoice);
	if (playerHandSize > 0)
	{
		dealerPlay(dealerHand, dealerHandSize, deck, deckIndex);
		checkWinner(playerHand, playerHandSize, dealerHand, dealerHandSize, languageChoice);
	}
}

void runGame()
{
	const int DECKSIZE = 52;
	Card deck[DECKSIZE];
	int playerHandSize = 0;
	int dealerHandSize = 0;
	int deckIndex = 0;
	Card playerHand[DECKSIZE];
	Card dealerHand[DECKSIZE];
	int gameOption = -1;

	// Сбрасываем цвет на стандартный при запуске игры
	setColor(COLOR_DEFAULT);

	do
	{
		gameOption = showMenu(languageChoice);
		switch (gameOption)
		{
		case STARTNEWGAME:
			// Визуальная очистка консоли через сдвиг экрана пустыми строками
			for (int i = 0; i < 40; i++) {
				cout << endl;
			}

			startNewGame(deck, DECKSIZE, playerHand, playerHandSize, dealerHand, dealerHandSize, deckIndex);

			if (languageChoice == 2) {
				cout << endl << "Рука Дилера:" << endl;
				printHand(dealerHand, dealerHandSize, true);
				cout << endl << "Рука Гравця:" << endl;
				printHand(playerHand, playerHandSize, false);
			}
			else {
				cout << endl << "Dealer's Hand:" << endl;
				printHand(dealerHand, dealerHandSize, true);
				cout << endl << "Player's Hand:" << endl;
				printHand(playerHand, playerHandSize, false);
			}

			playRound(deck, DECKSIZE, playerHand, playerHandSize, dealerHand, dealerHandSize, deckIndex);
			break;

		case STOPGAME:
			if (languageChoice == 2) {
				cout << "Гру зупинено" << endl;
			}
			else {
				cout << "Game stopped" << endl;
			}
			// Возвращаем стандартный цвет консоли перед полным выходом из программы
			setColor(COLOR_DEFAULT);
			break;

		case CHANGELANGUAGE:
			cout << "Select language / Оберіть мову:" << endl;
			cout << "1 - English" << endl << "2 - Українська" << endl;
			cout << ">> ";
			cin >> languageChoice;
			break;

		case CHANGECOLOR:
			chooseColorMenu(languageChoice);
			break;

		default:
			if (languageChoice == 2) {
				cout << "Некоректний вибір. Спробуйте ще раз." << endl;
			}
			else {
				cout << "Invalid option. Please try again." << endl;
			}
			break;
		}
		cout << endl;
	} while (gameOption != STOPGAME);
}
