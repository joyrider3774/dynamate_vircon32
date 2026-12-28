#ifndef SOUND_H
#define SOUND_H

#include "audio.h"
#include "commonvars.h"

// ===========================================================================
// The Playdate version's sounds and music. The numbers are the order of the sounds in Dynamate.xml; the
// music plays on channel 0, the sounds on the others
// ===========================================================================

#define SND_MENU 0
#define SND_SELECT 1
#define SND_ERROR 2
#define SND_EXPLODE 3
#define SND_MOVE 4
#define SND_TELEPORT 5
#define SND_LEVELPASS 6
#define SND_LEVELFAIL 7
#define MUS_TITLE 8

bool musicPlaying = false;

void InitSound()
{
	for (int i = 1; i < sound_channels; i++)
	{
		select_channel(i);
		set_channel_volume(1.0);
	}
	select_channel(0);
	set_channel_volume(0.7);
}

void PlaySound(int id)
{
	select_sound(id);
	set_sound_loop(false);
	play_sound(id);
}

void StartMusic()
{
	if (musicPlaying)
		return;
	select_sound(MUS_TITLE);
	set_sound_loop(true);
	play_sound_in_channel(MUS_TITLE, 0);
	musicPlaying = true;
}

#endif
