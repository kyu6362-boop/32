#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define N_PROJECT 8

static double calc_average(const char *fname)
{
    FILE *fp=fopen(fname, "r");
    if(fp==NULL) return 0.0;

    double val, sum=0.0;
    int count = 0;
    while(fscanf(fp, "%lf", &val)==1){
        sum += val;
        count++;
    }
    fclose(fp);

    if(count==0) return 0.0;
    return sum/count;
}

int main(void)
{
    char fname[256];

    FILE *fp_noisy=fopen("E_noisy.dat", "w");
    FILE *fp_ae=fopen("E_ae.dat",    "w");
    FILE *fp_dae=fopen("E_dae.dat",   "w");

    for(int p = 1; p<=N_PROJECT; p++){
        double avg;

        sprintf(fname, "project%d/result/E_noisy.dat", p);
        avg = calc_average(fname);
        fprintf(fp_noisy, "%d %f\n", p, avg);

        sprintf(fname, "project%d/result/E_ae.dat", p);
        avg = calc_average(fname);
        fprintf(fp_ae, "%d %f\n", p, avg);

        sprintf(fname, "project%d/result/E_dae.dat", p);
        avg = calc_average(fname);
        fprintf(fp_dae, "%d %f\n", p, avg);
    }

    fclose(fp_noisy);
    fclose(fp_ae);
    fclose(fp_dae);

    return 0;
}
