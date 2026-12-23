/**
 * This is a test for the wgrib2 project. 
 * 
 * It tests all options related to Section 1 code tables.
 * 
 * Alyson Stahl, 12/2026
 */
#include <stdio.h>
#include <string.h>
#include "wgrib2.h"
#include "fnlist.h"

/* Max buffer size for inv_out */
#define BUFF_SIZE 100

/* Number of values in CodeTable_1.2.dat */
#define NUM_1_2 8

/* Number of values in CodeTable_1.3.dat */
#define NUM_1_3 19

/* Number of values CodeTable_1.4.dat */
#define NUM_1_4 13

/* Length of section 1 to use for tests */
#define SEC1_LEN 25

int
main()
{
    /* Test values for code table 1.2 */
    unsigned char values_1_2[NUM_1_2+1] = {
        /* Values found in CodeTable_1.2.dat */
        0, 1, 2, 3, 4, 5, 6, 255, 
        /* Invalid table value for testing purposes */
        10
    };

    /* Test values for code table 1.3 */
    unsigned char values_1_3[NUM_1_3+1] = {
        /* Values found in CodeTable_1.3.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 255, 
        /* Invalid table value for testing purposes */
        18
    };

    /* Test values for code table 1.4 */
    unsigned char values_1_4[NUM_1_4+1] = {
        /* Values found in CodeTable_1.4.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 255, 
        /* Invalid table value for testing purposes */
        12
    };

    printf("Testing code_table_1_0()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int val = 2;

        sec1[9] = val;

        int ret = code_table_1_0(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_0()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;
        int val = 2;
        
        sec1[9] = val;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_0(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >=0. */
        mode = 0;
        const char *exp_inv_out = "code table 1.0=2";

        f_code_table_1_0(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_1_1()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int val = 2;

        sec1[10] = val;

        int ret = code_table_1_1(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_1()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;
        int val = 2;
        
        sec1[10] = val;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_1(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >=0. */
        mode = 0;
        const char *exp_inv_out = "code table 1.1=2";

        f_code_table_1_1(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_1_2()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int val = 2;

        sec1[11] = val;

        int ret = code_table_1_2(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_2()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_2(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >=0. Checks all values in CodeTable_1.2.dat */
        mode = 0;
        const char *exp_inv_out[NUM_1_2+1] = {
            "code table 1.2=0 Analysis",
            "code table 1.2=1 Start of forecast",
            "code table 1.2=2 Verifying time of forecast",
            "code table 1.2=3 Observation time",
            "code table 1.2=4 Local time",
            "code table 1.2=5 Simulation start",
            "code table 1.2=6 Start of data assimilation",
            "code table 1.2=255 Missing",
            "code table 1.2=10"
        };

        for (int i = 0; i < NUM_1_2+1; i++) {
            sec1[11] = values_1_2[i];
            f_code_table_1_2(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_1_3()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int val = 2;

        sec1[19] = val;

        int ret = code_table_1_3(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_3()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_3(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >=0. Checks all values in CodeTable_1.3.dat */
        mode = 0;
        const char *exp_inv_out[NUM_1_3+1] = {
            "code table 1.3=0 Operational products",
            "code table 1.3=1 Operational test products",
            "code table 1.3=2 Research products",
            "code table 1.3=3 Re-analysis products",
            "code table 1.3=4 THORPEX Interactive Grand Global Ensemble (TIGGE)",
            "code table 1.3=5 THORPEX Interactive Grand Global Ensemble (TIGGE) test",
            "code table 1.3=6 S2S operational products",
            "code table 1.3=7 S2S test products",
            "code table 1.3=8 Uncertainties in Ensembles of Regional ReAnalyses project (UERRA)",
            "code table 1.3=9 Uncertainties in Ensembles of Regional ReAnalyses project (UERRA) test",
            "code table 1.3=10 Copernicus regional reanalysis",
            "code table 1.3=11 Copernicus regional reanalysis test",
            "code table 1.3=12 Destination Earth",
            "code table 1.3=13 Destination Earth test",
            "code table 1.3=14 Lead Centre for Global Climate Reanalyses (LC-GCR)",
            "code table 1.3=15 Lead Centre for Global Climate Reanalyses (LC-GCR) test",
            "code table 1.3=16 Machine Learning Model Intercomparison Project (MLMIP)",
            "code table 1.3=17 Machine Learning Model Intercomparison Project (MLMIP) test",
            "code table 1.3=255 Missing",
            "code table 1.3=18"
        };

        for (int i = 0; i < NUM_1_3+1; i++) {
            sec1[19] = values_1_3[i];
            f_code_table_1_3(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_1_4()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int val = 2;

        sec1[20] = val;

        int ret = code_table_1_4(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_4()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_4(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >=0. Checks all values in CodeTable_1.4.dat */
        mode = 0;
        const char *exp_inv_out[NUM_1_4+1] = {
            "code table 1.4=0 Analysis products",
            "code table 1.4=1 Forecast products",
            "code table 1.4=2 Analysis and forecast products",
            "code table 1.4=3 Control forecast products",
            "code table 1.4=4 Perturbed forecast products",
            "code table 1.4=5 Control and perturbed forecast products",
            "code table 1.4=6 Processed satellite observations",
            "code table 1.4=7 Processed radar observations",
            "code table 1.4=8 Event probability",
            "code table 1.4=9 Experimental data",
            "code table 1.4=10 ML based forecast",
            "code table 1.4=11 Multi-model ensemble forecast products",
            "code table 1.4=255 Missing",
            "code table 1.4=12"
        };

        for (int i = 0; i < NUM_1_4+1; i++) {
            sec1[20] = values_1_4[i];
            f_code_table_1_4(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_1_5()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int ret;
        int val = 2;

        sec1[22] = val;

        /* Test with size < 23. Should return -1. */
        sec1[3] = 22; 
        ret = code_table_1_5(sec);
        if (ret != -1) {
            printf("Test failed for size < 23. Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size == 23 (boundary case) */
        sec1[3] = 23;

        ret = code_table_1_5(sec);
        if (ret != val) {
            printf("Test failed for size == 23. Expected %d, but got %d.", val, ret);
            return 1;
        }

        /* Test with size > 23. */
        sec1[3] = SEC1_LEN;
        ret = code_table_1_5(sec);
        if (ret != val) {
            printf("Test failed for size > 23. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_5()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;
        int val = 2;
        
        sec1[3] = SEC1_LEN;
        sec1[22] = val;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_5(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and size < 23. Should do nothing. */
        mode = 0;
        sec1[3] = 22;  
        f_code_table_1_5(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and size < 23. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and size >= 23. */
        const char *exp_inv_out = "code table 1.5=2";
        sec1[3] = SEC1_LEN;

        f_code_table_1_5(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0 and size >= 23. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_1_6()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        int ret;
        int val = 2;

        sec1[23] = val;

        /** 
         * code_table_1_6_location() returns NULL unless sec size >= 24, sec[1][21] == 0, and 
         * sec[1][22] == 0
         */

        /* Test with size < 24, sec[1][21] != 0, and sec[1][22] != 0. Should return -1. */
        sec1[3] = 23; 
        sec1[21] = 1;
        sec1[22] = 1;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size < 24, sec[1][21] != 0, and sec[1][22] != 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size >= 24, sec[1][21] != 0, and sec[1][22] != 0. Should return -1. */
        sec1[3] = SEC1_LEN; 
        sec1[21] = 1;
        sec1[22] = 1;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size >= 24, sec[1][21] != 0, and sec[1][22] != 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size < 24, sec[1][21] == 0, and sec[1][22] != 0. Should return -1. */
        sec1[3] = 23; 
        sec1[21] = 0;
        sec1[22] = 1;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size < 24, sec[1][21] == 0, and sec[1][22] != 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size < 24, sec[1][21] != 0, and sec[1][22] == 0. Should return -1. */
        sec1[3] = 23; 
        sec1[21] = 1;
        sec1[22] = 0;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size < 24, sec[1][21] != 0, and sec[1][22] == 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size >= 24, sec[1][21] == 0, and sec[1][22] != 0. Should return -1. */
        sec1[3] = SEC1_LEN;
        sec1[21] = 0;
        sec1[22] = 1;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size >= 24, sec[1][21] == 0, and sec[1][22] != 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size >= 24, sec[1][21] != 0, and sec[1][22] == 0. Should return -1. */
        sec1[3] = SEC1_LEN;
        sec1[21] = 1;
        sec1[22] = 0;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size >= 24, sec[1][21] != 0, and sec[1][22] == 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size < 24, sec[1][21] == 0, and sec[1][22] == 0. Should return -1. */
        sec1[3] = 23; 
        sec1[21] = 0;
        sec1[22] = 0;
        ret = code_table_1_6(sec);
        if (ret != -1) {
            printf("Test failed for size < 24, sec[1][21] == 0, and sec[1][22] == 0." 
                        "Expected %d, but got %d.\n", -1, ret);
            return 1;
        }

        /* Test with size == 24, sec[1][21] == 0, and sec[1][22] == 0. (boundary case) */
        sec1[3] = 24;
        sec1[21] = 0;
        sec1[22] = 0;
        ret = code_table_1_6(sec);
        if (ret != val) {
            printf("Test failed for size == 24, sec[1][21] == 0, and sec[1][22] == 0." 
                        "Expected %d, but got %d.\n", val, ret);
            return 1;
        }

        /* Test with size > 24, sec[1][21] == 0, and sec[1][22] == 0. */
        sec1[3] = SEC1_LEN;
        sec1[21] = 0;
        sec1[22] = 0;
        ret = code_table_1_6(sec);
        if (ret != val) {
            printf("Test failed for size > 24, sec[1][21] == 0, and sec[1][22] == 0." 
                        "Expected %d, but got %d.\n", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_1_6()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char *sec[] = { NULL, sec1 };
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;
        int val = 2;
        
        sec1[3] = SEC1_LEN;
        sec1[23] = val;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_1_6(call_ARG0(inv_out,local));
        
        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and size < 24. Should do nothing. */
        mode = 0;
        sec1[3] = 22;  
        f_code_table_1_6(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and size < 24. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and size >= 24. */
        const char *exp_inv_out = "code table 1.6=2";
        sec1[3] = SEC1_LEN;

        f_code_table_1_6(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0 and size >= 24. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("SUCCESS!\n");
    return 0;
}
