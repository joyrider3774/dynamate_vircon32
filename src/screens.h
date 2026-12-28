#ifndef SCREENS_H
#define SCREENS_H

#include "input.h"
#include "string.h"
#include "commonvars.h"
#include "gfx.h"
#include "sound.h"
#include "settings.h"
#include "levels.h"
#include "engine.h"

// ===========================================================================
// The screens, as the Playdate version has them (dynamate.cpp) without its level editor and the levels
// made with it: the intro, the title screen, the credits, picking a level, playing it, and the menus
// over the field when it is done, failed or paused
// ===========================================================================

// ---------------------------------------------------------------------------
// The buttons. As the Playdate version's CInput: a button held does its thing, then waits a while
// before it does it again (10 frames in a level, 20 in the menus, its 5 and 10 at 30 frames a second)
// ---------------------------------------------------------------------------

int inputDelay = 0;
int inputUpdateDelay = 20;

bool InputReady()
{
	return inputDelay == 0;
}

void InputDelay()
{
	inputDelay = inputUpdateDelay;
}

bool HeldA()
{
	return gamepad_button_a() > 0;
}

bool HeldB()
{
	return gamepad_button_b() > 0;
}

bool HeldUp()
{
	return gamepad_up() > 0;
}

bool HeldDown()
{
	return gamepad_down() > 0;
}

bool HeldLeft()
{
	return gamepad_left() > 0;
}

bool HeldRight()
{
	return gamepad_right() > 0;
}

bool AnyHeld()
{
	return HeldA() || HeldB() || HeldUp() || HeldDown() || HeldLeft() || HeldRight() || (gamepad_button_start() > 0);
}

//a screen starts once every button is let go, as in the Playdate version
bool ScreenInit(int delay)
{
	if (AnyHeld())
		return false;
	inputUpdateDelay = delay;
	inputDelay = 0;
	return true;
}

// ---------------------------------------------------------------------------
// The field
// ---------------------------------------------------------------------------

//the picture of a piece, 0 for none (the Playdate version's DrawLevel)
int PieceImage(int p)
{
	int solid = SOLID(p) != 0;
	int l = L7(p);
	int n = 0;
	if (l == DM_P_RED)
		n = 14;
	else if (l == DM_P_BLUE)
		n = 16;
	else if (l == DM_P_GREEN)
		n = 15;
	else if (l == DM_P_YELLOW)
		n = 13;
	else if (l == DM_P_BLACK)
		n = 12;
	else if (l == DM_P_HORI)
		n = 4;
	else if (l == DM_P_VERT)
		n = 3;
	else if (l == DM_P_TELE1)
		n = 5;
	else if (l == DM_P_TELE2)
		n = 6;
	else if (l == DM_P_ROTCOL)
		n = 7;
	else if (l == DM_P_ROT_CW)
		n = 8;
	else if (l == DM_P_ROT_CCW)
		n = 9;
	else if (l == DM_P_GRAY)
		n = 10;
	else if (l == DM_P_DIE)
		n = 11;
	else
		return 0;
	//the moving pieces are 16 further down
	if (!solid)
		n += 16;
	return n;
}

void DrawLevel()
{
	for (int y = 0; y < TILEROWS; y++)
		for (int x = 0; x < TILECOLUMNS; x++)
		{
			int n = PieceImage(dmField[(y << 4) + x]);
			if (n != 0)
				DrawImageScreen(IMG_PIECE0 + n, TX(x), TY(y));
		}
}

//the cursor, its 4 frames going round
int cursorX = 8;
int cursorY = 8;
int cursorAnim = 0;
int cursorCounter = 0;

void DrawCursor()
{
	DrawImageScreen(IMG_CURSOR0 + cursorAnim, TX(cursorX), TY(cursorY));
	cursorCounter++;
	//a frame every 3 of the Playdate's, 6 here
	if (cursorCounter > 5)
	{
		cursorCounter = 0;
		cursorAnim++;
		if (cursorAnim >= 4)
			cursorAnim = 0;
	}
}

void SetCursorX(int x)
{
	if (x < 0)
		cursorX = TILECOLUMNS - 1;
	else if (x >= TILECOLUMNS)
		cursorX = 0;
	else
		cursorX = x;
}

void SetCursorY(int y)
{
	if (y < 0)
		cursorY = TILEROWS - 1;
	else if (y >= TILEROWS)
		cursorY = 0;
	else
		cursorY = y;
}

//the level, the best and the moves, at the bottom right of the background
void DrawLevelInfo()
{
	int[80] text;
	int[12] num;
	strcpy(text, "Level: ");
	itoa(lvl + 1, num, 10);
	strcat(text, num);
	strcat(text, "\nBest: ");
	itoa(HighScores[lvl], num, 10);
	strcat(text, num);
	strcat(text, "\nMoves: ");
	itoa(dmMoves, num, 10);
	strcat(text, num);
	strcat(text, "\nStones: ");
	itoa(dmStonesLeft, num, 10);
	strcat(text, num);
	set_multiply_color(color_black);
	textfont_print_from_left(TEXT_FONT, SX(242), SY(182), text);
	set_multiply_color(color_white);
}

void DrawField()
{
	DrawImage(IMG_BACKGROUND, 0, 0);
	DrawLevel();
}

void InitLevel()
{
	dm_init_level(levelFields[lvl]);
}

// ---------------------------------------------------------------------------
// The menu panel over the field (or the title screen): its top left on the Vircon32 screen, a line of
// text centred in it, a picture centred in it
// ---------------------------------------------------------------------------

int menuX = 0;
int menuY = 0;

//the panel centred on cx, cy of the Playdate version's screen
void DrawMenuPanel(int cx, int cy)
{
	menuX = SX(cx) - ImageWidth(IMG_MENU) / 2;
	menuY = SY(cy) - ImageHeight(IMG_MENU) / 2;
	DrawImageScreen(IMG_MENU, menuX, menuY);
}

void MenuText(int y, int* text, bool dark)
{
	textfont* font = &FontLight;
	if (dark)
		font = &FontDark;
	textfont_print_centered(font, menuX + ImageWidth(IMG_MENU) / 2, menuY + SY(y), text);
}

void MenuItem(int y, int* text, int item)
{
	MenuText(y, text, Selected == item);
}

void MenuImage(int img, int y)
{
	DrawImageScreen(img, menuX + (ImageWidth(IMG_MENU) - ImageWidth(img)) / 2, menuY + SY(y));
}

//up and down through a menu's entries first to last, round
void MenuInput(int first, int last)
{
	if (InputReady() && HeldDown())
	{
		Selected++;
		if (Selected > last)
			Selected = first;
		PlaySound(SND_MENU);
		InputDelay();
	}
	if (InputReady() && HeldUp())
	{
		Selected--;
		if (Selected < first)
			Selected = last;
		PlaySound(SND_MENU);
		InputDelay();
	}
}

// ---------------------------------------------------------------------------
// The intro: the four pictures, each fading in from white and out again after 3.7 seconds
// ---------------------------------------------------------------------------

int introScreenNr = 1;
int introFrames = 0;

void Intro()
{
	if (GameState == GSIntroInit)
	{
		if (!ScreenInit(20))
			return;
		introScreenNr = 1;
		introFrames = 0;
		StartFade(FADE_IN, true);
		GameState = GSIntro;
	}
	if ((gamepad_button_a() == 1) || (gamepad_button_b() == 1) || (gamepad_button_start() == 1))
	{
		fadeAlpha = 0.0;
		fadeType = FADE_NONE;
		GameState = GSTitleScreenInit;
	}
	clear_screen(color_white);
	DrawImage(IMG_INTRO1 + introScreenNr - 1, 0, 0);
	introFrames++;
	if (introFrames > 222)
	{
		StartFade(FADE_OUT, true);
		introFrames = 0;
	}
	if (HandleFade() == FADE_NONE)
	{
		if (prevFadeType == FADE_OUT)
		{
			introScreenNr++;
			if (introScreenNr > 4)
			{
				fadeAlpha = 0.0;
				GameState = GSTitleScreenInit;
			}
			else
				StartFade(FADE_IN, true);
		}
	}
}

// ---------------------------------------------------------------------------
// The title screen: Play and Credits
// ---------------------------------------------------------------------------

void TitleScreen()
{
	if (GameState == GSTitleScreenInit)
	{
		if (!ScreenInit(20))
			return;
		Selected = 0;
		StartMusic();
		GameState = GSTitleScreen;
	}
	MenuInput(0, 1);
	if (gamepad_button_a() == 1)
	{
		PlaySound(SND_SELECT);
		if (Selected == 0)
		{
			lvl = GetLastUnLocked();
			GameState = GSLevelSelectMenuInit;
		}
		else
			GameState = GSCreditsInit;
	}
	clear_screen(color_white);
	DrawImage(IMG_TITLESCREEN, 0, 0);
	DrawMenuPanel(160, 150);
	MenuText(4, "Main Menu", true);
	MenuItem(42, "Play", 0);
	MenuItem(72, "Credits", 1);
}

// ---------------------------------------------------------------------------
// The credits
// ---------------------------------------------------------------------------

void Credits()
{
	if (GameState == GSCreditsInit)
	{
		if (!ScreenInit(20))
			return;
		GameState = GSCredits;
	}
	if ((gamepad_button_a() == 1) || (gamepad_button_b() == 1) || (gamepad_button_start() == 1))
	{
		PlaySound(SND_SELECT);
		GameState = GSTitleScreenInit;
	}
	clear_screen(color_white);
	DrawImage(IMG_TITLESCREEN, 0, 0);
	set_multiply_color(color_black);
	textfont_print_centered(TEXT_FONT, SX(160), SY(62), "Dynamate for Vircon32 is created by\nWillems Davy. It is a port of my GP2X\nand Playdate versions of the game.\n\nDynamate Engine created by\nBjorn Kalzen and Jonas Nordberg.\n\nGraphics are a modified version of the\ngraphics Flavor made for the GP32 version.\nMusic by Don Skeeto.");
	set_multiply_color(color_white);
}

// ---------------------------------------------------------------------------
// Picking a level: Next, Previous, Play (an unlocked one) and Quit, the level shown under the menu
// ---------------------------------------------------------------------------

void LevelSelectMenu()
{
	if (GameState == GSLevelSelectMenuInit)
	{
		if (!ScreenInit(20))
			return;
		Selected = 0;
		InitLevel();
		GameState = GSLevelSelectMenu;
	}
	if (gamepad_button_b() == 1)
	{
		PlaySound(SND_SELECT);
		GameState = GSTitleScreenInit;
	}
	MenuInput(0, 3);
	if (InputReady() && HeldA())
	{
		if (Selected == 0)
		{
			lvl++;
			if (lvl > MAXSTATICLEVELS - 1)
				lvl = 0;
			InitLevel();
			PlaySound(SND_SELECT);
		}
		else if (Selected == 1)
		{
			lvl--;
			if (lvl < 0)
				lvl = MAXSTATICLEVELS - 1;
			InitLevel();
			PlaySound(SND_SELECT);
		}
		else if (Selected == 2)
		{
			if (UnlockData[lvl] != 0)
			{
				cursorX = 8;
				cursorY = 8;
				PlaySound(SND_SELECT);
				GameState = GSGameInit;
			}
			else
				PlaySound(SND_ERROR);
		}
		else
		{
			PlaySound(SND_SELECT);
			GameState = GSTitleScreenInit;
		}
		InputDelay();
	}

	clear_screen(color_black);
	DrawField();
	//the level's name on its title plate
	int[80] text;
	int[12] num;
	strcpy(text, "Level ");
	itoa(lvl + 1, num, 10);
	strcat(text, num);
	strcat(text, ": ");
	strcat(text, levelNames[lvl]);
	int tx = SX(120) - ImageWidth(IMG_LEVELTITLE) / 2;
	DrawImageScreen(IMG_LEVELTITLE, tx, SY(15));
	set_multiply_color(color_black);
	textfont_print_centered(TEXT_FONT, SX(120), SY(15) + (ImageHeight(IMG_LEVELTITLE) - TEXT_FONT->character_height) / 2, text);
	set_multiply_color(color_white);
	DrawMenuPanel(120, 120);
	MenuText(4, "Select Level", true);
	MenuItem(24, "Next", 0);
	MenuItem(44, "Previous", 1);
	MenuItem(64, "Play", 2);
	MenuItem(84, "Quit", 3);
	if (UnlockData[lvl] != 0)
		MenuImage(IMG_UNLOCKED, 108);
	else
		MenuImage(IMG_LOCKED, 108);
	DrawLevelInfo();
}

// ---------------------------------------------------------------------------
// Playing a level: the cursor goes round the field (diagonally too), A and a direction moves the piece
// under it, B is the game menu
// ---------------------------------------------------------------------------

//frames between the steps of a move: a step a frame at the Playdate's 30 frames a second
#define STEP_FRAMES 2
int stepFrames = 0;

void LevelDone()
{
	if (dmState == DM_FINISHED)
	{
		if ((HighScores[lvl] == 0) || (HighScores[lvl] > dmMoves))
			HighScores[lvl] = dmMoves;
		if (lvl + 1 < MAXSTATICLEVELS)
			UnlockData[lvl + 1] = 1;
		SaveSettings();
		GameState = GSWinMenuInit;
	}
	else if (dmState != DM_NORMAL)
		GameState = GSDiedMenuInit;
}

//One step of a move: its sound. When the move is done the cursor goes to where the piece stopped
void MovePieceIter()
{
	stepFrames++;
	if (stepFrames < STEP_FRAMES)
		return;
	stepFrames = 0;
	if (dm_step() == 0)
	{
		if (dmCmd == DM_MOVE)
			PlaySound(SND_MOVE);
		else if (dmCmd == DM_EXPL)
			PlaySound(SND_EXPLODE);
		else if (dmCmd == DM_TELE)
			PlaySound(SND_TELEPORT);
	}
	else
	{
		GameState = GSGame;
		cursorX = dmSrcX;
		cursorY = dmSrcY;
	}
}

void MovePiece(int direction)
{
	dm_init_step(cursorX, cursorY, direction);
	GameState = GSMovePieceIter;
	stepFrames = STEP_FRAMES - 1;
	MovePieceIter();
}

void Game()
{
	if (GameState == GSGameInit)
	{
		if (!ScreenInit(10))
		{
			clear_screen(color_black);
			DrawField();
			DrawLevelInfo();
			return;
		}
		GameState = GSGame;
	}

	if (GameState == GSMovePieceIter)
		MovePieceIter();
	else
	{
		if (HeldB())
		{
			PlaySound(SND_SELECT);
			GameState = GSInGameMenuInit;
		}
		else if (InputReady())
		{
			bool a = HeldA();
			bool up = HeldUp();
			bool down = HeldDown();
			bool left = HeldLeft();
			bool right = HeldRight();
			if (a)
			{
				if (up)
				{
					MovePiece(DM_UP);
					InputDelay();
				}
				else if (down)
				{
					MovePiece(DM_DOWN);
					InputDelay();
				}
				else if (left)
				{
					MovePiece(DM_LEFT);
					InputDelay();
				}
				else if (right)
				{
					MovePiece(DM_RIGHT);
					InputDelay();
				}
			}
			else if (up || down || left || right)
			{
				if (up)
					SetCursorY(cursorY - 1);
				if (down)
					SetCursorY(cursorY + 1);
				if (left)
					SetCursorX(cursorX - 1);
				if (right)
					SetCursorX(cursorX + 1);
				InputDelay();
			}
		}
		if (GameState == GSGame)
			LevelDone();
	}

	clear_screen(color_black);
	DrawField();
	if (GameState != GSMovePieceIter)
		DrawCursor();
	DrawLevelInfo();
}

// ---------------------------------------------------------------------------
// The menus over the field
// ---------------------------------------------------------------------------

void WinMenu()
{
	if (GameState == GSWinMenuInit)
	{
		if (!ScreenInit(20))
			return;
		if (lvl == MAXSTATICLEVELS - 1)
			Selected = 3;
		else
			Selected = 1;
		PlaySound(SND_LEVELPASS);
		GameState = GSWinMenu;
	}
	if (lvl == MAXSTATICLEVELS - 1)
		MenuInput(2, 3);
	else
		MenuInput(1, 3);
	if (gamepad_button_a() == 1)
	{
		PlaySound(SND_SELECT);
		if (Selected == 1)
		{
			lvl++;
			InitLevel();
			cursorX = 8;
			cursorY = 8;
			GameState = GSGameInit;
		}
		else if (Selected == 2)
			GameState = GSLevelSelectMenuInit;
		else
			GameState = GSTitleScreenInit;
	}
	clear_screen(color_black);
	DrawField();
	DrawMenuPanel(120, 120);
	MenuText(4, "You Win!", true);
	if (lvl == MAXSTATICLEVELS - 1)
		MenuImage(IMG_ALLLEVELSCOMPLETED, 24);
	else
	{
		MenuImage(IMG_LEVELCOMPLETED, 24);
		MenuItem(59, "Next", 1);
	}
	MenuItem(82, "Select Level", 2);
	MenuItem(105, "Quit", 3);
	DrawLevelInfo();
}

void DiedMenu()
{
	if (GameState == GSDiedMenuInit)
	{
		if (!ScreenInit(20))
			return;
		Selected = 1;
		PlaySound(SND_LEVELFAIL);
		GameState = GSDiedMenu;
	}
	MenuInput(1, 3);
	if (gamepad_button_a() == 1)
	{
		PlaySound(SND_SELECT);
		if (Selected == 1)
		{
			InitLevel();
			cursorX = 8;
			cursorY = 8;
			GameState = GSGameInit;
		}
		else if (Selected == 2)
			GameState = GSLevelSelectMenuInit;
		else
			GameState = GSTitleScreenInit;
	}
	clear_screen(color_black);
	DrawField();
	DrawMenuPanel(120, 120);
	MenuText(4, "You Died!", true);
	if (dmState == DM_OUT_OF_MOVES)
		MenuImage(IMG_OUTOFMOVES, 24);
	else if (dmState == DM_HIT_DIE_PIECE)
		MenuImage(IMG_DEATHPIECE, 24);
	else if (dmState == DM_OUT_OF_FIELD)
		MenuImage(IMG_PIECEOUTSIDEPLAYFIELD, 24);
	else if (dmState == DM_INFINITE_LOOP)
		MenuImage(IMG_INFINITELOOP, 24);
	MenuItem(59, "Retry", 1);
	MenuItem(82, "Select Level", 2);
	MenuItem(105, "Quit", 3);
	DrawLevelInfo();
}

void InGameMenu()
{
	if (GameState == GSInGameMenuInit)
	{
		if (!ScreenInit(20))
			return;
		Selected = 0;
		GameState = GSInGameMenu;
	}
	if (gamepad_button_b() == 1)
	{
		PlaySound(SND_SELECT);
		GameState = GSGameInit;
	}
	MenuInput(0, 3);
	if (gamepad_button_a() == 1)
	{
		PlaySound(SND_SELECT);
		if (Selected == 0)
			GameState = GSGameInit;
		else if (Selected == 1)
		{
			InitLevel();
			cursorX = 8;
			cursorY = 8;
			GameState = GSGameInit;
		}
		else if (Selected == 2)
			GameState = GSLevelSelectMenuInit;
		else
			GameState = GSTitleScreenInit;
	}
	clear_screen(color_black);
	DrawField();
	DrawMenuPanel(120, 120);
	MenuText(4, "Game Menu", true);
	MenuItem(27, "Resume Play", 0);
	MenuItem(50, "Retry", 1);
	MenuItem(73, "Select Level", 2);
	MenuItem(96, "Quit", 3);
	DrawLevelInfo();
}

#endif
