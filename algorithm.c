#include "algorithm.h"
#include <stdlib.h>
#include <string.h>

static const char SYMBOLS[] = "abcdefghijklmnopqrstuvwxyz ,0123456789";

static int arm_divide(int value, int divisor, int *remainder)
{
int R0 = value;
int R1 = divisor;
int R3 = R1;
int R4 = 0;

while (R3 <= (R0 >> 1))
R3 <<= 1;

while (R3 >= R1) {
if (R0 >= R3) {
R0 -= R3;
R4 = (R4 << 1) | 1;
} else {
R4 <<= 1;
}
R3 >>= 1;
}

*remainder = R0;
return R4;
}

char *algorithm(char *input)
{
int len_symbols = strlen(SYMBOLS);
int b_param = len_symbols / 2;
int in_len = strlen(input);

char *out = malloc(in_len + 1);
int i, j, k;
int idx, rem;
char c;

if (!out)
return NULL;

for (i = 0; i < in_len; i++) {

c = input[i];
idx = 0;

/* find character in SYMBOLS */
for (j = 0; j < len_symbols; j++) {
if (SYMBOLS[j] == c) {
idx = j;
break;
}
}

/* 3 ARM divide transforms */
for (k = 0; k < 3; k++) {
arm_divide(idx + b_param, len_symbols, &rem);
idx = rem; /* ARM uses remainder */
}

out[i] = SYMBOLS[idx];
}

out[in_len] = '\0';
return out;
}
