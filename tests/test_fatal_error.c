/**
 * This is a test for the wgrib2 project. This tests the fatal_error() function.
 * 
 * Alyson Stahl, 11/2026
 */

#include <stdio.h>
#include <setjmp.h>
#include <string.h>
#include "wgrib2.h"

extern jmp_buf fatal_err;

#define ERR_FILE "test_fatal_error.txt"

int
main() 
{
    printf("Testing fatal_error()...\n");

    /** Redirect stderr to a file to check the error message */
    freopen(ERR_FILE, "w", stderr);

    if (setjmp(fatal_err) == 0) {
        fatal_error("Test error message", "");
        printf("fatal_error() did not exit as expected\n");
        return 10;
    } 
    
    /** Check the contents of ERR_FILE for the expected error message */
    fflush(stderr);
    
    FILE *fp = fopen(ERR_FILE, "r");
    if (fp == NULL) return 1;
    
    char buffer[256];
    size_t message_length = fread(buffer, 1, sizeof(buffer) - 1, fp);
    buffer[message_length] = '\0';
    int extra_data = fgetc(fp);
    int read_error = ferror(fp);
    fclose(fp);
    
    if (read_error) {
        printf("Error reading from stderr file.\n");
        return 2;
    }
    if (extra_data != EOF) {
        printf("Unexpected extra data in stderr file.\n");
        return 3;
    }
    if (strcmp(buffer, "\n*** FATAL ERROR: Test error message ***\n\n") != 0) {
        printf("Unexpected error message: %s\n", buffer);
        return 4;
    }
    
    remove(ERR_FILE);
    
    printf("SUCCESS!\n");
    return 0;
}