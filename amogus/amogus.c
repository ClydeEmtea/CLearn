#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));
    const char target[] = "0111110011110101";
    short found = 0;
    int count = 0;

    while (found == 0) {
        count++;

        char *res = malloc(strlen(target)+1);
        if (res == NULL) return 1;

        for (size_t i = 0; i < strlen(target); i++) {
            char c = '0' + rand() % 2;
            res[i] = c;
            if (c == '0') {
                printf("  ");
            } else {
                printf("##");
            }
            if ((i + 1) % 4 == 0) printf("\n");
        }

        res[strlen(target)] = '\0';
        if (strcmp(target, res) == 0) found = 1;
        free(res);
        printf("%d\n\n", count);
    }

    return 0;
}
