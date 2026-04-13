#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "parserDef.h"
#include "lexerDef.h"
#include "setADT.h"

void printGrammar(grammar g, SET terminal, SET non_terminal){
    for(int i = 0; i < g->ruleslen; i++){
        printf("%d:<%s> ==> ", i+1, non_terminal->arr[g->rules[i]->lhs.val].data);
        for(int j = 0; j < g->rules[i]->rhslen; j++){
            if(g->rules[i]->rhs[j].type == NT)
                printf("<%s> ", non_terminal->arr[g->rules[i]->rhs[j].val].data);
            else{
                if(g->rules[i]->rhs[j].val == -1)
                    printf("@ ");
                else
                    printf("%s ", terminal->arr[g->rules[i]->rhs[j].val].data);
            }
        }
        printf("\n");
        fflush(stdout);
    }
}

grammar readFiles(SET terminal, SET non_terminal){
    FILE *fp;
    fp = fopen("grammar.txt", "r");
    if(fp == NULL){
        perror("Error opening grammar file");
    }
    grammar g = (grammar)malloc(sizeof(GRAMMAR));
    g->rules = NULL;
    g->ruleslen = 0;
    char buf[128];
    while(feof(fp) == 0){
        // fscanf(fp, "%[^\n]%*c", buf);
        // printf("%s\n", buf);
        fgets(buf, 128, fp);
        buf[strcspn(buf, "\n")] = '\0';
        buf[strcspn(buf, "\r")] = '\0';
        char* tok = strtok(buf, " ");
        char tokClean[30];
        strncpy(tokClean, tok+1, strlen(tok)-2);
        tokClean[strlen(tok)-2] = '\0';
        parseRule s = (parseRule)malloc(sizeof(rule));
        s->rhslen = 0;
        s->rhs = NULL;
        s->lhs.val = SET_find_elem(non_terminal, tokClean);
        s->lhs.type = NT;
        tok = strtok(NULL, " ");
        tok = strtok(NULL, " ");
        while(tok != NULL){
            if(tok[0] == '<'){
                strncpy(tokClean, tok+1, strlen(tok)-2);
                tokClean[strlen(tok)-2] = '\0';
                if (s->rhs == NULL) {
                    s->rhs = (PATTERN)malloc(sizeof(pattern));
                    s->rhslen = 0;
                } else {
                    s->rhs = (PATTERN)realloc(s->rhs, (s->rhslen + 1) * sizeof(pattern));
                }
                s->rhs[s->rhslen].val = SET_find_elem(non_terminal, tokClean);
                s->rhs[s->rhslen].type = NT;
                s->rhslen++;
            }
            else{
                if (s->rhs == NULL) {
                    s->rhs = (PATTERN)malloc(sizeof(pattern));
                    s->rhslen = 0;
                } else {
                    s->rhs = (PATTERN)realloc(s->rhs, (s->rhslen + 1) * sizeof(pattern));
                }
                s->rhs[s->rhslen].val = SET_find_elem(terminal, tok);
                s->rhs[s->rhslen].type = T;
                s->rhslen++;
            }
            tok = strtok(NULL, " ");
        }
        g->rules = (parseRule*)realloc(g->rules, (g->ruleslen+1)*sizeof(parseRule));
        g->rules[g->ruleslen] = s;
        g->ruleslen++;
        // printf("%s : Done\n", non_terminal->arr[g->rules[g->ruleslen-1]->lhs.val].data);
    }
    fclose(fp);
    return g;
}
FirstAndFollow ComputeFirstAndFollowSets(grammar G, SET terminal, SET nonterminal){
    FirstAndFollow faf = (FirstAndFollow)malloc(sizeof(firstandfollow));
    faf->size = nonterminal->length;// Since that's all the first and follow we require.
    faf->first = (SET*)malloc(sizeof(SET) * faf->size);
    faf->follow = (SET*)malloc(sizeof(SET) * faf->size);
    faf->firstVisited = (bool*)malloc(sizeof(bool) * faf->size);
    faf->followVisited = (bool*)malloc(sizeof(bool) * faf->size);
    for(int i = 0; i < faf->size; i++){
        faf->firstVisited[i] = false;
        faf->followVisited[i] = false;
        faf->first[i] = NULL;
        faf->follow[i] = NULL;
    }
    for(int i = 0; i < nonterminal->length; i++) {
        pattern p = {.type = NT, .val = i};
        findFirst(p, G, terminal, faf);
    }
    faf->followVisited[0] = true;
    SET eofdollar = SET_init();
    SET_add_elem(eofdollar, "$");
    faf->follow[0] = eofdollar;
    for(int i = 1; i < nonterminal->length; i++) {
        pattern p = {.type = NT, .val = i};
        findFollow(p, G, terminal, faf);
    }
    return faf;
}

SET findFirst(pattern p, grammar g, SET terminal, FirstAndFollow sets){
    if(p.type == T){
        SET term = SET_init();
        if(p.val == -1)
            SET_add_elem(term, "@");
        else
            SET_add_elem(term, terminal->arr[p.val].data);
        return term;
    }
    else if(sets->firstVisited[p.val] == true) 
        return sets->first[p.val];
    else
        sets->firstVisited[p.val] = true;
    int flag = 0;
    for(int i = 0; i < g->ruleslen; i++){
        if(g->rules[i]->lhs.val == p.val){
            flag = 1;
            for(int j = 0; j < g->rules[i]->rhslen; j++){
                SET x = findFirst(g->rules[i]->rhs[j], g, terminal, sets);
                SET y = SET_union(sets->first[p.val], x);
                sets->first[p.val] = y;
                if(SET_find_elem(x, "@") == -1){
                    break;
                }
                else{
                    if(j != g->rules[i]->rhslen - 1)
                        sets->first[p.val] = SET_remove_elem(sets->first[p.val], "@");
                }
            }
        }
        else if(flag == 1) 
            break;
    }
    return sets->first[p.val];
}

int* patternInRhs(pattern p, grammar g){
    int* arr = (int*)calloc(100, sizeof(int));
    int c = 1;
    for(int i = 0; i < g->ruleslen; i++){
        for(int j = 0; j < g->rules[i]->rhslen; j++){
            if(g->rules[i]->rhs[j].type==NT && g->rules[i]->rhs[j].val == p.val){
                arr[c++] = i;
                break;
            }
        }
    }
    arr[0] = c;
    arr = realloc(arr, c*sizeof(int));
    return arr;
}

SET findFollow(pattern p, grammar g, SET terminal, FirstAndFollow sets){
    if(sets->followVisited[p.val])
        return sets->follow[p.val];
    sets->followVisited[p.val] = true;
    sets->follow[p.val] = SET_init();
    int *rulesInRhs = patternInRhs(p, g);
    int len = rulesInRhs[0];
    for(int i = 1; i < len; i++){
        int flag = 0, flag1 = 0;
        for(int j = 0; j < g->rules[rulesInRhs[i]]->rhslen; j++){
            if(flag ==0){
                if(g->rules[rulesInRhs[i]]->rhs[j].type==NT && g->rules[rulesInRhs[i]]->rhs[j].val == p.val && j != g->rules[rulesInRhs[i]]->rhslen-1)
                    flag = 1;
                continue;
            }
            SET s = findFirst(g->rules[rulesInRhs[i]]->rhs[j], g, terminal, sets);
            for(int i = 0; i < s->length; i++){
                SET_add_elem(sets->follow[p.val], s->arr[i].data);
            }
            if(SET_find_elem(s, "@") != -1)
                flag1 = 1;
            else
                flag1 = 0;
            if(SET_find_elem(s, "@") == -1 || g->rules[rulesInRhs[i]]->rhs[j].type == T)
                break;
        }
        if(flag == 0 || flag1 == 1){
            SET ff = findFollow(g->rules[rulesInRhs[i]]->lhs, g, terminal, sets);
            for(int i = 0; i < ff->length; i++){
                SET_add_elem(sets->follow[p.val], ff->arr[i].data);
            }
        }
    }
    sets->follow[p.val] = SET_remove_elem(sets->follow[p.val], "@");
    free(rulesInRhs);
    return sets->follow[p.val];
}

int* patternInLhs(pattern p, grammar g){
    int* arr = (int*)calloc(100, sizeof(int));
    int c = 1, flag = 0;
    for(int i = 0; i < g->ruleslen; i++){
        if(g->rules[i]->lhs.val == p.val){
            flag = 1;
            arr[c++] = i;
        }
        else if(flag == 1)
            break;
    }
    arr[0] = c;
    arr = realloc(arr, c*sizeof(int));
    return arr;
}

table createParseTable(FirstAndFollow F, SET terminal, grammar g){
    table parseTable = (table)malloc(sizeof(TABLE));
    for(int i = 0; i < 52; i++)
        for(int j = 0; j < 57; j++)
            parseTable->table[i][j] = -1;
    for(int i = 0; i < 52; i++){
        pattern p = {.type = NT, .val = i};
        int *rulesInLhs = patternInLhs(p, g);
        int len = rulesInLhs[0];
        int flag = SET_find_elem(F->first[i], "@")==-1?0:1;
        if(flag == 1 && len == 3){// First set contains @, and anly two rule of type A->B and A->@
            for(int k = 0; k < F->first[i]->length - 1; k++){
                int x = SET_find_elem(terminal, F->first[i]->arr[k].data);
                if(x == -1 || x >= 57){
                    printf("ERROR:Terminal unrecognized!\n");
                    exit(1);
                }
                parseTable->table[i][x] = rulesInLhs[1];
            }
            for(int k = 0; k < F->follow[i]->length; k++){
                int x = SET_find_elem(terminal, F->follow[i]->arr[k].data);
                if(x == -1 || x >= 57){
                    printf("ERROR:Terminal unrecognized!\n");
                    exit(1);
                }
                parseTable->table[i][x] = rulesInLhs[2];
            }
            continue;
        }
        else if(flag == 0 && len == 2){// First set doesn't contian @ and only one rule
            for(int k = 0; k < F->first[i]->length; k++){
                int x = SET_find_elem(terminal, F->first[i]->arr[k].data);
                if(x == -1 || x >= 57){
                    printf("ERROR:Terminal unrecognized!\n");
                    exit(1);
                }
                parseTable->table[i][x] = rulesInLhs[1];
            }
            continue;
        }
        else{
            for(int j = 1; j < len; j++){
                if(flag == 1 && j == len-1)// First set contains @, need its follow set is given len -1 rule of form A->@
                    break;
                for(int k = 0; k < g->rules[rulesInLhs[j]]->rhslen; k++){
                    SET x = findFirst(g->rules[rulesInLhs[j]]->rhs[k], g, terminal, F);
                    int lengthofrun = SET_find_elem(x, "@")==-1?x->length:x->length-1;
                    for(int l = 0; l < lengthofrun; l++){
                        int pos = SET_find_elem(terminal, x->arr[l].data);
                        if(pos == -1 || pos >= 57){
                            printf("ERROR:Terminal unrecognized!\n");
                            exit(1);
                        }
                        parseTable->table[i][pos] = rulesInLhs[j];
                    }
                    if(SET_find_elem(x, "@") == -1)
                        break;
                }
            }
            if(flag == 1)
                for(int k = 0; k < F->follow[i]->length; k++){
                    int x = SET_find_elem(terminal, F->follow[i]->arr[k].data);
                    if(x == -1 || x >= 57){
                        printf("ERROR:Terminal unrecognized!\n");
                        exit(1);
                    }
                    parseTable->table[i][x] = rulesInLhs[len-1];
                }
        }
    }
    return parseTable;
}

parseTree parseInputSourceCode(char* testcaseFile, table T){}
void printParseTree(parseTree PT, char* outfile){}

void deallocGrammar(grammar g){
    for(int i=0; i < g->ruleslen; i++){
        free(g->rules[i]->rhs);
    }
    free(g);
}

void deallocFirstAndFollow(FirstAndFollow faf){
    free(faf->firstVisited);
    free(faf->followVisited);
    free(faf->first);
    free(faf->follow);
    free(faf);
}