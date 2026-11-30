#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

FILE *file;

int check_path(const char *path) {
    struct stat path_stat;

    if (stat(path, &path_stat) != 0) {
        return 0;
    }

    if (S_ISDIR(path_stat.st_mode)) {
        return 1;
    } 
    
    if (S_ISREG(path_stat.st_mode)) {
        return 2;
    }
}

int output_from_file(const char *path) {
    int symbol;
    file = fopen(path, "r");

    if (file == NULL) {
        printf("Not able to open the file.");
        exit(0);
    }

    while ((symbol = fgetc(file)) != EOF) {
        putchar(symbol);
    }

    fclose(file);
    printf("\n");
}

int main (int argc, char **argv) {
    char *command_name = argv[0];

    if (argc == 1) {
        printf("%s: Empty parameter \n", command_name);
        exit(0);
    }

    char *path = argv[1];
    int type_path = check_path(path);

    switch (type_path) {
        case 0:
            printf("%s: %s: No such file or directory \n", command_name, path);
            break;
        case 1:
            printf("%s: %s: Is a directory \n", command_name, path);
            break;
        case 2:
            output_from_file(path);
            break;
        default:
            break;
    }
}