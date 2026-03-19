// Implements a dictionary's functionality
// indian guy explination
// https://www.youtube.com/watch?v=NtenfekUdlI&list=PLzyapAQkgueI8JkD5ZhvDrg7hvYoqyRzB cs50
// explination . i recommend to watch the walkthroughs.
// https://cs50.harvard.edu/x/2024/psets/5/speller/
#include "dictionary.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

int no_words = 0;
// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    // to find a word in a dictionary using a cursor like searching system
    int hash_value = hash(word);
    node *cursor = table[hash_value];
    while (cursor != NULL)
    {

        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
        else
        {
            cursor = cursor->next;
        }
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    // it works so dont touch it MF!
    return toupper(word[0]) - 'A';
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    for (int i = 0; i < N; i++)
    {
        // to set all node indexes to null inetially to keep our hash table fresh
        table[i] = NULL;
    }
    // first we open the dictionary file and read from it
    // check if it exist
    FILE *dict_file = fopen(dictionary, "r");
    if (dict_file == NULL)
    {
        printf("was not able to open dicitonary\n");
        return false;
    }
    // read from it one at a time with fscan
    char buffer[45]; // longest word in english

    while (fscanf(dict_file, "%s", buffer) != EOF)
    {
        node *new_word = malloc(sizeof(node));
        int hash_value = hash(buffer); // to find the hash value from the hash funciton
        strcpy(new_word->word, buffer);
        // to insert a node to the hash table
        new_word->next = table[hash_value];
        table[hash_value] = new_word;
        // to say that new word next will be the hash table value
        // then hash table would point to out new word
        no_words++;
        // to count words while hashing through the dictionary
        // this saves a ton of time and memory
    }
    fclose(dict_file);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return no_words;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    // making the cursor go to next word and freeing temp
    for (int i = 0; i < N; i++)
    {
        node *temp = table[i];
        node *cursor = table[i];
        while (cursor != NULL)
        {
            cursor = cursor->next;
            free(temp);
            temp = cursor;
        }
    }
    return true;
}
