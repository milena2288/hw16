#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

double* random_elements(double *ptr_array, int n);
int put_elements(double *ptr_array, int n);
double* make_d(double *a, int na, double *c, int nc, int *nd);

int main() {
    setlocale(LC_CTYPE, "RUS");

    int na, nb, nc, nd;
    double *a, *b, *c, *d;

    na = rand() % 41 + 10;
    nb = rand() % 41 + 10;
    nc = rand() % 41 + 10;

    a = (double*)malloc(na * sizeof(double));
    b = (double*)malloc(nb * sizeof(double));
    c = (double*)malloc(nc * sizeof(double));
    if (a == NULL || b == NULL || c == NULL) {
        puts("error");
        return -1;
    }
    random_elements(a, na);
    random_elements(b, nb);
    random_elements(c, nc);

    d = make_d(a, na, c, nc, &nd);
    if (d == NULL) {
        puts("error");
        return -1;
    }

    printf("Массив a, элементов: %d\n", na);
    put_elements(a, na);
    printf("Массив b, элементов: %d\n", nb);
    put_elements(b, nb);
    printf("Массив c, элементов: %d\n", nc);
    put_elements(c, nc);
    printf("Массив d, элементов: %d\n", nd);
    put_elements(d, nd);

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}

double* random_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++)
        ptr_array[i] = (double)rand() / RAND_MAX * 2 - 1;
    return ptr_array;
}

int put_elements(double *ptr_array, int n) {
    printf("| индекс | значение |\n");
    for (int i = 0; i < n; i++)
        printf("| %6d | %8.3f |\n", i, ptr_array[i]);
    return n;
}

// Вариант 3
// Создаёт d: положительные элементы a и отрицательные элементы c чередуются (a, c, a, c, ...),
// когда один набор закончился, в конец дописываются оставшиеся элементы другого
double* make_d(double *a, int na, double *c, int nc, int *nd) {
    double *d = (double*)malloc((na + nc) * sizeof(double));
    if (d == NULL)
        return NULL;

    int i = 0, j = 0, k = 0;
    while (i < na || j < nc) {
        while (i < na && a[i] <= 0)
            i++;
        if (i < na) {
            d[k] = a[i];
            k++;
            i++;
        }
        while (j < nc && c[j] >= 0)
            j++;
        if (j < nc) {
            d[k] = c[j];
            k++;
            j++;
        }
    }

    *nd = k;
    return d;
}
