#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define MAX_IH 16
#define MAX_IW 16
#define MAX_IZ 16
#define MAX_SAMPLE 100
#define MAX_N_BLOCK 100
#define N_PATTERN 5
#define N_BLOCK2 20

static int IH,IW,IZ;
static int sample_n;
static double Xnoisy[MAX_IH][MAX_IW][MAX_IZ];

static void plusnoise(double Xout[MAX_IH][MAX_IW][MAX_IZ], int noise_p, int block_h, int block_w, int block_z)
{
    int n_blocks=noise_p/(block_h*block_w*block_z);
    for(int i=0;i<n_blocks;i++){
        int py=rand()%(IH-block_h+1);
        int px=rand()%(IW-block_w+1);
        int pz=rand()%(IZ-block_z+1);
        for(int by=0;by<block_h;by++)
            for(int bx=0;bx<block_w;bx++)
                for(int bz=0;bz<block_z;bz++){
                    int ny=py+by, nx=px+bx, nz=pz+bz;
                    if(ny<IH&&nx<IW&&nz<IZ)
                        Xout[ny][nx][nz]=1.0;
                }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));
    IH=16;
    IW=16;
    IZ=16;
    sample_n=100;
    int block_h=1;
    int block_w=2;
    int block_z=1;
    int noise_p=(int)(IH*IW*IZ*0.30);
    int step=sample_n/N_PATTERN;
    char fname[256];
    FILE *fp, *fp1, *fs;

    fp1=fopen("../../../20260525_2/project1/data/clean/ae_study_input.dat","r");
    fp=fopen("../data/noisy/dae_study_input.dat","w");
    for(int k=0;k<sample_n;k++){
        int i,j,l,m; double v;
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<IZ;z++){
                    fscanf(fp1,"%d %d %d %d %lf",&i,&j,&l,&m,&v);
                    Xnoisy[j][l][m]=v;
                }
        plusnoise(Xnoisy, noise_p, block_h, block_w, block_z);

        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<IZ;z++)
                    fprintf(fp,"%d %d %d %d %f\n",k,y,x,z,Xnoisy[y][x][z]);

        for(int p=0;p<N_PATTERN;p++){
            if(k==p*step){
                sprintf(fname,"../data/noisy/dae_study_sample%d_input.dat",k);
                fs=fopen(fname,"w");
                for(int y=0;y<IH;y++)
                    for(int x=0;x<IW;x++)
                        for(int z=0;z<IZ;z++)
                            fprintf(fs,"%d %d %d %f\n",y,x,z,Xnoisy[y][x][z]);
                fclose(fs);

                for(int z=0;z<IZ;z++){
                    if(z%4!=0) continue;
                    sprintf(fname,"../data/noisy/dae_study_sample%d_z%d_input.dat",k,z);
                    fs=fopen(fname,"w");
                    for(int y=0;y<IH;y++)
                        for(int x=0;x<IW;x++)
                            fprintf(fs,"%d %d %f\n",y,x,Xnoisy[y][x][z]);
                    fclose(fs);
                }
            }
        }
    }
    fclose(fp);
    fclose(fp1);

    fp1=fopen("../../../20260525_2/project1/data/clean/unseen_input.dat","r");
    fp=fopen("../data/noisy/unseen_input.dat","w");
    for(int k=0;k<sample_n;k++){
        int i,j,l,m; double v;
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<IZ;z++){
                    fscanf(fp1,"%d %d %d %d %lf",&i,&j,&l,&m,&v);
                    Xnoisy[j][l][m]=v;
                }
        plusnoise(Xnoisy, noise_p, block_h, block_w, block_z);

        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<IZ;z++)
                    fprintf(fp,"%d %d %d %d %f\n",k,y,x,z,Xnoisy[y][x][z]);

        for(int p=0;p<N_PATTERN;p++){
            if(k==p*step){
                sprintf(fname,"../data/noisy/unseen_sample%d_input.dat",k);
                fs=fopen(fname,"w");
                for(int y=0;y<IH;y++)
                    for(int x=0;x<IW;x++)
                        for(int z=0;z<IZ;z++)
                            fprintf(fs,"%d %d %d %f\n",y,x,z,Xnoisy[y][x][z]);
                fclose(fs);

                for(int z=0;z<IZ;z++){
                    if(z%4!=0) continue;
                    sprintf(fname,"../data/noisy/unseen_sample%d_z%d_input.dat",k,z);
                    fs=fopen(fname,"w");
                    for(int y=0;y<IH;y++)
                        for(int x=0;x<IW;x++)
                            fprintf(fs,"%d %d %f\n",y,x,Xnoisy[y][x][z]);
                    fclose(fs);
                }
            }
        }
    }
    fclose(fp);
    fclose(fp1);

    return 0;
}
