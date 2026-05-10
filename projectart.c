#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define BLUE "\x1b[1;34m]"
#define CYAN "\x1b[1;36m]"
#define YELLOW "\x1b[33m"
#define RESET "\x1b[0m"

void print_line(int width) {

    for (int i = 0; i < width; i++)
    printf("-");
    printf("\n");
}


int main(int argc,char *argv[]){
 if (argc < 2) {
    printf("usage: %s <file.layout>\n",
         argv[0]);
         return 1;
 }

 FILE *file = fopen(argv[1], "r");
 if (!file){
    perror("Error file");
    return 1;
 }

char line[256];
printf("\n");
while (fgets(line, sizeof(line), file)){
    line[strcspn(line, "\n")] = 0;
    if (line[0] == '#') {
        printf("\n%s[Title: %s]%s\n",
        BLUE, line + 2, RESET);
        print_line(40);
    }
    else if(strncmp(line, "---", 3) == 0){

        printf("%s", YELLOW);
        print_line(50);
        printf("%s",RESET);
    }
    else if (line[0] == '>') {

        printf("   %s|%s %s\n", 
        CYAN, RESET, line+2);

    }
    else if (strlen(line) > 0){
        printf("    %s\n", line);
    }
}

printf("\n");
fclose(file);





    return 0;
}