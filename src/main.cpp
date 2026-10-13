#include "egtb.h"
#include "tb/egtb/tb_reader.h"
#include "tb/misc.h"

#include <algorithm> 
#include <tuple> 
#include <cctype>
#include <locale>
#include <iostream>
#include <iomanip>
#include <charconv>


using namespace std;


void test()
{
	constexpr int16_t DRAW = egtb::DRAW;
	using Test = tuple<string, int16_t, uint8_t, bool>;
#ifdef ATOMIC
	auto tests = {
		Test("8/8/8/8/8/8/8/kBBK4 w - - 0 1",          1,   1, true ), // KBBvK
		Test("8/8/8/8/8/2N5/8/k1BK4 w - - 0 1",        1,   1, true ), // KBNvK
		Test("8/8/8/8/8/K7/Pk6/B7 b - - 0 1",        -34,   6, true ), // KBPvK
		Test("8/8/8/8/8/8/1B6/bkK5 w - - 0 1",         1,   1, true ), // KBvKB
		Test("8/8/8/8/8/8/1n6/k3BK2 w - - 0 1",        3,   3, true ), // KBvKN
		Test("8/5B2/8/8/k7/8/3p4/K7 b - - 0 1",       51,   1, true ), // KBvKP
		Test("8/8/K7/8/8/k7/P7/7N b - - 0 1",        -36,   2, true ), // KNPvK
		Test("8/8/8/8/8/8/2N5/nkK5 w - - 0 1",         1,   1, true ), // KNvKN
		Test("8/8/1N6/8/5k2/8/1p6/7K b - - 0 1",      33,   1, true ), // KNvKP
		Test("8/8/8/8/7K/Pk6/P7/8 b - - 0 1",        -36,   4, true ), // KPPvK
		Test("2K5/8/8/8/1P6/8/7k/8 w - - 0 1",        23,   1, true ), // KPvK
		Test("3K4/8/8/4p3/8/4k3/1P6/8 w - - 0 1",     61,   1, true ), // KPvKP
		Test("8/8/8/8/8/3K3B/8/Qk6 b - - 0 1",       -20,  20, true ), // KQBvK
		Test("8/8/7N/8/8/8/1K6/Qk6 b - - 0 1",       -22,  22, true ), // KQNvK
		Test("8/8/8/8/5K2/P7/8/Q1k5 b - - 0 1",      -24,   2, true ), // KQPvK
		Test("8/8/8/8/8/1K6/8/1k4QQ b - - 0 1",      -16,  16, true ), // KQQvK
		Test("7Q/8/8/8/3K4/8/8/Rk6 b - - 0 1",       -18,  18, true ), // KQRvK
		Test("8/7Q/8/8/8/4K3/8/1k6 b - - 0 1",       -22,  22, true ), // KQvK
		Test("8/8/6b1/8/Q7/8/8/k2K4 b - - 0 1",      -50,  50, true ), // KQvKB
		Test("8/8/8/Q5n1/8/8/3K4/2k5 w - - 0 1",      33,  33, true ), // KQvKN
		Test("8/1K4Q1/k7/8/3p4/8/8/8 b - - 0 1",     -60,  16, true ), // KQvKP
		Test("2Q5/3q4/8/8/5k2/8/8/1K6 w - - 0 1",     15,  15, true ), // KQvKQ
		Test("8/8/8/8/8/2r5/8/Q1K2k2 w - - 0 1",      25,  25, true ), // KQvKR
		Test("8/8/8/8/8/8/K7/Rk4B1 b - - 0 1",       -38,  38, true ), // KRBvK
		Test("7R/7N/8/8/2K5/8/2k5/8 b - - 0 1",      -36,  36, true ), // KRNvK
		Test("8/8/8/8/K7/8/Pk6/R7 b - - 0 1",        -28,   4, true ), // KRPvK
		Test("8/8/8/8/4K3/8/8/RRk5 b - - 0 1",       -20,  20, true ), // KRRvK
		Test("8/8/8/8/8/3R4/1kb5/4K3 w - - 0 1",       9,   9, true ), // KRvKB
		Test("8/8/8/8/2R5/8/8/nk1K4 w - - 0 1",       11,  11, true ), // KRvKN
		Test("8/8/1p6/8/8/6RK/6k1/8 b - - 0 1",     -124,  35, true ), // KRvKP
		Test("8/8/8/8/8/8/3RK3/1kr5 w - - 0 1",        7,   7, true ), // KRvKR
		// The winner's slower line within the 50-move rule
		Test("8/8/8/K7/1p6/8/8/4R1k1 b - - 0 1",    -118,  99, true ),
		// The longest lines per category (3-5 pieces, pawns / pawnless, within the 50-move
		// rule / cursed) not covered above (cursed: DTZ > 100, stored as 101)
		Test("8/K7/8/8/1p6/8/8/6Rk b - - 0 1",      -122, 101, false), // KRvKP
		Test("7N/8/8/8/8/8/8/knKQ4 b - - 0 1",      -104, 100, true ), // KQNvKN
		Test("6K1/7k/8/8/5Q2/8/2n1N3/8 b - - 0 1",  -126, 101, false), // KQNvKN
		Test("kb6/8/8/P7/3P4/3K4/8/8 w - - 0 1",     145,   1, true ), // KPPvKB
		Test("8/6k1/7K/2P5/6n1/8/8/6N1 w - - 0 1",   167, 101, false), // KNPvKN
		// Checkmated: a loss in 0 plies. With the white king on b6 Ka7 would escape:
		// adjacent kings can't give check, so it's a draw.
		Test("k7/1Q6/2K5/8/8/8/8/8 b - - 0 1",         0,   0, true ),
		Test("k7/1Q6/1K6/8/8/8/8/8 b - - 0 1",      DRAW,   0, true ),
		// Draws: KRvK, bare kings
		Test("8/8/8/8/8/8/1R6/K6k w - - 0 1",       DRAW,   0, true ),
		Test("8/8/8/8/8/8/8/K6k w - - 0 1",         DRAW,   0, true ),
		// En passant capture next to the white king explodes it
		Test("8/8/8/8/Pp6/8/1K6/7k b - a3 0 1",        1,   1, true ),
		// With the 50-move counter: cursed (DTZ > 100 - counter) and not
		Test("8/8/1p6/8/8/6RK/6k1/8 b - - 99 1",    -124,    35, false),
	};
#else
	auto tests = {
		Test("7k/8/5K2/8/8/1R6/P7/8 w - - 99 1",   50,   2, false),
		Test("7k/8/5K2/8/8/1R6/P7/8 w - - 98 1",   50,   2, true ),
		Test("8/8/8/8/8/3k4/8/1R6 b - - 0 1",     -35,  35, true ),
		Test("8/8/8/8/8/P7/8/7k b - - 0 1",       -45,   2, true ),
		Test("8/8/K7/8/8/6b1/8/3b4 w - - 0 1",    -47,  45, true ),
		Test("8/4p3/8/8/8/P7/P7/8 w - - 99 105",   68,   1, true ),
		Test("2Q2R2/8/8/8/8/8/8/1K5k w - - 0 1",  110,  90, true ),
		Test("8/1P6/8/8/8/K2P4/8/2k5 w - - 0 1",  142,   9, true ),
		Test("8/5N2/5B2/8/k7/8/8/2K5 w - - 0 1",  148, 101, false),
		Test("8/8/8/8/8/5P2/1B6/2N3k1 w - - 0 1", 174, 101, false),
		Test("8/8/8/8/8/5Pp1/3B4/6N1 w - - 0 1",  174, 101, false),
		Test("8/8/8/5N2/8/B4P2/8/6k1 w - - 0 1",  162, 101, false),
		Test("8/8/8/8/3N4/B4P2/8/6k1 b - - 0 1", -161, 101, false),
		Test("8/5P2/8/8/3N4/B7/8/7k w - - 0 1",    72,   1, true ),
		Test("8/2NK4/8/8/8/B2k4/8/8 b - - 0 1",  -105, 101, false),
		Test("8/2NK4/8/8/8/B7/2k5/8 w - - 1 2",   104, 100, false),
		Test("8/2NK4/8/8/8/B7/2k5/8 w - - 0 1",   104, 100, true ),
		Test("8/8/8/8/k7/8/8/K3K1N1 w - - 0 1",   104, 100, true ),
		Test("8/8/8/8/k7/8/8/K3K1N1 w - - 1 2",   104, 100, false),
		Test("8/8/8/8/k7/8/4N3/K3K3 b - - 1 1",  DRAW,   0, true ),
		Test("8/8/8/8/1k6/8/4N3/K3K3 w - - 0 1", DRAW,   0, true ),
		Test("8/p7/8/1P6/7p/7R/8/8 b - - 0 25",     4,   1, true ),
		Test("8/8/8/pP6/7p/7R/8/8 w - a6 0 26",    -3,   1, true ),
	};
#endif
	for (auto& test : tests)
	{
		auto& fen = get<0>(test);
		auto& dtw = get<1>(test);
		auto& dtz = get<2>(test);
		auto& is_dtz_ok = get<3>(test);
		cout << "Test " << setw(40) << left << fen << ": ";
		auto data = probe_fen(fen);
		if (get<0>(data) != dtw)
			cout << "DTW " << get<0>(data) << " != " << dtw << " --> ERROR";
		else if (get<1>(data) != dtz)
			cout << "DTZ " << (int)get<1>(data) << " != " << (int)dtz << " --> ERROR";
		else if (get<2>(data) != is_dtz_ok)
			cout << "50-move rule flag: " << get<2>(data) << " != " << is_dtz_ok << " --> ERROR";
		else
			cout << "PASSED";
		cout << endl;
	}
}


void trim(string& s)
{
	s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); }));
	s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), s.end());
}


int main(int argc, char* argv[])
{
	init(argc, argv);
	// Tables: the folder given as the first argument, or EGTB next to the program
	string egtb_path = (argc > 1) ? string(argv[1]) : CommandLine::binaryDirectory + "EGTB";
	bool is_init = init_EGTB(egtb_path);
	if (!is_init)
	{
		cout << "\nError: Not all tablebase files have been loaded." << endl;
		close_TB();
		return -1;
	}

	test();
	cout << "\nEnter your FEN, or a number to select a move, or 'q' to exit:\n";

	string fen;
	vector<MoveInfo> moves;
	for (;;)
	{
		string s;
		getline(cin, s);
		trim(s);
		if (s == "quit" || s == "q")
			break;
		if (s == "test" || s == "t")
		{
			test();
			continue;
		}

		if (!fen.empty() && s.length() >= 1 && s.length() <= 2)
		{
			size_t val;
			auto res = from_chars(s.data(), s.data() + s.size(), val).ec;
			if (res != std::errc{} || val == 0 || val > moves.size())
				continue;
			fen = next_fen(fen, moves[val - 1].move);
			if (fen.empty())
				continue;
			cout << fen << "\n";
		}
		else
		{
			fen = s;
		}

		moves = get_endgame_moves(fen);
		size_t i = 0;
		for (auto& move : moves)
		{
			if (i != 0)
				cout << (i % 3 == 0 ? "\n" : "    ");
			i++;
			// The winner's number of moves (dtw is from the opponent's point of view;
			// negative: the move loses). Atomic games end with the winner's move (dtw 0:
			// this move wins), antichess games with the loser's move (dtw 0: a loss).
#ifdef ATOMIC
			int16_t num_full_moves = (move.dtw <= 0) ? (-move.dtw + 2) / 2 : ((-move.dtw - 1) / 2);
			const bool is_lost = false;
#else
			int16_t num_full_moves = (move.dtw < 0) ? (-move.dtw + 1) / 2 : ((-move.dtw - 1) / 2);
			const bool is_lost = (move.dtw == 0 && move.dtz == 0);
#endif
			string dtw = (abs(move.dtw) >= egtb::DRAW) ? "draw"
			           : is_lost                       ? "loss"
			           : move.is_dtz_ok                ? ("#" + to_string(num_full_moves))
			                                           : ("#" + to_string(num_full_moves) + "*"); // cursed-win or blessed-loss
			cout << setw(2) << right << i << ": " << setw(7) << left << move.san;
			cout << setw(5) << left << dtw << " DTZ=" << setw(3) << left << (int)move.dtz;
		}
		cout << endl;
	}

	close_TB();
	return 0;
}
