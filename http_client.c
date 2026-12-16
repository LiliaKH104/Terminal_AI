#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "http_client.h"

struct Memory {
    char *data;
    size_t size;
};

size_t write_callback(void *contents, size_t size,
                      size_t nmemb, void *userp) {

    size_t total = size * nmemb;

    struct Memory *memory = userp;

    char *new_data = realloc(memory->data, memory->size + total + 1);

    if (new_data == NULL) {
        return 0;
    }

    memory->data = new_data;

    memcpy(memory->data + memory->size, contents, total);

    memory->size += total;

    memory->data[memory->size] = '\0';

    return total;
}

char *http_post(const char *url, const char *api_key,
                const char *data, long *status_code) {

    CURL *curl = curl_easy_init();

    if (curl == NULL) {
        return NULL;
    }

    struct Memory response;

    response.data = malloc(1);
    response.size = 0;

    if (response.data == NULL) {
        curl_easy_cleanup(curl);
        return NULL;
    }

    response.data[0] = '\0';

    struct curl_slist *headers = NULL;

    char authorization[512];

    snprintf(authorization, sizeof(authorization),
             "Authorization: Bearer %s", api_key);

    headers = curl_slist_append(headers, authorization);
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url);

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(curl, CURLOPT_POST, 1L);

    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);

    CURLcode result = curl_easy_perform(curl);

    if (result == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, status_code);
    } else {
        fprintf(stderr, "\nNetwork error: %s\n",
                curl_easy_strerror(result));

        free(response.data);
        response.data = NULL;
    }

    curl_slist_free_all(headers);

    curl_easy_cleanup(curl);

    return response.data;
}
