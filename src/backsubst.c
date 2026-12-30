#include "backsubst.h"

/*
* Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
* Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
* Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
*/

int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {
	/*
	* Tutaj należy umieścić właściwą implemntację.
	*/

	int i, j; /* wersja 1 */
	double suma;

	for (i = x->r - 1; i >= 0; i--) {
		if (fabs(mat->data[i][i]) < 1e-10) {
			return 1;
		}

		suma = b->data[i][0];
		for (j = i + 1; j < x->r; j++) {
			suma = suma - mat->data[i][j] * x->data[j][0];
		}
		x->data[i][0] = suma / mat->data[i][i];
	}

	return 0;
}


