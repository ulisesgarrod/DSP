#ifndef P2_H
#define P2_H
#include "out_imp.h"
#include <stdio.h>
#define MAX_COEFS 100

void bypass_BK(float *in, float *out, int bsize)
{
	int i;
	for (i = 0; i < bsize; i++)
		out[i] = in[i];
}

void mi_filtro1(float *in, float *out, int bsize)
{
	static float valorPrevio = 0.0f;
	for (int i = 0; i < bsize; i++) {
		out[i] = 0.5f * (in[i] + valorPrevio);
		valorPrevio = in[i];
	}
}

void mi_filtro2(float *in, float *out, int bsize, int num_coefs)
{
	float ba[10] = {0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1};
	if (num_coefs <= MAX_COEFS) {
		static float valorPrevio[MAX_COEFS] = {0.0f};
		float aux;
		for (int i = 0; i < bsize; i++) {
			out[i] = 0;
			for (int j = 0; j < num_coefs; j++) out[i] += ba[j] * valorPrevio[j];
			for (int j = 1; j < num_coefs; j++) {
				aux = valorPrevio[num_coefs - j - 1];
				valorPrevio[num_coefs - j - 1] = valorPrevio[num_coefs - j];
				valorPrevio[num_coefs - j] = aux;
			}
			valorPrevio[0] = in[i];
		}
	} else printf("Esta funcion no tolera coeficientes superiores a MAX_COEFS");
}

void mi_filtro3(float *in, float *out, int bsize, int num_coefs)
{
	float *ba = h;
	if (num_coefs <= MAX_COEFS) {
		static float valorPrevio[MAX_COEFS] = {0.0f};
		float aux;
		for (int i = 0; i < bsize; i++) {
			out[i] = in[i] * ba[0];
			for (int j = 1; j < num_coefs; j++) out[i] += ba[j] * valorPrevio[j - 1];
			for (int j = 1; j < num_coefs; j++) {
				aux = valorPrevio[num_coefs - j - 1];
				valorPrevio[num_coefs - j - 1] = valorPrevio[num_coefs - j];
				valorPrevio[num_coefs - j] = aux;
			}
			valorPrevio[0] = in[i];
		}
	} else printf("Esta funcion no tolera coeficientes superiores a MAX_COEFS");
}
#endif
