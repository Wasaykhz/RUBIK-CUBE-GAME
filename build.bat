@echo off
REM only the RAYLIB line changes from pc to pc: the folder with raylib.h and libraylib.a
set RAYLIB=C:/raylib/raylib/src

gcc src/main.c src/cube.c src/solver.c src/game.c src/input.c src/render.c src/hud.c -o game.exe -std=c99 -Wall -Wextra -I src -I %RAYLIB% -L %RAYLIB% -lraylib -lopengl32 -lgdi32 -lwinmm
if %errorlevel%==0 (echo Build OK - run game.exe) else (echo Build FAILED)
