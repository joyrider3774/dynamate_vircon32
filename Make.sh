#!/bin/bash
# Build script for Dynamate for Vircon32.
# Assumes compile, assemble, png2vircon, wav2vircon and packrom are on PATH.

abort_build()
{
    echo
    echo BUILD FAILED
    exit 1
}

# create obj and bin folders if non existing, since the
# development tools will not create them themselves
mkdir -p obj
mkdir -p bin

echo
echo Compile the C code
echo --------------------------
compile src/dynamate.c -o obj/dynamate.asm || abort_build

echo
echo Assemble the ASM code
echo --------------------------
assemble obj/dynamate.asm -o obj/dynamate.vbin || abort_build

echo
echo Convert the PNG textures
echo --------------------------
png2vircon assets/graphics/texture0.png -o obj/texture0.vtex || abort_build
png2vircon assets/graphics/texture1.png -o obj/texture1.vtex || abort_build
png2vircon src/fonts/FontDark.png -o obj/FontDark.vtex || abort_build
png2vircon src/fonts/FontLight.png -o obj/FontLight.vtex || abort_build
png2vircon src/fonts/Roboto_Black_17.png -o obj/Roboto_Black_17.vtex || abort_build

echo
echo Convert the WAV sounds
echo --------------------------
wav2vircon assets/sounds/menu.wav -o obj/menu.vsnd || abort_build
wav2vircon assets/sounds/select.wav -o obj/select.vsnd || abort_build
wav2vircon assets/sounds/error.wav -o obj/error.vsnd || abort_build
wav2vircon assets/sounds/explode.wav -o obj/explode.vsnd || abort_build
wav2vircon assets/sounds/move.wav -o obj/move.vsnd || abort_build
wav2vircon assets/sounds/teleport.wav -o obj/teleport.vsnd || abort_build
wav2vircon assets/sounds/passlevel.wav -o obj/passlevel.vsnd || abort_build
wav2vircon assets/sounds/fail.wav -o obj/fail.vsnd || abort_build
wav2vircon assets/music/title.wav -o obj/title_music.vsnd || abort_build

echo
echo Pack the ROM
echo --------------------------
packrom Dynamate.xml -o "bin/Dynamate.v32" || abort_build

echo
echo BUILD SUCCESSFUL
