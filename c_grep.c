#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// A struct to hold our command-line options
typedef struct {
    int case_insensitive;
    int line_numbers;
    const char *pattern;
} Options;

// Function to search a single file
void search_file(const char *filename, Options *opts) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror(filename);
        return;
    }

    char line[4096];
    int line_num = 0;
    
    // Create a mutable copy of the pattern for case-insensitive search
    char *pattern_lower = NULL;
    if (opts->case_insensitive) {
        pattern_lower = strdup(opts->pattern);
        for (char *p = pattern_lower; *p; ++p) *p = tolower(*p);
    }

    while (fgets(line, sizeof(line), file)) {
        line_num++;
        char *line_to_search = line;

        // For case-insensitive search, we search in a lowercased copy of the line
        char *line_lower = NULL;
        if (opts->case_insensitive) {
            line_lower = strdup(line);
            for (char *p = line_lower; *p; ++p) *p = tolower(*p);
            line_to_search = line_lower;
        }
        
        // strstr finds the first occurrence of a substring
        if (strstr(line_to_search, opts->case_insensitive ? pattern_lower : opts->pattern)) {
            // If more than one file is being searched, prefix with filename
            // (This part is a simplification. A real grep is more complex here)
            
            if (opts->line_numbers) {
                printf("%s:%d:%s", filename, line_num, line);
            } else {
                printf("%s:%s", filename, line);
            }
            // Ensure the line ends with a newline if it doesn't have one
            if (line[strlen(line) - 1] != '\n') {
                printf("\n");
            }
        }
        
        if (line_lower) free(line_lower);
    }

    if (pattern_lower) free(pattern_lower);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s [-i] [-n] <pattern> <file1> [file2...]\n", argv[0]);
        return 1;
    }

    Options opts = {0, 0, NULL};
    int first_file_index = 2;

    // --- Simple Argument Parsing ---
    int arg_index = 1;
    while(arg_index < argc && argv[arg_index][0] == '-') {
        if (strcmp(argv[arg_index], "-i") == 0) {
            opts.case_insensitive = 1;
        } else if (strcmp(argv[arg_index], "-n") == 0) {
            opts.line_numbers = 1;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[arg_index]);
            return 1;
        }
        arg_index++;
    }
    
    if (arg_index >= argc - 1) {
         fprintf(stderr, "Usage: %s [-i] [-n] <pattern> <file1> [file2...]\n", argv[0]);
        return 1;
    }

    opts.pattern = argv[arg_index];
    first_file_index = arg_index + 1;

    // Iterate over all files provided
    for (int i = first_file_index; i < argc; i++) {
        search_file(argv[i], &opts);
    }

    return 0;
}