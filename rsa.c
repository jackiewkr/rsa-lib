#include "rsa.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

/* gcd(): Return the greatest common divisor of a & b*/
static long long gcd( long long a, long long b )
{
    //TODO: make less loopy
    long long gcd = -1;

    for (long long i = 1; i < a && i < b; i++) {
        if (a % i == 0 && b % i == 0) {
            gcd = i;
        }
    }
    return gcd;
}

/* RSA_Gen(): Create public & private key for RSA protocol.
 *
 * Parameters:
 *  p,q: prime numbers (unsigned long int / long long)
 *
 * Returns:
 *  An array of type long long of size 3. */
long long* RSA_Gen( long long p, long long q)
{
    /* Seed random with current time */
    srand(time(NULL));

    /* Compute N, z */
    long long N = p * q;
    long long z = (p - 1) * (q - 1);

    printf("p: %lu, q: %lu, N: %lu\n", p, q, N);

    /* Compute e */
    // choose random e and check if meets condition, else rerandom it
    int found = 0;
    long long e = -1;

    while (!found) {
        long long rndm = (long long)rand() % N;
        if (gcd(rndm, z) == 1 && rndm > 1) {
            found++;
            e = rndm;
        }
    }


    /* Compute d */
    // same randomisation as e and checking if meets condition
    found = 0;
    long long d = -1;

    while (!found) {
        long long rndm = (long long)rand() % N;
        long long result = (rndm * e) - 1;

        if ((result % z) == 0 && rndm > 1)
        {
            found++;
            d = rndm;
        }
    }

    long long* return_values = malloc(3 * sizeof(long long));
    return_values[0] = N;
    return_values[1] = d;
    return_values[2] = e;

    return return_values;
}

//modular exponetiation pseudocode from bruce schneier
long long modular_power(long long base, long long exp, long long mod)
{
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp >>= 1;
        base = (base * base) % mod;
    }

    return result;
}

// using modular arithmetic by decomposing 
long long RSA_Enc( long long m, long long N, long long e)
{
    long long c = modular_power(m, e, N);
    return c;
}

long long RSA_Dec( long long c, long long N, long long d)
{
    long long m = modular_power(c, d, N);
    return m;
}
