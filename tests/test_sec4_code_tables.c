/**
 * This is a test for the wgrib2 project. 
 * 
 * It tests all options related to Section 4 code tables.
 * 
 * Alyson Stahl, 12/2026
 */
#include <stdio.h>
#include <string.h>
#include "grb2.h"
#include "wgrib2.h"
#include "fnlist.h"
#include <math.h>

#define ERR_TOL 1e-6

/* Max buffer size for inv_out */
#define BUFF_SIZE 500

/* Number of values in CodeTable_4.0.dat */
#define NUM_4_0 212

/* Number of local use values in Code Table 4.0 that are used in the tests */
#define NUM_4_0_LOCAL 14

/* Number of validation values in Code Table 4.0 */
#define NUM_4_0_VALIDATION 1

/* Total number of test values for Code Table 4.0 */
#define NUM_4_0_TOTAL (NUM_4_0+NUM_4_0_LOCAL+NUM_4_0_VALIDATION)

/* Number of values in CodeTable_4.3.dat */
#define NUM_4_3 33

/* Number of values in CodeTable_4.4.dat */
#define NUM_4_4 13

/* Number of values in CodeTable_4.7.dat */
#define NUM_4_7 27

/* Number of values in CodeTable_4.8.dat */
#define NUM_4_8 3

/* Number of values in CodeTable_4.9.dat */
#define NUM_4_9 12

/* Number of values in CodeTable_4.10.dat */
#define NUM_4_10 36

/* Number of values in CodeTable_4.11.dat */
#define NUM_4_11 6

/* Number of values in CodeTable_4.15.dat */
#define NUM_4_15 8

/* Number of values in CodeTable_4.16.dat */
#define NUM_4_16 7

/* Number of values in CodeTable_4.91.dat */
#define NUM_4_91 13

/* Number of values in CodeTable_4.208.dat */
#define NUM_4_208 7

/* Number of values in CodeTable_4.212.dat */
#define NUM_4_212 14

/* Number of values in CodeTable_4.222.dat */
#define NUM_4_222 8

/* Number of values in CodeTable_4.235.dat */
#define NUM_4_235 3

/* Number of values in CodeTable_4.235.USAF.dat */
#define NUM_4_235_USAF 7

/* Number of values in CodeTable_4.240.dat */
#define NUM_4_240 10

/* Length of section 1 to use for tests*/
#define SEC1_LEN 22

/* Length of section 4 */
#define SEC4_LEN 300

int
main()
{
    /** Test values for code table 4.0 */
    unsigned int values_4_0[NUM_4_0_TOTAL+1] = {
        /* Values found in CodeTable_4.0.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 20,
        30, 31, 32, 33, 34, 35, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
        53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 67, 68, 70, 71, 72, 73,
        76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92,
        93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107,
        108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120,
        121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133,
        134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146,
        147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159,
        160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172,
        173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185,
        186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198,
        199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211,
        212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224,
        225, 226, 227, 228, 254, 1000, 1001, 1002, 1100, 1101, 65535, 
        /* Validation */
        52,
        /* JMA1 & JMA2 */
        50000, 50002, 50008, 50009, 50010, 50011, 50012, 50020, 51020,
        51021, 51022, 52020, 51122, 51123,
        /* Invalid table value for testing purposes */
        16
    };

    /** Test values for code table 4.3 */
    unsigned int values_4_3[NUM_4_3+1] = {
        /* Values found in CodeTable_4.3.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 
        19, 20, 21, 22, 23, 
        /** NCEP only */
        192, 193, 194, 195, 196, 197, 198, 199, 
        /* End NCEP only */
        255, 
        /* Invalid table value for testing purposes */
        24
    };

    /** Test values for code table 4.4 */
    unsigned int values_4_4[NUM_4_4+1] = {
        /* Values found in CodeTable_4.4.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 12, 13, 255,
        /* Invalid table value for testing purposes */
        14
    };

    /** Test values for code table 4.7 */
    unsigned int values_4_7[NUM_4_7+1] = {
        /* Values found in CodeTable_4.7.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 19, 11, 12,
        /** NCEP only */
        192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204,
        /* End NCEP only */
        255, 
        /* Invalid table value for testing purposes */
        13
    };

    /** Test values for code table 4.8 */
    unsigned int values_4_8[NUM_4_8+1] = {
        /* Values found in CodeTable_4.8.dat */
        0, 1, 255,
        /* Invalid table value for testing purposes */
        2
    };
    
    /** Test values for code table 4.9 */
    unsigned int values_4_9[NUM_4_9+1] = {
        /* Values found in CodeTable_4.9.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 255,
        /* Invalid table value for testing purposes */
        11
    };
    
    /** Test values for code table 4.10 */
    unsigned int values_4_10[NUM_4_10+1] = {
        /* Values found in CodeTable_4.10.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 19, 11, 12, 13, 100, 101, 102,
        /** NCEP only */
        192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209,
        /* End NCEP only */
        255, 
        /* Invalid table value for testing purposes */
        14
    };
    
    /** Test values for code table 4.11 */
    unsigned int values_4_11[NUM_4_11+1] = {
        /* Values found in CodeTable_4.11.dat */
        1, 2, 3, 4, 5, 255,
        /* Invalid table value for testing purposes */
        6
    };
    
    /** Test values for code table 4.15 */
    unsigned int values_4_15[NUM_4_15+1] = {
        /* Values found in CodeTable_4.15.dat and CodeTable_4.15_short.dat*/
        0, 1, 2, 3, 4, 5, 6, 255,
        /* Invalid table value for testing purposes */
        7
    };
    
    /** Test values for code table 4.16 */
    unsigned int values_4_16[NUM_4_16+1] = {
        /* Values found in CodeTable_4.16.dat */
        0, 1, 2, 3, 4, 5, 255,
        /* Invalid table value for testing purposes */
        6
    };

    /** Test values for code table 4.91 */
    unsigned int values_4_91[NUM_4_91+1] = {
        /* Values found in CodeTable_4.91.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 255,
        /* Invalid table value for testing purposes */
        12
    };

    /** Test values for code table 4.208 */
    unsigned int values_4_208[NUM_4_208+1] = {
        /* Values found in CodeTable_4.208.dat */
        0, 1, 2, 3, 4, 255,
        /* Invalid table value for testing purposes */
        5
    };

    /** Test values for code table 4.212 */
    unsigned int values_4_212[NUM_4_212+1] = {
        /* Values found in CodeTable_4.212.dat */
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 255,
        /* Invalid table value for testing purposes */
        14,
    };

    /** Test values for code table 4.222 */
    unsigned int values_4_222[NUM_4_222+1] = {
        /* Values found in CodeTable_4.222.dat */
        0, 1, 4, 5, 6, 7, 8, 255,
        /* Invalid table value for testing purposes */
        9
    };

    /** Test values for code table 4.235 */
    unsigned int values_4_235[NUM_4_235+1] = {
        /* Values found in CodeTable_4.235.dat */
        0, 1, 255,
        /* Invalid table value for testing purposes */
        2,
    };
    int values_4_235_usaf[NUM_4_235_USAF+1] = {
        /* Values found in CodeTable_4.235.USAF.dat */
        0, 1, 2, 3, 4, 5, 6,
        /* Invalid table value for testing purposes */
        7
    };

    /** Test values for code table 4.240 */
    unsigned int values_4_240[NUM_4_240+1] = {
        /* Values found in CodeTable_4.240.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 65535,
        /* Invalid table value for testing purposes */
        9
    };

    printf("Testing code_table_4_0()...\n");
    {
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 256;

        sec[4] = sec4;
        sec4[7] = (val >> 8) & 0xff;
        sec4[8] = val & 0xff;

        int ret = code_table_4_0(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_4_0()...\n");
    {
        int mode;
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_0(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. Checks all values in CodeTable_4.0.dat */
        mode = 0;
        const char *exp_inv_out[NUM_4_0_TOTAL+1] = {
            "code table 4.0=0 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time",
            "code table 4.0=1 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=2 Derived forecasts based on all ensemble members at a horizontal "
                "level or in a horizontal layer at a point in time",
            "code table 4.0=3 Derived forecasts based on a cluster of ensemble members over a "
                "rectangular area at a horizontal level or in a horizontal layer at a point in "
                "time",
            "code table 4.0=4 Derived forecasts based on a cluster of ensemble members over a "
                "circular area at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=5 Probability forecasts at a horizontal level or in a horizontal "
                "layer at a point in time",
            "code table 4.0=6 Percentile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time",
            "code table 4.0=7 Analysis or forecast error at a horizontal level or in a "
                "horizontal layer at a point in time",
            "code table 4.0=8 Average, accumulation, extreme values or other statistically "
                "processed values at a horizontal level or in a horizontal layer in a continuous "
                "or non-continuous time interval",
            "code table 4.0=9 Probability forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval",
            "code table 4.0=10 Percentile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval",
            "code table 4.0=11 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer, in a continuous or non-continuous "
                "interval",
            "code table 4.0=12 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer, in a continuous or non-continuous "
                "interval",
            "code table 4.0=13 Derived forecasts based on a cluster of ensemble members over "
                "a rectangular area, at a horizontal level or in a horizontal layer, in a "
                "continuous or non-continuous interval",
            "code table 4.0=14 Derived forecasts based on a cluster of ensemble members over "
                "a circular area, at a horizontal level or in a horizontal layer, in a continuous "
                "or non-continuous interval",
            "code table 4.0=15 Average, accumulation, extreme values or other statistically "
                "processed values over a spatial area at a horizontal level or in a horizontal "
                "layer at a point in time",
            "code table 4.0=20 Radar product",
            "code table 4.0=30 Satellite product (deprecated)",
            "code table 4.0=31 Satellite product",
            "code table 4.0=32 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for simulated (synthetic) satellite data",
            "code table 4.0=33 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for simulated "
                "(synthetic) satellite data",
            "code table 4.0=34 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer, in a continuous or non-continuous "
                "interval for simulated (synthetic) satellite data",
            "code table 4.0=35 Satellite product with or without associated quality values",
            "code table 4.0=40 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for atmospheric chemical constituents",
            "code table 4.0=41 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for atmospheric "
                "chemical constituents",
            "code table 4.0=42 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for atmospheric chemical "
                "constituents",
            "code table 4.0=43 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for atmospheric chemical constituents",
            "code table 4.0=44 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for aerosol (deprecated)",
            "code table 4.0=45 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for aerosol",
            "code table 4.0=46 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for aerosol",
            "code table 4.0=47 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for aerosol",
            "code table 4.0=48 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for optical properties of aerosol",
            "code table 4.0=49 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for optical "
                "properties of aerosol",
            "code table 4.0=50 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for aerosol",
            "code table 4.0=51 Categorical forecasts at a horizontal level or in a horizontal "
                "layer at a point in time",
            "code table 4.0=53 Partitioned parameters at a horizontal level or in a "
                "horizontal layer at a point in time",
            "code table 4.0=54 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for partitioned "
                "parameters",
            "code table 4.0=55 Spatio-temporal changing tiles at a horizontal level or "
                "horizontal layer at a point in time",
            "code table 4.0=56 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for spatio-temporal "
                "changing tile parameters (deprecated)",
            "code table 4.0=57 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for atmospheric chemical constituents based on a "
                "distribution function",
            "code table 4.0=58 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for atmospheric "
                "chemical constituents based on a distribution function",
            "code table 4.0=59 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for spatio-temporal "
                "changing tile parameters (corrected version of template 4.56)",
            "code table 4.0=60 Individual ensemble reforecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=61 Individual ensemble reforecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer, in a continuous or non-continuous "
                "time interval",
            "code table 4.0=62 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for spatio-temporal changing tiles "
                "at a horizontal level or horizontal layer at a point in time",
            "code table 4.0=63 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for spatio-temporal changing tiles",
            "code table 4.0=67 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for atmospheric chemical "
                "constituents based on a distribution function",
            "code table 4.0=68 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for atmospheric chemical constituents based on a distribution function",
            "code table 4.0=70 Post-processing analysis or forecast at a horizontal level or "
                "in a horizontal layer at a point in time",
            "code table 4.0=71 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=72 Post-processing average, accumulation, extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval",
            "code table 4.0=73 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer, in a continuous or "
                "non-continuous time interval",
            "code table 4.0=76 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for atmospheric chemical constituents with source or "
                "sink",
            "code table 4.0=77 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for atmospheric "
                "chemical constituents with source or sink",
            "code table 4.0=78 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for atmospheric chemical "
                "constituents with source or sink",
            "code table 4.0=79 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for atmospheric chemical constituents with source or sink",
            "code table 4.0=80 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for optical properties of aerosol with source or sink",
            "code table 4.0=81 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for optical "
                "properties of aerosol with source or sink",
            "code table 4.0=82 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for aerosol with source or sink",
            "code table 4.0=83 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for aerosol with source or sink",
            "code table 4.0=84 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for aerosol with source or sink",
            "code table 4.0=85 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for aerosol",
            "code table 4.0=86 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time",
            "code table 4.0=87 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval",
            "code table 4.0=88 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a specified local time",
            "code table 4.0=89 Post-processed quantile forecasts at a horizontal level or in "
                "a horizontal layer at a point in time",
            "code table 4.0=90 Post-processed quantile forecasts at a horizontal level or in "
                "a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=91 Categorical forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval",
            "code table 4.0=92 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a specified local time",
            "code table 4.0=93 Post-processing analysis or forecast at a horizontal level or "
                "in a horizontal layer at a specified local time",
            "code table 4.0=94 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a specified local "
                "time",
            "code table 4.0=95 Average, accumulation, extreme values or other statistically "
                "processed value at a horizontal level or in a horizontal layer at a specified "
                "local time",
            "code table 4.0=96 Average, accumulation, extreme values or other statistically "
                "processed values of an individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a specified local time",
            "code table 4.0=97 Average, accumulation, extreme values or other statistically "
                "processed values of post-processing analysis or forecast at a horizontal level "
                "or in a horizontal layer at a specified local time",
            "code table 4.0=98 Average, accumulation, extreme values or other statistically "
                "processed values of a post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a specified local "
                "time",
            "code table 4.0=99 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for wave 2D spectra with explicit list of frequencies "
                "and directions",
            "code table 4.0=100 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for wave 2D spectra "
                "with explicit list of frequencies and directions",
            "code table 4.0=101 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for wave 2D spectra with frequencies and directions "
                "defined by formulae",
            "code table 4.0=102 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for wave 2D spectra "
                "with frequencies and directions defined by formulae",
            "code table 4.0=103 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for waves selected by period range",
            "code table 4.0=104 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for waves selected "
                "by period range",
            "code table 4.0=105 Anomalies, significance and other derived products from an "
                "analysis or forecast in relation to a reference period at a horizontal level or "
                "in a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=106 Anomalies, significance and other derived products from an "
                "individual ensemble forecast, control and perturbed in relation to a reference "
                "period at a horizontal level or in a horizontal layer in a continuous or "
                "non-continuous time interval",
            "code table 4.0=107 Anomalies, significance and other derived products from "
                "derived forecasts based on all ensemble members in relation to a reference "
                "period at a horizontal level or in a horizontal layer in a continuous or "
                "non-continuous time interval",
            "code table 4.0=108 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for generic optical products",
            "code table 4.0=109 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for generic optical "
                "products",
            "code table 4.0=110 Average, accumulation, extreme values or other statistically "
                "processed values at a horizontal level or in a horizontal layer in a continuous "
                "or non-continuous time interval for generic optical products",
            "code table 4.0=111 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer, in a continuous or non-continuous "
                "interval for generic optical products",
            "code table 4.0=112 Anomalies, significance and other derived products as "
                "probability forecasts in relation to a reference period at a horizontal level or "
                "in a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=113 Generalized tiles at a horizontal level or horizontal layer "
                "at a point in time",
            "code table 4.0=114 Average, accumulation, and/or extreme values or other "
                "statistically processed values on generalized tiles at a horizontal level or in "
                "a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=115 Individual ensemble forecast, control and perturbed on "
                "generalized tiles at a horizontal level or in a horizontal layer at a point in "
                "time",
            "code table 4.0=116 Individual ensemble forecast, control and perturbed on "
                "generalized tiles at a horizontal level or in a horizontal layer in a continuous "
                "or non-continuous time interval",
            "code table 4.0=117 Individual large ensemble forecast, control and perturbed, at "
                "a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=118 Individual large ensemble forecast, control and perturbed, at "
                "a horizontal level or in a horizontal layer, in a continuous or non-continuous "
                "interval",
            "code table 4.0=119 Probability forecasts from large ensembles at a horizontal "
                "level or in a horizontal layer at a point in time",
            "code table 4.0=120 Probability forecasts from large ensembles at a horizontal "
                "level or in a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=121 Probability forecasts from large ensembles with "
                "spatiotemporal processing based on focal (moving window) statistics at a "
                "horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=122 Probability forecasts from large ensembles with "
                "spatiotemporal processing based on focal (moving window) statistics at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval",
            "code table 4.0=123 Probability forecasts from large ensembles with "
                "spatiotemporal processing based on focal (moving window) statistics in relation "
                "to a reference period at a horizontal level or in a horizontal layer in a "
                "continuous or non-continuous time interval",
            "code table 4.0=124 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for radionuclides",
            "code table 4.0=125 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for radionuclides",
            "code table 4.0=126 Average, accumulation, and/or extreme values or other "
                "statistically processed values at a horizontal level or in a horizontal layer in "
                "a continuous or non-continuous time interval for radionuclides",
            "code table 4.0=127 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for radionuclides",
            "code table 4.0=128 Anomalies significance and other derived products from an "
                "analysis or forecast in relation to a reference period at a horizontal level or "
                "in a horizontal layer at a point in time",
            "code table 4.0=129 Anomalies significance and other derived products from an "
                "individual ensemble forecast, control and perturbed in relation to a reference "
                "period at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=130 Anomalies significance and other derived products from "
                "derived forecasts based on all ensemble members in relation to a reference "
                "period at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=131 Anomalies significance and other derived products as "
                "probability forecasts in relation to a reference period at a horizontal level or "
                "in a horizontal layer at a point in time",
            "code table 4.0=132 Quantile forecasts of anomalies, significance and other "
                "derived products in relation to a reference period at a horizontal level or in a "
                "horizontal layer at a point in time",
            "code table 4.0=133 Post-processed quantile forecasts of anomalies, significance "
                "and other derived products in relation to a reference period at a horizontal "
                "level or in a horizontal layer at a point in time",
            "code table 4.0=134 Quantile forecasts of anomalies, significance and other "
                "derived products in relation to a reference period at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=135 Post-processed quantile forecasts of anomalies, significance "
                "and other derived products in relation to a reference period at a horizontal "
                "level or in a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=136 Probability forecasts of anomalies, significance and other "
                "derived products in relation to a reference period with spatiotemporal "
                "processing based on focal (moving window) statistics in relation to a reference "
                "period at a horizontal level or in at a point in time",
            "code table 4.0=137 Derived reforecast based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=138 Derived reforecast based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval",
            "code table 4.0=139 Reforecast at a horizontal level or in a horizontal layer at "
                "a point in time for waves selected by period range",
            "code table 4.0=140 Individual ensemble reforecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for waves selected "
                "by period range",
            "code table 4.0=141 Reforecast at a horizontal level or in a horizontal layer at "
                "a point in time for wave 2D spectra with explicit list of frequencies and "
                "directions",
            "code table 4.0=142 Individual ensemble reforecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for wave 2D spectra "
                "with explicit list of frequencies and directions",
            "code table 4.0=143 Random fields used in an ensemble forecast, at a horizontal "
                "level or in a horizontal layer at a point in time",
            "code table 4.0=144 Analysis or forecast at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for waves selected by "
                "period range",
            "code table 4.0=145 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for waves selected by period range",
            "code table 4.0=146 Verification scores for analysis or forecast at a horizontal "
                "level or in a horizontal layer at a point in time ",
            "code table 4.0=147 Verification scores for average, accumulation, and/or extreme "
                "values or other statistically processed values at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=148 Verification scores for individual ensemble forecast, control "
                "and perturbed, at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=149 Verification scores for individual ensemble forecast, control "
                "and perturbed, at a horizontal level or in a horizontal layer in a continuous or "
                "non-continuous time interval",
            "code table 4.0=150 Verification scores for derived forecast based on all "
                "ensemble members at a horizontal level or in a horizontal layer at a point in "
                "time",
            "code table 4.0=151 Verification scores for derived forecasts based on all "
                "ensemble members at a horizontal level or in a horizontal layer in a continuous "
                "or non-continuous time interval",
            "code table 4.0=152 Individual large ensemble reforecast, control and perturbed, "
                "at a horizontal level or in a horizontal layer at a point in time for "
                "atmospheric chemical constituents",
            "code table 4.0=153 Individual large ensemble reforecast, control and perturbed, "
                "at a horizontal level or in a horizontal layer in a continuous or non-continuous "
                "time interval for atmospheric chemical constituents",
            "code table 4.0=154 Individual large ensemble reforecast, control and perturbed, "
                "at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=155 Individual large ensemble reforecast, control and perturbed, "
                "at a horizontal level or in a horizontal layer in a continuous or non-continuous "
                "time interval",
            "code table 4.0=156 Average, accumulation, extreme values or other statistically "
                "processed values at a horizontal layer in a continuous or non-continuous time "
                "interval for optical properties of aerosol",
            "code table 4.0=157 Individual ensemble forecast",
            "code table 4.0=158 Average, accumulation, extreme values or other statistically "
                "processed values at a continuous or non-continuous time interval for optical "
                "properties of aerosol with source or sink",
            "code table 4.0=159 Individual ensemble forecast",
            "code table 4.0=160 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for waves selected "
                "by period range",
            "code table 4.0=161 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for waves selected by period range",
            "code table 4.0=162 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for waves selected by period range",
            "code table 4.0=163 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for waves "
                "selected by period range",
            "code table 4.0=164 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for waves selected by period range",
            "code table 4.0=165 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for waves selected by "
                "period range",
            "code table 4.0=166 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for atmospheric "
                "chemical constituents",
            "code table 4.0=167 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for atmospheric chemical constituents",
            "code table 4.0=168 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for aerosol",
            "code table 4.0=169 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for optical "
                "properties of aerosol",
            "code table 4.0=170 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for atmospheric "
                "chemical constituents with source or sink",
            "code table 4.0=171 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for atmospheric chemical constituents with source or sink",
            "code table 4.0=172 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for optical "
                "properties of aerosol with source or sink",
            "code table 4.0=173 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for aerosol with source or sink",
            "code table 4.0=174 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for aerosol",
            "code table 4.0=175 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for optical properties of aerosol",
            "code table 4.0=176 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval for optical properties of aerosol with source or sink",
            "code table 4.0=177 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for atmospheric chemical constituents",
            "code table 4.0=178 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for atmospheric chemical "
                "constituents",
            "code table 4.0=179 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for aerosol",
            "code table 4.0=180 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for optical properties of aerosol",
            "code table 4.0=181 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for atmospheric chemical constituents with source or "
                "sink",
            "code table 4.0=182 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for atmospheric chemical "
                "constituents with source or sink",
            "code table 4.0=183 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for optical properties of aerosol with source or sink",
            "code table 4.0=184 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for aerosol with source or "
                "sink",
            "code table 4.0=185 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for aerosol",
            "code table 4.0=186 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for optical properties of "
                "aerosol",
            "code table 4.0=187 Quantile forecasts at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for optical properties of "
                "aerosol with source or sink",
            "code table 4.0=188 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for atmospheric chemical constituents",
            "code table 4.0=189 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for atmospheric "
                "chemical constituents",
            "code table 4.0=190 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for aerosol",
            "code table 4.0=191 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for optical properties of aerosol",
            "code table 4.0=192 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for atmospheric chemical constituents with "
                "source or sink",
            "code table 4.0=193 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for atmospheric "
                "chemical constituents with source or sink",
            "code table 4.0=194 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for optical properties of aerosol with "
                "source or sink",
            "code table 4.0=195 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for aerosol "
                "with source or sink",
            "code table 4.0=196 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for aerosol",
            "code table 4.0=197 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for optical "
                "properties of aerosol",
            "code table 4.0=198 Probability forecasts at a horizontal level or in a "
                "horizontal layer in a continuous or non-continuous time interval for optical "
                "properties of aerosol with source or sink",
            "code table 4.0=199 Derived products of post-processed forecasts based on all "
                "ensemble members at a horizontal level or in a horizontal layer at a point in "
                "time",
            "code table 4.0=200 Derived products of post-processed forecasts based on all "
                "ensemble members at a horizontal level or in a horizontal layer  in a continuous "
                "or non-continuous time interval",
            "code table 4.0=201 Probability of post-processed forecast at a horizontal level "
                "or in a horizontal layer at a point in time",
            "code table 4.0=202 Probability of post-processed forecast at a horizontal level "
                "or in a horizontal layer in a continuous or non-continuous time interval",
            "code table 4.0=203 Satellite product with channel, bandwidth and polarization",
            "code table 4.0=204 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for simulated (synthetic) satellite data with channel, "
                "bandwidth and polarization",
            "code table 4.0=205 Individual ensemble forecast, control and perturbed at a "
                "horizontal level or in a horizontal layer at a point in time for simulated "
                "(synthetic) satellite data with channel, bandwidth and polarization",
            "code table 4.0=206 Individual ensemble forecast, control and perturbed at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous "
                "interval for simulated (synthetic) satellite data with channel, bandwidth and "
                "polarization",
            "code table 4.0=207 Satellite product with or without associated quality values "
                "with channel, bandwidth and polarization",
            "code table 4.0=208 Post-processing individual ensemble reforecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=209 Post-processing individual ensemble reforecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer, in a continuous or "
                "non-continuous time interval",
            "code table 4.0=210 Post-processing individual ensemble reforecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=211 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a point in time for "
                "atmospheric chemical constituents",
            "code table 4.0=212 Post-processing average, accumulation, extreme values or "
                "other statistically processed values at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for atmospheric chemical "
                "constituents",
            "code table 4.0=213 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer, in a continuous or "
                "non-continuous time interval for atmospheric chemical constituents",
            "code table 4.0=214 Post-processing analysis or forecast at a horizontal level or "
                "in a horizontal layer at a point in time for aerosol",
            "code table 4.0=215 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer at a point in time for "
                "aerosol",
            "code table 4.0=216 Post-processing average, accumulation, extreme values or "
                "other statistically processed values at a horizontal level or in a horizontal "
                "layer in a continuous or non-continuous time interval for aerosol",
            "code table 4.0=217 Post-processing individual ensemble forecast, control and "
                "perturbed, at a horizontal level or in a horizontal layer, in a continuous or "
                "non-continuous time interval for aerosol",
            "code table 4.0=218 Post-processing derived forecasts based on all ensemble "
                "members at a horizontal level or in a horizontal layer at a point in time for "
                "atmospheric chemical constituents",
            "code table 4.0=219 Post-processing derived forecasts based on all ensemble "
                "members at a horizontal level or in a horizontal layer in a continuous or "
                "non-continuous time interval for atmospheric chemical constituents",
            "code table 4.0=220 Post-processing derived forecasts based on all ensemble "
                "members at a horizontal level or in a horizontal layer at a point in time for "
                "aerosol",
            "code table 4.0=221 Post-processing derived forecasts based on all ensemble "
                "members at a horizontal level or in a horizontal layer in a continuous or "
                "non-continuous time interval for aerosol",
            "code table 4.0=222 Individual ensemble forecast, control and perturbed with "
                "spatiotemporal processing based on focal (moving window) statistics at a "
                "horizontal level or in a horizontal layer at a point in time",
            "code table 4.0=223 Individual ensemble forecast, control and perturbed with "
                "spatiotemporal processing based on focal (moving window) statistics at a "
                "horizontal level or in a horizontal layer in a continuous or non-continuous time "
                "interval",
            "code table 4.0=224 Analysis or forecast at a horizontal level or in a horizontal "
                "layer at a point in time for aerosol with source or sink",
            "code table 4.0=225 Individual ensemble forecast, control and perturbed, at a "
                "horizontal level or in a horizontal layer at a point in time for aerosol with "
                "source or sink",
            "code table 4.0=226 Derived forecasts based on all ensemble members at a "
                "horizontal level or in a horizontal layer at a point in time for aerosol with "
                "source or sink",
            "code table 4.0=227 Quantile forecasts at a horizontal level or in a horizontal "
                "layer at a point in time for aerosol with source or sink",
            "code table 4.0=228 Probability forecasts at a horizontal level or in a "
                "horizontal layer at a point in time for aerosol with source or sink",
            "code table 4.0=254 CCITT IA5 character string",
            "code table 4.0=1000 Cross-section of analysis and forecast at a point in time",
            "code table 4.0=1001 Cross-section of averaged or otherwise statistically "
                "processed analysis or forecast over a range of time",
            "code table 4.0=1002 Cross-section of analysis and forecast, averaged or "
                "otherwise statistically processed over latitude or longitude",
            "code table 4.0=1100 Hovmoller-type grid with no averaging or other statistical "
                "processing",
            "code table 4.0=1101 Hovmoller-type grid with averaging or other statistical "
                "processing",
            "code table 4.0=65535 Missing",
            "code table 4.0=52",
            "code table 4.0=50000", 
            "code table 4.0=50002",
            "code table 4.0=50008",
            "code table 4.0=50009",
            "code table 4.0=50010",
            "code table 4.0=50011",
            "code table 4.0=50012",
            "code table 4.0=50020",
            "code table 4.0=51020",
            "code table 4.0=51021",
            "code table 4.0=51022",
            "code table 4.0=52020",
            "code table 4.0=51122",
            "code table 4.0=51123",
            "code table 4.0=16"
        };

        for (int i = 0; i < NUM_4_0_TOTAL+1; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            f_code_table_4_0(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_1()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;
        sec4[9] = val;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt <= 15 || pdt == 20 || (pdt >= 30 && pdt <= 35) || (pdt >= 40 && pdt <= 49) 
                    || pdt == 51 || (pdt >= 53 && pdt <= 63) || pdt == 67 || pdt == 68 || 
                    (pdt >= 70 && pdt <= 74) || pdt == 91 || pdt == 254 || (pdt >= 1000 && pdt <= 1002) || 
                    pdt == 1100 || pdt == 1101) {
                exp_ret[i] = 1;
            } else {
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0. */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_1(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center == 0." 
                        " Expected %d, but got %d.\n", values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }


        /* Testing each PDT number with the center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;

        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            exp_ret[i] = 1;
        }

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_1(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center == %d (JMA1)." 
                        " Expected %d, but got %d.\n", values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }
        
        /* Testing each PDT number with the center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_1(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center == %d (JMA2)." 
                        " Expected %d, but got %d.\n", values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_1()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_1(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_1(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and a valid PDT number.  */
        sec4[7] = 0;
        sec4[8] = 0;
        sec4[9] = 2;
        const char *exp_inv_out = "code table 4.1=2";

        f_code_table_4_1(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                    exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_2()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;
        sec4[10] = val;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt <= 15 || pdt == 20 || (pdt >= 30 && pdt <= 35) || (pdt >= 40 && pdt <= 49) || 
                    pdt == 51 || (pdt >= 53 && pdt <= 63) || pdt == 67 || pdt == 68 || 
                    (pdt >= 70 && pdt <= 74) || pdt == 91 || pdt == 254 || (pdt >= 1000 && pdt <= 1002) 
                    || pdt == 1100 || pdt == 1101) {
                exp_ret[i] = 1;
            } else {
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0. */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_2(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center == 0." 
                        " Expected %d, but got %d.\n", values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }


        /* Testing each PDT number with the center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;

        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            exp_ret[i] = 1;
        }

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_2(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center == %d (JMA1)." 
                        " Expected %d, but got %d.\n", values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }
        
        /* Testing each PDT number with the center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_2(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center == %d (JMA2)." 
                        " Expected %d, but got %d.\n", values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_2()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_2(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_2(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and a valid PDT number.  */
        sec4[7] = 0;
        sec4[8] = 0;
        sec4[10] = 2;
        const char *exp_inv_out = "code table 4.2=2";

        f_code_table_4_2(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                    exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_3()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        sec4[12] = 3;  /* PDT 53 & 54 */
        sec4[19] = 1;  /* PDT 57, 58, 67, & 68 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt <= 35 || pdt == 47 || pdt == 60 || pdt == 61 || (pdt >= 1000 && pdt <= 1002) 
                    || pdt == 1100 || pdt == 1101) {
                exp_loc[i] = 11;
                exp_ret[i] = val;
            } else if ((pdt >= 40 && pdt <= 43) || pdt == 52) {
                exp_loc[i] = 13;
                exp_ret[i] = val;
            } else if ((pdt >= 44 && pdt <= 46)) {
                exp_loc[i] = 24;
                exp_ret[i] = val;
            } else if (pdt == 48 || pdt == 49) {
                exp_loc[i] = 35;
                exp_ret[i] = val;
            } else if (pdt == 53 || pdt == 54) {
                exp_loc[i] = 15 + 2 * sec4[12];
                exp_ret[i] = val;
            } else if (pdt == 56 || pdt == 59 || pdt == 62 || pdt == 63) {
                exp_loc[i] = 17;
                exp_ret[i] = val;
            } else if (pdt == 57 || pdt == 58 || pdt == 67 || pdt == 68) {
                exp_loc[i] = 20 + 5*sec4[19];
                exp_ret[i] = val;
            } else if ((pdt >= 70 && pdt <= 73)) {
                exp_loc[i] = 16;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0 */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_3(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_3(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = 0. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            exp_loc[i] = 11;
            exp_ret[i] = val;
        }      

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_3(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_3(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA1). Expected %d, but got %d.", 
                        values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_3(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_3(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA2). Expected %d, but got %d.", 
                        values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
  
        
        /* Testing the np == 255 case case for templates 57, 58, 67, and 68*/
        unsigned int test_np255_pdts[4] = { 57, 58, 67, 68 };

        int np = sec4[19];
        sec4[20 + 5*np] = 0;
        sec4[20] = val; 
        sec4[19] = 255;
        sec1[5] = 0;
        sec1[6] = 0;

        for (int i = 0; i < 4; i++) {
            sec4[7] = (test_np255_pdts[i] >> 8) & 0xff;
            sec4[8] = test_np255_pdts[i] & 0xff;
            ret = code_table_4_3(sec);
            if (ret != val) {
                printf("Test failed for pdt = %u and np = 255. Expected %d, but got %d.", 
                        test_np255_pdts[i], val, ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_3()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_3(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and center = 0. */
        mode = 0;
        const char *exp_inv_out_1[NUM_4_3+1] = {
            "code table 4.3=0 anl",
            "code table 4.3=1 init",
            "code table 4.3=2 fcst",
            "code table 4.3=3 bias-corr fcst",
            "code table 4.3=4 ens fcst",
            "code table 4.3=5 prob fcst",
            "code table 4.3=6 fcst err",
            "code table 4.3=7 anl err",
            "code table 4.3=8 obs",
            "code table 4.3=9 clim",
            "code table 4.3=10 prob wt fcst",
            "code table 4.3=11 bias-corr ens fcst",
            "code table 4.3=12 post-proc anl",
            "code table 4.3=13 post-proc fcst",
            "code table 4.3=14 nowcast",
            "code table 4.3=15 hindcast",
            "code table 4.3=16 physical retrieval",
            "code table 4.3=17 regression analysis",
            "code table 4.3=18 difference between two forecasts",
            "code table 4.3=19 first guess",
            "code table 4.3=20 analysis increment",
            "code table 4.3=21 initialization increment for analysis",
            "code table 4.3=22 blended forecast",
            "code table 4.3=23 anomaly",
            "code table 4.3=192",
            "code table 4.3=193",
            "code table 4.3=194",
            "code table 4.3=195",
            "code table 4.3=196",
            "code table 4.3=197",
            "code table 4.3=198",
            "code table 4.3=199",
            "code table 4.3=255 missing",
            "code table 4.3=24"
        };

        for (int i = 0; i < NUM_4_3+1; i++) {
            sec4[11] = values_4_3[i];
            f_code_table_4_3(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0 and center = 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

        /* Testing with mode >= 0 and center = NCEP. */
        mode = 0;
        sec1[5] = (NCEP >> 8) & 0xff;
        sec1[6] = NCEP & 0xff;
        const char *exp_inv_out_2[NUM_4_3+1] = {
            "code table 4.3=0 anl",
            "code table 4.3=1 init",
            "code table 4.3=2 fcst",
            "code table 4.3=3 bias-corr fcst",
            "code table 4.3=4 ens fcst",
            "code table 4.3=5 prob fcst",
            "code table 4.3=6 fcst err",
            "code table 4.3=7 anl err",
            "code table 4.3=8 obs",
            "code table 4.3=9 clim",
            "code table 4.3=10 prob wt fcst",
            "code table 4.3=11 bias-corr ens fcst",
            "code table 4.3=12 post-proc anl",
            "code table 4.3=13 post-proc fcst",
            "code table 4.3=14 nowcast",
            "code table 4.3=15 hindcast",
            "code table 4.3=16 physical retrieval",
            "code table 4.3=17 regression analysis",
            "code table 4.3=18 difference between two forecasts",
            "code table 4.3=19 first guess",
            "code table 4.3=20 analysis increment",
            "code table 4.3=21 initialization increment for analysis",
            "code table 4.3=22 blended forecast",
            "code table 4.3=23 anomaly",
            "code table 4.3=192 fcst confidence",
            "code table 4.3=193 probability-matched mean",
            "code table 4.3=194 neighborhood probability",
            "code table 4.3=195 bias-corrected and downscaled ensemble forecast",
            "code table 4.3=196 perturbed analysis for ensemble initialization",
            "code table 4.3=197 ensemble agreement scale probability",
            "code table 4.3=198 post-processed deterministic-expert-weighted forecast",
            "code table 4.3=199 ens fcst based on counting",
            "code table 4.3=255 missing",
            "code table 4.3=24"
        };

        for (int i = 0; i < NUM_4_3+1; i++) {
            sec4[11] = values_4_3[i];
            f_code_table_4_3(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_2[i]) != 0) {
                printf("Test failed for mode >= 0 and center = %d (NCEP). Expected \"%s\", but got \"%s\".\n", 
                        NCEP, exp_inv_out_2[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_4()...\n"); 
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 2;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];   
        
        sec[1] = sec1;
        sec[4] = sec4;

        sec4[12] = 3;  /* PDT 53 & 54 */
        sec4[19] = 1;  /* PDT 57, 58, 67, & 68 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt <= 15 || (pdt >= 32 && pdt <= 34) || pdt == 51 || pdt == 60 || pdt == 61 || 
                    pdt == 91 || (pdt >= 1000 && pdt <= 1002) ) {
                exp_loc[i] = 17;
                exp_ret[i] = val;
            } else if ((pdt >= 40 && pdt <= 43)) {
                exp_loc[i] = 19;
                exp_ret[i] = val;
            } else if ((pdt >= 44 && pdt <= 47)) {
                exp_loc[i] = 30;
                exp_ret[i] = val;
            } else if (pdt == 48 || pdt == 49) {
                exp_loc[i] = 41;
                exp_ret[i] = val;
            } else if (pdt == 52) {
                exp_loc[i] = 20;
                exp_ret[i] = val;
            } else if (pdt == 53 || pdt == 54) {
                exp_loc[i] = 21 + 2 * sec4[12];
                exp_ret[i] = val;
            } else if (pdt == 55 || pdt == 56 || pdt == 59 || pdt == 62 || pdt == 63) {
                exp_loc[i] = 23;
                exp_ret[i] = val;
            } else if (pdt == 57 || pdt == 58 || pdt == 67 || pdt == 68) {
                exp_loc[i] = 26 + 5*sec4[19];
                exp_ret[i] = val;
            } else if ((pdt >= 70 && pdt <= 73)) {
                exp_loc[i] = 22;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0 */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_4(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_4(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = 0. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 50000 || (pdt >= 50008 && pdt <= 50012)) {
                exp_loc[i] = 17;
                exp_ret[i] = val;
            } else if (pdt == 50020) {
                exp_loc[i] = 29;
                exp_ret[i] = val;
            }
        }      

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_4(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_4(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA1). Expected %d, but got %d.", 
                        values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_4(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_4(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA2). Expected %d, but got %d.", 
                        values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing the np == 255 case case for templates 57, 58, 67, and 68*/
        unsigned int test_np255_pdts[4] = { 57, 58, 67, 68 };

        int np = sec4[19];
        sec4[26 + 5*np] = 0;
        sec4[26] = val; 
        sec4[19] = 255;
        sec1[5] = 0;
        sec1[6] = 0;

        for (int i = 0; i < 4; i++) {
            sec4[7] = (test_np255_pdts[i] >> 8) & 0xff;
            sec4[8] = test_np255_pdts[i] & 0xff;
            ret = code_table_4_4(sec);
            if (ret != val) {
                printf("Test failed for pdt = %u and np = 255. Expected %d, but got %d.", 
                        test_np255_pdts[i], val, ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_4()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_3(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        const char *exp_inv_out[NUM_4_4+1] = {
            "code table 4.4=0 (Minute)",
            "code table 4.4=1 (Hour)",
            "code table 4.4=2 (Day)",
            "code table 4.4=3 (Month)",
            "code table 4.4=4 (Year)",
            "code table 4.4=5 (Decade (10 years))",
            "code table 4.4=6 (Normal (30 years))",
            "code table 4.4=7 (Century (100 years))",
            "code table 4.4=10 (3 hours)",
            "code table 4.4=11 (6 hours)",
            "code table 4.4=12 (12 hours)",
            "code table 4.4=13 (Second)",
            "code table 4.4=255 (Missing)",
            "code table 4.4=14"
        };

        for (int i = 0; i < NUM_4_4+1; i++) {
            sec4[17] = values_4_4[i];
            f_code_table_4_4(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_4_not_used()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret;
        int exp_ret[NUM_4_0_TOTAL] = {0};

        exp_ret[16] = 1;
        exp_ret[17] = 1;
        exp_ret[18] = 1;
        
        sec[1] = sec1;
        sec[4] = sec4;
        sec4[9] = val;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;

            ret = code_table_4_4_not_used(sec);

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", values_4_0[i], ret, exp_ret[i]);
                return 1;
            }

        }
    }
    printf("Testing code_table_4_5a()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        sec4[12] = 3;  /* PDT 53 & 54 */
        sec4[19] = 1;  /* PDT 57, 58, 67, & 68 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt <= 15 || pdt == 51 || pdt == 60 || pdt == 61 || pdt == 91 ||pdt == 1100 || pdt == 1101) {
                exp_loc[i] = 22;
                exp_ret[i] = val;
            } else if ((pdt >= 40 && pdt <= 43)) {
                exp_loc[i] = 24;
                exp_ret[i] = val;
            } else if (pdt == 44) {
                exp_loc[i] = 33;
                exp_ret[i] = val;
            } else if ((pdt >= 45 && pdt <= 47)) {
                exp_loc[i] = 35;
                exp_ret[i] = val;
            } else if (pdt == 48 || pdt == 49) {
                exp_loc[i] = 46;
                exp_ret[i] = val;
            } else if (pdt == 52) {
                exp_loc[i] = 25;
                exp_ret[i] = val;
            } else if (pdt == 53 || pdt == 54) {
                exp_loc[i] = 26 + 2 * sec4[12];
                exp_ret[i] = val;
            } else if (pdt == 55 || pdt == 56 || pdt == 59 || pdt == 62 || pdt == 63) {
                exp_loc[i] = 28;
                exp_ret[i] = val;
            } else if (pdt == 57 || pdt == 58 || pdt == 67 || pdt == 68) {
                exp_loc[i] = 31 + 5*sec4[19];
                exp_ret[i] = val;
            } else if ((pdt >= 70 && pdt <= 73)) {
                exp_loc[i] = 27;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0 */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_5a(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_5a(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = 0. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 50000 || (pdt >= 50008 && pdt <= 50012)) {
                exp_loc[i] = 22;
                exp_ret[i] = val;
            }
        }      

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_5a(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_5a(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA1). Expected %d, but got %d.", 
                        values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_5a(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_5a(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA2). Expected %d, but got %d.", 
                        values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
  
        
        /* Testing the np == 255 case case for templates 57, 58, 67, and 68*/
        unsigned int test_np255_pdts[4] = { 57, 58, 67, 68 };

        int np = sec4[19];
        sec4[31 + 5*np] = 0;
        sec4[31] = val; 
        sec4[19] = 255;
        sec1[5] = 0;
        sec1[6] = 0;

        for (int i = 0; i < 4; i++) {
            sec4[7] = (test_np255_pdts[i] >> 8) & 0xff;
            sec4[8] = test_np255_pdts[i] & 0xff;
            ret = code_table_4_5a(sec);
            if (ret != val) {
                printf("Test failed for pdt = %u and np = 255. Expected %d, but got %d.", 
                        test_np255_pdts[i], val, ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_5a()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        sec4[22] = 1;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_5a(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_5a(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and a valid PDT number.  */
        sec4[7] = 0;
        sec4[8] = 0;
        const char *exp_inv_out = "code table 4.5a=1";

        f_code_table_4_5a(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                    exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_5b()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        sec4[12] = 3;  /* PDT 53 & 54 */
        sec4[19] = 1;  /* PDT 57, 58, 67, & 68 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt <= 15 || pdt == 51 || pdt == 60 || pdt == 61 || pdt == 91 ||pdt == 1100 || pdt == 1101) {
                exp_loc[i] = 28;
                exp_ret[i] = val;
            } else if ((pdt >= 40 && pdt <= 43)) {
                exp_loc[i] = 30;
                exp_ret[i] = val;
            } else if (pdt == 44) {
                exp_loc[i] = 39;
                exp_ret[i] = val;
            } else if ((pdt >= 45 && pdt <= 47)) {
                exp_loc[i] = 41;
                exp_ret[i] = val;
            } else if (pdt == 48 || pdt == 49) {
                exp_loc[i] = 52;
                exp_ret[i] = val;
            } else if (pdt == 53 || pdt == 54) {
                exp_loc[i] = 32 + 2 * sec4[12];
                exp_ret[i] = val;
            } else if (pdt == 55 || pdt == 56 || pdt == 59 || pdt == 62 || pdt == 63) {
                exp_loc[i] = 34;
                exp_ret[i] = val;
            } else if (pdt == 57 || pdt == 58 || pdt == 67 || pdt == 68) {
                exp_loc[i] = 37 + 5*sec4[19];
                exp_ret[i] = val;
            } else if ((pdt >= 70 && pdt <= 73)) {
                exp_loc[i] = 33;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0 */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_5b(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_5b(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = 0. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 50000 || (pdt >= 50008 && pdt <= 50012)) {
                exp_loc[i] = 28;
                exp_ret[i] = val;
            }
        }      

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_5b(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_5b(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA1). Expected %d, but got %d.", 
                        values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_5b(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_5b(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA2). Expected %d, but got %d.", 
                        values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
  
        
        /* Testing the np == 255 case case for templates 57, 58, 67, and 68*/
        unsigned int test_np255_pdts[4] = { 57, 58, 67, 68 };

        int np = sec4[19];
        sec4[37 + 5*np] = 0;
        sec4[37] = val; 
        sec4[19] = 255;
        sec1[5] = 0;
        sec1[6] = 0;

        for (int i = 0; i < 4; i++) {
            sec4[7] = (test_np255_pdts[i] >> 8) & 0xff;
            sec4[8] = test_np255_pdts[i] & 0xff;
            ret = code_table_4_5b(sec);
            if (ret != val) {
                printf("Test failed for pdt = %u and np = 255. Expected %d, but got %d.", 
                        test_np255_pdts[i], val, ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_5b()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        sec4[28] = 1;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_5b(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_5b(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and a valid PDT number.  */
        sec4[7] = 0;
        sec4[8] = 0;
        const char *exp_inv_out = "code table 4.5b=1";

        f_code_table_4_5b(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                    exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_6()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];

        sec[4] = sec4;

        sec[4][19] = 2; /* PDT 58 & 68 */
        sec4[22] = 1;  /* PDT 33 & 34 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 1 || pdt == 11 || pdt == 60 || pdt == 61) {
                exp_loc[i] = 34;
                exp_ret[i] = val;
            } else if (pdt == 41 || pdt == 43) {
                exp_loc[i] = 36;
                exp_ret[i] = val;
            } else if (pdt == 33 || pdt == 34) {
                exp_loc[i] = 23 + 11*sec4[22];
                exp_ret[i] = val;
            } else if (pdt == 49) {
                exp_loc[i] = 58;
                exp_ret[i] = val;
            } else if (pdt == 58 || pdt == 68) {
                exp_loc[i] = 43 + 5*sec4[19];
                exp_ret[i] = val;
            } else if (pdt == 59 || pdt == 63) {
                exp_loc[i] = 40;
                exp_ret[i] = val;
            } else if (pdt == 71 || pdt == 73) {
                exp_loc[i] = 39;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_6(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_6(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_6()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        sec4[34] = 1;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_6(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_6(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and a valid PDT number.  */
        sec4[7] = 0;
        sec4[8] = 11;
        const char *exp_inv_out = "code table 4.6=1";

        f_code_table_4_6(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                    exp_inv_out, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_7()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];

        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if ((pdt >= 2 && pdt <= 4) || (pdt >= 12 && pdt <= 14)) {
                exp_loc[i] = 34;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_7(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_7(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_7()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_7(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and an invalid PDT (PDT == 0). Should do nothing. */
        mode = 0;
        f_code_table_4_7(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and center = 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 2;
        const char *exp_inv_out_1[NUM_4_7+1] = {
            "code table 4.7=0 Unweighted mean of all members",
            "code table 4.7=1 Weighted mean of all members",
            "code table 4.7=2 Standard deviation with respect to cluster mean",
            "code table 4.7=3 Standard deviation with respect to cluster mean, normalized",
            "code table 4.7=4 Spread of all members",
            "code table 4.7=5 Large anomaly index of all members",
            "code table 4.7=6 Unweighted mean of the cluster members",
            "code table 4.7=7 Interquartile range (range between the 25th and 75th quantile)",
            "code table 4.7=8 Minimum of all ensemble members",
            "code table 4.7=9 Maximum of all ensemble members",
            "code table 4.7=19",
            "code table 4.7=11 Median of all ensemble members",
            "code table 4.7=12 Index based on all ensemble members",
            "code table 4.7=192",
            "code table 4.7=193",
            "code table 4.7=194",
            "code table 4.7=195",
            "code table 4.7=196",
            "code table 4.7=197",
            "code table 4.7=198",
            "code table 4.7=199",
            "code table 4.7=200",
            "code table 4.7=201",
            "code table 4.7=202",
            "code table 4.7=203",
            "code table 4.7=204",
            "code table 4.7=255 Missing",
            "code table 4.7=13"
        };

        for (int i = 0; i < NUM_4_7+1; i++) {
            sec4[34] = values_4_7[i];
            f_code_table_4_7(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0 and center = 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

        /* Testing with mode >= 0 and center = NCEP. */
        mode = 0;
        sec1[5] = (NCEP >> 8) & 0xff;
        sec1[6] = NCEP & 0xff;
        const char *exp_inv_out_2[NUM_4_7+1] = {
            "code table 4.7=0 Unweighted mean of all members",
            "code table 4.7=1 Weighted mean of all members",
            "code table 4.7=2 Standard deviation with respect to cluster mean",
            "code table 4.7=3 Standard deviation with respect to cluster mean, normalized",
            "code table 4.7=4 Spread of all members",
            "code table 4.7=5 Large anomaly index of all members",
            "code table 4.7=6 Unweighted mean of the cluster members",
            "code table 4.7=7 Interquartile range (range between the 25th and 75th quantile)",
            "code table 4.7=8 Minimum of all ensemble members",
            "code table 4.7=9 Maximum of all ensemble members",
            "code table 4.7=19",
            "code table 4.7=11 Median of all ensemble members",
            "code table 4.7=12 Index based on all ensemble members",
            "code table 4.7=192 Unweighted Mode of All Members",
            "code table 4.7=193 Percentile value (10%) of All Members",
            "code table 4.7=194 Percentile value (50%) of All Members",
            "code table 4.7=195 Percentile value (90%) of All Members",
            "code table 4.7=196 Statistically decided weights for each ensemble member",
            "code table 4.7=197 Climate Percentile (percentile values from climate distribution)",
            "code table 4.7=198 Deviation of Ensemble Mean from Daily Climatology",
            "code table 4.7=199 Extreme Forecast Index",
            "code table 4.7=200 Equally Weighted Mean",
            "code table 4.7=201 Percentile value (5%) of All Members",
            "code table 4.7=202 Percentile value (25%) of All Members",
            "code table 4.7=203 Percentile value (75%) of All Members",
            "code table 4.7=204 Percentile value (95%) of All Members",
            "code table 4.7=255 Missing",
            "code table 4.7=13"
        };

        for (int i = 0; i < NUM_4_7+1; i++) {
            sec4[34] = values_4_7[i];
            f_code_table_4_7(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_2[i]) != 0) {
                printf("Test failed for mode >= 0 and center = %d (NCEP). Expected \"%s\", but got \"%s\".\n", 
                        NCEP, exp_inv_out_2[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_8()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];

        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 3 || pdt == 4 || pdt == 13 || pdt == 14) {
                exp_loc[i] = 40;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number. */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_8(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_8(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_8()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_8(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and an invalid PDT (PDT == 0). Should do nothing. */
        mode = 0;
        f_code_table_4_8(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 3;
        const char *exp_inv_out_1[NUM_4_8+1] = {
            "code table 4.8=0 Anomaly correlation",
            "code table 4.8=1 Root mean square",
            "code table 4.8=255 Missing",
            "code table 4.8=2",
        };

        for (int i = 0; i < NUM_4_8+1; i++) {
            sec4[40] = values_4_8[i];
            f_code_table_4_8(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_9()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];

        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 5 || pdt == 9) {
                exp_loc[i] = 36;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_9(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_9(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_9()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_9(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and an invalid PDT (PDT == 0). Should do nothing. */
        mode = 0;
        f_code_table_4_9(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 5;
        const char *exp_inv_out_1[NUM_4_9+1] = {
            "code table 4.9=0 Probability of event below lower limit",
            "code table 4.9=1 Probability of event above upper limit",
            "code table 4.9=2 Probability of event between lower and upper limits "
                "(the range includes the lower limit but not the upper limit)",
            "code table 4.9=3 Probability of event above lower limit",
            "code table 4.9=4 Probability of event below upper limit",
            "code table 4.9=5 Probability of event equal to lower limit",
            "code table 4.9=6 Probability of event in above normal category",
            "code table 4.9=7 Probability of event in near normal category",
            "code table 4.9=8 Probability of event in below normal category",
            "code table 4.9=9 Probability based on counts of categorical boolean",
            "code table 4.9=10 Probability of event within the quantile of the "
                "probability distribution function",
            "code table 4.9=255 Missing",
            "code table 4.9=11"
        };

        for (int i = 0; i < NUM_4_9+1; i++) {
            sec4[36] = values_4_9[i];
            f_code_table_4_9(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_10()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        sec4[22] = 1;  /* PDT 34 */
        sec4[19] = 1;  /* PDT 67 & 68 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];

            if (pdt == 8) {
                exp_loc[i] = 46;
                exp_ret[i] = val;
            
            } else if (pdt == 9) {
                exp_loc[i] = 59;
                exp_ret[i] = val;
            } else if (pdt == 10) {
                exp_loc[i] = 47;
                exp_ret[i] = val;
            } else if (pdt == 11) {
                exp_loc[i] = 49;
                exp_ret[i] = val;
            } else if (pdt == 12 || pdt == 42) {
                exp_loc[i] = 48;
                exp_ret[i] = val;
            } else if (pdt == 13) {
                exp_loc[i] = 80;
                exp_ret[i] = val;
            } else if (pdt == 14) {
                exp_loc[i] = 76;
                exp_ret[i] = val;
            } else if (pdt == 15) {
                exp_loc[i] = 34;
                exp_ret[i] = val;
            } else if (pdt == 34) {
                exp_loc[i] = 38 + 11 * sec4[22];
                exp_ret[i] = val;
            } else if (pdt == 43) {
                exp_loc[i] = 51;
                exp_ret[i] = val;
            } else if (pdt == 67 || pdt == 68) {
                exp_loc[i] = 55 + 5 * sec4[19];
                exp_ret[i] = val;
            } else if (pdt == 1001) {
                exp_loc[i] = 26;
                exp_ret[i] = val;
            } else if (pdt == 1002) {
                exp_loc[i] = 24;
                exp_ret[i] = val;
            } else if (pdt == 1101) {
                exp_loc[i] = 38;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0 */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_10(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_10(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = 0. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 50011) {
                exp_loc[i] = 46;
                exp_ret[i] = val;
            }
        }      

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_10(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_10(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA1). Expected %d, but got %d.", 
                        values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_10(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_10(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA2). Expected %d, but got %d.", 
                        values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
  
    }
    printf("Testing f_code_table_4_10()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_10(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_10(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and center = 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 8; /* valid PDT */
        const char *exp_inv_out_1[NUM_4_10+1] = {
            "code table 4.10=0 ave",
            "code table 4.10=1 acc",
            "code table 4.10=2 max",
            "code table 4.10=3 min",
            "code table 4.10=4 last-first",
            "code table 4.10=5 RMS",
            "code table 4.10=6 StdDev",
            "code table 4.10=7 covar",
            "code table 4.10=8 first-last",
            "code table 4.10=9 ratio",
            "code table 4.10=19",
            "code table 4.10=11 summation",
            "code table 4.10=12 return period",
            "code table 4.10=13 median",
            "code table 4.10=100 severity",
            "code table 4.10=101 mode",
            "code table 4.10=102 index processing",
            "code table 4.10=192",
            "code table 4.10=193",
            "code table 4.10=194",
            "code table 4.10=195",
            "code table 4.10=196",
            "code table 4.10=197",
            "code table 4.10=198",
            "code table 4.10=199",
            "code table 4.10=200",
            "code table 4.10=201",
            "code table 4.10=202",
            "code table 4.10=203",
            "code table 4.10=204",
            "code table 4.10=205",
            "code table 4.10=206",
            "code table 4.10=207",
            "code table 4.10=208",
            "code table 4.10=209",
            "code table 4.10=255 missing",
            "code table 4.10=14"
        };

        for (int i = 0; i < NUM_4_10+1; i++) {
            sec4[46] = values_4_10[i];
            f_code_table_4_10(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0 and center = 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

        /* Testing with mode >= 0 and center = NCEP. */
        mode = 0;
        sec1[5] = (NCEP >> 8) & 0xff;
        sec1[6] = NCEP & 0xff;
        const char *exp_inv_out_2[NUM_4_10+1] = {
            "code table 4.10=0 ave",
            "code table 4.10=1 acc",
            "code table 4.10=2 max",
            "code table 4.10=3 min",
            "code table 4.10=4 last-first",
            "code table 4.10=5 RMS",
            "code table 4.10=6 StdDev",
            "code table 4.10=7 covar",
            "code table 4.10=8 first-last",
            "code table 4.10=9 ratio",
            "code table 4.10=19",
            "code table 4.10=11 summation",
            "code table 4.10=12 return period",
            "code table 4.10=13 median",
            "code table 4.10=100 severity",
            "code table 4.10=101 mode",
            "code table 4.10=102 index processing",
            "code table 4.10=192 climatological mean",
            "code table 4.10=193 average of forecasts",
            "code table 4.10=194 average of uninitialized analyses",
            "code table 4.10=195 average of forecast accumulations",
            "code table 4.10=196 average of cuccessive forecast accumulations",
            "code table 4.10=197 average of forecast averages",
            "code table 4.10=198 average of successive forecast averages",
            "code table 4.10=199 climatological average of analyses",
            "code table 4.10=200 climatological average of forecasts",
            "code table 4.10=201 climatological RMS",
            "code table 4.10=202 climatological StdDev of forecasts",
            "code table 4.10=203 climatological StdDev of analyses",
            "code table 4.10=204 average of forecast accumulations in 6h intervals",
            "code table 4.10=205 average of forecast averages in 6h intervals",
            "code table 4.10=206 average of forecast accumulations in 12h intervals",
            "code table 4.10=207 average of forecast averages in 12h intervals",
            "code table 4.10=208 variance",
            "code table 4.10=209 coefficient",
            "code table 4.10=255 missing",
            "code table 4.10=14"
        };

        for (int i = 0; i < NUM_4_10+1; i++) {
            sec4[46] = values_4_10[i];
            f_code_table_4_10(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_2[i]) != 0) {
                printf("Test failed for mode >= 0 and center = %d (NCEP). Expected \"%s\", but got \"%s\".\n", 
                        NCEP, exp_inv_out_2[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_11()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        sec4[22] = 1;  /* PDT 34 */

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];

            if (pdt == 8) {
                exp_loc[i] = 47;
                exp_ret[i] = val;  
            } else if (pdt == 9) {
                exp_loc[i] = 60;
                exp_ret[i] = val;
            } else if (pdt == 10) {
                exp_loc[i] = 48;
                exp_ret[i] = val;
            } else if (pdt == 11) {
                exp_loc[i] = 50;
                exp_ret[i] = val;
            } else if (pdt == 12 || pdt == 42) {
                exp_loc[i] = 49;
                exp_ret[i] = val;
            } else if (pdt == 13) {
                exp_loc[i] = 81;
                exp_ret[i] = val;
            } else if (pdt == 14) {
                exp_loc[i] = 77;
                exp_ret[i] = val;
            } else if (pdt == 34) {
                exp_loc[i] = 39 + 11 * sec4[22];
                exp_ret[i] = val;
            } else if (pdt == 43) {
                exp_loc[i] = 52;
                exp_ret[i] = val;
            } else if (pdt == 1001) {
                exp_loc[i] = 27;
                exp_ret[i] = val;
            } else if (pdt == 1101) {
                exp_loc[i] = 39;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number with center = 0 */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_11(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_11(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = 0. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
        for (int i = NUM_4_0+NUM_4_0_VALIDATION; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 50011) {
                exp_loc[i] = 47;
                exp_ret[i] = val;
            }
        }      

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_11(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_11(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA1). Expected %d, but got %d.", 
                        values_4_0[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each PDT number with center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_11(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_11(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u and center = %d (JMA2). Expected %d, but got %d.", 
                        values_4_0[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_11()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_11(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;
        
        f_code_table_4_11(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 8; /* valid PDT */

        const char *exp_inv_out_1[NUM_4_11+1] = {
            "code table 4.11=1 Successive times processed have same forecast time, "
                "start time of forecast is incremented",
            "code table 4.11=2 Successive times processed have same start time of forecast, "
                "forecast time is incremented",
            "code table 4.11=3 Successive times processed have start time of forecast "
                "incremented and forecast time decremented so that valid time remains constant",
            "code table 4.11=4 Successive times processed have start time of forecast "
                "decremented and forecast time incremented so that valid time remains constant",
            "code table 4.11=5 Floating subinterval of time between forecast time "
                "and end of overall time interval",
            "code table 4.11=255 Missing",
            "code table 4.11=6"
        };

        for (int i = 0; i < NUM_4_11+1; i++) {
            sec4[47] = values_4_11[i];
            f_code_table_4_11(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

    }
    printf("Testing f_code_table_4_11s()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_11s(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /** 
         * Testing with mode >= 0 and no index for n (number of time range specifications). 
         * Should also do nothing.
         */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;   /* Invalid PDT number in stat_proc_verf_time_location() */

        f_code_table_4_11s(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and no index for n (number of time range "
                        "specifications). Expected empty inv_out, but got \"%s\".\n", 
                        inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number for Code Table 4.11. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 91;       /* PDT has index for n, but no value for Code Table 4.11 */
        
        f_code_table_4_11s(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 8;    /* Valid PDT */
        sec4[41] = 2;   /* Value for n */
        sec4[59] = 1;   /* Value for the second type of time interval */

        const char *exp_inv_out_1[NUM_4_11+1] = {
            "code table 4.11=1,1",
            "code table 4.11=2,1",
            "code table 4.11=3,1",
            "code table 4.11=4,1",
            "code table 4.11=5,1",
            "code table 4.11=255,1",
            "code table 4.11=6,1"
        };

        for (int i = 0; i < NUM_4_11+1; i++) {
            sec4[47] = values_4_11[i];
            f_code_table_4_11s(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_15()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 15) {
                exp_loc[i] = 35;
                exp_ret[i] = val;  
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_15(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_15(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_15()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_15(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;
        
        f_code_table_4_15(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 15; /* valid PDT */

        const char *exp_inv_out_1[NUM_4_15+1] = {
            "code table 4.15=0 Data is calculated directly from the source grid with no interpolation",
            "code table 4.15=1 Bilinear interpolation using the 4 source grid grid-point values "
                "surrounding the nominal grid-point" ,
            "code table 4.15=2 Bicubic interpolation using the 4 source grid grid-point values "
                "surrounding the nominal grid-point" ,
            "code table 4.15=3 Using the value from the source grid grid-point which is nearest to "
                "the nominal grid-point" ,
            "code table 4.15=4 Budget interpolation using the 4 source grid grid-point values surrounding "
                "the nominal grid-point" ,
            "code table 4.15=5 Spectral interpolation using the 4 source grid grid-point values surrounding "
                "the nominal grid-point" ,
            "code table 4.15=6 Neighbor-budget interpolation using the 4 source grid grid-point values "
                "surrounding the nominal grid-point" ,
            "code table 4.15=255 Missing" ,
            "code table 4.15=7"
        };

        for (int i = 0; i < NUM_4_15+1; i++) {
            sec4[35] = values_4_15[i];
            f_code_table_4_15(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

    }
    printf("Testing code_table_4_16()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 35) {
                exp_loc[i] = 13;
                exp_ret[i] = val;  
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_16(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_16(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_16()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_16(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;
        
        f_code_table_4_16(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 35; /* valid PDT */

        const char *exp_inv_out_1[NUM_4_16+1] = {
            "code table 4.16=0 Confidence index",
            "code table 4.16=1 Quality indicator",
            "code table 4.16=2 Correlation of product with used calibration product",
            "code table 4.16=3 Standard deviation",
            "code table 4.16=4 Random error",
            "code table 4.16=5 Probability",
            "code table 4.16=255 Missing",    
            "code table 4.16=6",
        };

        for (int i = 0; i < NUM_4_16+1; i++) {
            sec4[13] = values_4_16[i];
            f_code_table_4_16(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

    }
    printf("Testing code_table_4_91()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 47) {
                exp_loc[i] = 14;
                exp_ret[i] = val;  
            } else if ((pdt >= 44 && pdt <= 49)) {
                exp_loc[i] = 13;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_91(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_91(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_91()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_91(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;
        
        f_code_table_4_91(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 49; /* valid PDT */

        const char *exp_inv_out_1[NUM_4_91+1] = {
            "code table 4.91=0 Smaller than first limit",
            "code table 4.91=1 Greater than second limit",
            "code table 4.91=2 Between first and second limit. The range includes the first "
                "limit but not the second limit",
            "code table 4.91=3 Greater than first limit",
            "code table 4.91=4 Smaller than second limit",
            "code table 4.91=5 Smaller or equal first limit",
            "code table 4.91=6 Greater or equal second limit",
            "code table 4.91=7 Between first and second. The range includes the first limit "
                "and the second limit",
            "code table 4.91=8 Greater or equal first limit",
            "code table 4.91=9 Smaller or equal second limit",
            "code table 4.91=10 Between first and second limit. The range includes the second "
                "limit but not the first limit",
            "code table 4.91=11 Equal to first limit",
            "code table 4.91=255 Missing",   
            "code table 4.91=12",
        };

        for (int i = 0; i < NUM_4_91+1; i++) {
            sec4[13] = values_4_91[i];
            f_code_table_4_91(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_91b()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 48 || pdt == 49) {
                exp_loc[i] = 24;
                exp_ret[i] = val;  
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_91b(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_91b(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_91b()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_91b(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;
        
        f_code_table_4_91b(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 49; /* valid PDT */

        const char *exp_inv_out_1[NUM_4_91+1] = {
            "code table 4.91=0 Smaller than first limit",
            "code table 4.91=1 Greater than second limit",
            "code table 4.91=2 Between first and second limit. The range includes the first "
                "limit but not the second limit",
            "code table 4.91=3 Greater than first limit",
            "code table 4.91=4 Smaller than second limit",
            "code table 4.91=5 Smaller or equal first limit",
            "code table 4.91=6 Greater or equal second limit",
            "code table 4.91=7 Between first and second. The range includes the first limit "
                "and the second limit",
            "code table 4.91=8 Greater or equal first limit",
            "code table 4.91=9 Smaller or equal second limit",
            "code table 4.91=10 Between first and second limit. The range includes the second "
                "limit but not the first limit",
            "code table 4.91=11 Equal to first limit",
            "code table 4.91=255 Missing",   
            "code table 4.91=12",
        };

        for (int i = 0; i < NUM_4_91+1; i++) {
            sec4[24] = values_4_91[i];
            f_code_table_4_91b(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing prt_code_table_4_91()...\n");
    {
        char inv_out[BUFF_SIZE] = "";
        double val1 = 1.0;
        double val2 = 2.0;

        const char *exp_inv_out_1[NUM_4_91+1] = {
            "<1",
            ">2",
            ">=1,<2",
            ">1",
            "<2",
            "<=1",
            ">=2",
            ">=1,<=2",
            ">=1",
            "<=2",
            ">1,<=2",
            "=1",
            "??? code_table_4.91=255",
            "??? code_table_4.91=12"
        };

        for (int i = 0; i < NUM_4_91+1; i++) {
            prt_code_table_4_91(values_4_91[i], val1, val2, inv_out);
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for interval type %d. Expected \"%s\", but got \"%s\".\n", 
                        values_4_91[i], exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing scan_code_table_4_91()...\n");
    {
#define NUM_TESTS 9
        int type_of_interval;
        double val1, val2;
        int ret;

        int exp_ret[NUM_TESTS] = {0};
        double exp_val1[NUM_TESTS] = { 
            1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, UNDEFINED,
        };
        double exp_val2[NUM_TESTS] = { 
            UNDEFINED, UNDEFINED, UNDEFINED, UNDEFINED, UNDEFINED, 2.0, 2.0, 2.0, UNDEFINED,
        };
        int exp_type_of_interval[NUM_TESTS] = {0, 3, 11, 5, 8, 2, 7, 10, 255};

        exp_ret[NUM_TESTS-1] = 1;

        const char *strings[NUM_TESTS] = {
            /* TODO: Populate this array with strings that will yield the expected results */
            "<1",
            ">1",
            "=1",
            "<=1",
            ">=1",
            ">=1,<2",
            ">=1,<=2",
            ">1,<=2",
            "invalid"
        };


        for (int i = 0; i < NUM_TESTS; i++) {
            ret = scan_code_table_4_91(&type_of_interval, &val1, &val2, strings[i]);
            const char *val1_str = UNDEFINED_VAL(val1) ? "UNDEFINED" : "1.0";
            const char *val2_str = UNDEFINED_VAL(val2) ? "UNDEFINED" : "2.0";
            const char *exp_val1_str = UNDEFINED_VAL(exp_val1[i]) ? "UNDEFINED" : "1.0";
            const char *exp_val2_str = UNDEFINED_VAL(exp_val2[i]) ? "UNDEFINED" : "2.0";
            if (ret != exp_ret[i] || fabs(val1 - exp_val1[i]) > ERR_TOL || fabs(val2 - exp_val2[i]) > ERR_TOL || 
                    type_of_interval != exp_type_of_interval[i]) {
                printf("Test failed for string \"%s\". Expected ret=%d, val1=%s, val2=%s, type_of_interval=%d, but got "
                        "ret=%d, val1=%s, val2=%s, type_of_interval=%d.\n",
                        strings[i], exp_ret[i], exp_val1_str, exp_val2_str, exp_type_of_interval[i],
                        ret, val1_str, val2_str, type_of_interval);
                return 1;
            }
        }

    }
    printf("Testing code_table_4_230()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if ((pdt >= 40 && pdt <= 43) || pdt == 57 || pdt == 58 || pdt == 67 || pdt == 68) {
                exp_loc[i] = 11;
                exp_ret[i] = val;  
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                unsigned char tmp1 = sec4[exp_loc[i]];
                unsigned char tmp2 = sec4[exp_loc[i] + 1];

                sec4[exp_loc[i]] = (val >> 8) & 0xff;
                sec4[exp_loc[i] + 1] = val & 0xff;

                ret = code_table_4_230(sec);

                sec4[exp_loc[i]] = tmp1;
                sec4[exp_loc[i] + 1] = tmp2;
            } else {
                ret = code_table_4_230(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_230()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        const char *exp_inv_out_invalid_table = "code table 4.230=47";
        const char *exp_inv_out_no_string = "code table 4.230=17";
        const char *exp_inv_out_with_string = "code table 4.230=17 Nitric acid";

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_230(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Remaining tests use mode >= 0 */
        mode = 0;

        /* Testing with invalid PDT. Should do nothing.*/
        sec4[7] = 0;
        sec4[8] = 0;
        sec4[12] = 17;
        
        f_code_table_4_230(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with valid PDT and invalid value for Code Table 4.230. */
        sec4[7] = 0;
        sec4[8] = 40;
        sec4[12] = 47;

        f_code_table_4_230(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_invalid_table) != 0) {
            printf("Test failed for invalid table value. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_invalid_table, inv_out);
            return 1;
        }

        /* Testing valid value for Code Table 4.230 with Master Table > 4 and Center != ECMWF */
        sec1[9] = 5;
        sec1[5] = 0;
        sec1[6] = 0;
        sec4[12] = 17;

        f_code_table_4_230(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_with_string) != 0) {
            printf("Test failed for Master Table > 4 and Center != ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_with_string, inv_out);
            return 1;
        }

        /* Testing valid value for Code Table 4.230 with Master Table <= 4 and Center != ECMWF */
        sec1[9] = 0;
        sec1[5] = 0;
        sec1[6] = 0;
        sec4[12] = 17;

        f_code_table_4_230(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_with_string) != 0) {
            printf("Test failed for Master Table <= 4 and Center != ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_with_string, inv_out);
            return 1;
        }

        /* Testing valid value for Code Table 4.230 with Master Table > 4 and Center == ECMWF */
        sec1[9] = 5;
        sec1[5] = (ECMWF >> 8) & 0xff;
        sec1[6] = ECMWF & 0xff;
        sec4[12] = 17;

        f_code_table_4_230(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_with_string) != 0) {
            printf("Test failed for Master Table > 4 and Center == ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_with_string, inv_out);
            return 1;
        }
        
        /* Testing valid value for Code Table 4.230 with Master Table <= 4 and Center == ECMWF */
        sec1[9] = 0;
        sec1[5] = (ECMWF >> 8) & 0xff;
        sec1[6] = ECMWF & 0xff;
        sec4[12] = 17;

        f_code_table_4_230(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_no_string) != 0) {
            printf("Test failed for Master Table <= 4 and Center == ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_no_string, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_233()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 47) {
                exp_loc[i] = 12;
                exp_ret[i] = val;
            } else if ((pdt >= 44 && pdt <= 49)) {
                exp_loc[i] = 11;
                exp_ret[i] = val;  
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                unsigned char tmp1 = sec4[exp_loc[i]];
                unsigned char tmp2 = sec4[exp_loc[i] + 1];

                sec4[exp_loc[i]] = (val >> 8) & 0xff;
                sec4[exp_loc[i] + 1] = val & 0xff;

                ret = code_table_4_233(sec);

                sec4[exp_loc[i]] = tmp1;
                sec4[exp_loc[i] + 1] = tmp2;
            } else {
                ret = code_table_4_233(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_233()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        const char *exp_inv_out_invalid_table = "code table 4.233=47";
        const char *exp_inv_out_no_string = "code table 4.233=17";
        const char *exp_inv_out_with_string = "code table 4.233=17 Nitric acid";

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_233(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Remaining tests use mode >= 0 */
        mode = 0;

        /* Testing with invalid PDT. Should do nothing.*/
        sec4[7] = 0;
        sec4[8] = 0;
        sec4[12] = 17;
        
        f_code_table_4_233(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with valid PDT and invalid value for Code Table 4.230. */
        sec4[7] = 0;
        sec4[8] = 44;
        sec4[12] = 47;

        f_code_table_4_233(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_invalid_table) != 0) {
            printf("Test failed for invalid table value. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_invalid_table, inv_out);
            return 1;
        }

        /* Testing valid value for Code Table 4.230 with Master Table > 4 and Center != ECMWF */
        sec1[9] = 5;
        sec1[5] = 0;
        sec1[6] = 0;
        sec4[12] = 17;

        f_code_table_4_233(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_with_string) != 0) {
            printf("Test failed for Master Table > 4 and Center != ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_with_string, inv_out);
            return 1;
        }

        /* Testing valid value for Code Table 4.230 with Master Table <= 4 and Center != ECMWF */
        sec1[9] = 0;
        sec1[5] = 0;
        sec1[6] = 0;
        sec4[12] = 17;

        f_code_table_4_233(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_with_string) != 0) {
            printf("Test failed for Master Table <= 4 and Center != ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_with_string, inv_out);
            return 1;
        }

        /* Testing valid value for Code Table 4.230 with Master Table > 4 and Center == ECMWF */
        sec1[9] = 5;
        sec1[5] = (ECMWF >> 8) & 0xff;
        sec1[6] = ECMWF & 0xff;
        sec4[12] = 17;

        f_code_table_4_233(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_with_string) != 0) {
            printf("Test failed for Master Table > 4 and Center == ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_with_string, inv_out);
            return 1;
        }
        
        /* Testing valid value for Code Table 4.230 with Master Table <= 4 and Center == ECMWF */
        sec1[9] = 0;
        sec1[5] = (ECMWF >> 8) & 0xff;
        sec1[6] = ECMWF & 0xff;
        sec4[12] = 17;

        f_code_table_4_233(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out_no_string) != 0) {
            printf("Test failed for Master Table <= 4 and Center == ECMWF. Expected \"%s\", but "
                    "got \"%s\".\n", exp_inv_out_no_string, inv_out);
            return 1;
        }
    }
    printf("Testing code_table_4_235()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 52) {
                exp_loc[i] = 11;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_235(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_235(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_235()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_235(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT. Should do nothing. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_235(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and center = 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 52;

        const char *exp_inv_out_1[NUM_4_235+1] = {
            "code table 4.235=0 Total Wave Spectrum (combined wind waves and swell)",
            "code table 4.235=1 Generalized Partition",
            "code table 4.235=255 Missing",
            "code table 4.235=2",
        };

        for (int i = 0; i < NUM_4_235+1; i++) {
            sec4[11] = values_4_235[i];
            f_code_table_4_235(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0 and center = 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }

        /* Testing with mode >= 0 and center = USAF. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 52;
        
        sec1[5] = (USAF >> 8) & 0xff;
        sec1[6] = USAF & 0xff;

        const char *exp_inv_out_2[NUM_4_235_USAF+1] = {
            "code table 4.235=0 No precip",
            "code table 4.235=1 rain",
            "code table 4.235=2 thunderstorm (TRW)",
            "code table 4.235=3 freezing rain (ZR)",
            "code table 4.235=4 mixed/ice",
            "code table 4.235=5 snow",
            "code table 4.235=6 severe thunderstorm (TRW)",
            "code table 4.235=7",
        };

        for (int i = 0; i < NUM_4_235_USAF+1; i++) {
            sec4[11] = values_4_235_usaf[i];
            f_code_table_4_235(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_2[i]) != 0) {
                printf("Test failed for mode >= 0 and center = %d (USAF). Expected \"%s\", but got \"%s\".\n", 
                        USAF, exp_inv_out_2[i], inv_out);
                return 1;
            }
        }

    }
    printf("Testing code_table_4_240()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 57 || pdt == 58 || pdt == 67 || pdt == 68) {
                exp_loc[i] = 17;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                unsigned char tmp1 = sec4[exp_loc[i]];
                unsigned char tmp2 = sec4[exp_loc[i] + 1];

                sec4[exp_loc[i]] = (val >> 8) & 0xff;
                sec4[exp_loc[i] + 1] = val & 0xff;

                ret = code_table_4_240(sec);

                sec4[exp_loc[i]] = tmp1;
                sec4[exp_loc[i] + 1] = tmp2;
            } else {
                ret = code_table_4_240(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_240()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_240(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0 and invalid PDT number. Should also do nothing */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 16;

        f_code_table_4_240(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode >= 0 and invalid PDT number. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        sec4[7] = 0;
        sec4[8] = 57; /* valid PDT */
        const char *exp_inv_out_1[NUM_4_240+1] = {
            "code table 4.240=0 No specific distribution function given",
            "code table 4.240=1 Delta functions with spatially variable concentration and fixed "
                "diameters Dl (p1) in metre",
            "code table 4.240=2 Delta functions with spatially variable concentration and fixed "
                "masses Ml (p1) in kg",
            "code table 4.240=3 Gaussian (normal) distribution with spatially variable concentration "
                "and fixed mean diameter Dl (p1) and variance (p2)",
            "code table 4.240=4 Gaussian (normal) distribution with spatially variable concentration, "
                "mean diameter and variance",
            "code table 4.240=5 Log-normal distribution with spatially variable number density, mean "
                "diameter and variance",
            "code table 4.240=6 Log-normal distribution with spatially variable number density, mean "
                "diameter and fixed variance (p1)",
            "code table 4.240=7 Log-normal distribution with spatially variable number density and mass "
                "density and fixed variance (p1) and fixed particle density (p2)",
            "code table 4.240=8 No distribution function. The encoded variable is derived from variables "
                "characterized by type of distribution function of type No. 7 (see above) with fixed variance (p1) and fixed particle density (p2)",
            "code table 4.240=65535 Missing value",
            "code table 4.240=9",
        };

        for (int i = 0; i < NUM_4_240+1; i++) {
            sec4[17] = (values_4_240[i] >> 8) & 0xff;
            sec4[18] = values_4_240[i] & 0xff;
            f_code_table_4_240(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out_1[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out_1[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_4_241()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 59 || pdt == 62 || pdt == 63) {
                exp_loc[i] = 16;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_241(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_241(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_241()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_241(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Remaining tests use mode >= 0 */
        mode = 0;

        /* Testing with invalid PDT. Should do nothing.*/
        sec4[7] = 0;
        sec4[8] = 0;
        sec4[16] = 3;
        
        f_code_table_4_241(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with valid PDT. */
        sec4[7] = 0;
        sec4[8] = 59;
        sec4[16] = 3;
        const char *exp_inv_out= "code table 4.241=3";

        f_code_table_4_241(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for invalid table value. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }

    }
    printf("Testing code_table_4_242()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 3;
        int exp_loc[NUM_4_0_TOTAL];
        int ret, exp_ret[NUM_4_0_TOTAL];
        
        sec[1] = sec1;
        sec[4] = sec4;

        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            int pdt = values_4_0[i];
            if (pdt == 59 || pdt == 62 || pdt == 63) {
                exp_loc[i] = 11;
                exp_ret[i] = val;
            } else {
                exp_loc[i] = -1;
                exp_ret[i] = -1;
            }
        }

        /* Testing each PDT number  */
        for (int i = 0; i < NUM_4_0_TOTAL; i++) {
            sec4[7] = (values_4_0[i] >> 8) & 0xff;
            sec4[8] = values_4_0[i] & 0xff;
            if (exp_loc[i] > 0) {
                int tmp = sec4[exp_loc[i]];
                sec4[exp_loc[i]] = val;
                ret = code_table_4_242(sec);
                sec4[exp_loc[i]] = tmp;
            } else {
                ret = code_table_4_242(sec);
            }

            if (ret != exp_ret[i]) {
                printf("Test failed for pdt = %u. Expected %d, but got %d.", 
                        values_4_0[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_4_242()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec4[SEC4_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[4] = sec4;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_4_242(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Remaining tests use mode >= 0 */
        mode = 0;

        /* Testing with invalid PDT. Should do nothing.*/
        sec4[7] = 0;
        sec4[8] = 0;
        sec4[11] = 3;
        
        f_code_table_4_242(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for invalid PDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with valid PDT. */
        sec4[7] = 0;
        sec4[8] = 59;
        sec4[11] = 3;
        const char *exp_inv_out= "code table 4.242=3";

        f_code_table_4_242(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for invalid table value. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }

    }
    printf("SUCCESS!\n");
    return 0;
}
