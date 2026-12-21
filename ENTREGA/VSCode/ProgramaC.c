#include <stdio.h>
#include "out_imp.h"
#include "P2.h"
#include "P3.h"

#define BUFF_SIZE 48000
#define BLOCK_SIZE 32
#define fs 48000    

float w[2] = {0.0, 0.0};
float imp[BUFF_SIZE] = {0.0, };
float out_imp[BUFF_SIZE] = {0.0, };
float audiochannel_0_left_in[BLOCK_SIZE] = {0.0, };
float audiochannel_0_left_out[BLOCK_SIZE] = {0.0, };

void main(void)
{
    int i, nBK;
    imp[0] = 1.0;

    FILE *fptr = fopen("out_imp.txt", "w");
    nBK = BUFF_SIZE / BLOCK_SIZE;
    int nb;

    for (nb = 0; nb < nBK; nb++) {
        for (i = 0; i < BLOCK_SIZE; i++)
            audiochannel_0_left_in[i] = imp[i + nb * BLOCK_SIZE];

        //bypass_BK(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE);
        //mi_filtro1(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE);
        //mi_filtro2(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE, 10);
        //mi_filtro3(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE, 51);
        //mi_filtro4(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE, 51);
        mi_filtro5(audiochannel_0_left_in, audiochannel_0_left_out, BLOCK_SIZE, 51, 4);

        for (i = 0; i < BLOCK_SIZE; i++)
            out_imp[i + nb * BLOCK_SIZE] = audiochannel_0_left_out[i];
    }

    for (i = 0; i < (nb - 1) * BLOCK_SIZE; i++)
        fprintf(fptr, "%e\n", out_imp[i]);
    fclose(fptr);
}
