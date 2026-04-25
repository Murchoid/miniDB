#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024

int main() {

    char input[MAX_LEN];

    while(1) {

        printf("minidb>");
        fgets(input, MAX_LEN, stdin);

        if(strncmp(input, ".exit", 5) == 0) {
            break;
        }

        
    }

}