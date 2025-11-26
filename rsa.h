#ifndef RSA_H_
#define RSA_H_

/* RSA_Gen(): Create public & private key for RSA protocol.
 *
 * Parameters:
 *  p,q: prime numbers (unsigned long int / long long)
 *
 * Returns:
 *  An array of type long long of size 3. */
long long* RSA_Gen( long long p, long long q);

/* RSA_Dec(): Encrypts a message via RSA */
long long RSA_Enc( long long m, long long N, long long e);

/* RSA_Dec(): Decrypts a message via RSA */
long long RSA_Dec( long long c, long long N, long long d);

#endif //RSA_H_
