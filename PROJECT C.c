#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MINUTES 480

int poisson(double lambda) {
    double L = exp(-lambda), p = 1.0;
    int k = 0;
    do { k++; p *= (double)rand() / RAND_MAX; } while (p > L);
    return k - 1;
}

int main() {
    srand(time(0));
    double lambda;
    printf("Average arrivals per minute (λ): ");
    scanf("%lf", &lambda);

    int t1 = 0, t2 = 0, queue = 0, served = 0, maxWait = 0;
    double totalWait = 0;

    for (int t = 0; t < MINUTES; t++) {
        queue += poisson(lambda);
        if (t1 > 0) t1--;
        if (t2 > 0) t2--;
        if (t1 == 0 && queue > 0) { totalWait += queue - 1; if (queue - 1 > maxWait) maxWait = queue - 1; queue--; served++; t1 = 2 + rand() % 2; }
        if (t2 == 0 && queue > 0) { totalWait += queue - 1; if (queue - 1 > maxWait) maxWait = queue - 1; queue--; served++; t2 = 2 + rand() % 2; }
    }

    printf("\n--- Bank Queue Simulation ---\n");
    printf("Total Served: %d\nAverage Wait: %.2f min\nLongest Wait: %d min\n",
           served, served ? totalWait / served : 0, maxWait);
    return 0;
}