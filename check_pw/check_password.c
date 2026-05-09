#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

char specialSet[34] = "!#$%%&'()*+,-./:;<=>?@[\\]\"^_`{|}~";

/**
 * check_password_info - Validate a password string and print out information to user.
 *
 * @param  pw   Null-terminated password string to validate.
 * @return      true if the password meets all criteria, false otherwise.
 */
bool check_password_winfo(const char *pw) {
    size_t i = 0;

    bool has_digit = false;
    bool has_upper = false;
    bool has_special = false;

    size_t count_consec = 1;
    size_t count_rep = 1;

    while (pw[i] != '\0') {
        unsigned char ch = (unsigned char)pw[i];

        if (ch >= 65 && ch <= 90) has_upper = true;
        if (ch >= 48 && ch <= 57) has_digit = true;

        for (size_t j = 0; j < 34; j++) {
            if (ch == specialSet[j]) {
                has_special = true;
                break;
            }
        }

        if (i > 0) {
            int diff = (int)ch - (int)pw[i - 1];
            
            count_consec = (diff == 0) ? count_consec + 1 : 1;
            count_rep = (abs(diff) == 1) ? count_rep + 1 : 1;

            if (count_consec > 3 || count_rep > 3) {
                printf("Password contains more than 3 consecutive or repeated characters!\n");
                return false;
            }
        }
        i++;
    }

    if (i < 9) {
        printf("Password too short!\n");
        return false;
    }
    if (!has_digit) {
        printf("Password contains no number!\n");
        return false;
    }
    if (!has_upper) {
        printf("Password contains no uppercase letter!\n");
        return false;
    }
    if (!has_special) {
        printf("Password contains no special character!\n");
        return false;
    }
 
    printf("Strong password!\n");
    return true;
}

/**
 * check_password - Validate a password string with no user feedback.
 *
 * @param  pw   Null-terminated password string to validate.
 * @return      true if the password meets all criteria, false otherwise.
 */
bool check_password(const char *pw) {
    size_t len = 0;

    bool has_digit = false;
    bool has_upper = false;
    bool has_special = false;

    size_t count_consec = 1;
    size_t count_rep = 1;

    while (pw[len] != '\0') {
        unsigned char ch = (unsigned char)pw[len];

        if (ch >= 65 && ch <= 90) has_upper = true;
        if (ch >= 48 && ch <= 57) has_digit = true;

        for (size_t j = 0; j < 34; j++) {
            if (ch == specialSet[j]) {
                has_special = true;
                break;
            }
        }
        len++;
    }

    if (!(len > 8 && has_digit && has_upper && has_special)) {
        return false;
    }

    for (size_t j = 1; j < len; j++) {
        int diff = (int)pw[j] - (int)pw[j - 1];
        
        count_consec = (diff == 0) ? count_consec + 1 : 1;
        count_rep = (abs(diff) == 1) ? count_rep + 1 : 1;

        if (count_consec > 3 || count_rep > 3) {
            return false;
        }
        
    } 

    return true;
}
   

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <password_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    size_t len = 0;
    unsigned long long count_valid = 0;

    FILE* file = fopen(argv[1], "r");
    char line_buffer[256];

    if (file == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    while (fgets(line_buffer, sizeof(line_buffer), file)) {
        len = strlen(line_buffer);
        line_buffer[len] = '\0';

        if (line_buffer[0] != '\0')
            if (check_password(line_buffer)) count_valid++;
    }

    fclose(file);
    return EXIT_SUCCESS;
}