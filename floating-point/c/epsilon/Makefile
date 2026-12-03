CC := gcc
GNUPLOT := gnuplot

CFLAGS := -Wall -Wextra -g
LDLIBS := -lm

TARGETS := epsilon numerical_derivative_sin rounding_demo
CSV := numerical_derivative_sin.csv
SVG := numerical_derivative_sin.svg

.PHONY: all clean data plot

all: $(TARGETS)

epsilon: check_epsilon.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

rounding_demo: rounding_demo.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

numerical_derivative_sin: numerical_derivative_sin.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

data: numerical_derivative_sin
	./numerical_derivative_sin --csv > $(CSV)

plot: data
	$(GNUPLOT) plot_numerical_derivative.gnuplot
	@echo "Graph written to $(SVG)"

clean:
	$(RM) $(TARGETS) *.o my_program $(CSV) $(SVG)
