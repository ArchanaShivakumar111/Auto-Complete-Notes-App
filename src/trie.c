#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "include/trie.h"

TrieNode *createNode() {
    TrieNode *node = malloc(sizeof(TrieNode));
    if (!node) {
        perror("Failed to allocate memory for TrieNode");
        exit(EXIT_FAILURE);
    }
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

void saveTrieRecursive(TrieNode *node, FILE *file) {
    if (!node) return;

    fwrite(&node->isEndOfWord, sizeof(bool), 1, file);
    fwrite(&node->frequency, sizeof(int), 1, file);
    fwrite(node->nextWord, MAX_WORD_LENGTH, 1, file);

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        bool childExists = (node->children[i] != NULL);
        fwrite(&childExists, sizeof(bool), 1, file);

        if (childExists) {
            saveTrieRecursive(node->children[i], file);
        }
    }
}

void saveDictionary(TrieNode *root, const char *filename) {
    if (!root) {
        printf("Error: Cannot save an empty Trie.\n");
        return;
    }

    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file for saving");
        return;
    }

    saveTrieRecursive(root, file);

    fclose(file);
    printf("Successfully saved dictionary to %s.\n", filename);
}

TrieNode *loadTrieRecursive(FILE *file) {
    TrieNode *node = createNode();

    if (fread(&node->isEndOfWord, sizeof(bool), 1, file) != 1) { free(node); return NULL; }
    if (fread(&node->frequency, sizeof(int), 1, file) != 1) { free(node); return NULL; }
    if (fread(node->nextWord, MAX_WORD_LENGTH, 1, file) != 1) { free(node); return NULL; }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        bool childExists;
        if (fread(&childExists, sizeof(bool), 1, file) != 1) { freeTrie(node); return NULL; }

        if (childExists) {
            node->children[i] = loadTrieRecursive(file);
            if (!node->children[i]) { freeTrie(node); return NULL; }
        }
    }

    return node;
}

TrieNode *loadDictionary(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return NULL;
    }

    TrieNode *root = loadTrieRecursive(file);

    if (ferror(file) || !root) {
        perror("Error reading file during load");
        if (root) freeTrie(root);
        fclose(file);
        return NULL;
    }

    fclose(file);
    printf("Successfully loaded dictionary from %s.\n", filename);
    return root;
}