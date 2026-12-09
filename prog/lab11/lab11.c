#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    FILE *in, *out;
    char buf[1000];
    char **lines = NULL;
    char **p;
    char *temp;
    int n = 0;
    int i, j, len;

    in = fopen("/Users/nikopich/Desktop/LNY/prog/lab11/input.txt", "r");
    if (in == NULL) {
        printf("Не вдалося відкрити input.txt\n");
        return 1;
    }

    while (fgets(buf, 1000, in) != NULL) {
        len = strlen(buf);
        if (buf[len - 1] != '\n' && len < 999) {
            buf[len] = '\n';
            buf[len + 1] = '\0';
        }

        p = realloc(lines, (n + 1) * sizeof(char *));
        if (p == NULL) {
            printf("Помилка пам'яті\n");
            return 1;
        }
        lines = p;

        lines[n] = malloc(strlen(buf) + 1);
        if (lines[n] == NULL) {
            printf("Помилка пам'яті\n");
            return 1;
        }
        strcpy(lines[n], buf);
        n++;
    }
    fclose(in);

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (strlen(lines[j]) > strlen(lines[j + 1])) {
                temp = lines[j];
                lines[j] = lines[j + 1];
                lines[j + 1] = temp;
            }
        }
    }

    out = fopen("/Users/nikopich/Desktop/LNY/prog/lab11/sorted.txt", "w");
    if (out == NULL) {
        printf("Не вдалося створити sorted.txt\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        fputs(lines[i], out);
    }
    fclose(out);

    for (i = 0; i < n; i++) {
        free(lines[i]);
    }
    free(lines);

    printf("Готово! Відсортовано рядків: %d\n", n);
    return 0;
}