	// CÓDIGO DE EJEMPLO PARA COMPILAR EN C DE ESCRITORIO Y ADELANTAR
	// 	LAS PRÁCTICAS Y TRABAJO DE DSP
	// SE GRABA A FICHERO LA RESPUESTA IMPULSO DEL FILTRO PROGRAMADO
	//	QUE SE ANALIZA EN MATLAB CON EL SCRIPT resp_frec.m	
	// GERMÁN RAMOS 18/11/2024

	#include <stdio.h>
	#include "out_imp.h"

	#define BUFF_SIZE   48000
	#define BLOCK_SIZE 32
	#define fs  48000
	#define MAX_COEFS 100 //Necesario para poder usar mi_filtro2()

	// Order of coefs b0, b1, b2, -a1, -a2 - FILTER EXAMPLES
	// low-pass 50Hz
	//float ba[5] = {10.6598345407346e-006,    21.3196690814693e-006,    10.6598345407346e-006, -1.99074405950505e+000,  990.786698843212e-003};
	// low-pass 1KHz
	//float ba[5] = {3.916126660547359e-003, 7.832253321094718e-003, 3.916126660547359e-003, -1.815341082704568e+000, 8.310055893467572e-001};

	// high-pass 50Hz
	//float ba[5] = {990.786697940427e-003 ,  -1.98157339588085e+000,    990.786697940427e-003, -1.98148850914457e+000,   981.658282617134e-003};
	// high-pass 5KHz
	//float ba[5] = {0.626845271634967,  -1.253690543269933,   0.626845271634967, -1.109228792618427, 0.398152293921440};

	//Filtro CIC 10 coeficientes
	float ba[10] = {0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1};

	// paso banda 48000Hz MATLAB Practica2 50 COEFICIENTES
	//float *ba = h;

	float w[2] = {0.0,0.0};

	// input and output buffers (1 second @48KHz)
	float imp[BUFF_SIZE] = {0.0, };
	float out_imp[BUFF_SIZE] = {0.0, };

	// SAM audio buffers in/out
	float audiochannel_0_left_in[BLOCK_SIZE] = {0.0, };
	float audiochannel_0_left_out[BLOCK_SIZE] = {0.0, };

	// function prototypes
	void bypass_BK(float *in, float *out, int bsize);
	void mi_filtro1(float *in, float *out, int bsize);
	void mi_filtro2(float *in, float *out, int bsize, int num_coefs,float *ba);


	void main(void)
	{
		int i, nBK;
		imp[0] = 1.0;       // create impulse

		FILE *fptr;			// create output txt file
		fptr = fopen("out_imp.txt", "w");

		nBK = 	BUFF_SIZE / BLOCK_SIZE; 	// number of blocks
		int nb;

		for (nb=0; nb<nBK; nb++)
		{
			// fill audiochannel_0_left_in with the new BLOCK_SIZE samples
			for (i=0; i<BLOCK_SIZE; i++)
				audiochannel_0_left_in[i] = imp[i + nb*BLOCK_SIZE];
			
			// filter block to audiochannel_0_left_out
			// CALL YOUR BLOCK FILTERING FUNCTION HERE
			//bypass_BK(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE);	// bypass example
			//mi_filtro1(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE);
			mi_filtro2(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE, 10, ba);
			//mi_filtro3(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE, 51, ba);
			// DEBÉIS ESCRIBIR ESTA FUNCIÓN QUE FILTRA 1 SOS, Y LUEGO IMPLEMENTAR LA DE N SOS EN CASCADA
			//SOS_BK(audiochannel_0_left_in, audiochannel_0_left_out, ba, w, BLOCK_SIZE);	// my examples

			// fill out_imp with audiochannel_0_left_out samples
			for (i=0; i<BLOCK_SIZE; i++)
				out_imp[i + nb*BLOCK_SIZE] = audiochannel_0_left_out[i];
		}
		
	// generate file with output impulse response
		for (i=0; i<((nb-1)*BLOCK_SIZE); i++) 		// rounded to multiples of BLOCK_SIZE samples
		fprintf(fptr, "%e\n", out_imp[i]);
		fclose(fptr);
	}

	// bypass block_processing example
	void bypass_BK(float *in, float *out, int bsize)
	{
		int i;
		for (i=0; i<bsize; i++)
			out[i] = in[i];
	}

	//Funcion para el primer filtro de la P2, y=0.5*(x(n)+x(x-100)) PASO BAJO
	void mi_filtro1(float *in, float *out, int bsize)
	{
		static float valorPrevio = 0.0f;

		for (int i = 0; i<bsize; i++) {
			out[i] = 0.5f*(in[i]+valorPrevio);
			valorPrevio = in[i];
		}
	}

	//Funcion para el segundo filtro de la P2, filtro CIC de 10 coeficientes (todos son 0.1) y(n) = 0.1*sum(x(n+k))
	void mi_filtro2(float *in, float *out, int bsize, int num_coefs, float *ba)
	{
		if(num_coefs<=MAX_COEFS) {
			static float valorPrevio[MAX_COEFS] = {0.0f};
			float aux;

			for (int i = 0; i<bsize; i++) {
				out[i] = 0;
				for (int j = 0; j<num_coefs; j++) {
					out[i] += ba[j]*valorPrevio[j];
				}

				for (int j = 1; j<num_coefs; j++) {
					aux = valorPrevio[num_coefs-j-1];
					valorPrevio[num_coefs-j-1] = valorPrevio[num_coefs-j];
					valorPrevio[num_coefs-j] = aux;
				}
				valorPrevio[0] = in[i];
			}
		} else {
			printf("Esta funcion no tolera coeficientes superiores a MAX_COEFS");
		}
	}

	//Funcion para el segundo filtro de la P2, filtro FIR diseñado con MATLAB de 50 coeficientes
	void mi_filtro3(float *in, float *out, int bsize, int num_coefs, float *ba) {
		if(num_coefs<=MAX_COEFS) {
			static float valorPrevio[MAX_COEFS] = {0.0f};
			float aux;

			for (int i = 0; i<bsize; i++) {
				out[i] = in[i]*ba[0];
				for (int j = 1; j<num_coefs; j++) {
						out[i] += ba[j]*valorPrevio[j-1];
					}
				for (int j = 1; j<num_coefs; j++) {
					aux = valorPrevio[num_coefs-j-1];
					valorPrevio[num_coefs-j-1] = valorPrevio[num_coefs-j];
					valorPrevio[num_coefs-j] = aux;
				}
				valorPrevio[0] = in[i];
			}
		} else {
			printf("Esta funcion no tolera coeficientes superiores a MAX_COEFS");
		}
	}