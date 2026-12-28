#ifndef ENGINE_H
#define ENGINE_H

// ===========================================================================
// The Dynamate engine by Jonas Norberg (dynamate_base.cpp), for Vircon32's C.
//
// The original keeps everything in bytes and leans on them wrapping: a position stepping off the left or
// top of the field becomes 255 and so fails the "more than 15" test, and a position is (y << 4 | x) cut
// to a byte. Vircon32 has only 32 bit words, so every such value is cut to 8 bits by hand (& 255) where
// the original would have wrapped
//
// How to use it, as the original's how_to_dm.txt has it:
// 1. dm_init_level(a level's field)
// 2. let the player move the cursor and pick the piece to move
// 3. dm_init_step(x, y, direction)
// 4. dm_step(), and update the graphics: dmCmd says what happened, dmSrcX/Y and dmDstX/Y where
// 5. while dm_step() returned 0 go back to 4
// 6. dmState: DM_NORMAL goes back to 2, DM_FINISHED is the level done, anything else failed
// ===========================================================================

#define DM_T_EMPTY 0
#define DM_T_EXPL 16
#define DM_T_TELE 32

#define DM_P_EMPTY 0
#define DM_P_RED 16
#define DM_P_GREEN 17
#define DM_P_BLUE 18
#define DM_P_BLACK 24
#define DM_P_YELLOW 25
#define DM_P_HORI 32
#define DM_P_VERT 33
#define DM_P_TELE1 34
#define DM_P_TELE2 35
#define DM_P_ROTCOL 36
#define DM_P_ROT_CW 37
#define DM_P_ROT_CCW 38
#define DM_P_GRAY 48
#define DM_P_DIE 49

//what dm_step did
#define DM_NOTHING 0
#define DM_MOVE 1
#define DM_EXPL 2
#define DM_TELE 3

//how the level stands
#define DM_NORMAL 0
#define DM_FINISHED 1
#define DM_OUT_OF_MOVES 2
#define DM_OUT_OF_FIELD 3
#define DM_HIT_DIE_PIECE 4
#define DM_INFINITE_LOOP 5

#define DM_UP 0
#define DM_RIGHT 1
#define DM_DOWN 2
#define DM_LEFT 3

#define SOLID(x) (128 & (x))
#define SUBTYPE(x) (112 & (x))
#define L7(x) (127 & (x))
#define POS(x, y) ((((y) << 4) | (x)) & 255)

int[256] dmField;
int dmState;
int dmMoves;
int dmStonesLeft;
int dmCmd;
//where the piece was before the step, the piece and where it is now
int dmSrcX;
int dmSrcY;
int dmSp;
int dmDstX;
int dmDstY;
//the way it is heading, and where and which way it started, to see it going round in a loop
int dmSpeedX;
int dmSpeedY;
int dmFirstX;
int dmFirstY;
int dmFirstSpeedX;
int dmFirstSpeedY;

int[4] dmXSpeeds = { 0, 1, 0, -1 };
int[4] dmYSpeeds = { -1, 0, 1, 0 };

void dm_init_level(int* field)
{
	dmCmd = DM_NOTHING;
	dmState = DM_NORMAL;
	dmMoves = 0;
	dmStonesLeft = 0;
	for (int c = 0; c < 256; c++)
	{
		int p = field[c];
		dmField[c] = p;
		if (SUBTYPE(p) == DM_T_EXPL)
			dmStonesLeft++;
	}
}

void dm_init_step(int x, int y, int direction)
{
	dmCmd = DM_NOTHING;
	dmDstX = x;
	dmFirstX = x;
	dmDstY = y;
	dmFirstY = y;
	dmSpeedX = dmXSpeeds[direction];
	dmFirstSpeedX = dmSpeedX;
	dmSpeedY = dmYSpeeds[direction];
	dmFirstSpeedY = dmSpeedY;
}

//whether a moving stone explodes against the one it runs into
bool WillExplode(int source, int dest)
{
	if (SUBTYPE(source) != DM_T_EXPL)
		return false;
	if (SUBTYPE(dest) != DM_T_EXPL)
		return false;
	int both = ((source & 15) << 4) | (dest & 15);
	//r->g, g->b, b->r, black->r, g, b, black, yellow, and r, g, b->yellow
	return (both == 1) || (both == 18) || (both == 32) ||
		(both == 128) || (both == 129) || (both == 130) || (both == 136) || (both == 137) ||
		(both == 9) || (both == 25) || (both == 41);
}

//the other teleporter like the one at pos (the first after it, from the start of the field on)
int FindOther(int pos, int piece)
{
	int c = 0;
	while (c < pos)
	{
		if (L7(dmField[c]) == piece)
			return c;
		c++;
	}
	c++;
	while (c < 256)
	{
		if (L7(dmField[c]) == piece)
			return c;
		c++;
	}
	//no other teleporter: the piece stays where it is
	return pos;
}

//Flies through the teleporters, arrows and turners from the destination on, to the first piece that is
//none of them (or one that stops it)
void Teleport()
{
	int dpos = POS(dmDstX, dmDstY);
	int dp = dmField[dpos];
	int ldp = L7(dp);
	int lsp = L7(dmSp);
	int ts = SUBTYPE(dmSp);
	int td;
	do
	{
		if (ldp == DM_P_TELE1)
		{
			if (lsp != DM_P_TELE1)
			{
				dpos = FindOther(dpos, ldp);
				dmDstX = dpos & 15;
				dmDstY = dpos >> 4;
			}
		}
		else if (ldp == DM_P_TELE2)
		{
			if (lsp != DM_P_TELE2)
			{
				dpos = FindOther(dpos, ldp);
				dmDstX = dpos & 15;
				dmDstY = dpos >> 4;
			}
		}
		else if (ldp == DM_P_ROTCOL)
		{
			//red, green and blue go round
			if ((ts == DM_T_EXPL) && ((dmSp & 8) == 0))
			{
				dmSp = (dmSp + 1) & 255;
				if ((dmSp & 7) == 3)
					dmSp = dmSp & (255 - 7);
			}
		}
		else if (ldp == DM_P_VERT)
		{
			if (dmSpeedY == 0)
				return;
		}
		else if (ldp == DM_P_HORI)
		{
			if (dmSpeedX == 0)
				return;
		}
		else if (ldp == DM_P_ROT_CW)
		{
			int x = dmSpeedX;
			dmSpeedX = -dmSpeedY;
			dmSpeedY = x;
		}
		else if (ldp == DM_P_ROT_CCW)
		{
			int x = dmSpeedX;
			dmSpeedX = dmSpeedY;
			dmSpeedY = -x;
		}
		dmDstX = (dmDstX + dmSpeedX) & 255;
		dmDstY = (dmDstY + dmSpeedY) & 255;
		dpos = POS(dmDstX, dmDstY);
		dp = dmField[dpos];
		ldp = L7(dp);
		td = SUBTYPE(dp);
	}
	while (td == DM_T_TELE);
}

//off the field, which is all right just after an explosion: then that ends
int OutOfField(int spos, int prevCmd)
{
	dmState = DM_OUT_OF_FIELD;
	dmCmd = DM_NOTHING;
	if (prevCmd == DM_EXPL)
	{
		dmCmd = DM_EXPL;
		dmField[spos] = DM_P_EMPTY;
		dmState = DM_NORMAL;
		dmStonesLeft--;
		if (dmStonesLeft == 0)
			dmState = DM_FINISHED;
	}
	return 1;
}

//one step: 0 while the move goes on
int dm_step()
{
	int prevCmd = dmCmd;
	if (dmMoves > 200)
	{
		dmState = DM_OUT_OF_MOVES;
		dmCmd = DM_NOTHING;
	}
	dmSrcX = dmDstX;
	dmSrcY = dmDstY;
	dmDstX = (dmDstX + dmSpeedX) & 255;
	dmDstY = (dmDstY + dmSpeedY) & 255;
	int spos = POS(dmSrcX, dmSrcY);
	dmSp = dmField[spos];
	//a piece that can not move
	if ((SOLID(dmSp) != 0) || (SUBTYPE(dmSp) == DM_T_EMPTY))
	{
		dmState = DM_NORMAL;
		dmCmd = DM_NOTHING;
		return 1;
	}
	if ((dmDstX > 15) || (dmDstY > 15))
		return OutOfField(spos, prevCmd);
	int dpos = POS(dmDstX, dmDstY);
	int dp = dmField[dpos];
	dmCmd = DM_MOVE;
	if (SUBTYPE(dp) == DM_T_TELE)
	{
		dmCmd = DM_TELE;
		Teleport();
		if ((dmDstX > 15) || (dmDstY > 15))
			return OutOfField(spos, prevCmd);
		dpos = POS(dmDstX, dmDstY);
		dp = dmField[dpos];
	}
	int lsp = L7(dmSp);
	int ldp = L7(dp);
	if (WillExplode(lsp, ldp))
	{
		dmField[spos] = DM_P_EMPTY;
		dmField[dpos] = dmSp;
		dmCmd = DM_EXPL;
		dmStonesLeft--;
		if (prevCmd == DM_NOTHING)
			dmMoves = (dmMoves + 1) & 255;
		return 0;
	}
	//done exploding
	if (prevCmd == DM_EXPL)
	{
		dmField[spos] = DM_P_EMPTY;
		dmStonesLeft--;
		if (dmStonesLeft == 0)
			dmState = DM_FINISHED;
		dmCmd = DM_EXPL;
		return 1;
	}
	//back where it started, the same way: it would go round for ever
	if ((dmFirstX == dmDstX) && (dmFirstY == dmDstY) && (dmFirstSpeedX == dmSpeedX) && (dmFirstSpeedY == dmSpeedY))
	{
		dmState = DM_INFINITE_LOOP;
		dmCmd = DM_NOTHING;
		return 1;
	}
	if (ldp == DM_P_EMPTY)
	{
		dmField[spos] = DM_P_EMPTY;
		dmField[dpos] = dmSp;
		if (prevCmd == DM_NOTHING)
			dmMoves = (dmMoves + 1) & 255;
		return 0;
	}
	dmCmd = DM_NOTHING;
	if (ldp == DM_P_DIE)
	{
		dmState = DM_HIT_DIE_PIECE;
		return 1;
	}
	return 1;
}

#endif
