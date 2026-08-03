#ifndef APP_STR_H_
#define APP_STR_H_

void split_text_into_words(const char* text, char*** words, int* count);
void word_occurrences(const char** words, int count, char*** occurrences, int* occurrences_count, int** occurrences_frequency);

#endif // APP_STR_H_
