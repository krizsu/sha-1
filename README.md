# SHA-1

SHA-1 implemented from scratch in C, based on [FIPS PUB 180-4](https://csrc.nist.gov/files/pubs/fips/180-4/final/docs/fips180-4.pdf).

Includes a one-shot function `sha1_compute` and a streaming version. 

Also comes with  a `sha1sum`-like command-line program.

## Build and run
```bash
gcc -std=c11 -O2 -Wall -Wextra sha.c main.c -o sha1
./sha1 <file>
```
The output format matches `sha1sum`.