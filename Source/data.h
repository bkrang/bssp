extern enum Color color[81];
extern enum Piece piece[81];
extern int hands[2][NO_PIECES];
extern int side;
extern int xside;
extern int hash;
extern int ply;
extern int hply;

extern gen_t gen_dat[GEN_STACK];
extern int first_move[MAX_PLY];
extern int history[81][81];
extern hist_t hist_dat[HIST_STACK];

extern int hash_piece[2][NO_PIECES][NO_SQUARES];
extern int hash_inhand_piece[2][NO_PIECES][NO_SQUARES];
extern int hash_side;

extern int mailbox[143];
extern int mailbox81[81]; 

extern int init_color[81];
extern int init_piece[81];
extern int init_hands[2][NO_PIECES];

extern int offsets[NO_PIECES+1];
extern int offset[2][NO_PIECES+1][8];
extern bool slide[NO_PIECES+1][8];

extern int promotion[NO_PIECES + 1];

extern char *piece_char[15];

/* Evaluation */
extern int piece_value[NO_PIECES];
extern tact_entry tact_data[128];
extern int tact_size;
extern int attacks[NO_SQUARES][NO_SQUARES];

/* SUPER SOMA */
extern xref_entry xref[XREF_STACK];
extern int xref_size;