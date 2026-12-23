/**
 * This is a test for the wgrib2 project. 
 * 
 * It tests all options related to Section 6 code tables.
 * 
 * Alyson Stahl, 12/2026
 */
#include <stdio.h>
#include <string.h>
#include "wgrib2.h"
#include "fnlist.h"

/* Max buffer size for inv_out */
#define BUFF_SIZE 100

/* Number of values in CodeTable_6.0.dat */
#define NUM_6_0 3

/* Length of section 6 */
#define SEC6_LEN 7

int
main()
{
    printf("Testing code_table_6_0()...\n");
    {
        unsigned char sec6[SEC6_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;

        sec[6] = sec6;
        sec6[5] = val;

        int ret = code_table_6_0(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_6_0()...\n");
    {
        int mode;
        unsigned char sec6[SEC6_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[6] = sec6;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_6_0(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. Checks all values in CodeTable_6.0.dat */
        unsigned char values[NUM_6_0+1] = {0, 254, 255, 1};

        /* First testing with mode = 0. */
        mode = 0;
        const char *exp_inv_out_1[NUM_6_0+1] = {
            "code table 6.0=0",
            "code table 6.0=254",
            "code table 6.0=255",
            "code table 6.0=1"
        };

        for (int i = 0; i < NUM_6_0+1; i++) {
            sec6[5] = values[i];
            f_code_table_6_0(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode == 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

        /* Next testing with mode > 0. */
        mode = 1;
        const char *exp_inv_out_2[NUM_6_0+1] = {
            "code table 6.0=0 A bit map applies to this product and is specified in this Section",
            "code table 6.0=254 A bit map defined previously in the same GRIB message applies to this product",
            "code table 6.0=255 A bit map does not apply to this product",
            "code table 6.0=1"
        };

        for (int i = 0; i < NUM_6_0+1; i++) {
            sec6[5] = values[i];
            f_code_table_6_0(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_2[i]) != 0) {
                printf("Test failed for mode > 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out_2[i], inv_out);
                return 1;
            }
        }

    }
    printf("SUCCESS!\n");
    return 0;
}
