#include <stdio.h>
#include <float.h>

int main(void)
{
    volatile float f_one = 1.0f;
    volatile float f_eps = 1.0f;

    while (f_one + f_eps / 2.0f > f_one) {
        f_eps /= 2.0f;
    }

    volatile double d_one = 1.0;
    volatile double d_eps = 1.0;

    while (d_one + d_eps / 2.0 > d_one) {
        d_eps /= 2.0;
    }

    printf("float:  計算値 = %.10g, FLT_EPSILON = %.10g\n",
           (double)f_eps, (double)FLT_EPSILON);
    printf("double: 計算値 = %.17g, DBL_EPSILON = %.17g\n",
           (double)d_eps, DBL_EPSILON);

    return 0;
}
