#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define IH 16
#define IW 16
#define ID 16
#define INPUT_N (IH*IW*ID)
#define HIDDEN_N 64
#define OH 4
#define OW 4
#define OD 4
#define SAMPLE_N 100
#define N_PATTERN 5

static double F2[INPUT_N];
static double z[HIDDEN_N];
static double y[INPUT_N];
static double D2[HIDDEN_N][INPUT_N];
static double DB2[INPUT_N];
static double Zn[SAMPLE_N][HIDDEN_N];
static double Zy[SAMPLE_N][INPUT_N];

static void dense_1(void)
{
    for(int i=0;i<INPUT_N;i++)
        F2[i]=DB2[i];
    for(int i=0;i<INPUT_N;i++)
        for(int j=0;j<HIDDEN_N;j++)
            F2[i]+=z[j]*D2[j][i];
    for(int i=0;i<INPUT_N;i++)
        y[i]=1.0/(1.0+exp(-F2[i]));
}

int main(void)
{
    FILE *fp;
    char fname[256];
    int sr,yr,xr,zr;

    fp=fopen("../../../20260525_2/project1/result/ae_1_D2.dat","r");
    if(!fp){fprintf(stderr,"Cannot open ae_1_D2.dat\n");return 1;}
    for(int i=0;i<HIDDEN_N;i++)
        for(int j=0;j<INPUT_N;j++)
            fscanf(fp,"%d %d %lf",&sr,&yr,&D2[i][j]);
    fclose(fp);

    fp=fopen("../../../20260525_2/project1/result/ae_1_DB2.dat","r");
    if(!fp){fprintf(stderr,"Cannot open ae_1_DB2.dat\n");return 1;}
    for(int i=0;i<INPUT_N;i++)
        fscanf(fp,"%d %lf",&sr,&DB2[i]);
    fclose(fp);

    fp=fopen("../result/ae_z1.dat","r");
    if(!fp){fprintf(stderr,"Cannot open ../result/ae_z1.dat\n");return 1;}
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<OH;y++)
            for(int x=0;x<OW;x++)
                for(int k=0;k<OD;k++)
                    fscanf(fp,"%d %d %d %d %lf",&sr,&yr,&xr,&zr,&Zn[s][y*OW*OD+x*OD+k]);
    fclose(fp);

    for(int n=0;n<SAMPLE_N;n++){
        for(int i=0;i<HIDDEN_N;i++)
            z[i]=Zn[n][i];
        dense_1();
        for(int j=0;j<INPUT_N;j++)
            Zy[n][j]=y[j];
    }

    fp=fopen("../result/ae_y1.dat","w");
    if(!fp){fprintf(stderr,"Cannot open ../result/ae_y1.dat\n");return 1;}
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int k=0;k<ID;k++)
                    fprintf(fp,"%d %d %d %d %f\n",s,y,x,k,Zy[s][y*IW*ID+x*ID+k]);
    fclose(fp);

    int step=SAMPLE_N/N_PATTERN;
    for(int p=0;p<N_PATTERN;p++){
        int idx=p*step;
        snprintf(fname,sizeof(fname),"../result/ae_sample%d_y1.dat",idx);
        fp=fopen(fname,"w");
        if(!fp){fprintf(stderr,"Cannot open %s\n",fname);return 1;}
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int k=0;k<ID;k++)
                    fprintf(fp,"%d %d %d %f\n",y,x,k,Zy[idx][y*IW*ID+x*ID+k]);
        fclose(fp);

        for(int k=0;k<ID;k++){
            if(k%4!=0) continue;
            snprintf(fname,sizeof(fname),"../result/ae_sample%d_z%d_y1.dat",idx,k);
            fp=fopen(fname,"w");
            if(!fp){fprintf(stderr,"Cannot open %s\n",fname);return 1;}
            for(int y=0;y<IH;y++)
                for(int x=0;x<IW;x++)
                    fprintf(fp,"%d %d %f\n",y,x,Zy[idx][y*IW*ID+x*ID+k]);
            fclose(fp);
        }
    }

    return 0;
}
