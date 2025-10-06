#include <stdbool.h>
#include <stdlib.h>

#include "defs.h"
#include "data.h"
#include "protos.h"

void init_board() {
    int i, j;

    // Init board
    for (i = 0; i < 81; ++i) {
        color[i] = init_color[i];
        piece[i] = init_piece[i];
    }

    // Init hands
    for (i = 0; i < 2; ++i) {
        for (j = 0; j < NO_PIECES; ++j) {
            hands[i][j] = init_hands[i][j];
        }
    }

    side = black;
    xside = white;

    ply = 0;
    hply = 0;
    set_hash();
}

void init_hash() {
    int i, j, k;

    srand(0);

    for (i = 0; i < 2; ++i) {
        for (j = 0; j < NO_PIECES; ++j) {
            for (k = 0; k < NO_SQUARES; ++k) {
                hash_piece[i][j][k] = hash_rand();
                hash_inhand_piece[i][j][k] = hash_rand();
            }
        }
    }

    hash_side = hash_rand();
}

int hash_rand() {
    int i;

    int r = 0;

    for (i = 0; i < 32; ++i) {
        r ^= rand() << i;
    }

    return r;
}

/*  set_hash() uses the modified (shogi suitable) Zobrist method of
    generating a unique number (hash) for the current position  */

void set_hash() {
    int i;

    hash = 0;

    // Hashes for pieces on board
    for (i = 0; i < NO_SQUARES; ++i) {
        if (color[i] != neutral) {
            hash ^= hash_piece[color[i]][piece[i]][i];
        }
    }

    // Hashes for pieces in hand
    for (i = 0; i < NO_PIECES; ++i) {
        if (hands[side][i] > 0) {
            hash ^= hash_inhand_piece[side][i][hands[side][i]]; // XORs board hash with hash of piece amount in hand
        }
    }

    if (side == white) {
        hash ^= hash_side;
    }
}

bool in_check(enum Color s) {
    int i;

    for (i = 0; i < NO_SQUARES; ++i) {
        if (piece[i] == king && color[i] == s) {
            return attack(i, (s ^ 1));
        }
    }

    return true;
}

bool is_promotion_zone(int sq, enum Color s) {
    switch (s) {
        case black:
            return (ROW(sq) < 3);
        case white:
            return (ROW(sq) > 5);
        default:
            exit(1);
    }
}

/*  Checks, if promotion unoptional,
    e.g. necessary for given peace */
bool is_promotion_unopt(int sq, enum Color s, enum Piece p) {
    switch (p) {
        case knight:
            /* For white knight */
            if (s && (ROW(sq) > 6 )) {
                return true;
            }
            /* For black knight */
            else if (ROW(sq) < 2) {
                return true;
            }
            break;
        case pawn:
        case lance:
            /* For white pawn or lance */
            if (s && ROW(sq) > 7) {
                return true;
            }
            /* For black pawn or lance */
            else if (ROW(sq) < 1) {
                return true;
            }
            break;
        default:
            break;
    }
    return false;
}

bool attack(int sq, enum Color s) {
    int i, j, n;

    for (i = 0; i < NO_SQUARES; ++i) {
        if (color[i] == s) {
            for (j = 0; j < offsets[piece[i]]; ++j) {
                for (n = i;;) {
                    n = mailbox[mailbox81[n] + offset[s][piece[i]][j]];

                    if (n == -1)
                        break;
                    if (n == sq)
                        return true;
                    if (color[n] != neutral)
                        break;
                    if (!(slide[piece[i]][j]))
                        break;
                }
            }
        }
    }

    return false;
}

bool attacks_from(int f, int t, enum Piece p, enum Color s) {
    int i;
    int n;

    for (i = 0; i < offsets[p]; ++i) {

        /* Dont check offstets in wrong direction */
        if (((f-t) < 0) && (offset[s][p][i] < 0)) {
            continue;
        }

        for (n = f;;) {
            n = mailbox[mailbox81[n] + offset[s][p][i]];

            if (n == -1)
                break;
            if (n == t)
                return true;
            if (color[n] != neutral)
                break;
            if (!(slide[p][i]))
                break;
        }
    }

    return false;
}

int intersectRankFile(int a, int b) {
    return (8*ROW(a) + COL(b));
}

int intersectDiaAnt(int a, int b) {
    if ((a + b) & 1) {
        return -1;
    }

    int sq = (10 * (ROW(b) + COL(b)) + 8 * (ROW(a) - COL(a)))/2;

    if (sq < 0 || sq > 80) {
        return -1;
    }

    if (sq == a || sq == b) {
        return -1;
    }

    return sq;
}

void gen_push(int from, int to, int bits) {
    gen_t *g;

    g = &gen_dat[first_move[ply+1]++];
    g->m.b.from = from;
    g->m.b.to = to;
    g->m.b.bits = (char)bits;
}

/**/
void gen_promote(int from, int to, int bits) {
    gen_t *g;

    g = &gen_dat[first_move[ply+1]++];
    g->m.b.from = from;
    g->m.b.to = to;
    g->m.b.bits = (char)(bits | PROMOTE);


}