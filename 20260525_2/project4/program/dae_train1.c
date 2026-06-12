#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<math.h>

#define R 0.01
#define IH 64
#define IW 64
#define INPUT_N (IH*IW)
#define HIDDEN_N 64
#define OH 8
#define OW 8
#define SAMPLE_N 100
#define MAX_LOOP 50000

static double X_data[SAMPLE_N][IH][IW]; 
static double T_data[SAMPLE_N][IH][IW];  
static double F1[INPUT_N];            
static double T1[INPUT_N];               
static double F2[INPUT_N];
static double EF[HIDDEN_N];
static double z[HIDDEN_N];
static double y[INPUT_N];
static double D1[INPUT_N][HIDDEN_N];
static double D2[HIDDEN_N][INPUT_N];
static double DB1[HIDDEN_N];
static double DB2[INPUT_N];
static double dL[INPUT_N];
static double dy_g[INPUT_N];
static double dL_output[INPUT_N];
static double dz[HIDDEN_N];
static double dL_hidden[HIDDEN_N];
static double dD1[INPUT_N][HIDDEN_N];
static double dD2[HIDDEN_N][INPUT_N];
static double FA[INPUT_N];
static double yA[INPUT_N];
static double Zn[SAMPLE_N][HIDDEN_N];
static double Zy[SAMPLE_N][INPUT_N];

static double loss_log[MAX_LOOP];
static double count_log[MAX_LOOP];

static void random_WB(void)
{
    for(int i=0;i<HIDDEN_N;i++)
        DB1[i]=0.0;
    for(int i=0;i<INPUT_N;i++)
        DB2[i]=0.0;
    for(int i=0;i<INPUT_N;i++)
        for(int j=0;j<HIDDEN_N;j++)
            D1[i][j]=((double)rand()/RAND_MAX-0.5)/(double)INPUT_N;
    for(int i=0;i<HIDDEN_N;i++)
        for(int j=0;j<INPUT_N;j++)
            D2[i][j]=((double)rand()/RAND_MAX-0.5)/(double)HIDDEN_N;
}

static void flatten_1(int n)
{
    for(int i=0;i<IH;i++)
        for(int j=0;j<IW;j++)
            F1[i*IW+j]=X_data[n][i][j];
}

static void flatten_t(int n)
{
    for(int i=0;i<IH;i++)
        for(int j=0;j<IW;j++)
            T1[i*IW+j]=T_data[n][i][j];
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

static void dense_forward(void)
{
    encoder_output();
    dense_1();
}

static double sum_of_squared_error(void)
{
    double loss=0.0;
    for(int i=0;i<INPUT_N;i++)
        loss+=0.5*(y[i]-T1[i])*(y[i]-T1[i]);
    return loss/(double)INPUT_N;
}

static double count1(void)
{
    double max=T1[0],min=T1[0];
    for(int i=0;i<INPUT_N;i++){
        if(T1[i]>max)max=T1[i];
        if(T1[i]<min)min=T1[i];
    }
    for(int i=0;i<INPUT_N;i++)
        FA[i]=(T1[i]>0.5*(max+min))?1.0:0.0;

    double max1=y[0],min1=y[0];
    for(int i=0;i<INPUT_N;i++){
        if(y[i]>max1)max1=y[i];
        if(y[i]<min1)min1=y[i];
    }
    for(int i=0;i<INPUT_N;i++)
        yA[i]=(y[i]>0.5*(max1+min1))?1.0:0.0;

    double count=0.0;
    for(int i=0;i<INPUT_N;i++)
        if(yA[i]==FA[i])count+=1.0;
    return count/(double)INPUT_N;
}

static void grad_output(void)
{
    for(int i=0;i<INPUT_N;i++){
        dL[i]=y[i]-T1[i];
        dy_g[i]=y[i]*(1.0-y[i]);
        dL_output[i]=dL[i]*dy_g[i];
    }
    for(int i=0;i<INPUT_N;i++){
        for(int j=0;j<HIDDEN_N;j++){
            dD2[j][i]=z[j]*dL_output[i];
            D2[j][i]-=R*dD2[j][i];
        }
        DB2[i]-=R*dL_output[i];
    }
}

static void grad_hidden(void)
{
    for(int i=0;i<HIDDEN_N;i++){
        dL_hidden[i]=0.0;
        for(int j=0;j<INPUT_N;j++)
            dD1[j][i]=0.0;
    }
    for(int i=0;i<HIDDEN_N;i++){
        dz[i]=z[i]*(1.0-z[i]);
        for(int j=0;j<INPUT_N;j++)
            dL_hidden[i]+=D2[i][j]*dL_output[j];
        dL_hidden[i]*=dz[i];
    }
    for(int i=0;i<INPUT_N;i++)
        for(int j=0;j<HIDDEN_N;j++)
            dD1[i][j]+=F1[i]*dL_hidden[j];

    for(int i=0;i<HIDDEN_N;i++){
        for(int j=0;j<INPUT_N;j++)
            D1[j][i]-=R*dD1[j][i];
        DB1[i]-=R*dL_hidden[i];
    }
}

static void train_autoencoder(void)
{
    for(int epoch=0;epoch<MAX_LOOP;epoch++){
        double loss_sum=0.0,count_sum=0.0;
        for(int n=0;n<SAMPLE_N;n++){
            flatten_1(n); 
            flatten_t(n);  
            dense_forward();
            loss_sum+=sum_of_squared_error();
            count_sum+=count1();
            grad_output();
            grad_hidden();
        }
        loss_sum/=(double)SAMPLE_N;
        count_sum/=(double)SAMPLE_N;
        loss_log[epoch]=loss_sum;
        count_log[epoch]=count_sum;
        if((epoch+1)%10==0){
            printf("epoch %d LOSS %lf COUNT %lf\n",epoch+1,loss_sum,count_sum);
        }
        if(loss_sum<0.001){
            printf("converged at epoch %d\n",epoch+1);
            break;
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));


    FILE *fp=fopen("../data/noisy/dae_study_input.dat","r");

    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                X_data[s][y][x]=0.0;

    int sr,yr,xr;
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                fscanf(fp,"%d %d %d %lf",&sr,&yr,&xr,&X_data[s][y][x]);
    fclose(fp);

    fp=fopen("../data/clean/ae_study_input.dat","r");

    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                T_data[s][y][x]=0.0;

    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                fscanf(fp,"%d %d %d %lf",&sr,&yr,&xr,&T_data[s][y][x]);
    fclose(fp);

    random_WB();
    train_autoencoder();

    for(int n=0;n<SAMPLE_N;n++){
        flatten_1(n);
        dense_forward();
        for(int i=0;i<HIDDEN_N;i++)
            Zn[n][i]=z[i];
        for(int j=0;j<INPUT_N;j++)
            Zy[n][j]=y[j];
    }

    fp=fopen("../result/dae_1_D1.dat","w");
    for(int i=0;i<INPUT_N;i++)
        for(int j=0;j<HIDDEN_N;j++)
            fprintf(fp,"%d %d %f\n",i,j,D1[i][j]);
    fclose(fp);

    fp=fopen("../result/dae_1_DB1.dat","w");
    for(int i=0;i<HIDDEN_N;i++)
        fprintf(fp,"%d %f\n",i,DB1[i]);
    fclose(fp);

    fp=fopen("../result/dae_1_D2.dat","w");
    for(int i=0;i<HIDDEN_N;i++)
        for(int j=0;j<INPUT_N;j++)
            fprintf(fp,"%d %d %f\n",i,j,D2[i][j]);
    fclose(fp);

    fp=fopen("../result/dae_1_DB2.dat","w");
    for(int i=0;i<INPUT_N;i++)
        fprintf(fp,"%d %f\n",i,DB2[i]);
    fclose(fp);

    fp=fopen("../result/dae_1_z.dat","w");
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<OH;y++)
            for(int x=0;x<OW;x++)
                fprintf(fp,"%d %d %d %f\n",s,y,x,Zn[s][y*OW+x]);
    fclose(fp);

    fp=fopen("../result/dae_1_y.dat","w");
    for(int s=0;s<SAMPLE_N;s++)
        for(int y=0;y<IH;y++)
            for(int x=0;x<IW;x++)
                fprintf(fp,"%d %d %d %f\n",s,y,x,Zy[s][y*IW+x]);
    fclose(fp);

    fp=fopen("../result/dae_1_loss.dat","w");
    for(int e=0;e<MAX_LOOP;e++){
        if(loss_log[e]<0.001&&loss_log[e]>0.0)break;
        fprintf(fp,"%d %f %f\n",e+1,loss_log[e],count_log[e]);
    }
    fclose(fp);

    return 0;
}
