/* board.c */
void init_board();
void init_hash();
int hash_rand();
void set_hash();
bool in_check(enum Color s);
bool is_promotion_zone(int sq, enum Color side);
bool is_promotion_unopt(int sq, enum Color s, enum Piece p);

bool attack(int sq, enum Color s);
bool attacks_from(int f, int t, enum Piece p, enum Color s);

int intersectRankFile(int a, int b);
int intersectDiaAnt(int a, int b);

/* main.c */
void load_sfen(char *sfen);

void show_board();
void show_tact();
void show_xref();

/* for attacks.c Debug*/
void show_attacks();
void show_attack_sq(int sq);

void print_piece(int p);
void print_position(int p);

int char2piece(char c, bool isPromoted);

/* eval.c */
int eval();

void get_ties();
void get_promotion_ties_sq(int sq, enum Color def_side);

void get_bishop_forks();
void get_rook_forks();

void tact_push(int from, int to, int type, int target);

void xref_init();

void gen_xref(int f, int t);
void xref_push(char from, char to, char bits);

/* attack.c */
void init_attacks();
void update_attacks(int f, int t);

bool is_defended(int sq);
bool is_attacked_by(int sq, enum Color side);