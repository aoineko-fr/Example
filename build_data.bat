@echo off
REM setlocal EnableDelayedExpansion

:: Path
set Tools=..\..\tools
set MSXtk=%Tools%\MSXtk\bin

echo ----------------------------------------
echo  Converting Arkos Tracker music...
%Tools%\compress\Pletter\pletter datasrc\music.akg  datasrc\music.pl5
%MSXtk%\MSXbin datasrc\music.pl5 -ad -t g_MusicData -o music.h

%Tools%\compress\Pletter\pletter datasrc\sfx.akx  datasrc\sfx.pl5
%MSXtk%\MSXbin datasrc\sfx.pl5 -ad -t g_SFXData -o sfx.h