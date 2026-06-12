#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define IH 16
#define IW 16
#define ID 16
#define INPUT_N (IH*IW*ID)
#define SAMPLE_N 100

static double clean_data[SAMPLE_N][IH][IW][ID];
static double noisy_data[SAMPLE_N][IH][IW][ID];
static double ae_data[SAMPLE_N][IH][IW][ID];

int main(void)
{
    FILE *fp;
    int sr,yr,xr,zr;

    fp=fopen("../../../20260525_2/project1/data/clean/unseen_input.dat","r");
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++)
                    clean_data[s][y][x][z]=0.0;
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++)
                    fscanf(fp,"%d %d %d %d %lf",&sr,&yr,&xr,&zr,&clean_data[s][y][x][z]);
    fclose(fp);

    fp=fopen("../data/noisy/unseen_input.dat","r");
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++)
                    noisy_data[s][y][x][z]=0.0;
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++)
                    fscanf(fp,"%d %d %d %d %lf",&sr,&yr,&xr,&zr,&noisy_data[s][y][x][z]);
    fclose(fp);

    fp=fopen("../result/ae_y1.dat","r");
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++)
                    ae_data[s][y][x][z]=0.0;
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++)
                    fscanf(fp,"%d %d %d %d %lf",&sr,&yr,&xr,&zr,&ae_data[s][y][x][z]);
    fclose(fp);

    double e_noisy=0.0;
    double e_ae=0.0;

    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                for(int z=0;z<ID;z++){
                    double diff_noisy=noisy_data[s][y][x][z]-clean_data[s][y][x][z];
                    double diff_ae=ae_data[s][y][x][z]-clean_data[s][y][x][z];
                    e_noisy+=diff_noisy*diff_noisy;
                    e_ae+=diff_ae*diff_ae;
                }

    e_noisy/=(double)(SAMPLE_N*INPUT_N);
    e_ae/=(double)(SAMPLE_N*INPUT_N);

    printf("E noisy: %f\n",e_noisy);
    printf("E ae: %f\n",e_ae);

    fp=fopen("../result/E_noisy.dat","a");
    fprintf(fp,"%f\n",e_noisy);
    fclose(fp);

    fp=fopen("../result/E_ae.dat","a");
    fprintf(fp,"%f\n",e_ae);
    fclose(fp);

    return 0;
}
