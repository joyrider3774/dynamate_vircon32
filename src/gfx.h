#ifndef GFX_H
#define GFX_H

#include "video.h"
#include "string.h"
#include "commonvars.h"
#include "images.h"
#include "libs/DrawPrimitives/draw_primitives.h"
#include "libs/TextFonts/textfont.h"
#include "fonts/FontDark.h"
#include "fonts/FontLight.h"
#include "fonts/Roboto_Black_17.h"

// ===========================================================================
// The pictures and the text: every picture is a region of one of the textures tools/make_assets.py
// made, with the same number as its IMG_ name; the fonts are the TextFonts library's
// ===========================================================================

void SetupImages()
{
	for (int i = 0; i < IMAGE_COUNT; i++)
	{
		int x = imageRects[i][1];
		int y = imageRects[i][2];
		select_texture(imageRects[i][0]);
		select_region(i);
		define_region(x, y, x + imageRects[i][3] - 1, y + imageRects[i][4] - 1, x, y);
	}
}

int ImageWidth(int img)
{
	return imageRects[img][3];
}

int ImageHeight(int img)
{
	return imageRects[img][4];
}

//at a point of the Vircon32 screen
void DrawImageScreen(int img, int x, int y)
{
	select_texture(imageRects[img][0]);
	select_region(img);
	draw_region_at(x, y);
}

//at a point of the Playdate version's screen
void DrawImage(int img, int x, int y)
{
	DrawImageScreen(img, SX(x), SY(y));
}

//the bars on either side of the screen
void DrawSideBars()
{
	DrawImageScreen(IMG_SIDEBARLEFT, 0, 0);
	DrawImageScreen(IMG_SIDEBARRIGHT, screen_width - SCREEN_X, 0);
}

//The fonts, for the TextFonts library: the menus' dark and light ones (the Playdate version's SFont
//pictures, made by tools/make_assets.py) and Roboto Black for the level information and the credits
//(made with the ttftovircon32 tool)
#define TEXT_FONT (&FontRoboto_Black_17)

void SetupFonts()
{
	setupFontDark();
	setupFontLight();
	setupFontRoboto_Black_17();
}

// ---------------------------------------------------------------------------
// Fading, as the Playdate version's startFade and handleFade: the screen goes to or comes from white
// (or black), 0.075 of the way a Playdate frame, which is two here
// ---------------------------------------------------------------------------

#define FADE_NONE 0
#define FADE_IN 1
#define FADE_OUT 2

int fadeType = FADE_NONE;
int prevFadeType = FADE_NONE;
float fadeAlpha = 0.0;
bool fadeWhite = true;

void StartFade(int type, bool white)
{
	prevFadeType = type;
	fadeType = type;
	fadeWhite = white;
	if (type == FADE_IN)
		fadeAlpha = 1.0;
	else
		fadeAlpha = 0.0;
}

int HandleFade()
{
	if (fadeType == FADE_IN)
	{
		fadeAlpha -= 0.0375;
		if (fadeAlpha <= 0.0)
		{
			fadeAlpha = 0.0;
			fadeType = FADE_NONE;
		}
	}
	else if (fadeType == FADE_OUT)
	{
		fadeAlpha += 0.0375;
		if (fadeAlpha >= 1.0)
		{
			fadeAlpha = 1.0;
			fadeType = FADE_NONE;
		}
	}
	return fadeType;
}

//the fade over what was drawn
void DrawFade()
{
	if (fadeAlpha <= 0.0)
		return;
	int a = (int)(fadeAlpha * 255.0);
	if (fadeWhite)
		set_multiply_color(make_color_rgba(255, 255, 255, a));
	else
		set_multiply_color(make_color_rgba(0, 0, 0, a));
	draw_filled_rectangle(SCREEN_X, 0, screen_width - SCREEN_X - 1, screen_height - 1);
	set_drawing_scale(1.0, 1.0);
	set_multiply_color(color_white);
}

#endif
