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

static double X_data[SAMPLE_N][IH][IW][ID];
static double F1[INPUT_N];
static double EF[HIDDEN_N];
static double z[HIDDEN_N];
static double D1[INPUT_N][HIDDEN_N];
static double DB1[HIDDEN_N];
static double Zn[SAMPLE_N][HIDDEN_N];

static void flatten_1(int n)
{
    for(int i=0;i<IH;i++)
        for(int j=0;j<IW;j++)
            for(int k=0;k<ID;k++)
                F1[i*IW*ID+j*ID+k]=X_data[n][i][j][k];
}

static void encoder_output(void)
{
    for(int j=0;j<HIDDEN_N;j++)
        EF[j]=DB1[j];
    for(int i=0;i<INPUT_N;i++)
        for(int j=0;j<HIDDEN_N;j++)
            EF[j]+=F1[i]*D1[i][j];
    for(int i=0;i<HIDDEN_N;i++)
        z[i]=1.0/(1.0+exp(-EF[i]));
}

int main(void)
{
    FILE *fp;
    char fname[256];
    int sr,yr,xr,zr;

    fp=fopen("../../../20260525_2/project1/result/ae_1_D1.dat","r");
    if(!fp){fprintf(stderr,"Cannot open ae_1_D1.dat\n");return 1;}
    for(int i=0;i<INPUT_N;i++)
        for(int j=0;j<HIDDEN_N;j++)
            fscanf(fp,"%d %d %lf",&sr,&yr,&D1[i][j]);
    fclose(fp);

    fp=fopen("../../../20260525_2/project1/result/ae_1_DB1.dat","r");
    if(!fp){fprintf(stderr,"Cannot open ae_1_DB1.dat\n");return 1;}
    for(int i=0;i<HIDDEN_N;i++)
        fscanf(fp,"%d %lf",&sr,&DB1[i]);
    fclose(fp);

    fp=fopen("../data/noisy/unseen_input.dat","r");
    if(!fp){fprintf(stderr,"Cannot open unseen_input.dat\n");return 1;}
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int k=0;k<ID;k++)
                    X_data[s][y][x][k]=0.0;
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int k=0;k<ID;k++)
                    fscanf(fp,"%d %d %d %d %lf",&sr,&yr,&xr,&zr,&X_data[s][y][x][k]);
    fclose(fp);

    for(int n=0;n<SAMPLE_N;n++){
        flatten_1(n);
        encoder_output();
        for(int i=0;i<HIDDEN_N;i++)
            Zn[n][i]=z[i];
    }

    fp=fopen("../result/ae_z1.dat","w");
    if(!fp){fprintf(stderr,"Cannot open ../result/ae_z1.dat\n");return 1;}
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<OH;y++)
            for(int x=0;x<OW;x++)
                for(int k=0;k<OD;k++)
                    fprintf(fp,"%d %d %d %d %f\n",s,y,x,k,Zn[s][y*OW*OD+x*OD+k]);
    fclose(fp);

    int step=SAMPLE_N/N_PATTERN;
    for(int p=0;p<N_PATTERN;p++){
        int t=p*step;
        snprintf(fname,sizeof(fname),"../result/ae_sample%d_z1.dat",t);
        fp=fopen(fname,"w");
        if(!fp){fprintf(stderr,"Cannot open %s\n",fname);return 1;}
        for(int y=0;y<OH;y++)
            for(int x=0;x<OW;x++)
                for(int k=0;k<OD;k++)
                    fprintf(fp,"%d %d %d %f\n",y,x,k,Zn[t][y*OW*OD+x*OD+k]);
        fclose(fp);

        for(int k=0;k<OD;k++){
            snprintf(fname,sizeof(fname),"../result/ae_sample%d_z1_z%d.dat",t,k);
            fp=fopen(fname,"w");
            if(!fp){fprintf(stderr,"Cannot open %s\n",fname);return 1;}
            for(int y=0;y<OH;y++)
                for(int x=0;x<OW;x++)
                    fprintf(fp,"%d %d %f\n",y,x,Zn[t][y*OW*OD+x*OD+k]);
            fclose(fp);
        }
    }

    return 0;
}
