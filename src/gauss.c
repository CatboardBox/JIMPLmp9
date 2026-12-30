#include "gauss.h"
#include "mat_io.h"
#include "math.h"

/*
* Zwraca 0 - elimnacja zakonczona sukcesem
* Zwraca 1 - macierz osobliwa - dzielenie przez 0
*/

void change_order(double *r1, double *r2, int len){
	double temp;
	for (int i = 0; i < len; i++){
		temp = *(r1+i);
		*(r1+i) = *(r2+i);
		*(r2+i) = temp;
	}
}	

void subrow(double *rowm, double *rows, int l, double mul){
	for (int i = 0; i < l; i++){
		*(rowm+i) -= *(rows+i) * mul;
	}
}

int eliminate(Matrix *mat, Matrix *b){
    /*
  	* Tutaj należy umieścić właściwą implemntację.
	*/
	double diag, mul, max;
	int max_n;
	for(int r = 0; r < mat->r; r++){
		/*mat->data[r][r] - aktualny wiersz tworzonej diagonali*/
		/*mat->data[r] - row operowany*/
		max = fabs(mat->data[r][r]);
		max_n = r;
		for (int x=r+1; x < mat->r; x++){
			if (fabs(mat->data[x][r]) > max) {
				max = fabs(mat->data[x][r]);
				max_n = r+x;
			}
		}
		if (max_n != r) {
			change_order(mat->data[r], mat->data[max_n], mat->r - r);
			change_order(b->data[r], b->data[max_n], b->r - r);
		}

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