#ifndef FILE_READER_H
#define FILE_READER_H

/// @brief Reads the file and searches for the token in the file
/// @param filename char* file name
/// @param token char* token
/// @return position of the token in the file, returns -1 if absent
int read_and_search_token(char *filename, char *token);

/// @brief Adds a new token to the file if not already present
/// @param filename char* file name
/// @param token char* token
void add_tokens(char *filename, char *token);

/// @brief Returns token from a file at a specified line no.
/// @param filename char* file name
/// @param line_number int line number
/// @param line char* line to be filled with the token
void get_token(char *filename, int line_number, char *line);

#endif