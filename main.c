#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "mistral.h"

int main() {

    printf("========================================\n");
    printf("              TERMINAL AI\n");
    printf("========================================\n");

    char question[1024];

    char *api_key = getenv("MISTRAL_API_KEY");

    if (api_key == NULL) {
        printf("Error: API key not found!\n");
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);

    while (1) {

        printf("\n-> Ask your question: ");

        if (fgets(question, sizeof(question), stdin) == NULL) {
            break;
        }

        question[strcspn(question, "\n")] = '\0';

        if (strcmp(question, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (strlen(question) == 0) {
            continue;
        }

        printf("\nAI: ");

        char *answer = ask_mistral(question, api_key);

        if (answer != NULL) {
            printf("%s\n", answer);
            free(answer);
        } else {
            printf("Something went wrong. Please try again.\n");
        }
    }

    curl_global_cleanup();

    return 0;
}
