#include "gauss.h"
#include "mat_io.h"
#include "math.h"

/*
* Zwraca 0 - elimnacja zakonczona sukcesem
* Zwraca 1 - macierz osobliwa - dzielenie przez 0
*/

void subrow(double *rowm, double *rows, int l, double mul){
	if (mul == -1) {mul = 1.0;}

	for (int i = 0; i < l; i++){
		*(rowm+i) -= *(rows+i) * mul;
	}
}

int eliminate(Matrix *mat, Matrix *b){
    /*
  	* Tutaj należy umieścić właściwą implemntację.
	*/
	double diag, mul;
	for(int r = 0; r < mat->r; r++){
		/*mat->data[r][r] - aktualny wiersz tworzonej diagonali*/
		/*mat->data[r] - row operowany*/

		for(int i=r+1; i < mat->r; i++){
			diag = mat->data[r][r];
			if (fabs(diag) < 1e-10) {return 1;}
			mul = mat->data[i][r]/diag;
			subrow(&mat->data[i][r], &mat->data[r][r], mat->c-r, mul);
			b->data[i][0] -= b->data[r][0]*mul;
		}
	}

	return 0;
}