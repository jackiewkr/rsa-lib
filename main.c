#include "rsa.h"

#include <stdio.h>

int main(void)
{
    long long p = 7459;
    long long q = 7919;

    long long* retvals = RSA_Gen(p,q);
    long long N = retvals[0];
    long long d = retvals[1];
    long long e = retvals[2];
    printf("Public key: (%llu,%llu), Private key: (%llu,%llu)\n", N, e, N, d);

    long long m = 1337;
    long long c = RSA_Enc(m, N, e);
    printf("m: %llu, c: %llu\n", m, c);
    printf("c: %llu, m': %llu\n", c, RSA_Dec(c, N, d));
    return 0;
}
