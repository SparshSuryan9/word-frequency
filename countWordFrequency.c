#include <stdio.h>
#include <string.h>
#include <ctype.h>  // For tolower()
#include <stdlib.h> // For exit()

// --- Constants ---
#define MAX_WORDS 500       // The maximum number of unique words we can handle
#define MAX_WORD_LEN 50     // The maximum length of any single word
#define MAX_PARA_LEN 2000   // The maximum length of the input paragraph

// --- Data Structure ---
// A structure to hold a unique word and its corresponding frequency count.
struct WordFrequency {
    char word[MAX_WORD_LEN];
    int count;
};

// --- Main Program Logic ---
int main() {
    // --- Variable Declarations ---
    char paragraph[MAX_PARA_LEN];
    char tempWord[MAX_WORD_LEN];
    
    // An array of our struct to store the unique words and their counts.
    struct WordFrequency frequencies[MAX_WORDS];
    
    int uniqueWordCount = 0;
    int i, j, isNewWord;

    // --- 1. Get Input From User ---
    printf("Enter a paragraph:\n");
    // Use fgets to safely read a line of text, including spaces.
    if (fgets(paragraph, sizeof(paragraph), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    // --- 2. Tokenize the Paragraph ---
    // strtok splits the string into "tokens" based on a set of delimiters.
    // Here, we split by spaces and common punctuation.
    const char *delimiters = " \n\t.,;!?()\"";
    char *token = strtok(paragraph, delimiters);

    // Loop through all the tokens (words) found by strtok
    while (token != NULL) {
        // --- 3. Process Each Word ---
        
        // Copy the token to a temporary variable to modify it.
        strncpy(tempWord, token, MAX_WORD_LEN - 1);
        tempWord[MAX_WORD_LEN - 1] = '\0'; // Ensure null-termination

        // Convert the word to lowercase for case-insensitive counting.
        for (i = 0; tempWord[i]; i++) {
            tempWord[i] = tolower(tempWord[i]);
        }

        // --- 4. Check if the Word is Already in our Frequency List ---
        isNewWord = 1; // Assume the word is new
        for (i = 0; i < uniqueWordCount; i++) {
            if (strcmp(frequencies[i].word, tempWord) == 0) {
                frequencies[i].count++; // If found, increment its count
                isNewWord = 0;          // Mark it as not a new word
                break;                  // Stop searching
            }
        }

        // --- 5. If it's a New Word, Add it to the List ---
        if (isNewWord) {
            // Check if we have space for a new unique word
            if (uniqueWordCount < MAX_WORDS) {
                strcpy(frequencies[uniqueWordCount].word, tempWord);
                frequencies[uniqueWordCount].count = 1;
                uniqueWordCount++;
            } else {
                printf("Warning: Maximum unique word limit reached.\n");
                // Stop processing further new words if the array is full
            }
        }
        
        // Get the next token from the paragraph
        token = strtok(NULL, delimiters);
    }

    // --- 6. Print the Results ---
    printf("\n--- Word Frequencies ---\n");
    if (uniqueWordCount == 0) {
        printf("No words were found in the input.\n");
    } else {
        for (i = 0; i < uniqueWordCount; i++) {
            // Use %-20s to left-align the word in a 20-character space for neat formatting
            printf("%-20s: %d\n", frequencies[i].word, frequencies[i].count);
        }
    }
    
    return 0; // Successful execution
}
