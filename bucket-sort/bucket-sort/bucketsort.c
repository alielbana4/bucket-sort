#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 10000
#define error(message, code) do { printf("%s\n", message); exit(code); } while(0)

typedef struct node {
    char* string;
    struct node* next;
} node;

typedef struct bucket {
    char* min_word;
    node* head;
} bucket;

void insert_sorted(node** head, char* new_value) {
    node* new_node = (node*)malloc(sizeof(node));
    new_node->string = strdup(new_value);
    new_node->next = NULL;

    if (*head == NULL || strcasecmp((*head)->string, new_value) > 0) {
        new_node->next = *head;
        *head = new_node;
        return;
    }

    node* current = *head;
    while (current->next != NULL && strcasecmp(current->next->string, new_value) < 0) {
        current = current->next;
    }

    new_node->next = current->next;
    current->next = new_node;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        error("bucketsort: Too few arguments.", 1);
    }

    bucket* buckets = (bucket*)malloc(argc * sizeof(bucket));
    buckets[0].min_word = strdup("");
    buckets[0].head = NULL;

    for (int i = 1; i < argc; i++) {
        buckets[i].head = NULL;
        buckets[i].min_word = strdup(argv[i]);
        if (strcasecmp(buckets[i - 1].min_word, buckets[i].min_word) >= 0)
            error("the CLAs need to be sorted alphabetically", 1);
    }

    char* line = (char*)malloc(MAX_LEN);

    while (fgets(line, MAX_LEN, stdin)) {
        if (line[strlen(line) - 1] == '\n')
            line[strlen(line) - 1] = '\0';

        char* input_string = strtok(line, " ");

        while (input_string != NULL) {
            int i;
            for (i = 1; i < argc; i++) {
                if (strcasecmp(input_string, buckets[i].min_word) < 0) {
                    break;
                }
            }

            insert_sorted(&buckets[i - 1].head, input_string);
            input_string = strtok(NULL, " ");
        }

        for (int i = 0; i < argc; i++) {
            if (buckets[i].head != NULL) {
                printf("bucket #%d: ", i);
                node* current = buckets[i].head;
                while (current != NULL) {
                    printf("%s ", current->string);
                    current = current->next;
                }
                printf("\n");
            }
        }
    }

    free(line);
    for (int i = 0; i < argc; i++) {
        free(buckets[i].min_word);
        node* current = buckets[i].head;
        while (current != NULL) {
            node* temp = current;
            free(current->string);
            current = current->next;
            free(temp);
        }
    }
    free(buckets);

    return 0;
}
