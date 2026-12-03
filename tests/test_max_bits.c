/**
 * This is a test for the wgrib2 project. It tests the f_grib_max_bits()
 * and f_set_grib_max_bits() options.
 * 
 * Alyson Stahl, 11/2026
 */
#include <stdio.h>
#include <setjmp.h>
#include <string.h>
#include "wgrib2.h"
#include "fnlist.h"

extern jmp_buf fatal_err;
extern int max_bits;

int 
main()
{
    int mode = -2;
    unsigned char **sec = NULL;
    float *data = NULL;
    unsigned int ndata = 0;
    char inv_out[64] = "";
    void **local = NULL;

    /** Default value */
    max_bits = 16;

    /** Calling f_grib_max_bits() should not do anything if mode < 0. */
    f_grib_max_bits(call_ARG0(inv_out,local));

    if (inv_out[0] != '\0') {
        printf("f_grib_max_bits() failed for mode < 0\n");
        printf("Expected inv_out to be empty, but got: %s\n", inv_out);
        return 1;
    }

    /** Calling f_set_grib_max_bits() should not do anything if mode < -1. */
    f_set_grib_max_bits(call_ARG1(inv_out,local, "4"));

    if (max_bits != 16) {
        printf("f_set_grib_max_bits() failed for mode < -1\n");
        printf("Expected max_bits = 16, but got: %d\n", max_bits);
        return 1;
    }

    /** Calling f_grib_max_bits() prints the current value of max_bits to inv_out. */
    mode = 0;
    f_grib_max_bits(call_ARG0(inv_out,local));

    if (strcmp(inv_out, "grib_max_bits=16") != 0) {
        printf("f_grib_max_bits() failed for mode >= 0\n");
        printf("Expected grib_max_bits=16, but got: %s\n", inv_out);
        return 1;
    }

    /** Calling f_set_grib_max_bits() with 0 <= i <= 25 should set max_bits = i. */
    f_set_grib_max_bits(call_ARG1(inv_out,local, "4"));
    if (max_bits != 4) {
        printf("f_set_grib_max_bits() failed for valid input.\n");
        printf("Expected max_bits = 4, but got: %d\n", max_bits);
        return 1;
    }

    /** Checking f_grib_max_bits() after setting max_bits to 4 */
    f_grib_max_bits(call_ARG0(inv_out,local));

    if (strcmp(inv_out, "grib_max_bits=4") != 0) {
        printf("f_grib_max_bits() failed after setting max_bits.\n");
        printf("Expected inv_out = \"grib_max_bits=4\", but got: %s\n", inv_out);
        return 1;
    }

    /** Calling f_set_grib_max_bits() i < 0 should result in fatal error. */
    if (setjmp(fatal_err) == 0) {
        f_set_grib_max_bits(call_ARG1(inv_out,local, "-1"));
        printf("f_set_grib_max_bits() did not trigger fatal error for i < 0\n");
        return 1;
    }

    /** Calling f_set_grib_max_bits() i > 25 should result in fatal error. */
    if (setjmp(fatal_err) == 0) {
        f_set_grib_max_bits(call_ARG1(inv_out,local, "26"));
        printf("f_set_grib_max_bits() did not trigger fatal error for i > 25\n");
        return 1;
    }
    
    printf("SUCCESS!\n");
    return 0;
}