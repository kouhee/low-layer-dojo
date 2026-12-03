#include <math.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    int csv_output = 0;
    if (argc == 2 && strcmp(argv[1], "--csv") == 0) {
        csv_output = 1;
    } else if (argc > 1) {
        fprintf(stderr, "Usage: %s [--csv]\n", argv[0]);
        return 2;
    }

    double x_double = 1.0;
    double sin_x_double = sin(x_double);
    double sin_exact_double = cos(x_double);
    float x_float = 1.0f;
    float sin_x_float = sinf(x_float);
    float sin_exact_float = cosf(x_float);
    double h = 1.0;

    if (csv_output) {
        puts("h,sin_double_error,linear_double_error,sin_float_error,linear_float_error");
    } else {
        printf("h\t\tsin double\tf(x)=x double\tsin float\tf(x)=x float\n");
    }

    for (int k = 0; k <= 16; k++) {
        volatile double x_plus_h_double = x_double + h;
        double sin_forward_double = (sin(x_plus_h_double) - sin_x_double) / h;
        double linear_forward_double = (x_plus_h_double - x_double) / h;
        double sin_double_error = fabs(sin_forward_double - sin_exact_double);
        double linear_double_error = fabs(linear_forward_double - 1.0);

        float h_float = (float)h;
        volatile float x_plus_h_float = x_float + h_float;
        volatile float sin_difference_float = sinf(x_plus_h_float) - sin_x_float;
        volatile float sin_forward_float = sin_difference_float / h_float;
        volatile float linear_difference_float = x_plus_h_float - x_float;
        volatile float linear_forward_float = linear_difference_float / h_float;
        double sin_float_error = fabs((double)sin_forward_float - (double)sin_exact_float);
        double linear_float_error = fabs((double)linear_forward_float - 1.0);

        if (csv_output) {
            printf("%.17g,%.17g,%.17g,%.17g,%.17g\n",
                   h, sin_double_error, linear_double_error,
                   sin_float_error, linear_float_error);
        } else {
            printf("%.1e\t%.3e\t%.3e\t%.3e\t%.3e\n",
                   h, sin_double_error, linear_double_error,
                   sin_float_error, linear_float_error);
        }

        h *= 0.1;
    }

    return 0;
}
