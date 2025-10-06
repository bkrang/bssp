#include "defs.h"
#include "data.h"
#include "protos.h"
#include <stdio.h>
#include <stdbool.h>

int piece_mat[2];

void eval_mat() {
    int i;
    for (i = 0; i < NO_SQUARES; ++i) {
        piece_mat[color[i]] += piece_value[piece[i]];
    }
}

int eval() {
    int score[2];

    tact_size = 0;
    xref_size = 0;
    init_attacks();

    get_ties();

    xref_init();

    eval_mat();

    score[white] = piece_mat[white];
    score[black] = piece_mat[black];

    /* Return score depending on side */
    if (side == white) {
        return score[white] - score[black];
    }
    return score[black] - score[white];
}

/* SUPER-SOMA strange implementation */

// A1 and A2

void get_ties() {
    int i;
    int j;

    int best_att;
    int best_def;

    for (i = 0; i < NO_SQUARES; ++i) {
        /* Defending material */
        if (piece[i]) {
            best_att = -1;
            best_def = -1;
            for (j = 0; j < NO_SQUARES; ++j) {
                if (attacks[i][j] == ATTACKER) {
                    if (best_att != -1 && piece_value[piece[best_att]] <= piece_value[piece[j]]) {
                        continue;
                    }
                    best_att = j;
                }
                else if (attacks[i][j] == DEFENDER) {
                    if (best_def != -1 && piece_value[piece[best_def]] <= piece_value[piece[j]]) {
                        continue;
                    }
                    best_def = j;
                }
            }
            
            if (best_att != -1 && best_def != -1) {
                tact_push(best_att, i, TIE, best_def);
            }
        }
        /* White pieces' promotion prevention */
        /*
        else if (ROW(i) > 5) {
            get_promotion_ties_sq(i, black);
        }
        */
        /* Black pieces' promotion prevention */
        /*
        else if (ROW(i) < 3) {
            get_promotion_ties_sq(i, white);
        }
        */
    }
}

void get_promotion_ties_sq(int sq, enum Color def_side) {
    int j;
    int prom_def = -1;
    /* Find cheapest white defender */
    for (j = 0; j < NO_SQUARES; ++j) {
        if (attacks[sq][j] == ATTACKER && color[j] == def_side) {
            
            if (prom_def != -1 && piece_value[piece[prom_def]] <= piece_value[piece[j]]) {
                continue;
            }
            
            prom_def = j;
        }
    }

    /* If there is any possible defender */
    if (prom_def != -1) {
        for (j = 0; j < NO_SQUARES; ++j) {
            /* For each black attacker (potential promotable peace) */
            if (attacks[sq][j] == ATTACKER && color[j] == (def_side^1)) {
                if (promotion[piece[j]]) {
                    print_piece(j);
                    print_position(j);

                    printf(" ---> ");

                    print_piece(sq);
                    print_position(sq);

                    printf("\n");
                }
            }
        }
    }
};

void tact_push(int from, int to, int type, int target) {
    tact_entry *t;

    t = &tact_data[tact_size++];
    t->from = (char)from;
    t->to = (char)to;
    t->type = (char)type;
    t->target = (char)target;
}

/*  Creates XREF table which will be later used by SUPER-SOMA algorithm */
void xref_init() {
    int i;
    int j;

    for (i = 0; i < NO_SQUARES; ++i) {
        if (piece[i]) {
            for (j = 0; j < NO_SQUARES; ++j) {
                if (attacks[i][j] == ATTACKER) {
                    gen_xref(j, i);
                }
            }
        }
    }

    get_bishop_forks();
    get_rook_forks();
}

void get_bishop_forks() {
    int i;
    int j;
    int k;

    /* intersect square */
    int xsq;

    for (i = 0; i < NO_SQUARES; ++i) {
        
        /* If there is no piece */
        if (!piece[i]) {
            continue;
        }

        if (!is_defended(i) || piece_value[piece[i]] >= piece_value[bishop]) {

            /* Go only though squares of the same parity (color), as first piece */
            for (j = i & 1; j < NO_SQUARES; j += 2) {
                
                /* You can't create fork by attacking the same piece */
                if (i == j) {
                    continue;
                }    

                /* Pieces in fork must be of the same color */
                if (color[i] != color[j]) {
                    continue;
                }

                if (!is_defended(j) || piece_value[piece[j]] >= piece_value[bishop]) {
                    xsq = intersectDiaAnt(i, j);

                    if (xsq != -1) {
                        if (!attacks_from(xsq, i, bishop, color[i]^1)) {
                            continue;
                        }
                        if (!attacks_from(xsq, j, bishop, color[j]^1)) {
                            continue;
                        }

                        /* Skip, if square is controlled/defended by other side */
                        if (is_attacked_by(xsq, color[i])) {
                            continue;
                        }

                        
                        for (k = 0; k < NO_SQUARES; ++k) {
                            /* For each bishop of the corresponding color */
                            if ((piece[k] == bishop) && (color[k] == (color[i]^1))) {
                                /* If bishop can reach the fork square */
                                if (attacks_from(k, xsq, bishop, color[k])) {
                                    gen_xref(k, xsq);
                                }
                            }
                        }

                        /* If there is bishop in hand */
                        if (hands[(color[i]^1)][bishop-1] > 0) {
                            gen_xref(-bishop, xsq);
                        }
                    }
                }
            }
        }
    }
}

void get_rook_forks() {
    int i;
    int j;
    int k;
    int l;

    /* intersect square */
    int xsq;

    for (i = 0; i < NO_SQUARES; ++i) {
        
        /* If there is no piece */
        if (!piece[i]) {
            continue;
        }

        if (!is_defended(i) || piece_value[piece[i]] >= piece_value[rook]) {

            for (j = 0; j < NO_SQUARES; ++j) {
                
                /* You can't create fork by attacking the same piece */
                if (i == j) {
                    continue;
                }

                /* Pieces in fork must be of the same color */
                if (color[i] != color[j]) {
                    continue;
                }

                if (!is_defended(j) || piece_value[piece[j]] >= piece_value[rook]) {
                    /*  If possible forked pieces are on the same file */
                    if (COL(i) == COL(j)) {
                        /*  If, would the rook be placed in the position of one
                            of possible forked pieces, it could not reach the other
                            it means there is piece in the middle between the two
                            so fork is not possible. */
                        if (!attacks_from(j, i, rook, color[i]^1)) {
                            continue;
                        }

                        for (xsq = i + 1; xsq < j; xsq += 9) {
                            /* Skip, if square is controlled/defended by other side */
                            if (is_attacked_by(xsq, color[i])) {
                                continue;
                            }

                            
                            for (k = 0; k < NO_SQUARES; ++k) {
                                /* For each rook of the corresponding color */
                                if ((piece[k] == rook) && (color[k] == (color[i]^1))) {
                                    /* If rook can reach the fork square */
                                    if (attacks_from(k, xsq, rook, color[k])) {
                                        gen_xref(k, xsq);
                                    }
                                }
                            }

                            /* If there is rook in hand */
                            if (hands[(color[i]^1)][rook-1] > 0) {
                                gen_xref(-rook, xsq);
                            }
                        }
                    }
                    /*  If possible forked pieces are on the same rank */
                    else if (ROW(i) == ROW(j)) {
                        /*  If, would the rook be placed in the position of one
                            of possible forked pieces, it could not reach the other
                            it means there is piece in the middle between the two
                            so fork is not possible. */
                        if (!attacks_from(j, i, rook, color[i]^1)) {
                            continue;
                        }

                        for (xsq = i + 1; xsq < j; ++xsq) {
                            /* Skip, if square is controlled/defended by other side */
                            if (is_attacked_by(xsq, color[i])) {
                                continue;
                            }

                            
                            for (k = 0; k < NO_SQUARES; ++k) {
                                /* For each rook of the corresponding color */
                                if ((piece[k] == rook) && (color[k] == (color[i]^1))) {
                                    /* If rook can reach the fork square */
                                    if (attacks_from(k, xsq, rook, color[k])) {
                                        gen_xref(k, xsq);
                                    }
                                }
                            }

                            /* If there is rook in hand */
                            if (hands[(color[i]^1)][rook-1] > 0) {
                                gen_xref(-rook, xsq);
                            }
                        }
                    }
                    /*  If pissible forked pieces are on different ranks and files */
                    else {
                        xsq = intersectRankFile(i, j);

                        if (xsq != -1) {
                            if (!attacks_from(xsq, i, rook, color[i]^1)) {
                                continue;
                            }
                            if (!attacks_from(xsq, j, rook, color[j]^1)) {
                                continue;
                            }

                            /* Skip, if square is controlled/defended by other side */
                            if (is_attacked_by(xsq, color[i])) {
                                continue;
                            }

                            
                            for (k = 0; k < NO_SQUARES; ++k) {
                                /* For each rook of the corresponding color */
                                if ((piece[k] == rook) && (color[k] == (color[i]^1))) {
                                    /* If rook can reach the fork square */
                                    if (attacks_from(k, xsq, rook, color[k])) {
                                        gen_xref(k, xsq);
                                    }
                                }
                            }

                            /* If there is rook in hand */
                            if (hands[(color[i]^1)][rook-1] > 0) {
                                gen_xref(-rook, xsq);
                            }
                        }
                    }
                }
            }
        }
    }
}

/*  If "from" square is negative, the absolute value (-f)
    indicates the type of piece and not the position */

void gen_xref(int f, int t) {
    int bits = 0;

    /* If the threat is a drop */
    if (f < 0 && !piece[t]) {
        bits |= DROP;
        xref_push(f, t, bits);
        return;
    }

    if (piece[t]) {
        bits |= CAPTURE;
    }

    /*  If piece attacks square belonging to
        promotion zone and piece is promotable */
    if (is_promotion_zone(t, color[f]) && promotion[piece[f]]) {
        xref_push(f, t, bits | PROMOTE);
    }
    /* If promotion isn't necessary and only legal move */
    if (!is_promotion_unopt(t, color[f], piece[f])) {
        xref_push(f, t, bits);
    }
}

void xref_push(char from, char to, char bits) {
    xref_entry *x;

    x = &xref[xref_size++];
    
    x->m.b.from = from;
    x->m.b.to = to;
    x->m.b.bits = bits;

    x->bdricrdx = 0;

    x->val = 0;
    x->first = 0;
    x->weight = 0;
}