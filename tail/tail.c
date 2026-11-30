#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

FILE *file;
const char *monitoring = "-f";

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
    file = fopen(path, "r+");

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

int live_monitoring_file(const char *path) {
    int symbol;
    file = fopen(path, "r");

    if (file == NULL) {
        printf("Not able to open the file.");
        exit(0);
    }

    size_t size = 102400;
    char *buffer = (char *)malloc(size * sizeof(char));
    int size_buffer = sizeof(buffer);

    long last_position = 0;

    setbuf(file, NULL); // Disable buffering data in RAM

    while (1)
    {
        // while ((symbol = fgetc(file)) != EOF) {
        //     putchar(symbol);
        //     fflush(stdout);
        // }

        fseek(file, 0, SEEK_END);//shift pointer to the end of file
        long current_position = ftell(file);

        if (current_position < last_position) {
            last_position = 0;
            //printf("\033[H\033[J");
            //system("clear");
            printf("\n");
        } else {
            fseek(file, last_position, SEEK_SET);
            size_t bytes_to_read = current_position - last_position;

            if (bytes_to_read > size_buffer) {
                printf("Buffer size is too small. Increase the buffer size to read the entire file.\n");
                bytes_to_read = size_buffer;
            }

            size_t bytes_read = fread(buffer, 1, bytes_to_read, file);
            fwrite(buffer, 1, bytes_read, stdout);
            fflush(stdout);

            last_position = ftell(file);
        }

        // Clear the EOF indicator so feof() or subsequent reads work when new data is written
        clearerr(file);

        // Sleep for 10 milliseconds to lower CPU usage
        usleep(10000);
    }

    //free(buffer);

    fclose(file);
    printf("\n");
}

int main (int argc, char **argv) {
    char *path;
    char *command_name = argv[0];

    if (argc == 1) {
        printf("%s: Empty parameter \n", command_name);
        exit(0);
    }

    if (strcmp(argv[1], monitoring) == 0) {
        path = argv[2];
        int type_path = check_path(path);

        switch (type_path) {
            case 0:
                printf("%s: you must be add path to file \n", command_name);
                break;
            case 1:
                printf("%s: error reading '%s': Is a directory \n", command_name, path);
                printf("%s: %s: cannot follow end of this type of file; giving up on this name \n", command_name, path);
                printf("%s: no files remaining \n", command_name);
                break;
            case 2:
                live_monitoring_file(path);
                break;
            default:
                break;
        }
    } else {
        path = argv[1];
        int type_path = check_path(path);

        switch (type_path) {
            case 0:
                printf("%s: cannot open %s for reading: No such file or directory \n", command_name, path);
                break;
            case 1:
                printf("%s: error reading '%s': Is a directory \n", command_name, path);
                break;
            case 2:
                output_from_file(path);
                break;
            default:
                break;
        }
    }
}