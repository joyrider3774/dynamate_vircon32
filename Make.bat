@echo off
REM Build script for Dynamate for Vircon32.
REM Assumes compile, assemble, png2vircon, wav2vircon and packrom are on PATH.

REM create obj and bin folders if non existing, since
REM the development tools will not create them themselves
if not exist obj mkdir obj
if not exist bin mkdir bin

echo.
echo Compile the C code
echo --------------------------
compile src\dynamate.c -o obj\dynamate.asm || goto :failed

echo.
echo Assemble the ASM code
echo --------------------------
assemble obj\dynamate.asm -o obj\dynamate.vbin || goto :failed

echo.
echo Convert the PNG textures
echo --------------------------
png2vircon assets\graphics\texture0.png -o obj\texture0.vtex || goto :failed
png2vircon assets\graphics\texture1.png -o obj\texture1.vtex || goto :failed
png2vircon src\fonts\FontDark.png -o obj\FontDark.vtex || goto :failed
png2vircon src\fonts\FontLight.png -o obj\FontLight.vtex || goto :failed
png2vircon src\fonts\Roboto_Black_17.png -o obj\Roboto_Black_17.vtex || goto :failed

echo.
echo Convert the WAV sounds
echo --------------------------
wav2vircon assets\sounds\menu.wav -o obj\menu.vsnd || goto :failed
wav2vircon assets\sounds\select.wav -o obj\select.vsnd || goto :failed
wav2vircon assets\sounds\error.wav -o obj\error.vsnd || goto :failed
wav2vircon assets\sounds\explode.wav -o obj\explode.vsnd || goto :failed
wav2vircon assets\sounds\move.wav -o obj\move.vsnd || goto :failed
wav2vircon assets\sounds\teleport.wav -o obj\teleport.vsnd || goto :failed
wav2vircon assets\sounds\passlevel.wav -o obj\passlevel.vsnd || goto :failed
wav2vircon assets\sounds\fail.wav -o obj\fail.vsnd || goto :failed
wav2vircon assets\music\title.wav -o obj\title_music.vsnd || goto :failed

echo.
echo Pack the ROM
echo --------------------------
packrom Dynamate.xml -o "bin\Dynamate.v32" || goto :failed
goto :succeeded

:failed
echo.
echo BUILD FAILED
exit /b %errorlevel%

:succeeded
echo.
echo BUILD SUCCESSFUL
exit /b

@echo on
