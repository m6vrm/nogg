#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const unsigned char search[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00
};

const unsigned char replace[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00
};

int main(int argc, char *argv[])
{
    const char *filepath = "Core.dll";
    if (argc >= 2)
        filepath = argv[1];

    int ret = 1;
    unsigned char* buffer = NULL;

    FILE *file = fopen(filepath, "rb+");
    if (!file) {
        fprintf(stderr, "failed to open file %s\n", filepath);
        goto cleanup;
    }

    fseek(file, 0, SEEK_END);
    unsigned long size = (unsigned long)ftell(file);
    fseek(file, 0, SEEK_SET);

    buffer = malloc(size);
    fread(buffer, 1, size, file);

    int found = 0;
    for (unsigned long i = 0; i <= size - sizeof(search); i++) {
        if (memcmp(&buffer[i], search, sizeof(search)) == 0) {
            memcpy(&buffer[i], replace, sizeof(replace));
            found = 1;
            break;
        }
    }

    if (!found) {
        fprintf(stderr, "pattern not found in file %s\n", filepath);
        goto cleanup;
    }

    fseek(file, 0, SEEK_SET);
    fwrite(buffer, 1, size, file);

    printf("successfully patched file %s\n", filepath);
    ret = 0;

cleanup:
    if (buffer) free(buffer);
    if (file) fclose(file);
    return ret;
}
