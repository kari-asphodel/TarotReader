#pragma once
#include <string>
#include <vector>
#include "TarotCard.h"
class TarotDeck
{
public:
	TarotDeck();

	void DisplayDeck();
	void DisplayCard(int index) const;
	const TarotCard& GetCard(int index) const;
	const TarotCard& DrawCard()const;
	std::vector<int>DrawUniqueCards(int amount) const;

	int GetCardCount() const;
	bool IsLoaded() const;
private:
	std::vector<TarotCard> cards;
	std::vector<std::string> artworks;

	void LoadDeckFromFile(const std::string& fileName);
	bool LoadArtworkFromFile(const std::string& fileName);
	bool IsValidIndex(int index) const;
};

