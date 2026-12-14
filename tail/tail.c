#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

static FILE *file;
static const char *monitoring = "-f";
static const char *line_count_numbers = "-n";
static constexpr int default_line_numbers = 10;
static constexpr int buffer_size = 1024000;
static const int time_sleep = 100000;

static int check_path(const char *path) {
    struct stat path_stat;

    if (stat(path, &path_stat) != 0) {
        return 0;
    }

    if (S_ISDIR(path_stat.st_mode)) { //directory?
        return 1;
    } 
    
    if (S_ISREG(path_stat.st_mode)) {//is it a regular file?
        return 2;
    }
}

static void output_from_file(const char *path, const long number_of_rows) {
    file = fopen(path, "r");

    if (!file) {
        printf("Not able to open the file.");
        exit(EXIT_FAILURE);
    }

    long rows;
    if (number_of_rows == 0) {
        rows = default_line_numbers;
    } else {
        rows = number_of_rows;
    }

    char *buffer = malloc(buffer_size * sizeof(*buffer));
    char (*message)[buffer_size] = malloc(rows * sizeof(*message));//created two-dimensional array with dynamic allocate

    if (buffer == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    if (message == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    int row = 0, filled = 0;

    while (fgets(buffer, buffer_size, file) != NULL) {
        strcpy(message[row++], buffer);

        if (filled < rows) {
           ++filled;
        }

        if (row > rows - 1) { // Reset the index to overwrite the oldest line
            row = 0;
        }
    }

    //tart sets the print order so the oldest line appears first, even after the buffer wraps.
    const int start = filled == rows ? row : 0;
    for (int i = 0; i < filled; i++) {
        fputs(message[(start + i) % rows], stdout);
    }

    free(message);
    free(buffer);
    fclose(file);
}

static int live_monitoring_file(const char *path) {
    file = fopen(path, "r");

    if (!file) {
        printf("Not able to open the file.");
        exit(EXIT_FAILURE);
    }

    long last_position = 0, line_start = 0;
    int at_line_start = 1;
    char *buffer = malloc(buffer_size * sizeof(*buffer));

    if (buffer == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    setbuf(file, nullptr); // Disable buffering data in RAM
    while (1)
    {
        fseek(file, 0, SEEK_END);//move the cursor to the end in file
        const long current_position = ftell(file);

        if (current_position < last_position) {
            last_position = 0;//set last position to 0 if data in file decrease
            line_start = 0;//return cursor to the beginning
        }

        if (current_position > last_position) {
            if (!at_line_start) {
                putchar('\n');//printing file changing from new line
            }

            fseek(file, line_start, SEEK_SET);//move cursor to start position

            while (fgets(buffer, buffer_size, file) != NULL) {
                fputs(buffer, stdout);
                at_line_start = strchr(buffer, '\n') != NULL ? 1 : 0;
            }

            last_position = ftell(file);
            putchar('\n');//printing file changing from new line
            fflush(stdout);
        }

        // Clear the EOF indicator so feof() or subsequent reads work when new data is written
        clearerr(file);

        // Minimum time to sleep to lower CPU usage
        usleep(time_sleep);
    }

    free(buffer);
}

int main (const int argc, char **argv) {
    char *path;
    char *command_name = argv[0];

    if (argc == 1) {
        printf("%s: Empty parameter \n", command_name);
        exit(EXIT_FAILURE);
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
    } else if (strcmp(argv[1], line_count_numbers) == 0) {
        char *number_of_lines = argv[2];
        if (number_of_lines == NULL) {
            printf("%s: you must be add count of lines \n", command_name);
            exit(EXIT_FAILURE);
        }

        const long number_of_rows = labs(strtol(argv[2], &number_of_lines, 10));//convert input to integer

        if (number_of_rows == 0 || *number_of_lines != '\0') {//if the input is not a number
            printf("%s: invalid number of lines: '%s' \n", command_name, argv[2]);
            exit(EXIT_FAILURE);
        }

        path = argv[3];

        if (argv[3] == NULL) {
            printf("%s: you must be add file for reading \n", command_name);
            exit(EXIT_FAILURE);
        }
        const int type_path = check_path(path);

        switch (type_path) {
            case 0:
                printf("%s: cannot open %s for reading: No such file or directory \n", command_name, path);
                break;
            case 1:
                printf("%s: error reading '%s': Is a directory \n", command_name, path);
                break;
            case 2:
                output_from_file(path, number_of_rows);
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
                output_from_file(path, 0);
                break;
            default:
                break;
        }
    }
}