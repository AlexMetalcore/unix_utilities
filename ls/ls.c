#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"

DIR *dir;
struct dirent *entry;

//char **argv or char *argv[]
int main (int argc, char **argv) {
    int returnval = 0;
    int countElements = 0;

    if (argc == 1) {
        dir = opendir(".");
    } else {
        dir = opendir(argv[1]);
    }

    if (dir != NULL) {
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                continue;
            }
            switch (entry->d_type) {
                case DT_DIR:
                    //returnval = access(entry->d_name, W_OK);
                    //printf ("Value: %d\n", returnval);
                    printf (BLUE "%-10s ", entry->d_name);
                    countElements++;
                    break;
                case DT_REG:
                    printf(GREEN "%-10s ", entry->d_name);
                    countElements++;
                    break;
                default:
                    break;
            }
        }
        closedir(dir);

        printf(YELLOW "\nCount elements: %d \n", countElements);
    } else {
        printf("%s: cannot access '%s': No such file or directory \n", argv[0], argv[1]);
        exit(0);
    }
}