#include "sha.h"
#include <stdio.h>

int main(int argc, char* argv[]){
    if(argc != 2){
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if(file == NULL){
        fprintf(stderr, "cannot open '%s'\n", argv[1]);
        return 1;
    }

    uint8_t chunk[4096];
    sha1_ctx ctx;
    sha1_init(&ctx);

    size_t n = 0;
    for(; (n = fread(chunk, 1, sizeof(chunk), file)) > 0;)
        sha1_update(&ctx, chunk, n);
    
    if(ferror(file)){
        fprintf(stderr, "cannot read '%s'\n", argv[1]);
        fclose(file);
        return 1;
    }
    fclose(file);

    uint8_t result[20];
    sha1(&ctx, result);

    for(int i = 0; i < 20; ++i)
        printf("%02x", result[i]);
    
    printf("  %s\n", argv[1]);
}