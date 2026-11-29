#ifndef MAIN_H
#define MAIN_H
#include<stdio.h>
#include <string.h>
#include<stdlib.h>
#define SUCCESS 0
#define FAILURE -1
#define FOUND -2
#define NOT_FOUND -3

typedef struct file{
    char* fileName;
    struct file* link;
} files;
 
typedef struct sub_node{
    int word_count;
    char* file_name;
    struct sub_node* link;
}sub_node;
typedef struct main_node{
    int file_count;
    char* word;
    struct main_node* main_link;
    struct sub_node* sub_link;
}main_node;

typedef struct hash{
    int index;
    int word_count;
    struct main_node *link;
} hash_t;
int validateInput(files **head);
int has_txt_extension(const char *filename);
int create_database(files *head, hash_t hash_table[]);
int display_database(hash_t *);
int search_word(hash_t *hash_table, char *word);
int save_database(hash_t *hash_table, files *file_head);
int update_database(hash_t *hash_table, files **file_head);
int insert_sub(sub_node **head,char* filename,int wordcount);
int insert_main(main_node **head,char* word,int filecount);
int add_files(hash_t *hash_table, files **head);
#endif // VALIDATION_H