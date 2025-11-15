#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/trie.h"

int main() {
    TrieNode *root = createNode();

    // Insert words + their likely next words
    insertWord(root, "note", "app");
    insertWord(root, "notebook", "entry");
    insertWord(root, "notice", "board");
    insertWord(root, "node", "connection");
    insertWord(root, "nice", "work");
    insertWord(root, "night", "sky");

    printf("Auto-Complete for Notes App\n");
    printf("Type prefix for suggestions, or type 'del <word>' to delete.\n");
    printf("Type 'exit' to quit.\n\n");

    char input[100];
    while (1) {
        printf("Enter prefix: ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
            break;

        if (strncmp(input, "del ", 4) == 0) {
            deleteWord(root, input + 4);
            continue;
        }

        suggestWords(root, input);
        predictNextWord(root, input);
        printf("\n");
    }

    freeTrie(root);
    return 0;
}
