#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    printf("========================================\n");
    printf("              Terminal AI\n");
    printf("========================================\n");

    char question[1024];

    while (1) {
        printf("-> Ask your question: ");

        if (fgets(question, sizeof(question), stdin) == NULL) {
            break;
        }

        question[strcspn(question, "\n")] = '\0';

        if (strcmp(question, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        printf("You asked: %s\n", question);
    }

    return 0;
}	
