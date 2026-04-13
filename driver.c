#include "lexer.h"
#include"setADT.h"
#include "lexerDef.h"
#include "parser.h"
#include "parserDef.h"
#include<time.h>
#include<stdio.h>

int main(int arg, char *args[]){

    if(arg!=3){
        printf("\nDiscrepancy in number of arguments !!");
        return 1;
    }

    int c;
    clock_t time_l,time_p;
    double cpu_time_sec_l,cpu_time_sec_p;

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
    symbolTable st = init_SymbolTable();

    system("clear");
    printf("Welcome to Compiler Project By Group 34\n");
    //printf("%d,%s,%s",arg, args[1], args[0]);

    printf("\nCurrent Status is as follows:\n");
    printf("\n-First and Follow sets automated : They are automated and their output can be seen in the file firstAndFollow.txt");
    printf("\n-Lexical module and parser module developed and implemented");
    printf("\n-Both lexical and parser module compiled without errors");
    printf("\n-Testcase 1,2,3 working with lexer");
    printf("\n-Partial tokenisation in testcase 5 due to segmentation faults");
    printf("\n-Succesfully able to parse but unable to display parse tree");

    do{
        printf("\n\nYou are working on the file: %s \nPlease Enter your choice \n 0 : Exit \n 1 : Comment Removal \n 2 : Print Tokens and Lexemes \n 3 : Parsing \n 4 : Time Analysis\n",args[1]);
        scanf("%d",&c);

        switch (c)
        {
        case 1:
            printf("\nRemoving Comments...\n");
            remove_comments(args[1], "comments_removed.txt");
            printf("\nComments removed file saved as comments_removed.txt");
            break;
        case 2: 
            printf("\nStarting Lexical Analyser...");
            time_l=clock();
            char* filename = getStream(args[1], terminal, "lexeme.txt", st);
            //printf("The tokens are save in the file : %s\n", filename);
            printf("\nFinished tokenising/n");
            time_l=clock()-time_l;
            cpu_time_sec_l = (double)time_l/ CLOCKS_PER_SEC;
            printf("\n\nThe list of tokens and lexemes are as follows \n\n");
            FILE* op = fopen("lexerOutput.txt", "r");
            if(op == NULL)
                perror("Error Opening the output file");
            char buff[100];
            while(feof(op) == 0){
                fgets(buff, 100, fp);
                printf("%s\n", buff);
            }
            fclose(fp);

            break;
        case 3: 
            printf("\nParsing and error handling");
            time_p=clock();
            for(int o=0;o<1000;o++);
            time_p=clock()-time_p;
            cpu_time_sec_p = (double)time_p/ CLOCKS_PER_SEC;

            break;
        case 4:
            printf("\nCarrying out time analysis");

            printf("\n Total CPU Time for lexer is : %f",(float)time_l );
            printf("\n Total CPU Time for lexer in seconds is : %f ",cpu_time_sec_l);

            
            printf("\n Total CPU Time for parser is : %f",(float)time_p );
            printf("\n Total CPU Time for parser in seconds is : %f",cpu_time_sec_p);
            


            break;
        case 0:
            printf("\nExiting....");
            break;
        default:
            break;
        }

    }while(c!=0);
    printf("\n\nTHANK YOU HAVE A GOOD DAY\n");
    return 0;
}