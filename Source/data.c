#include "defs.h"
#include <stdbool.h>

/* board represantation */
enum Color color[81];
enum Piece piece[81];


int hands[2][NO_PIECES];	/* Different*/

int side;	/* the side to move */
int xside;	/* the side not to move */
int hash;	/* unique number that corresponds to a position*/
int ply;	/* number of half-moves (ply) since
			   the root of search tree */
int hply;	/* h stands for history; number of half-moves since
			   the beginning of the game. */

/* gen_dat is some memory for move lists that are created by the move
   generators. The move list for ply n starts at first_move[n] and ends
   at first_move[n + 1]. */
gen_t gen_dat[GEN_STACK];
int first_move[MAX_PLY];

/* the history heuristic array (used for move ordering) */
int history[81][81];

/* the array for hist_t's; needed for taking back moves */
hist_t hist_dat[HIST_STACK];

/* random numbers for hash computing */
int hash_piece[2][NO_PIECES][NO_SQUARES];
int hash_inhand_piece[2][NO_PIECES][NO_SQUARES];
int hash_side;

/* Mailbox. */

int mailbox81[NO_SQUARES] = {
	 23,  24,  25,  26,  27,  28,  29,  30,  31,
	 34,  35,  36,  37,  38,  39,  40,  41,  42,
	 45,  46,  47,  48,  49,  50,  51,  52,  53,
	 56,  57,  58,  59,  60,  61,  62,  63,  64,
	 67,  68,  69,  70,  71,  72,  73,  74,  75,
	 78,  79,  80,  81,  82,  83,  84,  85,  86,
	 89,  90,  91,  92,  93,  94,  95,  96,  97,
	100, 101, 102, 103, 104, 105, 106, 107, 108,
	111, 112, 113, 114, 115, 116, 117, 118, 119,
};

int mailbox[(NO_COLS+2)*(NO_ROWS+4)] = {
	-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
	-1,  0,  1,  2,  3,  4,  5,  6,  7,  8, -1,
	-1,  9, 10, 11, 12, 13, 14, 15, 16, 17, -1,
	-1, 18, 19, 20, 21, 22, 23, 24, 25, 26, -1,
	-1, 27, 28, 29, 30, 31, 32, 33, 34, 35, -1,
	-1, 36, 37, 38, 39, 40, 41, 42, 43, 44, -1,
	-1, 45, 46, 47, 48, 49, 50, 51, 52, 53, -1,
	-1, 54, 55, 56, 57, 58, 59, 60, 61, 62, -1,
	-1, 63, 64, 65, 66, 67, 68, 69, 70, 71, -1,
	-1, 72, 73, 74, 75, 76, 77, 78, 79, 80, -1,
	-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

/*	Slide, offsets and offset are basically the vectors that
	pieces can move in. The only two difference from TSCP is
	that each movement direction has its own slide flag and
	offset has 2 separate arrays for 2 sides (could be done
	with ). */

bool slide[NO_PIECES+1][8] = {
	{false, false, false, false, false, false, false, false},	// No Piece
	
	{false, false, false, false, false, false, false, false},	// Pawn
	{false, false, false, false, false, false, false, false},	// Silver
	{false, false, false, false, false, false, false, false},	// Knight
	{false, false, false, false, false, false, false, false},	// King

	{false, false, false, false, false, false, false, false},	// Gold
	{false, false, false, false, false, false, false, false},	// Promoted Pawn
	{false, false, false, false, false, false, false, false},	// Promoted Lance
	{false, false, false, false, false, false, false, false},	// Promoted Knight
	{false, false, false, false, false, false, false, false},	// Promoted Silver

	{true, false, false, false, false, false, false, false},	// Lance
	{true, true, true, true, false, false, false, false},		// Rook
	{true, true, true, true, false, false, false, false},		// Promoted Rook
	{true, true, true, true, false, false, false, false},		// Bishop
	{true, true, true, true, false, false, false, false}		// Promoted Bishop
};

int offsets[NO_PIECES+1] = {
	0, 1, 5, 2, 8,
	6, 6, 6, 6, 6,
	1, 4, 8, 4, 8
};

int offset[2][NO_PIECES+1][8] = {
	// Sente (Black)
	{
		{0, 0, 0, 0, 0, 0, 0, 0},				// No Piece

		{-11, 0, 0, 0, 0, 0, 0, 0},				// Pawn
		{-12, -11, -10, 12, 10, 0, 0, 0},		// Silver
		{-23, -21, 0, 0, 0, 0, 0, 0},			// Knight
		{-11, -1, 1, 11, -12, -10, 10, 12},		// King

		{-12, -11, -10, -1, 1, 11, 0, 0},		// Gold
		{-12, -11, -10, -1, 1, 11, 0, 0},		// Promoted Pawn
		{-12, -11, -10, -1, 1, 11, 0, 0},		// Promoted Lance
		{-12, -11, -10, -1, 1, 11, 0, 0},		// Promoted Knight
		{-12, -11, -10, -1, 1, 11, 0, 0},		// Promoted Silver

		{-11, 0, 0, 0, 0, 0, 0, 0},				// Lance
		{-11, -1, 1, 11, 0, 0, 0, 0},			// Rook
		{-11, -1, 1, 11, -12, -10, 10, 12},		// Promoted Rook
		{-12, -10, 10, 12, 0, 0, 0, 0},			// Bishop
		{-12, -10, 10, 12, -11, -1, 1, 11}		// Promoted Bishop
	},

	// Gote (White)
	{
		{0, 0, 0, 0, 0, 0, 0, 0},				// No Piece

		{11, 0, 0, 0, 0, 0, 0, 0},				// Pawn
		{12, 11, 10, -12, -10, 0, 0, 0},		// Silver
		{23, 21, 0, 0, 0, 0, 0, 0},				// Knight
		{11, 1, -1, -11, 12, 10, -10, -12},		// King

		{12, 11, 10, 1, -1, -11, 0, 0},			// Gold
		{12, 11, 10, 1, -1, -11, 0, 0},			// Promoted Pawn
		{12, 11, 10, 1, -1, -11, 0, 0},			// Promoted Lance
		{12, 11, 10, 1, -1, -11, 0, 0},			// Promoted Knight
		{12, 11, 10, 1, -1, -11, 0, 0},			// Promoted Silver

		{11, 0, 0, 0, 0, 0, 0, 0},				// Lance
		{11, 1, -1, -11, 0, 0, 0, 0},			// Rook
		{11, 1, -1, -11, 12, 10, -10, -12},		// Promoted Rook
		{12, 10, -10, -12, 0, 0, 0, 0},			// Bishop
		{12, 10, -10, -12, 11, 1, -1, -11}		// Promoted Bishop
	}
};

/*	Promotions array. Indicates, into what piece can promote.
	Unpossibility of promotion endicated with 0 */
int promotion[NO_PIECES + 1] = {
		0,			// No Piece

		ppawn,		// Pawn
		psilver,	// Silver
		pknight,	// Knight
		0,			// King

		0,			// Gold
		0,			// Promoted Pawn
		0,			// Promoted Lance
		0,			// Promoted Knight
		0,			// Promoted Silver

		plance,		// Lance
		prook,		// Rook
		0,			// Promoted Rook
		pbishop,	// Bishop
		0			// Promoted Bishop
};

/* The piece letters for print_board() */
char *piece_char[NO_PIECES+1] = {
	"  ",		// Empty
	
	" P",		// Pawn
	" S",		// Silver General
	" N",		// Knight
	" K",		// King

	" G",		// Golden General
	"+P",		// Promoted Pawn
	"+L",		// Promoted Lance 
	"+N",		// Promoted Knight
	"+S",		// Promoted Silver General
	
	
	" L",		// Lance, 
	" R", "+R",	// Rook, Promoted Rook
	" B", "+B"	// Bishop, Promoted Bishop
};

int init_color[NO_SQUARES] = {
	white, white, white, white, white, white, white, white, white,
	neutral, white, neutral, neutral, neutral, neutral, neutral, white, neutral,
	white, white, white, white, white, white, white, white, white,
	neutral, neutral, neutral, neutral, neutral, neutral, neutral, neutral, neutral,
	neutral, neutral, neutral, neutral, neutral, neutral, neutral, neutral, neutral,
	neutral, neutral, neutral, neutral, neutral, neutral, neutral, neutral, neutral,
	black, black, black, black, black, black, black, black, black,
	neutral, black, neutral, neutral, neutral, neutral, neutral, black, neutral,
	black, black, black, black, black, black, black, black, black,
};

int init_piece[NO_SQUARES] = {
	lance, knight, silver, gold, king, gold, silver, knight, lance,
	no_piece,  rook, no_piece, no_piece, no_piece, no_piece, no_piece, bishop, no_piece,
	pawn, pawn, pawn, pawn, pawn, pawn, pawn, pawn, pawn,
	no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece,
	no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece,
	no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece, no_piece,
	pawn, pawn, pawn, pawn, pawn, pawn, pawn, pawn, pawn,
	no_piece, bishop, no_piece, no_piece, no_piece, no_piece, no_piece, rook, no_piece,
	lance, knight, silver, gold, king, gold, silver, knight, lance,
};

int init_hands[2][NO_PIECES] = {
	{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

/* Evaluation */

tact_entry tact_data[128];
int tact_size;

int attacks[NO_SQUARES][NO_SQUARES];

// Super SOMA test values
int piece_value[NO_PIECES+1] = {
	0,
    52,
    200,
    120,
    3999, // King has infinite value
    
    220,
    240,
    230,
    230,
    225,

    120,
    480,
    550,
    360,
    460
};

/*
int piece_value[NO_PIECES+1] = {
	0,
    53,
    261,
    118,
    1000000, // King has infinite value
    
    302,
    302,
    302,
    302,
    302,

    104,
    500,
    500,
    358,
    358
};
*/

/* SUPER SOMA */

xref_entry xref[XREF_STACK];
int xref_size;