#include<stdio.h>
#include<stdlib.h>
#include <omp.h>
#include <time.h>
#include<math.h>

int main(int argc, char **argv){
    double t0 = omp_get_wtime();
    long n = strtol(argv[1], NULL, 10);
    char *env = getenv("OMP_NUM_THREADS");
    int t = atoi(env);
    omp_set_num_threads(t);
    int a=0, b=10;
    double sum = 0.0;
    double E_sq = 0;
    #pragma omp parallel reduction(+:sum,E_sq)
    {
        unsigned int seed = ((unsigned int)time(NULL) + (unsigned int)clock()) ^ omp_get_thread_num();
        #pragma omp for
        for (int i = 0; i < n; i++) {
            double u = rand_r(&seed) / (double)(RAND_MAX + 1u);
            double x = a + u * (b - a);
            double f_x = exp(- (double)(x * x));
            sum += f_x;
            E_sq += f_x * f_x;
        }
    }
    double i = (double)(b - a) / n * sum;
    printf("%.6f\n", i);
    
    E_sq /= n;
    double E = sum / n;
    double dev = sqrt((b-a)*(E_sq-E*E));
    double V = dev / sqrt(n);
    printf("%.6f\n", V);

    double t1 = omp_get_wtime();
    printf("%.6f\n", t1 - t0);
    return 0;
}