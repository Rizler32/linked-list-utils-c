#include "app/str.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing is_palindrome\n");

    const char* palindrome0 = "abbcbba";
    const char* palindrome1 = "ab00ba";
    const char* not_palindrome = "abcdef";

    printf("is palindrome '%s': %s\n", palindrome0, is_palindrome(palindrome0) ? "true" : "false");
    printf("is palindrome '%s': %s\n", palindrome1, is_palindrome(palindrome1) ? "true" : "false");
    printf("is palindrome '%s': %s\n", not_palindrome, is_palindrome(not_palindrome) ? "true" : "false");

    return 0;
}
