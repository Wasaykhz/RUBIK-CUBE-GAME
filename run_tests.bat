@echo off
REM Tests do not need raylib.
gcc -std=c99 -Wall -Wextra -I src -o tests/t_cube.exe tests/tests_cube_solver.c src/cube.c src/solver.c || goto end
gcc -std=c99 -Wall -Wextra -I src -o tests/t_game.exe tests/tests_game.c src/game.c src/cube.c src/solver.c || goto end
echo --- cube and solver (Wasy) ---
tests\t_cube.exe
echo --- game rules (Hayee) ---
tests\t_game.exe
:end
