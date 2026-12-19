#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    int n = argc + 40;
    char a[n], rows[2][n];
    char (*p)[n] = &a;
    char (*q)[2][n] = &rows;

    /* Check the destination before copying through a pointer to an array. */
    if ((void *)a != (void *)&a || (void *)rows != (void *)&rows)
        return 1;
    if ((void *)&*p != (void *)a || (void *)&rows[1] != (void *)rows[1])
        return 2;
    if ((char *)(p + 1) - a != sizeof a ||
        (char *)(q + 1) - (char *)q != sizeof rows)
        return 3;
    memset(a, 'x', sizeof a);
    memcpy(&rows[1], &a, sizeof a);
    if ((*q)[1][n - 1] != 'x')
        return 4;
    puts("OK");
    return 0;
}
