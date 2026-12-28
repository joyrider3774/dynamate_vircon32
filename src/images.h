// made by tools/make_assets.py from the Playdate version's colour graphics and fonts, scaled 1.5
// times: do not edit
#ifndef IMAGES_H
#define IMAGES_H

#define TEXTURE_COUNT 2
#define IMAGE_COUNT 57

#define IMG_BACKGROUND 0
#define IMG_TITLESCREEN 1
#define IMG_INTRO1 2
#define IMG_INTRO2 3
#define IMG_INTRO3 4
#define IMG_INTRO4 5
#define IMG_LEVELTITLE 6
#define IMG_LOCKED 7
#define IMG_UNLOCKED 8
#define IMG_PIECEOUTSIDEPLAYFIELD 9
#define IMG_INFINITELOOP 10
#define IMG_DEATHPIECE 11
#define IMG_OUTOFMOVES 12
#define IMG_LEVELCOMPLETED 13
#define IMG_ALLLEVELSCOMPLETED 14
#define IMG_MENU 15
#define IMG_CURSOR0 16
#define IMG_CURSOR1 17
#define IMG_CURSOR2 18
#define IMG_CURSOR3 19
#define IMG_PIECE0 20
#define IMG_PIECE1 21
#define IMG_PIECE2 22
#define IMG_PIECE3 23
#define IMG_PIECE4 24
#define IMG_PIECE5 25
#define IMG_PIECE6 26
#define IMG_PIECE7 27
#define IMG_PIECE8 28
#define IMG_PIECE9 29
#define IMG_PIECE10 30
#define IMG_PIECE11 31
#define IMG_PIECE12 32
#define IMG_PIECE13 33
#define IMG_PIECE14 34
#define IMG_PIECE15 35
#define IMG_PIECE16 36
#define IMG_PIECE17 37
#define IMG_PIECE18 38
#define IMG_PIECE19 39
#define IMG_PIECE20 40
#define IMG_PIECE21 41
#define IMG_PIECE22 42
#define IMG_PIECE23 43
#define IMG_PIECE24 44
#define IMG_PIECE25 45
#define IMG_PIECE26 46
#define IMG_PIECE27 47
#define IMG_PIECE28 48
#define IMG_PIECE29 49
#define IMG_PIECE30 50
#define IMG_PIECE31 51
#define IMG_PIECE32 52
#define IMG_PIECE33 53
#define IMG_PIECE34 54
#define IMG_SIDEBARLEFT 55
#define IMG_SIDEBARRIGHT 56

//texture, left, top, width and height of every picture, in the order of the IMG_ numbers
int[IMAGE_COUNT][5] imageRects = {
	{0, 0, 0, 480, 360},
	{0, 481, 0, 480, 360},
	{0, 0, 361, 480, 360},
	{0, 481, 361, 480, 360},
	{1, 0, 0, 480, 360},
	{1, 481, 0, 480, 360},
	{0, 250, 722, 333, 48},
	{0, 678, 964, 105, 21},
	{0, 547, 964, 130, 21},
	{0, 793, 722, 198, 45},
	{0, 584, 722, 208, 45},
	{0, 163, 918, 159, 45},
	{0, 336, 964, 210, 21},
	{0, 0, 918, 162, 45},
	{0, 323, 918, 201, 40},
	{0, 0, 722, 249, 195},
	{0, 962, 0, 23, 23},
	{0, 986, 0, 23, 23},
	{0, 962, 361, 23, 23},
	{0, 986, 361, 23, 23},
	{0, 992, 722, 23, 23},
	{0, 525, 918, 23, 23},
	{0, 549, 918, 23, 23},
	{0, 573, 918, 23, 23},
	{0, 597, 918, 23, 23},
	{0, 621, 918, 23, 23},
	{0, 645, 918, 23, 23},
	{0, 669, 918, 23, 23},
	{0, 693, 918, 23, 23},
	{0, 717, 918, 23, 23},
	{0, 741, 918, 23, 23},
	{0, 765, 918, 23, 23},
	{0, 789, 918, 23, 23},
	{0, 813, 918, 23, 23},
	{0, 837, 918, 23, 23},
	{0, 861, 918, 23, 23},
	{0, 885, 918, 23, 23},
	{0, 909, 918, 23, 23},
	{0, 933, 918, 23, 23},
	{0, 957, 918, 23, 23},
	{0, 981, 918, 23, 23},
	{0, 0, 964, 23, 23},
	{0, 24, 964, 23, 23},
	{0, 48, 964, 23, 23},
	{0, 72, 964, 23, 23},
	{0, 96, 964, 23, 23},
	{0, 120, 964, 23, 23},
	{0, 144, 964, 23, 23},
	{0, 168, 964, 23, 23},
	{0, 192, 964, 23, 23},
	{0, 216, 964, 23, 23},
	{0, 240, 964, 23, 23},
	{0, 264, 964, 23, 23},
	{0, 288, 964, 23, 23},
	{0, 312, 964, 23, 23},
	{1, 0, 361, 80, 360},
	{1, 81, 361, 80, 360}
};

#endif
