BLOCKSDS	?= /opt/blocksds/core
BLOCKSDSEXT	?= /opt/blocksds/external

NAME		:= PocketTerrarium
GAME_TITLE	:= Pocket Terrarium
GAME_SUBTITLE	:= Mini ecosystem for DS
GAME_AUTHOR	:= Toan Binh Company

include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
