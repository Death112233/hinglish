#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Devanagari to Roman (Hinglish) Transliteration
 * * Hindi characters in UTF-8 are 3 bytes long.
 * This program iterates through the byte stream, identifies the Unicode 
 * codepoints, and maps them to their Roman equivalents.
 */

typedef struct {
    int codepoint;
    const char *roman;
} Mapping;

// Consonants mapping
Mapping consonants[] = {
    {0x0915, "k"}, {0x0916, "kh"}, {0x0917, "g"}, {0x0918, "gh"}, {0x0919, "n"},
    {0x091A, "ch"}, {0x091B, "chh"}, {0x091C, "j"}, {0x091D, "jh"}, {0x091E, "n"},
    {0x091F, "t"}, {0x0920, "th"}, {0x0921, "d"}, {0x0922, "dh"}, {0x0923, "n"},
    {0x0924, "t"}, {0x0925, "th"}, {0x0926, "d"}, {0x0927, "dh"}, {0x0928, "n"},
    {0x092A, "p"}, {0x092B, "ph"}, {0x092C, "b"}, {0x092D, "bh"}, {0x092E, "m"},
    {0x092F, "y"}, {0x0930, "r"}, {0x0932, "l"}, {0x0933, "l"}, {0x0935, "v"},
    {0x0936, "sh"}, {0x0937, "sh"}, {0x0938, "s"}, {0x0939, "h"},
    {0, NULL}
};

// Vowels (Independent)
Mapping vowels[] = {
    {0x0905, "a"}, {0x0906, "aa"}, {0x0907, "i"}, {0x0908, "ee"}, {0x0909, "u"},
    {0x090A, "oo"}, {0x090F, "e"}, {0x0910, "ai"}, {0x0913, "o"}, {0x0914, "au"},
    {0, NULL}
};

// Matras (Dependent Vowels)
Mapping matras[] = {
    {0x093E, "a"}, {0x093F, "i"}, {0x0940, "ee"}, {0x0941, "u"}, {0x0942, "oo"},
    {0x0947, "e"}, {0x0948, "ai"}, {0x094B, "o"}, {0x094C, "au"},
    {0, NULL}
};

// Special symbols
Mapping special[] = {
    {0x0902, "n"}, // Anusvara
    {0x0903, "h"}, // Visarga
    {0x094D, ""},  // Halant (handled logic-wise)
    {0, NULL}
};

const char* get_mapping(Mapping *table, int cp) {
    for (int i = 0; table[i].roman != NULL; i++) {
        if (table[i].codepoint == cp) return table[i].roman;
    }
    return NULL;
}

void transliterate(const unsigned char *input) {
    int i = 0;
    while (input[i] != '\0') {
        int cp = 0;
        int bytes = 0;

        // Simple UTF-8 decoding for Devanagari (mostly 3-byte sequences)
        if ((input[i] & 0x80) == 0) {
            printf("%c", input[i]);
            i++;
            continue;
        } else if ((input[i] & 0xE0) == 0xC0) {
            cp = ((input[i] & 0x1F) << 6) | (input[i+1] & 0x3F);
            bytes = 2;
        } else if ((input[i] & 0xF0) == 0xE0) {
            cp = ((input[i] & 0x0F) << 12) | ((input[i+1] & 0x3F) << 6) | (input[i+2] & 0x3F);
            bytes = 3;
        }

        const char *m;
        
        // Check if current is a consonant
        if ((m = get_mapping(consonants, cp)) != NULL) {
            printf("%s", m);
            
            // Check next character to decide if we need an implicit 'a'
            int next_i = i + bytes;
            int next_cp = 0;
            if (input[next_i] != '\0') {
                if ((input[next_i] & 0xF0) == 0xE0) {
                    next_cp = ((input[next_i] & 0x0F) << 12) | ((input[next_i+1] & 0x3F) << 6) | (input[next_i+2] & 0x3F);
                }
            }

            // Rules for implicit 'a':
            // If next is NOT a matra and NOT a halant and NOT end of word, add 'a'
            if (next_cp != 0x094D && get_mapping(matras, next_cp) == NULL && next_cp != 0) {
                // Check if next is a consonant or independent vowel or space
                if (get_mapping(consonants, next_cp) != NULL || get_mapping(vowels, next_cp) != NULL || input[next_i] == ' ') {
                    // Only add 'a' if it's not the end of the word (simplified rule)
                    if (input[next_i] != ' ' && input[next_i] != '\0') {
                        printf("a");
                    }
                }
            }
        } 
        else if ((m = get_mapping(vowels, cp)) != NULL) {
            printf("%s", m);
        } 
        else if ((m = get_mapping(matras, cp)) != NULL) {
            printf("%s", m);
        } 
        else if ((m = get_mapping(special, cp)) != NULL) {
            printf("%s", m);
        }

        i += (bytes ? bytes : 1);
    }
    printf("\n");
}

int main() {
    // Example Hindi string: "नमस्ते आप कैसे हैं"
    // Note: Your terminal must support UTF-8 to paste Hindi here
    char input[1024];
    
    printf("Enter Hindi text: ");
    if (fgets(input, sizeof(input), stdin)) {
        // Remove newline
        input[strcspn(input, "\n")] = 0;
        
        printf("Hinglish output: ");
        transliterate((unsigned char*)input);
    }

    return 0;
}
