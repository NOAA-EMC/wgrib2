/**
 * This is a test for the wgrib2 project. 
 * 
 * It tests all options related to Section 5 code tables.
 * 
 * Alyson Stahl, 12/2026
 */
#include <stdio.h>
#include <string.h>
#include "grb2.h"
#include "wgrib2.h"
#include "fnlist.h"

/* Max buffer size for inv_out */
#define BUFF_SIZE 100

/* Number of values in CodeTable_5.0.dat */
#define NUM_5_0 14

/* Number of values in CodeTable_5.1.dat */
#define NUM_5_1 3

/* Length of section 5 */
#define SEC5_LEN 300

int
main() 
{
    /** Test values for code table 5.0 */
    unsigned int values_5_0[NUM_5_0+1] = {
        /* Values found in CodeTable_5.0.dat */
        0, 1, 2, 3, 4, 40, 41, 42, 50, 51, 53, 61, 200, 65535,
        /* Invalid value for testing purposes */
        62
    };

    /** Test values for code table 5.1 */
    unsigned int values_5_1[NUM_5_1+1] = {
        /* Values found in CodeTable_5.1.dat */
        0, 1, 255,
        /* Invalid value for testing purposes */
        2
    };

    printf("Testing code_table_5_0()...\n");
    {
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val;
        int ret;

        sec[5] = sec5;

        /* Testing with low byte only. */
        val = 40;
        sec5[9] = (val >> 8) & 0xff;
        sec5[10] = val & 0xff;
        ret = code_table_5_0(sec);
        if (ret != val) {
            printf("Test failed. Expected %d, got %d\n", val, ret);
            return 1;
        }
       
        /* Testing with higher byte. */
        val = 65535;
        sec5[9] = (val >> 8) & 0xff;
        sec5[10] = val & 0xff;
        ret = code_table_5_0(sec);
        if (ret != val) {
            printf("Test failed. Expected %d, got %d\n", val, ret);
            return 1;
        }
        
    }
    printf("Testing f_code_table_5_0()...\n");
    {
        int mode;
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[5] = sec5;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_5_0(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;

        const char *exp_inv_out[NUM_5_0+1] = {
            "code table 5.0=0 Grid point data - simple packing",
            "code table 5.0=1 Matrix value at grid point - simple packing",
            "code table 5.0=2 Grid point data - complex packing",
            "code table 5.0=3 Grid point data - complex packing and spatial differencing",
            "code table 5.0=4 Grid point data - IEEE floating point data",
            "code table 5.0=40 Grid point data - JPEG 2000 code stream format",
            "code table 5.0=41 Grid point data - Portable Network Graphics (PNG)",
            "code table 5.0=42 Grid point data - CCSDS recommended lossless compression",
            "code table 5.0=50 Spectral data - simple packing",
            "code table 5.0=51 Spherical harmonics data - complex packing",
            "code table 5.0=53 Spectral data for limited area models - complex packing",
            "code table 5.0=61 Grid point data - simple packing with logarithm pre-processing",
            "code table 5.0=200 Run length packing with level values",
            "code table 5.0=65535 Missing",
            "code table 5.0=62",
        };

        for (int i = 0; i < NUM_5_0; i++) {
            sec5[9] = (values_5_0[i] >> 8) & 0xff;
            sec5[10] = values_5_0[i] & 0xff;
            f_code_table_5_0(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_5_1()...\n");
    {
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int exp_loc[NUM_5_0];
        int ret, exp_ret[NUM_5_0];

        sec[5] = sec5;
        sec5[20] = val;

        for (int i = 0; i < NUM_5_0; i++) {
            int gdt = values_5_0[i];
            if ((gdt >= 0 && gdt <= 3) || (gdt >= 40 && gdt <=42)) {
                exp_loc[i] = 20;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each GDT number. */
        for (int i = 0; i < NUM_5_0; i++) {
            sec5[9] = (values_5_0[i] >> 8) & 0xff;
            sec5[10] = values_5_0[i] & 0xff;
            ret = code_table_5_1(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.", 
                        values_5_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_5_1()...\n");
    {
        int mode;
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[5] = sec5;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_5_1(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid GDT number. Should do nothing. */
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 4;

        f_code_table_5_1(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid GDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and valid GDT number. */
        mode = 0;
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 3;

        const char *exp_inv_out[NUM_5_1+1] = {
            "code table 5.1=0 Floating point",
            "code table 5.1=1 Integer",
            "code table 5.1=255 Missing",
            "code table 5.1=2",
        };

        for (int i = 0; i < NUM_5_1; i++) {
            sec5[20] = values_5_1[i];
            f_code_table_5_1(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_5_4()...\n");
    {
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_5_0];

        sec[5] = sec5;
        sec5[21] = val;

        for (int i = 0; i < NUM_5_0; i++) {
            int gdt = values_5_0[i];
            if (gdt == 2 || gdt == 3) {
                exp_ret[i] = val;
            } else {
                exp_ret[i] = -1;
            }
        }

        /* Testing each GDT number. */
        for (int i = 0; i < NUM_5_0; i++) {
            sec5[9] = (values_5_0[i] >> 8) & 0xff;
            sec5[10] = values_5_0[i] & 0xff;
            ret = code_table_5_4(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.", 
                        values_5_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_5_4()...\n");
    {
        int mode;
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[5] = sec5;
        sec5[21] = 1;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_5_4(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid GDT number. Should do nothing. */
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 4;

        f_code_table_5_4(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid GDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and valid GDT number. */
        mode = 0;
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 2;

        const char *exp_inv_out = "code table 5.4=1";

        f_code_table_5_4(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0 and valid GDT number. Expected inv_out \"%s\", "
                        "but got \"%s\".\n", exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_5_5()...\n");
    {
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_5_0];

        sec[5] = sec5;
        sec5[22] = val;

        for (int i = 0; i < NUM_5_0; i++) {
            int gdt = values_5_0[i];
            if (gdt == 2 || gdt == 3) {
                exp_ret[i] = val;
            } else {
                exp_ret[i] = -1;
            }
        }

        /* Testing each GDT number. */
        for (int i = 0; i < NUM_5_0; i++) {
            sec5[9] = (values_5_0[i] >> 8) & 0xff;
            sec5[10] = values_5_0[i] & 0xff;
            ret = code_table_5_5(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.", 
                        values_5_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_5_5()...\n");
    {
        int mode;
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[5] = sec5;
        sec5[22] = 1;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_5_5(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid GDT number. Should do nothing. */
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 4;

        f_code_table_5_5(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid GDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and valid GDT number. */
        mode = 0;
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 2;

        const char *exp_inv_out = "code table 5.5=1";

        f_code_table_5_5(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0 and valid GDT number. Expected inv_out \"%s\", "
                        "but got \"%s\".\n", exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_5_6()...\n");
    {
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int exp_loc[NUM_5_0];
        int ret, exp_ret[NUM_5_0];

        sec[5] = sec5;
        sec5[47] = val;

        for (int i = 0; i < NUM_5_0; i++) {
            int gdt = values_5_0[i];
            if (gdt == 3) {
                exp_loc[i] = 47;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each GDT number. */
        for (int i = 0; i < NUM_5_0; i++) {
            sec5[9] = (values_5_0[i] >> 8) & 0xff;
            sec5[10] = values_5_0[i] & 0xff;
            ret = code_table_5_6(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.", 
                        values_5_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_5_6()...\n");
    {
        int mode;
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[5] = sec5;
        sec5[47] = 1;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_5_6(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid GDT number. Should do nothing. */
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 4;

        f_code_table_5_6(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid GDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and valid GDT number. */
        mode = 0;
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 3;

        const char *exp_inv_out = "code table 5.6=1";

        f_code_table_5_6(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0 and valid GDT number. Expected inv_out \"%s\", "
                        "but got \"%s\".\n", exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_5_7()...\n");
    {
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int exp_loc[NUM_5_0];
        int ret, exp_ret[NUM_5_0];

        sec[5] = sec5;
        sec5[11] = val;

        for (int i = 0; i < NUM_5_0; i++) {
            int gdt = values_5_0[i];
            if (gdt == 4) {
                exp_loc[i] = 11;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each GDT number. */
        for (int i = 0; i < NUM_5_0; i++) {
            sec5[9] = (values_5_0[i] >> 8) & 0xff;
            sec5[10] = values_5_0[i] & 0xff;
            ret = code_table_5_7(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.", 
                        values_5_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_5_7()...\n");
    {
        int mode;
        unsigned char sec5[SEC5_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[5] = sec5;
        sec5[11] = 1;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_5_7(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid GDT number. Should do nothing. */
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 2;

        f_code_table_5_7(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid GDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and valid GDT number. */
        mode = 0;
        mode = 0;
        sec5[9] = 0; 
        sec5[10] = 4;

        const char *exp_inv_out = "code table 5.7=1";

        f_code_table_5_7(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0 and valid GDT number. Expected inv_out \"%s\", "
                        "but got \"%s\".\n", exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("SUCCESS!\n");
    return 0;
}
