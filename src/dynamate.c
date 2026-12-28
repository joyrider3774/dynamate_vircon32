// ===========================================================================
// Dynamate for Vircon32, ported from the Playdate (and GP2X) version by Willems Davy. The Dynamate
// engine and game idea are by Bjorn Kalzen and Jonas Norberg
// ===========================================================================

#include "video.h"
#include "time.h"
#include "string.h"
#include "misc.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "settings.h"
#include "levels.h"
#include "engine.h"
#include "screens.h"

void main()
{
	memset(&GameSignature, 0, sizeof(game_signature));
	strcpy(GameSignature, "DYNAMATE_V1");
	select_gamepad(0);
	SetupImages();
	SetupFonts();
	InitSound();
	LoadSettings();
	while (true)
	{
		if (inputDelay > 0)
			inputDelay--;
		if ((GameState == GSIntroInit) || (GameState == GSIntro))
			Intro();
		else if ((GameState == GSTitleScreenInit) || (GameState == GSTitleScreen))
			TitleScreen();
		else if ((GameState == GSCreditsInit) || (GameState == GSCredits))
			Credits();
		else if ((GameState == GSLevelSelectMenuInit) || (GameState == GSLevelSelectMenu))
			LevelSelectMenu();
		else if ((GameState == GSGameInit) || (GameState == GSGame) || (GameState == GSMovePieceIter))
			Game();
		else if ((GameState == GSWinMenuInit) || (GameState == GSWinMenu))
			WinMenu();
		else if ((GameState == GSDiedMenuInit) || (GameState == GSDiedMenu))
			DiedMenu();
		else if ((GameState == GSInGameMenuInit) || (GameState == GSInGameMenu))
			InGameMenu();
		DrawFade();
		DrawSideBars();
		end_frame();
	}
}
