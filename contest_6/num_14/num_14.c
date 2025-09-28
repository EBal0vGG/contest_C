#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>

#define TYP_INIT 0
#define TYP_SMLE 1
#define TYP_BIGE 2

int64_t htonll(int64_t src) {
    static int typ = TYP_INIT;
    unsigned char c;
    union {
        int64_t ll;
        char c[8];
    } x;
    if (typ == TYP_INIT) {
        x.ll = 0x01;
        typ = (x.c[7] == 0x01ULL) ? TYP_BIGE : TYP_SMLE;
    }
    if (typ == TYP_BIGE)
        return src;
    x.ll = src;
    c = x.c[0]; x.c[0] = x.c[7]; x.c[7] = c;
    c = x.c[1]; x.c[1] = x.c[6]; x.c[6] = c;
    c = x.c[2]; x.c[2] = x.c[5]; x.c[5] = c;
    c = x.c[3]; x.c[3] = x.c[4]; x.c[4] = c;
    return x.ll;
}

int main(void) {
    FILE *input_file = fopen("matrix.in", "rb");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    uint16_t n;
    fread(&n, sizeof(uint16_t), 1, input_file);
    n = ntohs(n);
    int32_t elem;
    int64_t trace = 0;
    for (int i = 0, skip = n; i < n * n; i++)
    {
        fread(&elem, sizeof(uint32_t), 1, input_file);
        elem = ntohl(elem);

        if (skip == n) {
            trace += elem;
            skip = 0;
        } else {
            skip++;
        }
    }
    trace = htonll(trace);

    fclose(input_file);

    FILE *output_file = fopen("trace.out", "wb");
    if (output_file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }
    fwrite(&trace, sizeof(int64_t), 1, output_file);
    fclose(output_file);

    return 0;
}