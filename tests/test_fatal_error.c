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
        return 10;
    } 
    
    /** Check the contents of ERR_FILE for the expected error message */
    fflush(stderr);
    
    FILE *fp = fopen(ERR_FILE, "r");
    if (fp == NULL) return 1;
    
    char buffer[256];
    char *line = fgets(buffer, sizeof(buffer), fp);
    fclose(fp);
    
    if (line == NULL) return 2;
    if (strstr(line, "FATAL ERROR") == NULL) return 3;
    if (strstr(line, "Test error message") == NULL) return 4;
    
    remove(ERR_FILE);
    
    printf("SUCCESS!\n");
    return 0;
}