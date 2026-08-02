#include "app/str.h"

#include <stdlib.h>
#include <string.h>

void split_text_into_words(const char* text, char*** words, int* count) {
    // worst case: ogni parola è un carattere, separata ad uno spazio bianco -> numero di parole = lunghezza del testo / 2 + 1
    *words = malloc((strlen(text) / 2 + 1) * sizeof(char*));
    *count = 0;

    const char* temp = text;
    int word_length = 0;
    for (char c = temp++[0]; c != '\0'; c = temp++[0], word_length++) {
        if (c == ' ' || c == '\n' || c == '\t') {
            if (word_length == 0) continue; // skip multiple spaces

            // new word
            char* word = malloc((word_length + 1) * sizeof(char));
            strncpy(word, temp - word_length, word_length);
            word[word_length] = '\0';
            (*words)[*count++] = word;

            word_length = 0;
        }
    }

    *words = realloc(*words, (*count) * sizeof(char*)); // resize to actual count
}

void word_occurrences(const char** words, int count, char*** occurrences, int* occurrences_count) {
    // TODO
}
