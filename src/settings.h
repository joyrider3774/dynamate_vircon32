#ifndef SETTINGS_H
#define SETTINGS_H

#include "memcard.h"
#include "commonvars.h"
#include "levels.h"

// ===========================================================================
// The levels unlocked and the fewest moves each was done in, on the memory card when there is one: the
// Playdate version's dynamate.dat and high.dat
// ===========================================================================

int[MAXSTATICLEVELS] UnlockData;
int[MAXSTATICLEVELS] HighScores;

void LoadSettings()
{
	for (int i = 0; i < MAXSTATICLEVELS; i++)
	{
		UnlockData[i] = 0;
		HighScores[i] = 0;
	}
	UnlockData[0] = 1;
	if (!card_is_connected())
		return;
	if (!card_signature_matches(&GameSignature))
		return;
	card_read_data(&UnlockData, sizeof(game_signature), sizeof(UnlockData));
	card_read_data(&HighScores, sizeof(game_signature) + sizeof(UnlockData), sizeof(HighScores));
	UnlockData[0] = 1;
}

void SaveSettings()
{
	if (!card_is_connected())
		return;
	if (!card_is_empty() && !card_signature_matches(&GameSignature))
		return;
	card_write_signature(&GameSignature);
	card_write_data(&UnlockData, sizeof(game_signature), sizeof(UnlockData));
	card_write_data(&HighScores, sizeof(game_signature) + sizeof(UnlockData), sizeof(HighScores));
}

//the last level unlocked, where Play starts
int GetLastUnLocked()
{
	int n = 0;
	while ((n < MAXSTATICLEVELS) && (UnlockData[n] != 0))
		n++;
	return n - 1;
}

#endif
