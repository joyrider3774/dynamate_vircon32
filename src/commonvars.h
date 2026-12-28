#ifndef COMMONVARS_H
#define COMMONVARS_H

#include "memcard.h"

// ===========================================================================
// What the whole game shares. The Playdate version's screens are 320x240: everything is drawn 1.5 times
// as big (the pictures were scaled that much by tools/make_assets.py), which fills the 360 pixel high
// screen, and 80 pixel bars fill the sides
// ===========================================================================

#define WINDOW_WIDTH 320
#define WINDOW_HEIGHT 240
#define SCREEN_X 80

//a point of the Playdate version's screen on the Vircon32 one
#define SX(x) (SCREEN_X + ((x) * 3) / 2)
#define SY(y) (((y) * 3) / 2)
//the field's squares: 15 pixels there, 22.5 here
#define TX(x) (SCREEN_X + ((x) * 45) / 2)
#define TY(y) (((y) * 45) / 2)

#define TILEROWS 16
#define TILECOLUMNS 16

//the game states, and the same + GSInitDiff for the first frame of one
#define GSGame 2
#define GSInGameMenu 3
#define GSDiedMenu 5
#define GSWinMenu 6
#define GSLevelSelectMenu 7
#define GSTitleScreen 8
#define GSIntro 12
#define GSMovePieceIter 13
#define GSCredits 16

#define GSInitDiff 50

#define GSGameInit (GSGame + GSInitDiff)
#define GSInGameMenuInit (GSInGameMenu + GSInitDiff)
#define GSDiedMenuInit (GSDiedMenu + GSInitDiff)
#define GSWinMenuInit (GSWinMenu + GSInitDiff)
#define GSLevelSelectMenuInit (GSLevelSelectMenu + GSInitDiff)
#define GSTitleScreenInit (GSTitleScreen + GSInitDiff)
#define GSIntroInit (GSIntro + GSInitDiff)
#define GSCreditsInit (GSCredits + GSInitDiff)

int GameState = GSIntroInit;
//the level being played (0 to 29) and the entry picked in a menu
int lvl = 0;
int Selected = 0;

game_signature GameSignature;

#endif
