#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <ctype.h>
#include "get_words.h"

#ifndef DEBUG
#define DEBUG 0
#endif

// comparator for qsort: compare pointers to C-strings
static int cmp_str(const void *a, const void *b) {
    const char *const *pa = a;
    const char *const *pb = b;
    return strcmp(*pa, *pb);
}

static int search(char **arr, size_t len, const char *target) {
    for (size_t i = 0; i < len; ++i) {
        const char *dict_word = arr[i];

        int case_sensitive = 0;
        for (const char *p = dict_word; *p; ++p) {
            if (isupper((unsigned char)*p)) {
                case_sensitive = 1;
                break;
            }
        }

        int match;
        if (case_sensitive) {
            match = strcmp(dict_word, target) == 0;
        } else {
            match = strcasecmp(dict_word, target) == 0;
        }

        if (match) {
            return 1; // found
        }
    }
    return 0; // not found
}

static int process_file(const char *filename, char **dict, size_t dict_len) {
    int errors = 0;
    int fd;

    if (strcmp(filename, "(stdin)") == 0) {
        fd = STDIN_FILENO;
    } else {
        fd = open(filename, O_RDONLY);
        if (fd == -1) {
            return 1;
        }
    }

    char buf[4096];
    char line[4096];
    ssize_t bytes_read;
    size_t line_len = 0;
    size_t line_num = 0;

    while ((bytes_read = read(fd, buf, sizeof(buf))) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            char c = buf[i];
            if (c == '\n' || line_len >= sizeof(line) - 1) {
                line[line_len] = '\0';
                line_num++;

                //Process line
                size_t col = 1;
                char *p = line;

                while (*p) {
                    //Skip whitespace
                    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
                        col += (*p == '\t') ? 4 : 1;
                        p++;
                    }
                    if (!*p) break;

                    char *start = p;
                    size_t start_col = col;
                    while (*p && !isspace((unsigned char)*p)) {
                        col++, p++;
                    }

                    size_t wlen = p - start;
                    if (wlen == 0) {
                        continue;
                    }

                    char word[wlen + 1];
                    memcpy(word, start, wlen);
                    word[wlen] = '\0';

                    char original[wlen + 1];
                    strcpy(original, word);

                    //Strip punctuation
                    size_t s = 0;
                    while (word[s] && (word[s]=='(' || word[s]=='[' || word[s]=='{' || word[s]=='\'' || word[s]=='\"')) {
                        s++;
                    }
                    size_t e = strlen(word);
                    while (e > s && ispunct((unsigned char)word[e - 1])) {
                        e--;
                    }
                    if (s > 0 || e < strlen(word)) {
                        memmove(word, word + s, e - s);
                        word[e - s] = '\0';
                    }

                    if (word[0] == '\0') {
                        continue;
                    }

                    int has_letter = 0;
                    for (size_t k = 0; word[k]; k++) {
                        if (isalpha((unsigned char)word[k])) { 
                            has_letter = 1; break; 
                        }
                    }
                    if (!has_letter) {
                        continue;
                    }

                    if (!search(dict, dict_len, word)) {
                        printf("%s:%zu:%zu %s\n", filename, line_num, start_col, original);
                        errors = 1;
                    }
                }

                line_len = 0; // reset line buffer
            } else {
                line[line_len++] = c;
            }
        }
    }

    //Process last partial line (if no newline at EOF)
    if (line_len > 0) {
        line[line_len] = '\0';
        line_num++;

        size_t col = 1;
        char *p = line;
        while (*p) {
            while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
                col += (*p == '\t') ? 4 : 1;
                p++;
            }
            if (!*p) {
                break;
            }

            char *start = p;
            size_t start_col = col;
            while (*p && !isspace((unsigned char)*p)) {
                col++, p++;
            }

            size_t wlen = p - start;
            if (wlen == 0) {
                continue;
            }

            char word[wlen + 1];
            memcpy(word, start, wlen);
            word[wlen] = '\0';

            char original[wlen + 1];
            strcpy(original, word);

            size_t s = 0;
            while (word[s] && (word[s]=='(' || word[s]=='[' || word[s]=='{' || word[s]=='\'' || word[s]=='\"')) {
                s++;
            }
            size_t e = strlen(word);
            while (e > s && ispunct((unsigned char)word[e - 1])) {
                e--;
            }
            if (s > 0 || e < strlen(word)) {
                memmove(word, word + s, e - s);
                word[e - s] = '\0';
            }

            if (word[0] == '\0') {
                continue;
            }

            int has_letter = 0;
            for (size_t k = 0; word[k]; k++) {
                if (isalpha((unsigned char)word[k])) { 
                    has_letter = 1; break; 
                }
            }
            if (!has_letter) {
                continue;
            }

            if (!search(dict, dict_len, word)) {
                printf("%s:%zu:%zu %s\n", filename, line_num, start_col, original);
                errors = 1;
            }
        }
    }

    if (fd != STDIN_FILENO) {
        close(fd);
    }

    return errors;
}

static int scan_directory(const char *dirpath, const char *suffix, char **dict, size_t dict_len) {
    DIR *dir = opendir(dirpath);
    if (!dir) {
        return 1;
    }

    struct dirent *entry;
    struct stat st;
    char path[4096];
    int errors = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') { //Skips hidden
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", dirpath, entry->d_name);
        if (stat(path, &st) == -1) {
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            errors |= scan_directory(path, suffix, dict, dict_len);
        } else if (S_ISREG(st.st_mode)) {
            const char *dot = strrchr(path, '.');
            if (dot && strcmp(dot, suffix) == 0) {
                errors |= process_file(path, dict, dict_len);
            }
        }
    }

    closedir(dir);
    return errors;
}

int main(int argc, char *argv[]){
    if (argc < 2) {
        return EXIT_FAILURE;
    }

    char* suffix = ".txt";
    int argIndex = 1;
    if (strcmp(argv[argIndex], "-s") == 0) {
        if(argc <= argIndex + 1){
            return EXIT_FAILURE;
        }
        suffix = argv[argIndex + 1];
        argIndex += 2;
    }
    
    //Requires dictionary file (arguments are there, but not the dictionary file)
    if (argIndex >= argc) {
        return EXIT_FAILURE;
    }

    char *dictFile = argv[argIndex++];
    int dictFD = open(dictFile, O_RDONLY);
    if (dictFD == -1) {
        return EXIT_FAILURE;
    }

    // get words from the dictionary file
    int buffer_size = 64;
    size_t dict_len = 0;
    char **dict = get_words(dictFD, buffer_size, &dict_len);
    close(dictFD);
    if (!dict && dict_len == (size_t) - 1) { // error inside get_words
        return EXIT_FAILURE;
    }

    // sort words alphabetically
    if (dict_len > 1) qsort(dict, dict_len, sizeof(char*), cmp_str);
    int errors = 0;

    if(DEBUG){printf(" - Total words in dict: %zu\n", dict_len);}
    if(DEBUG){for (size_t i = 0; i < dict_len; ++i) printf("%s\n", dict[i]);}

    if (argIndex == argc) {
        //No input files: read from stdin
        errors |= process_file("(stdin)", dict, dict_len);
    } else {
        for (; argIndex < argc; ++argIndex) {
            struct stat st;
            if (stat(argv[argIndex], &st) == -1) {
                errors = 1;
                continue;
            }

            if (S_ISDIR(st.st_mode)) {
                errors |= scan_directory(argv[argIndex], suffix, dict, dict_len);
            } else {
                errors |= process_file(argv[argIndex], dict, dict_len);
            }
        }
    }

    // clean up
    for (size_t i = 0; i < dict_len; ++i) {
        free(dict[i]);
    }
    free(dict);
    return errors ? EXIT_FAILURE : EXIT_SUCCESS;
}