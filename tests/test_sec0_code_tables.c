/**
 * This is a test for the wgrib2 project. 
 * 
 * It tests all options related to Section 0 code tables.
 * 
 * Alyson Stahl, 12/2026
 */
#include <stdio.h>
#include <string.h>
#include "wgrib2.h"
#include "fnlist.h"

/* Max buffer size for inv_out */
#define BUFF_SIZE 100

/* Number of values in CodeTable_0.0.dat */
#define NUM_0_0 9

/* Length of section 0 */
#define SEC0_LEN 16

int
main()
{
    /** Test values for code table 0.0 */
    unsigned char values_0_0[NUM_0_0+1] = {
        /* Values found in CodeTable_0.0.dat */
        0, 1, 2, 3, 4, 10, 20, 191, 255,    
        /* Invalid table value for testing purposes */
        5
    };

    printf("Testing code_table_0_0()...\n");
    {
        unsigned char sec0[SEC0_LEN] = {0};
        unsigned char *sec[] = { sec0 };
        int val = 2;

        sec0[6] = val;

        int ret = code_table_0_0(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_0_0()...\n");
    {
        int mode;
        unsigned char sec0[SEC0_LEN] = {0};
        unsigned char *sec[] = { sec0 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_0_0(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. Checks all values in CodeTable_0.0.dat */
        mode = 0;
        const char *exp_inv_out[NUM_0_0+1] = {
            "code table 0.0=0 Meteorological products",
            "code table 0.0=1 Hydrological products",
            "code table 0.0=2 Land surface products",
            "code table 0.0=3 Satellite remote sensing products (formerly Space products)",
            "code table 0.0=4 Space weather products",
            "code table 0.0=10 Oceanographic products",
            "code table 0.0=20 Health and socioeconomic impacts",
            "code table 0.0=191 Computational parameters",
            "code table 0.0=255 Missing",
            "code table 0.0=5"
        };

        for (int i = 0; i < NUM_0_0+1; i++) {
            sec0[6] = values_0_0[i];
            f_code_table_0_0(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("SUCCESS!\n");
    return 0;
}
