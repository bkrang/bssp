#include <stdbool.h>

#define GEN_STACK 2000
#define MAX_PLY 32
#define HIST_STACK 800

#define XREF_STACK 512

#define NO_PIECES 14

#define NO_SQUARES 81
#define NO_COLS 9
#define NO_ROWS 9

#define ROW(x) (x / 9)
#define COL(x) (x % 9)

enum Color {
	neutral = -1,
	black, // gote
	white, // sente
};

/*	p prefix stands for Promoted	*/
enum Piece {
	no_piece,
	
	pawn,
	silver,
	knight,	
	king,
	
	gold,
	ppawn,
	plance,
	pknight,
	psilver,

	lance,
	rook,	prook,
	bishop,	pbishop,
};

#define CAPTURE 1
#define DROP	2
#define PROMOTE 32

typedef struct {
	char from;
	char to;
	char bits;
} move_word;

typedef union {
	move_word b;
	int u;
} move;

typedef struct {
	move m;
	int score;
} gen_t;

typedef struct {
	move m;
	char capture;
	int hash;
} hist_t;

/* Evaluation */

#define PIN         0x0
#define TIE         0x1 
#define DISC_ATT    0x2
#define SCREW		0x3

typedef struct {
    char from;
    char to;
    char type;      /*  Type of tactical entry */
    char target;    /*  Tied piece or piece that
                        is in danger because of pinning */
} tact_entry;

#define NONE        0x0
#define ATTACKER    0x1
#define DEFENDER    0x2

#define X_DEFENDER  0x3
#define X_ATTACKER  0x4

/* SUPER SOMA */

typedef struct {
	move m;
	
	/*	b		= Threat can be blocked
		d		= Threat can be defended by some other piece
		r		= Threatened piece can run from threat
		i		= Threatened piece has no safe moves (Immobile)
		c(+)	= Move gives check
		s		is omitted (ANDing with char,
				whose bdr bits setted to 1 does the same,
				allowing to safe last bit for "x")
		r		= Target is tied to defending another piece
		d		= Threat does immedietly capture, e.g. Fork
		x		= Entry is currently active (can be triggered later)
	*/
	char bdricrdx; 
	
	char val;
	char first;
	char weight;
} xref_entry;

#define BLOCKED		128
#define DEFENDED	64
#define RUN			32
#define IMMOBILE	16
#define CHECK		8

#define DEFENDING	4
#define FORK		2
#define ACTIVE		1

#define NEUTRALISABLE	224 // BLOCKED + DEFENDED + RUN