#include <float.h>
#include <stdio.h>

int main(void)
{
    const double x = 1.0;

    printf("DBL_EPSILON = %.17g\n", DBL_EPSILON);
    printf("h\t\t1+h\t\t\t差分の値\t誤差\n");

    for (int n = 8; n >= 1; --n) {
        double h = DBL_EPSILON * n / 8.0;
        volatile double x_plus_h = x + h;

        double estimate = (x_plus_h - x) / h;
        double error = estimate - 1.0;
        if (error < 0.0) {
            error = -error;
        }

        printf("%.3g\t%.17g\t%.8g\t%.8g\n",
               h, x_plus_h, estimate, error);
    }

    return 0;
}
