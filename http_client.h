#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

char *http_post(const char *url, const char *api_key,
                const char *data, long *status_code);

#endif
