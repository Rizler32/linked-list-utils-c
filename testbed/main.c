#include "app/str.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing String\n");

    const char* text = "puttanazza troia impestata troia troia puttanazza";
    printf("Original: \"%s\"\n", text);
    
    char** words;
    int count;
    split_text_into_words(text, &words, &count);

    printf("Words found: %d\n", count);
    for (int i = 0; i < count; ++i) {
        printf("Word %d: %s\n", i + 1, words[i]);
    }

    // occurrences
    char** occurrences;
    int occurrences_count;
    int* occurrences_frequency;
    word_occurrences((const char**)words, count, &occurrences, &occurrences_count, &occurrences_frequency);
    
    printf("Occurrences found: %d\n", occurrences_count);
    for (int i = 0; i < occurrences_count; ++i) {
        printf("Occurrence %d: %s, Frequency: %d\n", i + 1, occurrences[i], occurrences_frequency[i]);
        free(occurrences[i]);
    }

    free(occurrences);
    free(occurrences_frequency);

    for (int i = 0; i < count; ++i) {
        free(words[i]);
    }
    free(words);

    return 0;
}
