// C Program to Illustrate the use of clock() Function
#include <math.h>
#include <stdio.h>
#include <time.h>

int main()
{
	float a;
	clock_t time_req;

	// Without using pow function
	time_req = clock();
	for (int i = 0; i < 200000; i++) {
		a = log(i * i * i * i);
	}
	time_req = clock() - time_req;
	printf("Processor time taken for multiplication: %f "
		"seconds\n",
		(float)time_req / CLOCKS_PER_SEC);

	// Using pow function
	time_req = clock();
	for (int i = 0; i < 200000; i++) {
		a = log(pow(i, 4));
	}
	time_req = clock() - time_req;
	printf("Processor time taken in pow function: %f "
		"seconds\n",
		(float)time_req / CLOCKS_PER_SEC);
    
     FILE* fp = fopen("lexerOutput.txt", "r");
            if(fp == NULL)
                perror("Error Opening the ");
            char buf[100];
            while(feof(fp) == 0){
                // fscanf(fp, "%[^\n]%*c", buf);
                // printf("%s\n", buf);
                fgets(buf, 100, fp);
                printf("%s\n", buf);
                //buf[strcspn(buf, "\n")] = '\0';
                //buf[strcspn(buf, "\r")] = '\0';
                //SET_add_elem(terminal, buf);
            }
            // SET_print(terminal);
            fclose(fp);


            FILE* fp = fopen("lexerOutput.txt", "r");
            if(fp == NULL)
                perror("Error Opening the output file");
            char buff[100];
            while(feof(fp) == 0){
                fgets(buff, 100, fp);
                printf("%s", buff);
            }
            fclose(fp);

	return 0;
}
