#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>

#define ALPHABET_SIZE 26
#define MAX_WORD_LENGTH 100
#define MAX_SUGGESTIONS 10

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool isEndOfWord;
    int frequency;
    char nextWord[MAX_WORD_LENGTH];
} TrieNode;

TrieNode *createNode();
void insertWord(TrieNode *root, const char *word, const char *nextWord);
bool searchWord(TrieNode *root, const char *word);
void deleteWord(TrieNode *root, const char *word);
void suggestWords(TrieNode *root, const char *prefix);
void predictNextWord(TrieNode *root, const char *word);
void freeTrie(TrieNode *root);

TrieNode *loadDictionary(const char *filename);
void saveDictionary(TrieNode *root, const char *filename);

#endif
