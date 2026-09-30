#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

char* pass_generation(size_t length) {
    char* res = malloc(length + 1);
    if (res == NULL) return NULL;

    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz,.:?!@#$%^&*()1234567890";
    size_t n = strlen(chars);

    for (size_t i = 0; i < length; i++) {
        res[i] = chars[rand() % n];
    }
    res[length] = '\0';

    return res;
}

int main(void){
    srand((unsigned int)time(NULL));
    for (size_t i = 0; i < 10; i++) {
        char *password = pass_generation(10);
        if (password != NULL){
            printf("%s\n", password);
            free(password);
        }
    }

    return 0;
}
