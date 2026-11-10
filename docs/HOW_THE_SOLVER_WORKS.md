# How our solver works

We made the solver follow the same layer by layer method a person uses on a real cube.
There are seven stages. The first layer is the bottom face (yellow) and the last layer is
the top face (white).

1. bottom cross
2. bottom corners
3. middle layer
4. top cross
5. turn the top corners
6. place the top corners
7. place the top edges

## The idea
1. We copy the cube into a list of 54 numbers.
2. For each stage (and for each piece in stages 1 to 3) we try short sequences of moves.
   The moves are single turns or well known algorithms like `R U R' U'`.
3. After each sequence we check one thing: is the goal of this stage reached, and is
   everything from the earlier stages still in place?
4. The first sequence that passes is kept and we go on to the next piece or stage.

We try every sequence of 0 moves, then of 1, then of 2 and so on, so the first answer found
is the shortest one for that piece. This is called iterative deepening.

## Why it works
- A piece is solved when each of its stickers has the same colour as the centre sticker of
  the face it is on. The centres never move, so they are a fixed reference.
- The goal check of every stage also checks all earlier pieces, so a stage cannot finish
  while it breaks earlier work.
- Each algorithm is also tried turned to every side of the cube (`addrot` in `solver.c`).
- At the end of a stage the extra moves are removed: `U U'` disappears and `U U U` becomes `U'`.

## Numbers
- About 120 quarter turns on average, at most about 190.
- A few milliseconds to work out. It is not the shortest possible solution, but it is one a
  person can follow, which is what we wanted for the demo.
- The turns of each face are not typed in by hand. `cube_setup` in `cube.c` works them out from the
  3D position of every sticker, which gave us much less code and fewer typing mistakes.

## How we checked it
- `tests/tests_cube_solver.c` turns a face four times, turns and turns back, repeats
  `R U R' U'` six times, and solves 2000 random cubes.
- Earlier we also compared the generated turns with a hand written version on 100,000
  random moves and they matched every time.
