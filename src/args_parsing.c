#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"


int parse_args(const char *input, char ***parsed_args) {
    int argc = 0;
    *parsed_args = malloc(sizeof(char*));

    if (*parsed_args == NULL) {
        throw_error("Impossible to allocate memory for the list of arguments.");
        *parsed_args = ((void*)-1);
        return 0;
    }

    (*parsed_args)[argc] = malloc(sizeof(char));

    if ((*parsed_args)[argc] == NULL) {
        throw_error("Impossible to allocate memory for each argument.");
        *parsed_args = ((void*)-1);
        return 0;
    }

    int len = 0;

    int i = 0;
    char quoted = '\0';

    for (char c = *input; c != '\0'; c = input[++i]) {
        if (c == ' ' && !quoted) {
            if (len == 0) continue;
            (*parsed_args)[argc][len] = '\0';
            len = 0;
            *parsed_args = realloc(*parsed_args, sizeof(char*) * (++argc + 1));

            if (*parsed_args == NULL) {
                throw_error("Impossible to allocate memory for a new argument.");
                *parsed_args = ((void*)-1);
                return 0;
            }

            (*parsed_args)[argc] = malloc(sizeof(char));

            if ((*parsed_args)[argc] == NULL) {
                throw_error("Impossible to allocate memory for a new argument.");
                *parsed_args = ((void*)-1);
                return 0;
            }

            while ((c = input[++i]) == ' ') {}
        }

        if ((c == '"' || c == '\'') && (!quoted || quoted == c)) {
            quoted = quoted ? '\0' : c;
            continue;
        }

        if (c == '\\') {
            c = input[++i];

            switch (c) {
                case '\\':
                    c = '\\';
                    break;
                case 'a':
                    c = '\a';
                    break;
                case 'b':
                    c = '\b';
                    break;
                case 'f':
                    c = '\f';
                    break;
                case 'n':
                    c = '\n';
                    break;
                case 'r':
                    c = '\r';
                    break;
                case 't':
                    c = '\t';
                    break;
                case 'v':
                    c = '\v';
                    break;
                case 'e':
                    c = '\033';
                    break;
                case '?':
                    c = '\?';
                    break;
                case ' ':
                    c = ' ';
                    break;
                case '\0':
                    throw_error("Extra \"\\\" at end of line.");
                    *parsed_args = ((void*)-1);
                    return 0;
                default: {
                    const char fmt[] = "Invalid escape sequence \"\\%c\".";
                    char msg[sizeof(fmt)];
                    sprintf(msg, fmt, c);
                    throw_error(msg);
                    *parsed_args = ((void*)-1);
                    return 0;
                }
            }
        }

        (*parsed_args)[argc][len] = c;
        (*parsed_args)[argc] = realloc((*parsed_args)[argc], sizeof(char) * (++len + 1));

        if ((*parsed_args)[argc] == NULL) {
            throw_error("Impossible to allocate memory for a new character in the argument.");
            *parsed_args = ((void*)-1);
            return 0;
        }
    }

    (*parsed_args)[argc][len] = '\0';
    *parsed_args = realloc(*parsed_args, sizeof(char*) * (++argc + 1));

    if (*parsed_args == NULL) {
        throw_error("Impossible to allocate memory for each argument.");
        *parsed_args = ((void*)-1);
        return 0;
    }

    (*parsed_args)[argc] = NULL;

    if (quoted) {
        throw_error("Never closed quotes in the command");
        *parsed_args = ((void*)-1);
        return 0;
    }

    return argc;
}
