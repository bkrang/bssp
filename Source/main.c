#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <string.h>
#include <ctype.h>

#include "defs.h"
#include "data.h"
#include "protos.h"

int main(int argc, char *argv[]) {
	char s[256] = {0};

	init_hash();
	init_board();

	eval();

	for (;;) {
		printf("tnms> ");
		
		fgets(s, 255, stdin);
		s[strlen(s) - 1] = '\0';

		if (!strcmp(s, "d")) {
			show_board();
			continue;
		}
		if (!strcmp(s, "safeking")) {
			printf("Sente's king is ");
			if (in_check(black)) {
				printf("unsafe! : (");
			}
			else {
				printf("safe! : )");
			}
			printf("\n");

			printf("\nGote's king is ");
			if (in_check(white)) {
				printf("unsafe! : (");
			}
			else {
				printf("safe! : )");
			}
			printf("\n");
			continue;
		}
		if (!strcmp(s, "showtact")) {
			show_tact();
			continue;
		}
		if (!strcmp(s, "loadsfen")) {

			printf("Enter SFEN:\n");

			fgets(s, 255, stdin);
			load_sfen(s);
			continue;
		}
		if (!strcmp(s, "showattacks")) {
			show_attacks();
			continue;
		}
		if (!strcmp(s, "showattack")) {
			printf("Enter square index: ");

			fgets(s, 255, stdin);
			s[strlen(s) - 1] = '\0';

			show_attack_sq(atoi(s));

			continue;
		}
		if (!strcmp(s, "showxref")) {
			show_xref();
			continue;
		}
		if (!strcmp(s, "intersectDA")) {
			printf("Enter square A: ");
			
			fgets(s, 255, stdin);
			s[strlen(s) - 1] = '\0';

			int a = atoi(s);

			printf("Enter square B: ");
			
			fgets(s, 255, stdin);
			s[strlen(s) - 1] = '\0';

			int b = atoi(s);

			int inter_sq = intersectDiaAnt(a, b);
			
			if (inter_sq > -1) {
				printf("Intersection square is: ");
				print_position(inter_sq);
				printf("\n");
			}
			else {
				printf("There is no Diagona-Antidiagonal intersection or it lays our of board! \n");
			}
		}
		if (!strcmp(s, "intersectRF")) {
		
		}
	}

}

void show_board() {
	int i;

	printf("\n\n  9  8  7  6  5  4  3  2  1\n\n");
	for (i = 0; i < 81; ++i) {
		switch (color[i]) {
			case neutral:
				printf(" ..");
				break;
			case black:
				printf(" %s", piece_char[piece[i]]);
				break;
			case white:
				printf(" %c%c",
					piece_char[piece[i]][0],
					tolower(piece_char[piece[i]][1])
				);
				break;
			default:
				break;
		}
		if ((i+1) % 9 == 0) {
			printf("\t%c\n", 'A' + ROW(i));
		}
	}

	printf("\nPiece\tBlack\tWhite\n");

	for (i = 0; i < NO_PIECES; ++i) {
		printf("%s:\t%d\t%d\n", piece_char[i+1], hands[black][i], hands[white][i]);
	}

	printf("\nPosition hash: %#x\n", hash);

	printf("\n\n");
	
}

void show_attacks() {
	int i;

	for (i = 0; i < NO_SQUARES; ++i) {
		if (piece[i]) {
			printf("  Attack array for ");
			print_position(i);
			printf(" square\n\n");

			show_attack_sq(i);
			printf("\n\n");
		}
	}
}

void show_attack_sq(int sq) {
	int i;

	printf("  9  8  7  6  5  4  3  2  1\n\n");
	for (i = 0; i < NO_SQUARES; ++i) {
		switch (attacks[sq][i]) {
			case ATTACKER:
				printf("  A");
				break;
			case DEFENDER:
				printf("  D");
				break;
			case X_ATTACKER:
				printf(" XA");
				break;
			case X_DEFENDER:
				printf(" XD");
				break;
			default:
				printf(" ..");
				break;
		}
		
		if ((i+1) % 9 == 0) {
			printf("\t%c\n", 'A' + ROW(i));
		}
	}
}

void show_tact() {
	int i;

	printf("Tactical information about position:\n\n");

	printf("FROM     TO       TARGET   TYPE\n");
	for (i = 0; i < tact_size; ++i) {
		print_piece(tact_data[i].from);
		print_position(tact_data[i].from);

		printf(" --> ");

		print_piece(tact_data[i].to);
		print_position(tact_data[i].to);

		printf(" --- ");

		print_piece(tact_data[i].target);
		print_position(tact_data[i].target);

		printf("      ");
		
		switch (tact_data[i].type) {
			case PIN:
				printf("Pin");
				break;
			case DISC_ATT:
				printf("Discovered attack");
				break;
			case TIE:
				printf("Tie");
				break;
			default:
				break;
		}

		printf("\n");
	}
	printf("\n");
}

void show_xref() {
	int i;

	printf("\n");
	for (i = 0; i < xref_size; ++i) {

		/* If piece dropped */
		if (xref[i].m.b.bits & DROP) {
			printf("%s *", piece_char[-(xref[i].m.b.from)]);
		}
		else {
			print_piece(xref[i].m.b.from);
			printf(" ");
			print_position(xref[i].m.b.from);
		}

		if (xref[i].m.b.bits & CAPTURE) {
			printf("x");
		}
		else {
			printf("-");
		}

		print_piece(xref[i].m.b.to);
		print_position(xref[i].m.b.to);

		if (xref[i].m.b.bits & PROMOTE) {
			printf("+");
		}

		printf("\n");
	}
}

void print_piece(int p) {
	switch (color[p]) {
		case neutral:
			printf(" ");
			break;
		case black:
			printf("%s", piece_char[piece[p]]);
			break;
		case white:
			printf("%c%c",
				piece_char[piece[p]][0],
				tolower(piece_char[piece[p]][1])
			);
			break;
		default:
			break;
	}
}

void print_position(int p) {
	printf("%d%c", 9 -COL(p), '`' + ROW(p) + 1);
}

/*
int parse_position(char *ptr) {
	printf("%d", (ptr[1] - '`') * 9);
	return 0;
}
*/

void load_sfen(char *sfen) {
	int i = 0;
	int k;
	bool isPromoted = false;
	int count = 0;

	char *sfen_ptr = sfen;
	while (*sfen_ptr != 0) {
		/* If piece placement part of SFEN has ended */
		if (*sfen_ptr == ' ') {
			sfen_ptr++;
			break;
		}

		if (*sfen_ptr == '+') {
			isPromoted = true;
		}
		else if (isdigit(*sfen_ptr)) {
			for (k = 0; k < (*sfen_ptr - 48); ++k) {
				color[i] = neutral;
				piece[i] = no_piece;
				++i;
			}
		}
		else if (isalpha(*sfen_ptr)) {
			if (isupper(*sfen_ptr)) {
				color[i] = black;
				piece[i] = char2piece(*sfen_ptr + 32, isPromoted);
			}
			else {
				color[i] = white;
				piece[i] = char2piece(*sfen_ptr, isPromoted);
			}
			i++;
			isPromoted = false;
		}
		
		sfen_ptr++;
	}

	if (*sfen_ptr == 'w') {
		side = white;
		xside = black;
	}
	else {
		side = black;
		xside = white;
	}
	sfen_ptr +=2;

	/* Clear in hand array */
	for (i = 0; i < NO_PIECES; ++i) {
		for (k = 0; k < 2; ++k) {
			hands[k][i] = 0;
		}
	}
	while (*sfen_ptr != 0) {
		/* If pieces in hand part of SFEN has ended */
		if (*sfen_ptr == ' ') {
			sfen_ptr++;
			break;
		}

		if (isdigit(*sfen_ptr)) {
			if (count > 0) {
				count *= 10;
			}
			count += (*sfen_ptr - 48);
		}
		else if (isalpha(*sfen_ptr)) {
			if (isupper(*sfen_ptr)) {
				hands[black][char2piece(*sfen_ptr + 32, 0)-1] = count || 1;
			}
			else {
				hands[white][char2piece(*sfen_ptr, 0)-1] = count || 1;
			}
			isPromoted = false;
			count = 0;
		}
		
		sfen_ptr++;
	}

	/* If there is a move count part */

	/*
	while (*sfen_ptr != 0) {
		if (isdigit(*sfen_ptr)) {
			if (count > 0) {
				count *= 10;
			}
			count += (*sfen_ptr - 48);
		}
	}
	hply = count;
	*/

	set_hash();
	eval();
}


int char2piece(char c, bool isPromoted) {
	if (isPromoted) {
		switch (c) {
			case 'p':
				return ppawn;
			case 'l':
				return plance;
			case 'n':
				return pknight;
			case 's':
				return psilver;
			case 'r':
				return prook;
			case 'b':
				return pbishop;
			default:
				return -1;
		}
	}
	else {
		switch (c) {
			case 'p':
				return pawn;
			case 's':
				return silver;
			case 'n':
				return knight;
			case 'k':
				return king;
			case 'g':
				return gold;
			case 'l':
				return lance;
			case 'r':
				return rook;
			case 'b':
				return bishop;
			default:
				return -1;
		}
	}
}