/**
 * This is a test for the wgrib2 project. 
 * 
 * It tests all options related to Section 3 code tables.
 * 
 * Alyson Stahl, 12/2026
 */
#include <stdio.h>
#include <string.h>
#include "wgrib2.h"
#include "grb2.h"
#include "fnlist.h"
#include <setjmp.h>

extern jmp_buf fatal_err;

/* Max buffer size for inv_out */
#define BUFF_SIZE 500

/* Number of values in CodeTable_3.1.dat */
#define NUM_3_1 37

/* Number of local use values in Code Table 3.1 that are used in the tests */
#define NUM_3_1_LOCAL 2

/* Number of values in CodeTable_3.2.dat */
#define NUM_3_2 13

/* Number of values in CodeTable_3.2.USAF.dat */
#define NUM_3_2_USAF 14

/* Number of values in CodeTable_3.8.dat */
#define NUM_3_8 7

/* Number of values used in f_code_table_3_11() (CodeTable_3.11.dat is not used) */
#define NUM_3_11 4

/* Number of values in CodeTable_3.15.dat */
#define NUM_3_15 17

/* Number of values in CodeTable_3.20.dat */
#define NUM_3_20 3

/* Number of values in CodeTable_3.21.dat */
#define NUM_3_21 4

/* Length of section 1 to use for tests*/
#define SEC1_LEN 22

/* Length of section 3 used in tests */
#define SEC3_LEN 100

int
main()
{
    /** Test values for code table 3.1 */
    unsigned int values_3_1[NUM_3_1+NUM_3_1_LOCAL+1] = {
        /* Values found in CodeTable_3.1.dat */
        0, 1, 2, 3, 4, 5, 10, 12, 13, 20, 23, 30, 31, 33,
        40, 41, 42, 43, 50, 51, 52, 53, 61, 62, 63, 90, 100,
        101, 110, 120, 140, 150, 1000, 1100, 1200, 32768, 65535, 
        /* NCEP */
        32769, 
        /* JMA1 & JMA2 */
        40110,
        /* Invalid table value for testing purposes */
        258
    };

    /** Test values for code table 3.2 */
    int values_3_2[NUM_3_2+1] = {
        /* Values found in CodeTable_3.2.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 255, 
        /* Invalid table value for testing purposes */
        12
    };
    int values_3_2_usaf[NUM_3_2_USAF+1] = {
        /* Values found in CodeTable_3.2.USAF.dat */
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 192, 255, 
        /* Invalid table value for testing purposes */
        12
    };

    /** Test values for code table 3.8 */
    unsigned char values_3_8[NUM_3_8+1] = {
        /* Values found in CodeTable_3.8.dat */
        0, 1 , 2, 3, 4, 5, 255, 
        /* Invalid table value for testing purposes */
        6
    };

    /** Test values for code table 3.11 */
    unsigned char values_3_11[NUM_3_11+2] = {
       /* Values found in f_code_table_3_11() (CodeTable_3.11.dat is not used) */
        0, 1 , 2, 3, 255, 
        /* Invalid table value for testing purposes */
        4
    };

    /** Test values for code table 3.15 */
    unsigned char values_3_15[NUM_3_15+1] = {
        /* Values found in CodeTable_3.15.dat */
        20, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 160, 255, 
        /* Invalid table value for testing purposes */
        114
    };

    /** Test values for code table 3.20 */
    unsigned char values_3_20[NUM_3_20+1] = {
        /* Values found in CodeTable_3.20.dat */
        0, 1, 255, 
        /* Invalid table value for testing purposes */
        2
    };

    /** Test values for code table 3.21 */
    unsigned char values_3_21[NUM_3_21+1] = {
        /* Values found in CodeTable_3.21.dat */
        0, 1, 11, 255, 
        /* Invalid table value for testing purposes */
        2
    };
    
    printf("Testing code_table_3_0()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;

        sec[3] = sec3;
        sec3[5] = val;

        int ret = code_table_3_0(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_3_0()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[5] = 1;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_0(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /** Testing with mode >= 0. */
        mode = 0;
        const char *exp_inv_out = "code table 3.0=1";

        f_code_table_3_0(call_ARG0(inv_out,local));

        if (strcmp(inv_out, exp_inv_out) != 0) {
            printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                        exp_inv_out, inv_out);
            return 1;
        }
        
    }
    printf("Testing code_table_3_1()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 258;

        sec[3] = sec3;
        sec3[12] = (val >> 8) & 0xff;
        sec3[13] = val & 0xff;

        int ret = code_table_3_1(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }
    }
    printf("Testing f_code_table_3_1()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        
        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_1(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. Checks all values in CodeTable_3.1.dat */
        mode = 0;
        const char *exp_inv_out[NUM_3_1+NUM_3_1_LOCAL+1] = {
            "code table 3.1=0 Latitude/longitude",
            "code table 3.1=1 Rotated latitude/longitude",
            "code table 3.1=2 Stretched latitude/longitude",
            "code table 3.1=3 Stretched and rotated latitude/longitude",
            "code table 3.1=4 Variable resolution latitude/longitude",
            "code table 3.1=5 Variable resolution rotated latitude/longitude",
            "code table 3.1=10 Mercator",
            "code table 3.1=12 Transverse Mercator",
            "code table 3.1=13 Mercator with modelling subdomains definition",
            "code table 3.1=20 Polar stereographic projection",
            "code table 3.1=23 Polar stereographic with modelling subdomains definition",
            "code table 3.1=30 Lambert conformal",
            "code table 3.1=31 Albers equal area",
            "code table 3.1=33 Lambert conformal with modelling subdomains definition",
            "code table 3.1=40 Gaussian latitude/longitude",
            "code table 3.1=41 Rotated Gaussian latitude/longitude",
            "code table 3.1=42 Stretched Gaussian latitude/longitude",
            "code table 3.1=43 Stretched and rotated Gaussian latitude/longitude",
            "code table 3.1=50 Spherical harmonic coefficients",
            "code table 3.1=51 Rotated spherical harmonic coefficients",
            "code table 3.1=52 Stretched spherical harmonic coefficients",
            "code table 3.1=53 Stretched and rotated spherical harmonic coefficients",
            "code table 3.1=61 Spectral Mercator with modelling subdomains definition",
            "code table 3.1=62 Spectral polar stereographic with modelling subdomains definition",
            "code table 3.1=63 Spectral Lambert conformal with modelling subdomains definition",
            "code table 3.1=90 Space view perspective or orthographic",
            "code table 3.1=100 Triangular grid based on an icosahedron",
            "code table 3.1=101 General unstructured grid",
            "code table 3.1=110 Equatorial azimuthal equidistant projection",
            "code table 3.1=120 Azimuth-range projection",
            "code table 3.1=140 Lambert azimuthal equal area projection",
            "code table 3.1=150 Hierarchical Equal Area isoLatitude Pixelization grid (HEALPix)",
            "code table 3.1=1000 Cross-section grid with points equally spaced on the horizontal",
            "code table 3.1=1100 Hovmoller diagram grid with points equally spaced on the horizontal",
            "code table 3.1=1200 Time section grid",
            "code table 3.1=32768 Rotated Latitude/Longitude (Arakawa Staggered E-Grid)",
            "code table 3.1=65535 Missing",
            "code table 3.1=32769",
            "code table 3.1=40110",
            "code table 3.1=258"
        };
        for (int i = 0; i < NUM_3_1+NUM_3_1_LOCAL+1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            f_code_table_3_1(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n", 
                            exp_inv_out[i], inv_out);
                return 1;
            }
        }
        
    }
    printf("Testing code_table_3_2()...\n");
    {
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 6;
        int ret, exp_ret[NUM_3_1+NUM_3_1_LOCAL+1];
        
        for (int i = 0; i < NUM_3_1+NUM_3_1_LOCAL+1; i++) {
            if (values_3_1[i] < 50 || values_3_1[i] == 60 || values_3_1[i] == 90 || 
                    values_3_1[i] == 101 || values_3_1[i] == 110 || values_3_1[i] == 130 || 
                    values_3_1[i] == 140 || values_3_1[i] == 204 || values_3_1[i] == 1000 || 
                    values_3_1[i] == 1100
                ) {
                exp_ret[i] = val;
            } else {
                exp_ret[i] = -1;
            }
        }

        sec[1] = sec1;
        sec[3] = sec3;
        sec3[14] = val;

        /* Testing each GDT number with the center = 0 */
        for (int i = 0; i < NUM_3_1+NUM_3_1_LOCAL+1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;

            ret = code_table_3_2(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u and center == 0. Expected %d, but got %d.\n", 
                            values_3_1[i], exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each GDT number with the center = NCEP */
        sec1[5] = (NCEP >> 8) & 0xff;
        sec1[6] = NCEP & 0xff;
                
        exp_ret[35] = val;      /* gdt == 32768 */
        exp_ret[37] = val;      /* gdt == 32769 */

        for (int i = 0; i < NUM_3_1+NUM_3_1_LOCAL+1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;

            ret = code_table_3_2(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u and center == %d (NCEP)." 
                        " Expected %d, but got %d.\n", values_3_1[i], NCEP, exp_ret[i], ret);
                return 1;
            }
        }

        exp_ret[35] = -1; 
        exp_ret[37] = -1; 

        /* Testing each GDT number with the center = JMA1 */
        sec1[5] = (JMA1 >> 8) & 0xff;
        sec1[6] = JMA1 & 0xff;
                
        exp_ret[38] = val;      /* gdt == 40110 */

        for (int i = 0; i < NUM_3_1+NUM_3_1_LOCAL+1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;

            ret = code_table_3_2(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u and center == %d (JMA1)." 
                        " Expected %d, but got %d.\n", values_3_1[i], JMA1, exp_ret[i], ret);
                return 1;
            }
        }

        /* Testing each GDT number with the center = JMA2 */
        sec1[5] = (JMA2 >> 8) & 0xff;
        sec1[6] = JMA2 & 0xff;
                
        exp_ret[38] = val;      /* gdt == 40110 */

        for (int i = 0; i < NUM_3_1+NUM_3_1_LOCAL+1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;

            ret = code_table_3_2(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u and center == %d (JMA2)." 
                        " Expected %d, but got %d.\n", values_3_1[i], JMA2, exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_3_2()...\n");
    {
        int mode;
        unsigned char sec1[SEC1_LEN] = {0};
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[1] = sec1;
        sec[3] = sec3;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_2(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }
        
        /* Testing with an invalid GDT so that val < 0. */
        sec3[13] = 80;

        /* Testing with mode == 0. */
        f_code_table_3_2(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode == 0 and invalid GDT. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode > 0. */
        mode = 1;

        if (setjmp(fatal_err) == 0) {
            f_code_table_3_2(call_ARG0(inv_out,local));
            printf("Test failed for mode > 0 and invalid GDT. Expected a fatal error.\n");
            return 1; 
        }

        sec3[13] = 0;  /* Reset to a valid value */
        
        /* Testing with center != USAF. Checks all values in CodeTable_3.2.dat. */
        
        /* Testing with mode == 0. */
        mode = 0;

        const char *exp_inv_out1[NUM_3_2+1] = {
            "code table 3.2=0 Earth assumed spherical with radius = 6367470.0 m",
            "code table 3.2=1 Earth assumed spherical with radius specified (in m) by data producer",
            "code table 3.2=2 Earth assumed oblate spheroid with size as determined by IAU in 1965 "
                "(major axis = 6378160.0 m, minor axis = 6356775.0 m, f = 1/297.0)",
            "code table 3.2=3 Earth assumed oblate spheroid with major and minor axes specified (in km) by data producer",
            "code table 3.2=4 Earth assumed oblate spheroid as defined in IAG-GRS80 model "
                "(major axis = 6378137.0 m, minor axis = 6356752.314 m, f = 1/298.257222101)",
            "code table 3.2=5 Earth assumed represented by WGS-84 (as used by ICAO since 1998)",
            "code table 3.2=6 Earth assumed spherical with radius of 6371229.0 m",
            "code table 3.2=7 Earth assumed oblate spheroid with major or minor axes specified (in m) by data producer",
            "code table 3.2=8 Earth model assumed spherical with radius of 6371200 m, but the horizontal datum "
                "of the resulting latitude/longitude field is the WGS-84 reference frame",
            "code table 3.2=9 Earth represented by the Ordnance Survey Great Britain 1936 Datum, using the Airy "
                "1830 Spheroid, the Greenwich meridian as 0 longitude, and the Newlyn datum as mean sea level, 0 height",
            "code table 3.2=10 Earth model assumed WGS84 with corrected geomagnetic coordinates (latitude and "
                "longitude) defined by Gustafsson et al., 1992",
            "code table 3.2=11 Sun assumed spherical with radius = 695990000 m (Allen, C.W., Astrophysical "
                "Quantities, 3rd ed., Athlone: London, 1976) and Stonyhurst latitude and longitude system with "
                "origin at the intersection of the solar central meridian (as seen from Earth) and the solar "
                "equator (Thompson, W., Coordinate systems for solar image data, Astron. Astrophys. 2006, 449, 791-803)",
            "code table 3.2=255 Missing",
            "code table 3.2=12"
        };

        for (int i = 0; i < NUM_3_2+1; i++) {
            sec3[14] = values_3_2[i];
            f_code_table_3_2(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out1[i]) != 0) {
                printf("Test failed for mode == 0 and center == 0. Expected \"%s\", but got \"%s\".\n",
                            exp_inv_out1[i], inv_out);
                return 1;
            }
        }        

        /* Testing with mode > 0. */
        mode = 1;

        const char *exp_inv_out2[NUM_3_2+1] = {
            "code table 3.2=0 Earth assumed spherical with radius = 6367470.0 m, ave radius of " 
                "earth=6367.470000 km",
            "code table 3.2=1 Earth assumed spherical with radius specified (in m) by data producer, " 
                "ave radius of earth=6371.229000 km",
            "code table 3.2=2 Earth assumed oblate spheroid with size as determined by IAU in 1965 " 
                "(major axis = 6378160.0 m, minor axis = 6356775.0 m, f = 1/297.0), ave radius of "
                "earth=6367.467500 km",
            "code table 3.2=3 Earth assumed oblate spheroid with major and minor axes specified " 
                "(in km) by data producer, ave radius of earth=6367.500000 km",
            "code table 3.2=4 Earth assumed oblate spheroid as defined in IAG-GRS80 model (major " 
                "axis = 6378137.0 m, minor axis = 6356752.314 m, f = 1/298.257222101), ave radius of "
                "earth=6367.444570 km",
            "code table 3.2=5 Earth assumed represented by WGS-84 (as used by ICAO since 1998), ave " 
                "radius of earth=6367.444623 km",
            "code table 3.2=6 Earth assumed spherical with radius of 6371229.0 m, ave radius of "
                "earth=6371.229000 km",
            "code table 3.2=7 Earth assumed oblate spheroid with major or minor axes specified " 
                "(in m) by data producer, ave radius of earth=6367.444500 km",
            "code table 3.2=8 Earth model assumed spherical with radius of 6371200 m, but the horizontal "
                "datum of the resulting latitude/longitude field is the WGS-84 reference frame, ave radius "
                "of earth=6371.200000 km",
            "code table 3.2=9 Earth represented by the Ordnance Survey Great Britain 1936 Datum, using the "
                "Airy 1830 Spheroid, the Greenwich meridian as 0 longitude, and the Newlyn datum as mean sea "
                "level, 0 height, ave radius of earth=6366.910152 km",
            "code table 3.2=10 Earth model assumed WGS84 with corrected geomagnetic coordinates (latitude and "
                "longitude) defined by Gustafsson et al., 1992, ave radius of earth=6367.470000 km",
            "code table 3.2=11 Sun assumed spherical with radius = 695990000 m (Allen, C.W., Astrophysical "
                "Quantities, 3rd ed., Athlone: London, 1976) and Stonyhurst latitude and longitude system with "
                "origin at the intersection of the solar central meridian (as seen from Earth) and the solar "
                "equator (Thompson, W., Coordinate systems for solar image data, Astron. Astrophys. 2006, 449, "
                "791-803), ave radius of earth=6367.470000 km",
            "code table 3.2=255 Missing, ave radius of earth=6367.470000 km",
            "code table 3.2=12, ave radius of earth=6367.470000 km",
        };

        for (int i = 0; i < NUM_3_2+1; i++) {
            sec3[14] = values_3_2[i];

            if (values_3_2[i] == 1) {
                sec3[15] = 0;                 /* Scale factor */
                uint_char(6371229, sec3+16);  /* Radius in meters */
            }
            else if (values_3_2[i] == 3 || values_3_2[i] == 7) {
                sec3[20] = 0;  /* Major-axis scale factor */
                sec3[25] = 0;  /* Minor-axis scale factor */

                if (values_3_2[i] == 3) {
                    uint_char(6378, sec3+21); /* Major axis in km */
                    uint_char(6357, sec3+26); /* Minor axis in km */
                }
                else {
                    uint_char(6378137, sec3+21); /* Major axis in meters */
                    uint_char(6356752, sec3+26); /* Minor axis in meters */
                }
            }

            f_code_table_3_2(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out2[i]) != 0) {
                printf("Test failed for mode == 1 and center == 0. Expected \"%s\", but got \"%s\".\n",
                            exp_inv_out2[i], inv_out);
                return 1;
            }
        }  

        /* Testing with center == USAF. Checks all values in CodeTable_3.2.USAF.dat. */
        sec1[5] = (USAF >> 8) & 0xff;
        sec1[6] = USAF & 0xff;

        /* Testing with mode == 0. */
        mode = 0;
        const char *exp_inv_out3[NUM_3_2_USAF+1] = {
            "code table 3.2=0 Earth assumed spherical with radius = 6367470.0 m",
            "code table 3.2=1 Earth assumed spherical with radius specified (in m) by data producer",
            "code table 3.2=2 Earth assumed oblate spheroid with size as determined by IAU in 1965 "
                "(major axis = 6378160.0 m, minor axis = 6356775.0 m, f = 1/297.0)",
            "code table 3.2=3 Earth assumed oblate spheroid with major and minor axes specified (in km) by data producer",
            "code table 3.2=4 Earth assumed oblate spheroid as defined in IAG-GRS80 model "
                "(major axis = 6378137.0 m, minor axis = 6356752.314 m, f = 1/298.257222101)",
            "code table 3.2=5 Earth assumed represented by WGS-84 (as used by ICAO since 1998)",
            "code table 3.2=6 Earth assumed spherical with radius of 6371229.0 m",
            "code table 3.2=7 Earth assumed oblate spheroid with major or minor axes specified (in m) by data producer",
            "code table 3.2=8 Earth model assumed spherical with radius of 6371200 m, but the horizontal datum "
                "of the resulting latitude/longitude field is the WGS-84 reference frame",
            "code table 3.2=9 Earth represented by the Ordnance Survey Great Britain 1936 Datum, using the Airy "
                "1830 Spheroid, the Greenwich meridian as 0 longitude, and the Newlyn datum as mean sea level, 0 height",
            "code table 3.2=10 Earth model assumed WGS84 with corrected geomagnetic coordinates (latitude and "
                "longitude) defined by Gustafsson et al., 1992",
            "code table 3.2=11 Sun assumed spherical with radius = 695990000 m (Allen, C.W., Astrophysical "
                "Quantities, 3rd ed., Athlone: London, 1976) and Stonyhurst latitude and longitude system with "
                "origin at the intersection of the solar central meridian (as seen from Earth) and the solar "
                "equator (Thompson, W., Coordinate systems for solar image data, Astron. Astrophys. 2006, 449, 791-803)",
            "code table 3.2=192 Earth assumed spherical with radius = 6,370,000.0m (assigned for 557WW WRF)",
            "code table 3.2=255 Missing",
            "code table 3.2=12",
        };

        for (int i = 0; i < NUM_3_2_USAF+1; i++) {
            sec3[14] = values_3_2_usaf[i];
            f_code_table_3_2(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out3[i]) != 0) {
                printf("Test failed for mode == 0 and center == %d (USAF). Expected \"%s\", but got \"%s\".\n",
                            USAF, exp_inv_out3[i], inv_out);
                return 1;
            }
        }   

        /* Testing with mode > 0. */
        mode = 1;
        const char *exp_inv_out4[NUM_3_2_USAF+1] = {
            "code table 3.2=0 Earth assumed spherical with radius = 6367470.0 m, ave radius of "
                "earth=6367.470000 km",
            "code table 3.2=1 Earth assumed spherical with radius specified (in m) by data producer, "
                "ave radius of earth=6371.229000 km",
            "code table 3.2=2 Earth assumed oblate spheroid with size as determined by IAU in 1965 "
                "(major axis = 6378160.0 m, minor axis = 6356775.0 m, f = 1/297.0), ave radius of "
                "earth=6367.467500 km",
            "code table 3.2=3 Earth assumed oblate spheroid with major and minor axes specified "
                "(in km) by data producer, ave radius of earth=6367.500000 km",
            "code table 3.2=4 Earth assumed oblate spheroid as defined in IAG-GRS80 model (major axis "
                "= 6378137.0 m, minor axis = 6356752.314 m, f = 1/298.257222101), ave radius of "
                "earth=6367.444570 km",
            "code table 3.2=5 Earth assumed represented by WGS-84 (as used by ICAO since 1998), "
            "ave radius of earth=6367.444623 km",
            "code table 3.2=6 Earth assumed spherical with radius of 6371229.0 m, ave radius of "
                "earth=6371.229000 km",
            "code table 3.2=7 Earth assumed oblate spheroid with major or minor axes specified (in m) by "
                "data producer, ave radius of earth=6367.444500 km",
            "code table 3.2=8 Earth model assumed spherical with radius of 6371200 m, but the horizontal "
                "datum of the resulting latitude/longitude field is the WGS-84 reference frame, ave radius of "
                "earth=6371.200000 km",
            "code table 3.2=9 Earth represented by the Ordnance Survey Great Britain 1936 Datum, using the "
                "Airy 1830 Spheroid, the Greenwich meridian as 0 longitude, and the Newlyn datum as mean "
                "sea level, 0 height, ave radius of earth=6366.910152 km",
            "code table 3.2=10 Earth model assumed WGS84 with corrected geomagnetic coordinates (latitude "
                "and longitude) defined by Gustafsson et al., 1992, ave radius of earth=6367.470000 km",
            "code table 3.2=11 Sun assumed spherical with radius = 695990000 m (Allen, C.W., Astrophysical "
                "Quantities, 3rd ed., Athlone: London, 1976) and Stonyhurst latitude and longitude system "
                "with origin at the intersection of the solar central meridian (as seen from Earth) and "
                "the solar equator (Thompson, W., Coordinate systems for solar image data, Astron. Astrophys. "
                "2006, 449, 791-803), ave radius of earth=6367.470000 km",
            "code table 3.2=192 Earth assumed spherical with radius = 6,370,000.0m (assigned for 557WW WRF), "
            "ave radius of earth=6367.470000 km",
            "code table 3.2=255 Missing, ave radius of earth=6367.470000 km",
            "code table 3.2=12, ave radius of earth=6367.470000 km",
        };

        for (int i = 0; i < NUM_3_2_USAF+1; i++) {
            sec3[14] = values_3_2_usaf[i];

            if (values_3_2_usaf[i] == 1) {
                sec3[15] = 0;                 /* Scale factor */
                uint_char(6371229, sec3+16);  /* Radius in meters */
            }
            else if (values_3_2_usaf[i] == 3 || values_3_2_usaf[i] == 7) {
                sec3[20] = 0;  /* Major-axis scale factor */
                sec3[25] = 0;  /* Minor-axis scale factor */

                if (values_3_2_usaf[i] == 3) {
                    uint_char(6378, sec3+21); /* Major axis in km */
                    uint_char(6357, sec3+26); /* Minor axis in km */
                }
                else {
                    uint_char(6378137, sec3+21); /* Major axis in meters */
                    uint_char(6356752, sec3+26); /* Minor axis in meters */
                }
            }
            f_code_table_3_2(call_ARG0(inv_out,local));

            if (strcmp(inv_out, exp_inv_out4[i]) != 0) {
                printf("Test failed for mode > 0 and center == %d (USAF). Expected \"%s\", but got \"%s\".\n",
                            USAF, exp_inv_out4[i], inv_out);
                return 1;
            }
        }   

    }
    printf("Testing code_table_3_6()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_3_1];
        
        for (int i = 0; i < NUM_3_1; i++) {
            if (values_3_1[i] == 50 || values_3_1[i] == 51 || values_3_1[i] == 52 || values_3_1[i] == 53) {
                exp_ret[i] = val;
            } else {
                exp_ret[i] = -1;
            }
        }

        sec[3] = sec3;
        sec3[26] = val;

        for (int i = 0; i < NUM_3_1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            ret = code_table_3_6(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.\n",
                        values_3_1[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_3_6()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[26] = 1;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_6(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;

        const char *exp_inv_out[NUM_3_1];

        for (int i = 0; i < NUM_3_1; i++) {
            if (values_3_1[i] == 50 || values_3_1[i] == 51 || values_3_1[i] == 52 || values_3_1[i] == 53) {
                exp_inv_out[i] = "code table 3.6=1";
            } else {
                exp_inv_out[i] = "";
            }
        }

        for (int i = 0; i < NUM_3_1; i++) {
            char inv_out_i[BUFF_SIZE] = "";
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            f_code_table_3_6(call_ARG0(inv_out_i,local));
            if (strcmp(inv_out_i, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0 and gdt = %u. Expected inv_out_i \"%s\", but "
                        "got \"%s\".\n", values_3_1[i], exp_inv_out[i], inv_out_i);
                return 1;
            }
        }

    }
    printf("Testing code_table_3_7()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_3_1];
        
        for (int i = 0; i < NUM_3_1; i++) {
            if (values_3_1[i] == 50 || values_3_1[i] == 51 || values_3_1[i] == 52 || values_3_1[i] == 53) {
                exp_ret[i] = val;
            } else {
                exp_ret[i] = -1;
            }
        }

        sec[3] = sec3;
        sec3[27] = val;

        for (int i = 0; i < NUM_3_1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            ret = code_table_3_7(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.\n",
                        values_3_1[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_3_7()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[27] = 1;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_7(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;

        const char *exp_inv_out[NUM_3_1];

        for (int i = 0; i < NUM_3_1; i++) {
            if (values_3_1[i] == 50 || values_3_1[i] == 51 || values_3_1[i] == 52 || values_3_1[i] == 53) {
                exp_inv_out[i] = "code table 3.7=1";
            } else {
                exp_inv_out[i] = "";
            }
        }

        for (int i = 0; i < NUM_3_1; i++) {
            char inv_out_i[BUFF_SIZE] = "";
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            f_code_table_3_7(call_ARG0(inv_out_i,local));
            if (strcmp(inv_out_i, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0 and gdt = %u. Expected inv_out_i \"%s\", but "
                        "got \"%s\".\n", values_3_1[i], exp_inv_out[i], inv_out_i);
                return 1;
            }
        }
    }
    printf("Testing code_table_3_8()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret, exp_ret[NUM_3_1];
        
        for (int i = 0; i < NUM_3_1; i++) {
            if (values_3_1[i] == 100) {
                exp_ret[i] = val;
            } else {
                exp_ret[i] = -1;
            }
        }

        sec[3] = sec3;
        sec3[31] = val;

        for (int i = 0; i < NUM_3_1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            ret = code_table_3_8(sec);
            if (ret != exp_ret[i]) {
                printf("Test failed for gdt = %u. Expected %d, but got %d.\n",
                        values_3_1[i], exp_ret[i], ret);
                return 1;
            }
        }
    }
    printf("Testing f_code_table_3_8()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[13] = 100;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_8(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. Checks all values in CodeTable_3.8.dat */
        mode = 0;

        const char *exp_inv_out[NUM_3_8+1] = {
            "code table 3.8=0 Grid points at triangle vertices",
            "code table 3.8=1 Grid points at centres of triangles",
            "code table 3.8=2 Grid points at midpoints of triangle sides",
            "code table 3.8=3 Grid points at shape vertices",
            "code table 3.8=4 Grid points at centre of shapes",
            "code table 3.8=5 Grid points at midpoints of shape sides",
            "code table 3.8=255 Missing",
            "code table 3.8=6"
        };

        for (int i = 0; i < NUM_3_8+1; i++) {
            sec3[31] = values_3_8[i];
            f_code_table_3_8(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }

    }
    printf("Testing code_table_3_11()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;

        sec[3] = sec3;
        sec3[11] = val;

        int ret = code_table_3_11(sec);

        if (ret != val) {
            printf("Test failed. Expected %d, but got %d.", val, ret);
            return 1;
        }

    }
    printf("Testing f_code_table_3_11()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_11(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;

        const char *exp_inv_out[NUM_3_11+2] = {
            "code table 3.11=0 not used",
            "code table 3.11=1 thinned global grid, nx specified",
            "code table 3.11=2 thinned regional grid, nx specified",
            "code table 3.11=3 latitudes of rows are specified",
            "code table 3.11=255",
            "code table 3.11=4"
        };

        for (int i = 0; i < NUM_3_11+2; i++) {
            sec3[11] = values_3_11[i];
            f_code_table_3_11(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_3_15()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 20;
        int ret;

        sec[3] = sec3;

        for (int i = 0; i < NUM_3_1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            if (values_3_1[i] == 1000 || values_3_1[i] == 1200) {
                int exp_loc;
                if (values_3_1[i] == 1000) {
                    exp_loc = 62;
                } else {
                    exp_loc = 38;
                }
                sec3[exp_loc] = val;
                ret = code_table_3_15(sec);
                if (ret != val) {
                    printf("Test failed for gdt = %u. Expected %d, but got %d.\n",
                           values_3_1[i], val, ret);
                    return 1;
                }
                sec3[exp_loc] = 0;
            } else {
                ret = code_table_3_15(sec);
                if (ret != -1) {
                    printf("Test failed for gdt = %u. Expected -1, but got %d.\n",
                           values_3_1[i], ret);
                    return 1;
                }
            }
        }
    }
    printf("Testing f_code_table_3_15()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[12] = (1000 >> 8) & 0xff;
        sec3[13] = 1000 & 0xff;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_15(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;

        const char *exp_inv_out[NUM_3_15+1] = {
            "code table 3.15=20 Temperature [K]",
            "code table 3.15=100 Pressure [Pa]",
            "code table 3.15=101 Pressure deviation from mean sea level [Pa]",
            "code table 3.15=102 Altitude above mean sea level [m]",
            "code table 3.15=103 Height above ground [m]",
            "code table 3.15=104 Sigma coordinate",
            "code table 3.15=105 Hybrid coordinate",
            "code table 3.15=106 Depth below land surface [m]",
            "code table 3.15=107 Potential temperature (theta) [K]",
            "code table 3.15=108 Pressure deviation from ground to level [Pa]",
            "code table 3.15=109 Potential vorticity [K*m^2/kg/s]",
            "code table 3.15=110 Geometrical height [m]",
            "code table 3.15=111 Eta coordinate",
            "code table 3.15=112 Geopotential height [gpm]",
            "code table 3.15=113 Logarithmic hybrid coordinate",
            "code table 3.15=160 Depth below sea level [m]",
            "code table 3.15=255 Missing",
            "code table 3.15=114"
        };

        for (int i = 0; i < NUM_3_15+1; i++) {
            sec3[62] = values_3_15[i];
            f_code_table_3_15(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }

    }
    printf("Testing code_table_3_20()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret;

        sec[3] = sec3;

        for (int i = 0; i < NUM_3_1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            if (values_3_1[i] == 1000 || values_3_1[i] == 1100) {
                sec3[59] = val;
                ret = code_table_3_20(sec);
                if (ret != val) {
                    printf("Test failed for gdt = %u. Expected %d, but got %d.\n",
                           values_3_1[i], val, ret);
                    return 1;
                }
                sec3[59] = 0;
            } else {
                ret = code_table_3_20(sec);
                if (ret != -1) {
                    printf("Test failed for gdt = %u. Expected -1, but got %d.\n",
                           values_3_1[i], ret);
                    return 1;
                }
            }
        }
    }
    printf("Testing f_code_table_3_20()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[12] = (1000 >> 8) & 0xff;
        sec3[13] = 1000 & 0xff;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_20(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;
        
        const char *exp_inv_out[NUM_3_20+1] = {
            "code table 3.20=0 Rhumb",
            "code table 3.20=1 Great circle",
            "code table 3.20=255 Missing",
            "code table 3.20=2",
        };

        for (int i = 0; i < NUM_3_20+1; i++) {
            sec3[59] = values_3_20[i];
            f_code_table_3_20(call_ARG0(inv_out,local));
            if (strcmp(inv_out, exp_inv_out[i]) != 0) {
                printf("Test failed for mode >= 0. Expected \"%s\", but got \"%s\".\n",
                        exp_inv_out[i], inv_out);
                return 1;
            }
        }
    }
    printf("Testing code_table_3_21()...\n");
    {
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        int val = 1;
        int ret;

        sec[3] = sec3;

        for (int i = 0; i < NUM_3_1; i++) {
            sec3[12] = (values_3_1[i] >> 8) & 0xff;
            sec3[13] = values_3_1[i] & 0xff;
            if (values_3_1[i] == 1000 || values_3_1[i] == 1200) {
                int exp_loc;
                if (values_3_1[i] == 1000) {
                    exp_loc = 63;
                } else {
                    exp_loc = 39;
                }
                sec3[exp_loc] = val;
                ret = code_table_3_21(sec);
                if (ret != val) {
                    printf("Test failed for gdt = %u. Expected %d, but got %d.\n",
                           values_3_1[i], val, ret);
                    return 1;
                }
                sec3[exp_loc] = 0;
            } else {
                ret = code_table_3_21(sec);
                if (ret != -1) {
                    printf("Test failed for gdt = %u. Expected -1, but got %d.\n",
                           values_3_1[i], ret);
                    return 1;
                }
            }
        }
    }
    printf("Testing f_code_table_3_21()...\n");
    {
        int mode;
        unsigned char sec3[SEC3_LEN] = {0};
        unsigned char *sec[10] = {0};
        float *data = NULL;
        unsigned int ndata = 0;
        char inv_out[BUFF_SIZE] = "";
        void **local = NULL;

        sec[3] = sec3;
        sec3[12] = (1000 >> 8) & 0xff;
        sec3[13] = 1000 & 0xff;

        /* Testing with mode < 0. Should do nothing. */
        mode = -1;
        f_code_table_3_21(call_ARG0(inv_out,local));

        if (inv_out[0] != '\0') {
            printf("Test failed for mode < 0. Expected empty inv_out, "
                        "but got \"%s\".\n", inv_out);
            return 1;
        }

        /* Testing with mode >= 0. */
        mode = 0;

        const char *exp_inv_out[NUM_3_21+1] = {
            "code table 3.21=0 Explicit coordinate values set",
            "code table 3.21=1 Linear coordinates f(1) = C1, f(n) = f(n-1) + C2",
            "code table 3.21=11 Geometric coordinates f(1) = C1, f(n) = C2 x f(n-1)",
            "code table 3.21=255 Missing",
            "code table 3.21=2"
        };

        for (int i = 0; i < NUM_3_21+1; i++) {
            sec3[63] = values_3_21[i];
            f_code_table_3_21(call_ARG0(inv_out,local));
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
