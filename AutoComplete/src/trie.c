#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/trie.h"

TrieNode *createNode() {
    TrieNode *node = malloc(sizeof(TrieNode));
    node->isEndOfWord = false;
    node->frequency = 0;
    node->nextWord[0] = '\0';
    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;
    return node;
}

void insertWord(TrieNode *root, const char *word, const char *nextWord) {
    TrieNode *curr = root;
    for (int i = 0; word[i]; i++) {
        char ch = tolower(word[i]);
        if (!isalpha(ch)) continue;
        int idx = ch - 'a';
        if (!curr->children[idx]) curr->children[idx] = createNode();
        curr = curr->children[idx];
    }
    curr->isEndOfWord = true;
    curr->frequency++;
    if (nextWord && strlen(nextWord) > 0)
        strcpy(curr->nextWord, nextWord);
}

bool searchWord(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i]; i++) {
        char ch = tolower(word[i]);
        if (!isalpha(ch)) continue;
        int idx = ch - 'a';
        if (!curr->children[idx]) return false;
        curr = curr->children[idx];
    }
    return curr->isEndOfWord;
}

void collectSuggestions(TrieNode *node, char *buffer, int level) {
    if (node->isEndOfWord) {
        buffer[level] = '\0';
        printf("%s (used %d times)\n", buffer, node->frequency);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            buffer[level] = i + 'a';
            collectSuggestions(node->children[i], buffer, level + 1);
        }
    }
}

void suggestWords(TrieNode *root, const char *prefix) {
    TrieNode *curr = root;
    for (int i = 0; prefix[i]; i++) {
        char ch = tolower(prefix[i]);
        if (!isalpha(ch)) continue;
        int idx = ch - 'a';
        if (!curr->children[idx]) {
            printf("No suggestions found for \"%s\".\n", prefix);
            return;
        }
        curr = curr->children[idx];
    }

    char buffer[MAX_WORD_LENGTH];
    strcpy(buffer, prefix);
    printf("\nSuggestions for \"%s\":\n", prefix);
    collectSuggestions(curr, buffer, strlen(prefix));
}

void deleteWord(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i]; i++) {
        char ch = tolower(word[i]);
        if (!isalpha(ch)) continue;
        int idx = ch - 'a';
        if (!curr->children[idx]) return;
        curr = curr->children[idx];
    }
    if (curr->isEndOfWord) {
        curr->isEndOfWord = false;
        curr->frequency = 0;
        printf("Deleted word: %s\n", word);
    } else {
        printf("Word not found: %s\n", word);
    }
}

void predictNextWord(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i]; i++) {
        char ch = tolower(word[i]);
        if (!isalpha(ch)) continue;
        int idx = ch - 'a';
        if (!curr->children[idx]) {
            printf("No prediction available for \"%s\".\n", word);
            return;
        }
        curr = curr->children[idx];
    }

    if (curr->isEndOfWord && strlen(curr->nextWord) > 0)
        printf("Next word prediction: %s\n", curr->nextWord);
    else
        printf("No prediction available for \"%s\".\n", word);
}

void freeTrie(TrieNode *root) {
    for (int i = 0; i < ALPHABET_SIZE; i++)
        if (root->children[i]) freeTrie(root->children[i]);
    free(root);
}
