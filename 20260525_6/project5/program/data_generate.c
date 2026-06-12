#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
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

static void plusnoise(double Xout[MAX_IH][MAX_IW][MAX_IZ], double max_P)
{
    double cy=IH/2.0, cx=IW/2.0, cz=IZ/2.0;
    double max_D=sqrt(cy*cy+cx*cx+cz*cz);

    for(int y=0;y<IH;y++)
        for(int x=0;x<IW;x++)
            for(int z=0;z<IZ;z++){
                double dy=y-cy, dx=x-cx, dz=z-cz;
                double D=sqrt(dy*dy+dx*dx+dz*dz);
                double P=max_P*(1.0-D/max_D);
                double r=(double)rand()/RAND_MAX;
                if(r<P) Xout[y][x][z]=1.0;
            }
}

int main(void)
{
    srand((unsigned int)time(NULL));
    IH=16;
    IW=16;
    IZ=16;
    sample_n=100;
    double max_P=1.0;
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
        plusnoise(Xnoisy, max_P);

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
        plusnoise(Xnoisy, max_P);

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
