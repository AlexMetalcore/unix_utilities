#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

static FILE *file;
static const char *monitoring = "-f";
static const int default_line_numbers = 10;
static char symbol;

static int check_path(const char *path) {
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

static int output_from_file(const char *path) {
    int buffer_size = 102400;
    char message[default_line_numbers][buffer_size], buffer[buffer_size];
    file = fopen(path, "r");

    if (file == NULL) {
        printf("Not able to open the file.");
        exit(0);
    }

    int i = 0, n = 0;
    while (fgets(buffer, buffer_size, file) != NULL) {
        strcpy(message[i++], buffer);

        if (i > default_line_numbers - 1) { // Reset the index to overwrite the oldest line
            i = 0;
        }
    }

    while (n < default_line_numbers) {// Print the last 10 lines in the correct order
        printf("%s", message[(i + n++) % default_line_numbers]);
    }

    fclose(file);
    printf("\n");
}

static int live_monitoring_file(const char *path) {
    file = fopen(path, "r");

    if (file == NULL) {
        printf("Not able to open the file.");
        exit(0);
    }

    long last_position = 0, line_start = 0;
    int at_line_start = 1;

    setbuf(file, NULL); // Disable buffering data in RAM

    while (1)
    {
        fseek(file, 0, SEEK_END);//move the cursor to the end in file
        long current_position = ftell(file);

        if (current_position < last_position) {
            last_position = 0;//set last position to 0 if data in file decrease
        }

        if (current_position > last_position) {
            if (!at_line_start) {
                putchar('\n');//printing file changing from new line
            }

            fseek(file, line_start, SEEK_SET);//move cursor to start position
            while ((symbol = fgetc(file)) != EOF) {
                putchar(symbol);
                at_line_start = (symbol == '\n');

                if (at_line_start) {
                    line_start = ftell(file);
                }
            }
            
            fflush(stdout);
            last_position = ftell(file);
        }

        // Clear the EOF indicator so feof() or subsequent reads work when new data is written
        clearerr(file);

        // Minimum time to sleep to lower CPU usage
        usleep(100000);
    }

    fclose(file);
}

int main (const int argc, char **argv) {
    char *path;
    char *command_name = argv[0];

    if (argc == 1) {
        printf("%s: Empty parameter \n", command_name);
        exit(0);
    }

    if (strcmp(argv[1], monitoring) == 0) {
        path = argv[2];
        const int type_path = check_path(path);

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
        const int type_path = check_path(path);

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