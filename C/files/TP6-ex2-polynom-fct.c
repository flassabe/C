#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void poly_solve(double a, double b, double c);
void line_solve(double b, double c);

int main(int argc, char *argv[]) {
	if (argc != 4) {
		printf("Usage: %s a b c\n", argv[0]);
		return 1;
	}

	char *ptra = NULL, *ptrb = NULL, *ptrc = NULL;
	double a = strtod(argv[1], &ptra);
	double b = strtod(argv[2], &ptrb);
	double c = strtod(argv[3], &ptrc);
	if (ptra != argv[1]+strlen(argv[1]) || ptrb != argv[2]+strlen(argv[2]) || ptrc != argv[3]+strlen(argv[3])) {
		printf("Error, a, b and c must be valid floating point values!\n");
		return 1;
	}

	poly_solve(a, b, c);

	return 0;
}

void poly_solve(double a, double b, double c) {
	if (a == 0.0)
		line_solve(b, c);
	else {
		double det = b * b - 4.0 * a * c;
		if (det > 0.0) {
			printf("There are two solutions:\n");
			printf("x1=%lf\n", -(b+sqrt(det))/ (2.0 * a));
			printf("x2=%lf\n", -(b-sqrt(det))/ (2.0 * a));
		} else if (det == 0.0) {
			printf("There is one solution: x=%lf\n", -b / (2*a));
		} else {
			printf("There are two solutions:\n");
			printf("x1=%lf + %lfi\n", -b/(2.0*a), sqrt(-det)/(2.0*a));
			printf("x2=%lf + %lfi\n", -b/(2.0*a), -sqrt(-det)/(2.0*a));
		}
	}
}

void line_solve(double b, double c) {
	if (b == 0.0) {
		if (c == 0) {
			printf("Any number in |R is a solution\n");
		} else {
			printf("There is no solution to this equation\n");
		}
	} else {
		printf("There is one solution: x=%lf\n", c / b);
	}
}
