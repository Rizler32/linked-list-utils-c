#include "app/files.h"

#include <stdio.h>
#include <stdlib.h>

void read_file(const char* filename, char** content) {
    // open file in read mode
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    // obtain file length
    fseek(file, 0, SEEK_END);
    long long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    // allocate content
    *content = malloc(length + 1);
    if (!*content) {
        perror("Failed to allocate memory for file content");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    
    // read file
    fread(*content, 1, length, file);
    (*content)[length] = '\0'; // Null-terminate the string

    // close file
    fclose(file);
}
