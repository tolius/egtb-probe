# EGTB Probe

This is a program for reading data from the [antichess](https://en.wikipedia.org/wiki/Antichess) and [atomic chess](https://en.wikipedia.org/wiki/Atomic_chess) endgame tablebases (lichess rules) with DTW (Depth To Win) metric.

The variant is chosen at compile time:
- **egtb_probe_anti** reads the antichess tables (`.an0`, all 714 tables with 2-4 pieces),
- **egtb_probe_atomic** reads the atomic tables (`.at0`, all 145 tables with 3-5 pieces).

The tables are loaded from the folder given as the first argument, or from the `EGTB` folder next to the program. The program runs its tests, then shows the moves of the position entered as FEN with their DTW (`#n`: the winner's number of moves, negative if the move loses; `*`: a cursed win or a blessed loss because of the 50-move rule) and DTZ. Enter a move's number to play it, `t` to rerun the tests, `q` to exit.

The following code is used in the program:
- [Syzygy](https://github.com/mcostalba/Stockfish/tree/master/src/syzygy) (modified)
- [Multi-Variant Stockfish](https://github.com/ddugovic/Stockfish/tree/146269195b1b6a5e9d1121d9fd5767668a48a2a6) (modified)
- Dictzip from [dictd 1.12.1](https://sourceforge.net/projects/dict/) with [Tvangeste's tweaks](https://github.com/Tvangeste/dictzip-win32/tree/bb996c999e9f437b1abb98d941a0a7a98ba82f67) (modified)
- [zlib 1.3.0.1](https://github.com/madler/zlib/tree/643e17b7498d12ab8d15565662880579692f769d)

## License

This code is released under the GPLv3+ license.
