#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"

static DIR *dir;
static struct dirent *entry;

//char **argv or char *argv[]
int main (int argc, char **argv) {
    if (argc == 1) {
        dir = opendir(".");
    } else {
        dir = opendir(argv[1]);
    }

    if (dir != NULL) {
        int count_elements = 0;
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                continue;
            }
            switch (entry->d_type) {
                case DT_DIR:
                    printf (BLUE "%-10s ", entry->d_name);
                    count_elements++;
                    break;
                case DT_REG:
                    printf(GREEN "%-10s ", entry->d_name);
                    count_elements++;
                    break;
                default:
                    break;
            }
        }
        closedir(dir);

        printf(YELLOW "\nCount elements: %d \n", count_elements);
    } else {
        printf("%s: cannot access '%s': No such file or directory \n", argv[0], argv[1]);
        exit(EXIT_FAILURE);
    }
}