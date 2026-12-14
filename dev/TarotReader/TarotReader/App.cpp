#include "App.h"
#include "ConsoleColor.h"
#include "Input.h"
#include "TarotConstants.h"
#include "Sound.h"

#include <cstdlib>
#include <ctime>
#include <iostream>


App::App() : reading(deck)
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	if (deck.IsLoaded())
	{
		reading.LoadHistory("data/reading_history.txt");
	}
}
void App::Run()
{
	DisplayWelcome();
	Sound::Play(TarotConstants::WelcomeSound);
	int choice = 0;

	while (choice != TarotConstants::MenuMax)
	{
		if (!deck.IsLoaded())
		{
			ConsoleColor::Print("\nThe tarot deck could not be loaded.\n", ConsoleColor::Ink::Red);
			ConsoleColor::Print("\nThe program cannot continue.\n", ConsoleColor::Ink::Red);
			Input::WaitForEnter();
			return;
		}
		DisplayMenu();

		choice = Input::GetNumber("Choose your path: ", TarotConstants::MenuMin, TarotConstants::MenuMax);

		switch (choice)
		{
		case 1:
			reading.OneCardReading();
			break;
		case 2:
			reading.ThreeCardReading();
			break;
		case 3:
			BrowseCards();
			break;
		case 4:
			reading.DisplayHistory();
			break;
		case 5:
			DisplayAbout();
			break;
		case 6:
			std::cout << "\nThe cards have spoken. Until next time.\n";
			std::cout << std::flush;
			Sound::Play(TarotConstants::GoodbyeSound, false);
			break;
		default:
			ConsoleColor::Print("\nThe cards do not recognize that choice.\n", ConsoleColor::Ink::Red);
			break;
		}

		if (choice != TarotConstants::MenuMax)
		{
			//Sound::Loop(TarotConstants::AmbientSound);
			Input::WaitForEnter();
			ClearScreen();
			//Sound::Stop();
		}
	}
}

void App::DisplayMenu() const
{
	std::cout << "\n\n";
	ConsoleColor::Print("========================================\n", ConsoleColor::Ink::Purple);
	ConsoleColor::Print("          THE VEILED ARCANA\n", ConsoleColor::Ink::Purple);
	ConsoleColor::Print("          TAROT READER\n", ConsoleColor::Ink::Purple);
	ConsoleColor::Print("========================================\n", ConsoleColor::Ink::Purple);
	std::cout << "\n";
	ConsoleColor::Print("1. One-Card Reading\n", ConsoleColor::Ink::Cyan);
	ConsoleColor::Print("2. Three-Card Reading\n", ConsoleColor::Ink::Cyan);
	ConsoleColor::Print("3. Browse the Major Arcana\n", ConsoleColor::Ink::Cyan);
	ConsoleColor::Print("4. View History\n", ConsoleColor::Ink::Cyan);
	ConsoleColor::Print("5. About Tarot\n", ConsoleColor::Ink::Cyan);
	ConsoleColor::Print("6. Exit\n", ConsoleColor::Ink::Cyan);
	std::cout << "\n";
}

void App::BrowseCards()
{
	deck.DisplayDeck();
	int cardChoice = 0;
	std::cout << "\n";
	cardChoice = Input::GetNumber("\nEnter a card number (0-21): ", TarotConstants::FirstMajorArcana, TarotConstants::LastMajorArcana);
	if (cardChoice >= TarotConstants::FirstMajorArcana && cardChoice <= TarotConstants::LastMajorArcana)
	{
		deck.DisplayCard(cardChoice);
	}
	else
	{
		ConsoleColor::Print("\nThat card does not exist.\n", ConsoleColor::Ink::Red);
	}
}

void App::DisplayAbout() const
{
	std::cout << "\nABOUT THE MAJOR ARCANA\n";
	std::cout << "----------------------------------------\n";
	std::cout << "The Major Arcana contains 22 cards, numbered from 0 to 21. These cards often represent major themes, experiences, lessons, and transistions.\n";
}

void App::DisplayWelcome() const
{
	ConsoleColor::Print(R"(
              .       *       .
        *                       *
                 .-------.
                /         \
               |    *      |
               |           |
                \         /
                 '-------'
            *                 .
                 .       *

        THE VEILED ARCANA
           TAROT READER

)", ConsoleColor::Ink::Purple);
	ConsoleColor::Print("        The cards are waiting...\n\n", ConsoleColor::Ink::Cyan);
}

void App::ClearScreen() const
{
	std::system("cls");
}