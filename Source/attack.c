#include "defs.h"
#include "data.h"
#include "protos.h"

#include <stdbool.h>
#include <stdio.h>

void init_attacks() {
    int i;
    int j;

    /* Reset */
    for (i = 0; i < NO_SQUARES; ++i) {
        for (j = 0; j < NO_SQUARES; ++j) {
            attacks[i][j] = NONE;
        }
    }

    /* Init attack table */
    for (i = 0; i < NO_SQUARES; ++i) {
        /* Find piece */
        if (piece[i] != no_piece) {
            /* Init piece's attacks*/
            update_attacks(-1, i);
        }
    }
}

/*  TODO: Update attacks of sliding pieces (using the same
    update_attacks function with -1 as from argument),
    if they could not attack because of moved piece blocking */
void update_attacks(int f, int t) {
    int i;
    int j;
    int n;

    int blocking; /* Used for tactical entries generation
                     (e.g. pins, discovered attacks and etc.) */

    /*  Remove previous attacks by the piece, if piece moved (that doesn't 
        happen during initialization, when from square setted to -1) */
    if (f != -1) {
        for (i = 0; i < NO_SQUARES; ++i) {
            attacks[i][f] = NONE;
        }
    }


    for (j = 0; j < offsets[piece[t]]; ++j) {
        /* Reset blocking piece from previous offset itteration */
        blocking = -1;

        for (n = t;;) {
            n = mailbox[mailbox81[n] + offset[color[t]][piece[t]][j]];

            if (n == -1)
                break;

            /* If there is a piece */
            if (piece[n]) {
                /*  ... which is friendly */
                if (color[n] == color[t]) {
                    /* If there is no piece in the middle */
                    if (blocking == -1) {
                        attacks[n][t] = DEFENDER;
                    }
                    /* If there is a piece in the middle*/
                    else {
                        /* ... and it is friendly */
                        if (color[blocking] == color[t]) {
                            break;
                        }
                        /* ... and it is hostile */
                        else {
                            attacks[n][t] = X_DEFENDER;
                        }
                    }    
                }
                /* ... which is hostile */
                else {
                    /* If there are no any piece in the middle (direct attack) */
                    if (blocking == -1) {
                        attacks[n][t] = ATTACKER;
                    }
                    else {
                        /* If piece in the middle is friendly (discovered attack) */
                        if (color[blocking] == color[t]) {
                            tact_push(t, n, DISC_ATT, blocking);
                        }
                        /* If piece in the middle is hostile (pin) */
                        else {
                            if (piece_value[piece[n]] > piece_value[piece[t]]) {
                                tact_push(t, blocking, PIN, n);
                            }
                        }
                        attacks[n][t] = X_ATTACKER;
                    } 
                }

                /* If there is already a piece in the midle */
                if (blocking != -1) {
                    break;
                }
                blocking = n;
            }
            /* If square is empty */
            else {
                if (blocking == -1) {
                    attacks[n][t] = ATTACKER;
                }
                else {
                    attacks[n][t] = X_ATTACKER;
                }
            }
            
            if (!slide[piece[t]][j])
                break;
        }
    }
}


bool is_defended(int sq) {
    int i;

    for (i = 0; i < NO_SQUARES; ++i) {
        if (attacks[sq][i] == DEFENDER) {
            return true;
        }
    }

    return false;
}

bool is_attacked_by(int sq, enum Color side) {
    int i;

    for (i = 0; i < NO_SQUARES; ++i) {
        if (((attacks[sq][i] == ATTACKER) || (attacks[sq][i] == DEFENDER)) && (color[i] == side)) {
            return true;
        }
    }

    return false;
}