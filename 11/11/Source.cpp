#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <math.h>
#define SCREENW 79
#define SCREENH 25
void plot(FILE* fout, double a, double b, double (*f) (double))
{
	char screen[SCREENW][SCREENH];
	double x, y[SCREENW];
	double ymin = 0, ymax = 0;
	double hx, hy;
	int i, j;
	int xz, yz;
	hx = (b - a) / (SCREENW - 1);
	for (i = 0, x = a; i < SCREENW; ++i, x += hx)
	{
		y[i] = f(x);
		
			if (y[i] < ymin) ymin = y[i];
		if (y[i] > ymax) ymax = y[i];
	}
	hy = (ymax - ymin) / (SCREENH - 1);
	yz = (int)floor(ymax / hy + 0.5);
	xz = (int)floor(-a / hx + 0.5);
	for (j = 0; j < SCREENH; ++j) 
	{
		for (i = 0; i < SCREENW; ++i)
		{
			if (j == yz && i == xz)
				screen[i][j] = '+';
			else if (j == yz) screen[i][j] = '-';
			else if (i == xz) screen[i][j] = '|';
			else screen[i][j] = ' ';
		}
	}
	for (i = 0; i < SCREENW; ++i) 
	{
		j = (int)floor((ymax - y[i]) / hy + 0.5);
		screen[i][j] = '.';
	}
	for (j = 0; j < SCREENH; ++j) 
	{ for (i = 0; i < SCREENW; ++i)
	fputc(screen[i][j], fout);
	fprintf(fout, "\n");
	}
}
double f(double x)
{
	/*return cos(pow((pow(x, 5) + 2 * pow(x, 3) - x), 5));*/											//13
	return pow(sin(2 * x), 2) + cos(pow(x, 2) + 2);														//18
}
int main(void)
{
	plot(stdout, 0.0, 10.0, f); 
	printf("\n\n … Press any key: ");
	_getch();
	return 0;
}