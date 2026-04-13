#include "setADT.h"
#include "parser.h"
#include "lexer.h"

int main(){
    SET terminal = SET_init();
    FILE* fp = fopen("terminal.txt", "r");
    if(fp == NULL)
        perror("Error Opening the file terminal.txt");
    char buf[30];
    while(feof(fp) == 0){
        // fscanf(fp, "%[^\n]%*c", buf);
        // printf("%s\n", buf);
        fgets(buf, 30, fp);
        buf[strcspn(buf, "\n")] = '\0';
        buf[strcspn(buf, "\r")] = '\0';
        SET_add_elem(terminal, buf);
    }
    // SET_print(terminal);
    fclose(fp);
    SET nonterminal = SET_init();
    fp = fopen("non_terminal.txt", "r");
    if(fp == NULL)
        perror("Error Opening the file non_terminal.txt");
    while(feof(fp) == 0){
        // fscanf(fp, "%[^\r]%*c", buf);
        fgets(buf, 30, fp);
        buf[strcspn(buf, "\r\n")] = 0;
        SET_add_elem(nonterminal, buf);
    }
    // // SET_print(nonterminal);
    fclose(fp);
    // grammar g = readFiles(terminal, nonterminal);
    // printf("Printing Grammar\n");
    // printGrammar(g, terminal, nonterminal);
    // printf("Grammar Done\n");
    // FirstAndFollow faf = ComputeFirstAndFollowSets(g, terminal, nonterminal);
    // printf("After Computing\n");
    // for(int i = 0; i < faf->size; i++){
    //     printf("%d)FIRST(<%s>) : ", i+1, nonterminal->arr[i].data);
    //     SET_print(faf->first[i]);
    //     // printf("%d\n", faf->firstVisited[i]);
    // }
    // printf("After Printing First Set\n");
    // for(int i = 0; i < faf->size; i++){
    //     printf("%d)FIRST(<%s>) : ", i+1, nonterminal->arr[i].data);
    //     SET_print(faf->first[i]);
    //     if(SET_find_elem(faf->first[i], "@") != -1){
    //         printf("%d)FOLLOW(<%s>) : ", i+1, nonterminal->arr[i].data);
    //         SET_print(faf->follow[i]);
    //     }
    //     // printf("%d\n", faf->followVisited[i]);
    // }
    // printf("After Printing Follow Set\n");
    // printf("Calculating Parse Table\n");
    // table t = createParseTable(faf, terminal, g);
    // printf("Printing Parse Table\n");
    // for(int i = 0; i < 53; i++){
    //     for(int j = 0; j < 57; j++){
    //         if(i == 0 && j == 0){
    //             // printf("X  ");
    //         }
    //         else if(i == 0){
    //             // printf("%d  ", j-1);
    //         }
    //         else if(j == 0){
    //             // printf("%d  ", i-1);
    //         }
    //         else{
    //             printf("%d  ", t->table[i-1][j-1]);
    //         }
    //     }
    //     printf("\n");
    // }
    // printf("Printing Finished\n");
    // deallocFirstAndFollow(faf);
    // SET_dealloc(terminal);
    // SET_dealloc(nonterminal);
    // deallocGrammar(g);
    // free(t);
    // remove_comments("t2.txt", "t2_comments_removed.txt");
    symbolTable st = init_SymbolTable();
    char* filename = getStream("t4.txt", terminal, "lexeme.txt", st);
    printf("%s\n", filename);
    printf("Finished\n");   
    return 0;
}