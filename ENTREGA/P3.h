#ifndef P3_H
#define P3_H
void mi_filtro4(float *in,float *out,int bsize,int num_coefs)
{
	float B[]={0.003916126660547359,0.007832253321094718,0.003916126660547359};
	float A[]={1.0,-1.815341082704568,0.8310055893467572}; static float aux[3]={0.0f};
	for(int i=0;i<bsize;i++){aux[0]=in[i]-A[1]*aux[1]-A[2]*aux[2];out[i]=B[0]*aux[0]+B[1]*aux[1]+B[2]*aux[2];aux[2]=aux[1];aux[1]=aux[0];}
}
void mi_filtro5(float *in,float *out,int bsize,int num_coefs,int sections)
{
	float sos[4][6]={{1.0000f,-1.9184f,1.0000f,1.0000f,-1.9211f,0.9473f},{1.0000f,-1.9980f,1.0000f,1.0000f,-1.9684f,0.9744f},{1.0000f,-1.9584f,1.0000f,1.0000f,-1.9556f,0.9937f},{1.0000f,-1.9960f,1.0000f,1.0000f,-1.9936f,0.9979f}};
	float g[]={0.8082f,0.8082f,0.3854f,0.3854f,1.0000f}; static float aux[4][2]={0.0f};
	for(int z=0;z<bsize;z++){float x=in[z]*g[0];for(int j=0;j<sections;j++){float y=sos[j][0]*x+aux[j][0];aux[j][0]=sos[j][1]*x-sos[j][4]*y+aux[j][1];aux[j][1]=sos[j][2]*x-sos[j][5]*y;x=y*g[j+1];}out[z]=x;}
}
#endif
