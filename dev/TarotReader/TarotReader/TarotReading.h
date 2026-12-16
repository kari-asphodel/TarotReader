#pragma once
#include <string>
#include <vector>
#include "TarotDeck.h"
#include "ReadingRecord.h"

class TarotReading
{
public:
	TarotReading(TarotDeck& deck);
	void OneCardReading();
	void ThreeCardReading();
	void DisplayHistory() const;
	void SaveHistory(const std::string& fileName);
	void LoadHistory(const std::string& fileName);
private:
	TarotDeck& deck;
	std::vector<ReadingRecord> history;
	bool DetermineOrientation()const;
	void DisplayThreeCardSpread(const TarotCard& past, bool pastReversed, const TarotCard& present, bool presentReversed, const TarotCard& future, bool futureReversed) const; 
	void DisplayMeaning(const std::string& position, const TarotCard& card, bool isReversed) const;
	std::string GetCurrentDate() const;
};

