#include "app/str.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing String\n");

    const char* text = "puttanazza troia impestata";
    printf("Original: \"%s\"\n", text);
    
    char** words;
    int count;
    split_text_into_words(text, &words, &count);

    printf("Words found: %d\n", count);
    for (int i = 0; i < count; ++i) {
        printf("Word %d: %s\n", i + 1, words[i]);
        free(words[i]);
    }
    free(words);

    return 0;
}
