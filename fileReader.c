#include "fileReader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_and_search_token(char *filename, char *token) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        return -1;
    }

    char line[1024];
    int line_number = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        line[strcspn(line, "\n")] = '\0';
        line[strcspn(line, "\r")] = '\0';
        if (strcmp(line, token) == 0) {
        fclose(file);
        return line_number - 1;
        }
    }

    fclose(file);
    return -1;  // Token not found
}

void add_tokens(char *filename, char *token) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("fopen");
        return;
    }
    if(read_and_search_token(filename, token) != -1){//Already found
        fclose(file);
        return;
    }
    fprintf(file, "%s\n", token);
    fflush(file);
    fclose(file);
}

void get_token(char *filename, int line_number, char *line) {
    if (line_number < 0) {
        memset(line, 0, 1024); // Handle invalid negative line numbers
        return;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        memset(line, 0, 1024);
        return;
    }

    int current_line = 0;
    while (fgets(line, 1024, file) != NULL) {
        if (current_line == line_number) {
        line[strcspn(line, "\n")] = '\0';
        line[strcspn(line, "\r")] = '\0';
        fclose(file);
        return;
        }
        current_line++;
    }

    fclose(file);
    memset(line, 0, 1024); // Token not found or end of file reached
}