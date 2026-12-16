#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mistral.h"
#include "http_client.h"
#include <cjson/cJSON.h>

char *ask_mistral(const char *question, const char *api_key) {
	const char *url = "https://api.groq.com/openai/v1/chat/completions";
    cJSON *root = cJSON_CreateObject();

    cJSON_AddStringToObject(root, "model", "openai/gpt-oss-120b");

    cJSON *messages = cJSON_CreateArray();

    cJSON *message = cJSON_CreateObject();

    cJSON_AddStringToObject(message, "role", "user");

    cJSON_AddStringToObject(message, "content", question);

    cJSON_AddItemToArray(messages, message);

    cJSON_AddItemToObject(root, "messages", messages);

    char *json_data = cJSON_PrintUnformatted(root);

    long status_code = 0;

    char *response = http_post(url, api_key, json_data, &status_code);

    free(json_data);

    cJSON_Delete(root);

    if (response == NULL) {
        return NULL;
    }

    if (status_code != 200) {
    printf("\nHTTP error: %ld\n", status_code);
    printf("Server response: %s\n", response);

    free(response);
    return NULL;
}

    cJSON *result = cJSON_Parse(response);

    free(response);

    if (result == NULL) {
        return NULL;
    }

    cJSON *choices = cJSON_GetObjectItem(result, "choices");

    cJSON *first_choice = cJSON_GetArrayItem(choices, 0);

    cJSON *message_result = cJSON_GetObjectItem(first_choice, "message");

    cJSON *content = cJSON_GetObjectItem(message_result, "content");

    char *answer = NULL;

    if (cJSON_IsString(content)) {
        answer = strdup(content->valuestring);
    }

    cJSON_Delete(result);

    return answer;
}
