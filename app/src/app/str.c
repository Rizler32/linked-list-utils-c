#include "app/str.h"

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void split_text_into_words(const char* text, char*** words, int* count) {
    int len = strlen(text);
    // worst case: ogni parola è un carattere, separata ad uno spazio bianco -> numero di parole = lunghezza del testo / 2 + 1
    *words = malloc((len / 2 + 1) * sizeof(char*));
    *count = 0;

    char* temp = malloc((len + 1) * sizeof(char));
    strcpy(temp, text);
    temp[len] = ' '; // aggiungi uno spazio alla fine per facilitare l'ultima parola
    temp[len + 1] = '\0'; // null terminator

    int word_length = 1;
    for (char c = temp++[0]; c != '\0'; c = temp++[0], word_length++) {
        if (c == ' ' || c == '\n' || c == '\t' || c == '.' || c == ';' || c == ',' || c == '-') {
            if (word_length == 1) {
                word_length = 0; // così dopo il continue diventa 1
                continue; // skip multiple spaces
            }

            // new word
            word_length--; // decrementa per non contare lo spazio
            char* word = malloc(word_length * sizeof(char));
            strncpy(word, temp - word_length - 1, word_length);
            word[word_length] = '\0'; // null terminator

            (*words)[(*count)++] = word;

            word_length = 0;
            continue;
        }
    }

    *words = realloc(*words, (*count) * sizeof(char*)); // resize to actual count
}

void word_occurrences(const char** words, int count, char*** occurrences, int* occurrences_count, int** occurrences_frequency) {
    *occurrences = malloc(count * sizeof(char*)); // worst case
    *occurrences_count = 0;
    *occurrences_frequency = malloc(count * sizeof(int)); // worst case

    for (int i = 0; i < count; ++i) {
        bool already = false;
        for (int j = 0; j < i; ++j) {
            if (strcmp(words[i], words[j]) == 0) {
                already = true;
                break;
            }
        }
        if (already) continue;

        int n = 0;
        for (int j = i + 1; j < count; ++j) {
            if (strcmp(words[i], words[j]) == 0)
                n++;
        }

        (*occurrences_frequency)[*occurrences_count] = 1 + n;
        (*occurrences)[*occurrences_count] = strdup(words[i]);
        (*occurrences_count)++;
    }
}

bool _is_palindrome(const char* word, int a, int b) {
    if (word[a] != word[b]) return false;
    if (a < b) return _is_palindrome(word, a + 1, b - 1);
}

bool is_palindrome(const char* word) {
    return _is_palindrome(word, 0, strlen(word) - 1);
}
