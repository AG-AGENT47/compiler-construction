#include <stdio.h>
#include <stdlib.h>
#include "lexerDef.h"
#include<ctype.h>
#include <string.h>
#include "lexer.h"
#include "setADT.h"
#include "fileReader.h"

char* getStream(char* codefile, SET token, char* lexeme, symbolTable st) {
    FILE* fp = fopen(codefile, "r");
    FILE *lexFile = fopen(lexeme, "w");
    fclose(lexFile);
    twinBuffer tb = init_twinBuffer(fp);
    symbolTable lookUp = init_SymbolTable();
    populate_lookup_table(lookUp, token, lexeme);
    FILE *tokenized;
    int* ln = (int*)malloc(sizeof(int));
    *ln = 1;
    int entryNo = 1;
    char* tokenizedFile = "lexerOutput.txt";
    tokenized = fopen(tokenizedFile, "w");
    char *dot_pos = strrchr(codefile, '.');
    int length = dot_pos - codefile;
    char *new_filename = (char*)malloc(100*sizeof(char));
    strncpy(new_filename, codefile, length);
    strcpy(new_filename + length, "_tokenized.txt");
    FILE* codetokFile = fopen(new_filename, "w");
    while(feof(tokenized) == 0){
        tokenInfo tok = getNextToken(tb, fp, tokenized, ln, token, lexeme, lookUp);
        if(tok == NULL){
            break;
        }
        add_tokens(lexeme, tok->lex.data);
        insertSymbolTableEntry (st , entryNo++, read_and_search_token(lexeme, tok->lex.data), SET_find_elem(token, tok->token.data), tok->lineno);   
        char numb[10];     
        if(tok->lex.data[0] != '%'){
            sprintf(numb, "%d", tok->lineno);
            fputs("Line ", tokenized); 
            fputs(numb, tokenized); 
            //    printf("%s\n", lexeme->arr[lexeme->length-1].data);
            fputs(" :\t\tlexeme ", tokenized);//To remove
            fputs(tok->token.data, tokenized);
            fputs(" \t\t token ", tokenized);
            fputs(tok->lex.data, tokenized); //To remove
            fputs("\n", tokenized); //" "
        }
        fputs(tok->token.data, codetokFile);
        fputs("\n", codetokFile);
        fflush(tokenized);
        fflush(codetokFile);
        free(tok->lex.data);
        free(tok->token.data);
        free(tok);
    }
    fclose(fp);
    fclose(codetokFile);
    return new_filename;
}

void remove_comments(char *withCommentFile, char *no_comment_file) { //FILE *source removed as a parameter
    FILE *inputFilePtr = fopen(withCommentFile, "r"); 
    if (inputFilePtr == NULL) {
        perror("Error opening with comment file");
        return;
    }
    FILE *outputFileptr = fopen(no_comment_file, "w");
    if (outputFileptr == NULL) {
        perror("Error opening no comment file");
        return;
    }
    char line[256]; // Assuming a reasonable line length
    line[0] = '\n';
    int i = 1;
    while (fgets(line, sizeof(line), inputFilePtr) != NULL) {
        char *commentPos = strchr(line, '%');
        if (commentPos != NULL) {
            *commentPos = '\0';
        }
        if(line[0] == '\0'){
            line[0] = '\n';
            line[1] = '\0';
        }
        printf("Line %d: %s", i++, line);
        fprintf(outputFileptr, "%s", line);
    }
    fclose(inputFilePtr);
    fclose(outputFileptr);
}

twinBuffer init_twinBuffer(FILE* fp) {
    twinBuffer tb = (twinBuffer)malloc(sizeof(TwinBuffer));
    tb->mv=0;
    tb->sltr=0;
    tb->st=0;
    tb->stSltr=0;
    memset(tb->arr1, '\0', 256);
    memset(tb->arr2, '\0', 256);
    if(feof(fp) == 0){
        fread(tb->arr1 , sizeof(tb->arr1), 1, fp);
       // printf("%s\n", tb->arr1);
    }
    return tb;
}

symbolTable init_SymbolTable(){
    symbolTable st = (symbolTable)malloc(sizeof(SymbolTable));
    st->entryNo = (int*)malloc(100*sizeof(int));
    st->tk = (int*)malloc(100*sizeof(int));
    st->lx = (int*)malloc(100*sizeof(int));
    st->ln = (int*)malloc(100*sizeof(int));
    st->count=0;
    return st;
}

void fillBuffer (twinBuffer tb, FILE* fp) {
    if(tb->sltr != tb->stSltr){
        perror("Buffer Full\n");
        exit(1);
    }
    if(feof(fp) == 0) {
        if(tb->sltr == 0){
            memset(tb->arr2, '\0', 256);
            fread(tb->arr2 , sizeof(tb->arr2), 1, fp);
            //printf("%s\n", tb->arr2);
            tb->sltr = 1;
        } else {
            memset(tb->arr1, '\0', 256);
            fread(tb->arr1 , sizeof(tb->arr1), 1, fp);
           // printf("%s\n", tb->arr1);
            tb->sltr = 0;
        }
    }
}

void insertSymbolTableEntry (symbolTable st, int entryNum, int lex, int token, int lineNo){
    if(st == NULL){
        st = (symbolTable)realloc(st, sizeof(SymbolTable));
        st->entryNo = (int*)malloc(100*sizeof(int));
        st->tk = (int*)malloc(100*sizeof(int));
        st->lx = (int*)malloc(100*sizeof(int));
        st->ln = (int*)malloc(100*sizeof(int));
        st->count=0;
    }
    if(st->count%100 == 0 && st->count!=100){
        st->entryNo = (int*)realloc(st->entryNo,(st->count+100)*sizeof(int));
        st->tk = (int*)realloc(st->tk,(st->count+100)*sizeof(int));
        st->lx = (int*)realloc(st->lx,(st->count+100)*sizeof(int));
        st->ln = (int*)realloc(st->ln,(st->count+100)*sizeof(int));
    }
    st->entryNo[st->count] = entryNum;
    st->tk[st->count] = token;
    st->lx[st->count] = lex;
    st->ln[st->count] = lineNo;
    st->count++;
}

void populate_lookup_table(symbolTable lookup_table, SET token, char* lexeme){
    add_tokens(lexeme, "with");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "with"), SET_find_elem(token, "TK_WITH"), -1);
    add_tokens(lexeme, "parameters");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "parameters"), SET_find_elem(token, "TK_PARAMETERS"), -1);
    add_tokens(lexeme, "end");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "end"), SET_find_elem(token, "TK_END"), -1);
    add_tokens(lexeme, "while");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "while"), SET_find_elem(token, "TK_WHILE"), -1); 
    add_tokens(lexeme, "union");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "union"), SET_find_elem(token, "TK_UNION"), -1);
    add_tokens(lexeme, "endunion");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "endunion"), SET_find_elem(token, "TK_ENDUNION"), -1);
    add_tokens(lexeme, "definetype");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "definetype"), SET_find_elem(token, "TK_DEFINETYPE"), -1);
    add_tokens(lexeme, "as");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "as"), SET_find_elem(token, "TK_AS"), -1);
    add_tokens(lexeme, "type");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "type"), SET_find_elem(token, "TK_TYPE"), -1);
    add_tokens(lexeme, "global");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "global"), SET_find_elem(token, "TK_GLOBAL"), -1);
    add_tokens(lexeme, "_main");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "_main"), SET_find_elem(token, "TK_MAIN"), -1);
    add_tokens(lexeme, "parameter");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "parameter"), SET_find_elem(token, "TK_PARAMETER"), -1);
    add_tokens(lexeme, "list");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "list"), SET_find_elem(token, "TK_LIST"), -1);
    add_tokens(lexeme, "input");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "input"), SET_find_elem(token, "TK_INPUT"), -1);
    add_tokens(lexeme, "output");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "output"), SET_find_elem(token, "TK_OUTPUT"), -1);
    add_tokens(lexeme, "int");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "int"), SET_find_elem(token, "TK_INT"), -1);
    add_tokens(lexeme, "real");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "real"), SET_find_elem(token, "TK_REAL"), -1);
    add_tokens(lexeme, "endwhile");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "endwhile"), SET_find_elem(token, "TK_ENDWHILE"), -1);
    add_tokens(lexeme, "if");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "if"), SET_find_elem(token, "TK_IF"), -1);
    add_tokens(lexeme, "then");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "then"), SET_find_elem(token, "TK_THEN"), -1);
    add_tokens(lexeme, "endif");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "endif"), SET_find_elem(token, "TK_ENDIF"), -1);
    add_tokens(lexeme, "read");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "read"), SET_find_elem(token, "TK_READ"), -1);
    add_tokens(lexeme, "write");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "write"), SET_find_elem(token, "TK_WRITE"), -1);
    add_tokens(lexeme, "return");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "return"), SET_find_elem(token, "TK_RETURN"), -1);
    add_tokens(lexeme, "call");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "call"), SET_find_elem(token, "TK_CALL"), -1);
    add_tokens(lexeme, "record");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "record"), SET_find_elem(token, "TK_RECORD"), -1);
    add_tokens(lexeme, "endrecord");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "endrecord"), SET_find_elem(token, "TK_ENDRECORD"), -1);
    add_tokens(lexeme, "else");
    insertSymbolTableEntry(lookup_table, -1, read_and_search_token(lexeme, "else"), SET_find_elem(token, "TK_ELSE"), -1);
}

void customStrncpy(char* dest, char* source, int len){
    for(int i=0; i<len; i++){
        dest[i] = source[i];
    }
    dest[len] = '\0';
}

tokenInfo getNextToken (twinBuffer tb, FILE *fp, FILE* fout, int* lineNo, SET tokSET, char* lexSET, symbolTable st) {
    tokenInfo tok = (tokenInfo) malloc (sizeof(TokenInfo));
    int state = 0;
    char c;
    tb->st = tb->mv;
    tb->stSltr = tb->sltr;
    while(1){   
        if(tb->mv == 256){
            fillBuffer(tb, fp);
            tb->mv = 0;
        }
        char* arrToRead;
        if(tb->sltr == 0){
            arrToRead = tb->arr1;
        } else{
            arrToRead = tb->arr2;
        }
        c = arrToRead[tb->mv];  
        if(c == EOF || c == '\0')
            return NULL;
        switch (state)
        {
            case 0 : {
                if (isalpha(c)) {
                    if('a' == c || ('e' <= c && 'z' >= c))
                        state = 1;
                    else if('b' <= c && 'd' >= c)
                        state = 3;
                } else if (isdigit(c)) {
                    state = 30;
                } else if ('_' == c) {
                    state = 7;
                } else if ('#' == c) {
                    state = 11;
                } else if ('@' == c) {
                    state = 14;
                } else if ('&' == c) {
                    state = 17;
                } else if ('<' == c) {
                    state = 20;
                } else if ('=' == c) {
                    state = 61;
                } else if ('>' == c) {
                    state = 62;
                } else if ('[' == c) {
                    state = 41;
                } else if (']' == c) {
                    state = 42;
                } else if ('(' == c) {
                    state = 43;
                } else if (')' == c) {
                    state = 44;
                } else if (':' == c) {
                    state = 45;
                } else if (';' == c) {
                    state = 46;
                } else if (',' == c) {
                    state = 47;
                } else if ('.' == c) {
                    state = 48;
                } else if ('+' == c) {
                    state = 49;
                } else if ('-' == c) {
                    state = 50;
                } else if ('*' == c) {
                    state = 51;
                } else if ('/' == c) {
                    state = 52;
                } else if ('~' == c) {
                    state = 53;
                } else if ('\n' == c) {
                    state = 54;
                } else if (' ' == c || '\t' == c || '\r' == c || '\t'==c|| '\v' == c) {
                    state = 55;
                } else if ('!' == c) {
                    state = 57;
                } else if ('%' == c) {
                    state = 59;
                }
                else {
                    state = 101;
                }
                tb->mv++;
                break;
            }
            case 1 : {
                state = ('a' <= c && 'z' >= c)? 1 : 2 ;
                if(state == 1)
                    tb->mv++;
                break;
            } 
            case 2 : {
                tb->mv--; //Retract once
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                // Below code for lookup
                int tokenNo = read_and_search_token(lexSET, tok->lex.data);
                if(tokenNo==-1){
                    tok->token.len = strlen("TK_FIELDID");
                    tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                    customStrncpy(tok->token.data, "TK_FIELDID", tok->token.len);
                    tok->token.data[tok->token.len] = '\0';
                }
                else{
                    str temp = tokSET->arr[st->tk[tokenNo]];
                    tok->token.len = temp.len;
                    tok->token.data = (char*)malloc(temp.len* sizeof(char));
                    customStrncpy(tok->token.data, temp.data, temp.len);
                    tok->token.data[temp.len] = '\0';
                }
                tb->mv++;
                return tok;
                break;
            }
            case 3 : {
                if ('a' <= c && 'z' >= c) {
                    state = 1;
                } else if ('2' <= c && '7' >= c) {
                    state = 4;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 4 : {
                if ('b' <= c && 'd' >= c) {
                    state = 4;
                } else if ('2' <= c && '7' >= c) {
                    state = 5;
                } else {
                    state = 6;
                }
                tb->mv++;
                break;
            }
            case 5 : {
                state = ('2' <= c && '7' >= c)? 5 : 6; 
                tb->mv++;
                break;      
            } 
            case 6 : {
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                if(tok->lex.len > 20){
                    char dat[1024];
                    sprintf(dat, "Line %d Error:Variable Identifier is longer than the prescribed length of 20 characters.\n", *lineNo);
                    fputs(dat, fout);
                    fflush(fout);
                    free(tok->lex.data);
                    tb->mv++;
                    tb->st = tb->mv;
                    tb->stSltr = tb->sltr;
                    break;
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_ID");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_ID", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 7 : {
                if (isalpha(c)) {
                    state = 8;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 8 : {
                if (isalpha(c)) {
                    state = 8;
                }
                else if (isdigit(c)) {
                    state = 9;
                } else {
                    state = 10;
                }
                tb->mv++;
                break;
            }
            case 9 : {
                state = (isdigit(c)) ? 9 : 10;
                tb->mv++;
                break;
            }
            case 10 : {
                tb->mv--; //Retract once
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                if(tok->lex.len > 30){
                    char dat[256];
                    sprintf(dat, "Line %d Error:Function Identifier is longer than the prescribed length of 30 characters.\n", *lineNo);
                    fputs(dat, fout);
                    fflush(fout);
                    free(tok->lex.data);
                    tb->mv++;
                    tb->st = tb->mv;
                    tb->stSltr = tb->sltr;
                    break;
                }
                tok->lineno = *lineNo;
                // Below code for lookup
                int tokenNo = read_and_search_token(lexSET, tok->lex.data);
                if(tokenNo==-1){
                    tok->token.len = strlen("TK_FUNID");
                    tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                    customStrncpy(tok->token.data, "TK_FUNID", tok->token.len);
                    tok->token.data[tok->token.len] = '\0';
                }
                else{
                    str temp = tokSET->arr[st->tk[tokenNo]];
                    tok->token.len = temp.len;
                    tok->token.data = (char*)malloc(temp.len* sizeof(char));
                    customStrncpy(tok->token.data, temp.data, temp.len);
                    tok->token.data[temp.len] = '\0';
                }
                tb->mv++;
                return tok;
                break;
            }
            case 11: {
                if ('a' <= c && 'z' >= c) {
                    state = 12;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 12: {
                if ('a' <= c && 'z' >= c) {
                    state = 12;
                } else {
                    state = 13;
                }
                tb->mv++;
                break;
            }
            case 13 : {
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_RUID");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_RUID", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 14: {
                if ('@' == c) {
                    state = 15;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 15: {
                if ('@' == c) {
                    state = 16;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 16 : {
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_OR");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_OR", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 17: {
                if ('&' == c) {
                    state = 18;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 18: {
                if ('&' == c) {
                    state = 19;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 19 : {
                state = 0;
                tb->mv--;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_AND");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_AND", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 20: {
                if ('-' == c) {
                    state = 21;
                }
                else if ('=' == c) {
                    state = 25;
                } else {
                    state = 26;
                }
                tb->mv++;
                break;
            }
            case 21: {
                state = ('-' == c) ? 22 : 24;
                tb->mv++;
                break;
            }
            case 22: {
                if ('-' == c) {
                    state = 23;
                }
                else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 23 : {
                state = 0;
                tb->mv--;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_ASSIGNOP");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_ASSIGNOP", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }     
            case 24 : {
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_LT");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_LT", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                return tok;
                break;
            }
            case 25 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_LE");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_LE", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 26 : {
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_LT");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_LT", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 61: {
                if ('=' == c) {
                    state = 27;
                }else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 27 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_EQ");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_EQ", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 62: {
                if ('=' == c) {
                    state = 28;
                }
                else {
                    state = 29;
                    break;
                }
                tb->mv++;
                break;
            }
            case 28 : {
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_GE");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_GE", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 29 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_GT");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_GT", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                return tok;
                break;
            }
            case 30: {
                if(isdigit(c)){
                    state = 30;
                } else if ('.' == c) {
                    state = 31;
                } else {
                    state = 40;
                }
                tb->mv++;
                break;
            }
            case 31: {
                if (isdigit(c)) {
                    state = 32;
                } else {
                    state = 39;
                }
                tb->mv++;
                break;
            }
            case 32: {
                if (isdigit(c)) {
                    state = 33;
                } else{
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 33: {
                state = ('E' == c) ? 34 : 38;  
                tb->mv++;
                break;    
            }
            case 34: {
                if (isdigit(c)) {
                    state = 36;
                }
                else if ('+' == c || '-' == c) {
                    state = 35;
                }
                else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;   
            }
            case 35: {
                if(isdigit(c)){
                    state = 36;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 36: {
                if(isdigit(c)){
                    state = 37;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 37 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_RNUM");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_RNUM", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 38 : {
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_RNUM");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_RNUM", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 39 : {
                tb->mv--;
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_NUM");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_NUM", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 40 : {
                tb->mv--;
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_NUM");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_NUM", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 41 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_SQL");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_SQL", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 42 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_SQR");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_SQR", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }            
            case 43 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_OP");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_OP", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 44 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_CL");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_CL", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 45 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_COLON");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_COLON", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 46 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_SEM");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_SEM", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 47 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_COMMA");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_COMMA", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 48 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_DOT");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_DOT", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }            
            case 49 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_PLUS");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_PLUS", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }
            case 50 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_MINUS");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_MINUS", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }         
            case 51 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_MUL");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_MUL", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }            
            case 52 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_DIV");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_DIV", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }         
            case 53 : {
                tb->mv--;
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_NOT");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_NOT", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }         
            case 54 : {
                tb->mv--;
                state = 0;
                (*lineNo)=(*lineNo)+1;
                tb->mv++;
                tb->st = tb->mv;
                tb->stSltr = tb->sltr;
                break;            
            }  
            case 55 : {
                state = (' ' == c || '\t' == c || '\r' == c) ? 55 : 56; 
                if(state == 55)
                    tb->mv++;
                break;
            }       
            case 56 : {
                state = 0;
                tb->st = tb->mv;
                tb->stSltr = tb->sltr;
                break;
            }    
            case 57 : {
                if ('=' == c) {
                    state = 58;
                } else {
                    state = 100;
                    break;
                }
                tb->mv++;
                break;
            }
            case 58 : {
                state = 0;
                tb->mv--;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_NE");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_NE", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                return tok;
                break;
            }         
            case 59 : {
                if ('\n' == c) {
                    state = 60;
                    break;
                }
                tb->mv++;
                break;
            } 
            case 60 : {
                state = 0;
                if(tb->sltr == tb->stSltr){
                    tok->lex.len = tb->mv - tb->st + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    memset(tok->lex.data, '\0', tok->lex.len);
                    customStrncpy(tok->lex.data, arrToRead+tb->st, tok->lex.len);
                    tok->lex.data[tok->lex.len] = '\0';
                }
                else{
                    tok->lex.len = 256-tb->st + tb->mv + 1;
                    tok->lex.data = (char*)malloc(tok->lex.len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(tok->lex.data, tb->arr1+tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                    else{
                        customStrncpy(tok->lex.data, tb->arr2 + tb->st, 256-tb->st);
                        strncat(tok->lex.data, arrToRead, tb->mv+1);
                    }
                }
                tok->lineno = *lineNo;
                tok->token.len = strlen("TK_COMMENT");
                tok->token.data = (char*)malloc(tok->token.len*sizeof(char));
                customStrncpy(tok->token.data, "TK_COMMENT", tok->token.len);
                tok->token.data[tok->token.len] = '\0';
                tb->mv++;
                (*lineNo)=(*lineNo)+1;
                return tok;
                break;
            } 
            case 100:{
                tb->mv--;
                int len;
                char* data;
                if(tb->sltr == tb->stSltr){
                    len = tb->mv - tb->st + 1;
                    data = (char*)malloc(len*sizeof(char));
                    customStrncpy(data, arrToRead+tb->st, len);
                    data[len] = '\0';
                }
                else{
                    len = 256-tb->st + tb->mv + 1;
                    data = (char*)malloc(len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(data, tb->arr1, 256-tb->st);
                        strncat(data, arrToRead, len-1);
                    }
                    else{
                        customStrncpy(data, tb->arr2, 256-tb->st);
                        strncat(data, arrToRead, tb->mv+1);
                    }
                }
                char dat[1024];
                sprintf(dat, "Line %d Error: Unknown pattern <%s>\n", *lineNo, data);
                fputs(dat, fout);
                fflush(fout);
                free(data);
                tb->mv++;
                tb->st = tb->mv;
                state = 0;
                break;
            }
            default:  {
                tb->mv--;
                int len;
                char* data;
                if(tb->sltr == tb->stSltr){
                    len = tb->mv - tb->st + 1;
                    data = (char*)malloc(len*sizeof(char));
                    customStrncpy(data, arrToRead+tb->st, len);
                    data[len] = '\0';
                }
                else{
                    len = 256-tb->st + tb->mv + 1;
                    data = (char*)malloc(len*sizeof(char));
                    if(tb->sltr == 1){
                        customStrncpy(data, tb->arr1, 256-tb->st);
                        strncat(data, arrToRead, len-1);
                    }
                    else{
                        customStrncpy(data, tb->arr2, 256-tb->st);
                        strncat(data, arrToRead, tb->mv+1);
                    }
                }
                char dat[1024];
                sprintf(dat, "Line %d Error: Unknown symbol <%s>\n", *lineNo, data);
                fputs(dat, fout);
                fflush(fout);
                free(data);
                tb->mv++;
                tb->st = tb->mv;
                state = 0;
                break;
            }
        }
    }
    return tok;
}

