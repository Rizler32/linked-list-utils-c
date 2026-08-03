#include "app/files.h"
#include "app/str.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing Files/String\n");

    const char* filename = "test.txt";
    const char* text;
    read_file(filename, (char**)&text);

    char** words;
    int count;
    split_text_into_words(text, &words, &count);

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
