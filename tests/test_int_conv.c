/**
 * This is a test for the wgrib2 project. It tests various integer conversion routines.
 * Alyson Stahl, 11/2026
 */

#include <stdio.h>
#include <setjmp.h>
#include "wgrib2.h"
#include <limits.h>
#include <string.h>
#include <math.h>

#define ERR_TOL 1e-6
extern jmp_buf fatal_err;

int
main()
{
    printf("Testing int1() and int1_char()...\n");
    {
        int i;
        unsigned char encoded[1];
        int decoded;

        /** Testing with i > 0 */
        i = 1;
        int1_char(i, encoded);
        decoded = int1(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 1;
        }

        /** Testing with i < 0 */
        i = -1;
        int1_char(i, encoded);
        decoded = int1(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 1;
        }

        /** Testing with i = 0 */
        i = 0;
        int1_char(i, encoded);
        decoded = int1(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 1;
        }

        /** Testing with i = 127 (upper bound)*/
        i = 127;
        int1_char(i, encoded);
        decoded = int1(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 1;
        }

        /** Testing with i = -127 (lower bound) */
        i = -127;
        int1_char(i, encoded);
        decoded = int1(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 1;
        }

        /** Testing with i > 127 (throws fatal_error) */
        i = 128;
        if (setjmp(fatal_err) == 0) {
            int1_char(128, encoded);
            printf("Failed: expected fatal_error for i = %d\n", i);
            return 1;
        }

        /** Testing with i < -127 (throws fatal_error) */
        i = -128;
        if (setjmp(fatal_err) == 0) {
            int1_char(i, encoded);
            printf("Failed: expected fatal_error for i = %d\n", i);
            return 1;
        }
        
    }
    printf("Testing int2() and int2_char()...\n");
    {
        int i;
        unsigned char encoded[2];
        int decoded;

        /** Testing with i > 0 */
        i = 1;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }

        /** Testing with i < 0 */
        i = -1;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }

        /** Testing with i = 0 */
        i = 0;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }

        /** Testing with i = 128 (above upper bound for int1) */
        i = 128;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }

        /** Testing with i = -128 (below lower bound for int1) */
        i = -128;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }

        /** Testing with i = 32767 (upper bound for int2) */
        i = 32767;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }
        
        /** Testing with i = -32767 (lower bound for int2) */
        i = -32767;
        int2_char(i, encoded);
        decoded = int2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 2;
        }

        /** Testing int2_char() with i > 32767  */
        i = 32768;
        int2_char(i, encoded);
        if (encoded[0] != 0x00 || encoded[1] != 0x00) {
            printf("int2_char failed for i > 32767\n");
            return 2;
        }

        /** Testing int2_char() with i < -32767  */
        i = -32768;
        int2_char(i, encoded);
        if (encoded[0] != 0x80 || encoded[1] != 0x00) {
            printf("int2_char failed for i < -32767\n");
            return 2;
        }
    
    }
    printf("Testing int4() and int_char()...\n");
    {
        int i;
        unsigned char encoded[4];
        int decoded;

        /** Testing with i > 0 */
        i = 1;
        int_char(i, encoded);
        decoded = int4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 3;
        }

        /** Testing with i < 0 */
        i = -1;
        int_char(i, encoded);
        decoded = int4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 3;
        }

        /** Testing with i = 0 */
        i = 0;
        int_char(i, encoded);
        decoded = int4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 3;
        }

        /** Testing with i = 32768 (above upper bound for int2) */
        i = 32768;
        int_char(i, encoded);
        decoded = int4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 3;
        }

        /** Testing with i = -32768 (below lower bound for int2) */
        i = -32768;
        int_char(i, encoded);
        decoded = int4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 3;
        }
    }
    printf("Testing int_n()...\n");
    {
        int i, n;
        unsigned char encoded1[1];
        unsigned char encoded2[2];
        unsigned char encoded4[4];
        int decoded;

        /** Testing with n = 1 and i < 0 */
        i = -1;
        n = 1;
        int1_char(i, encoded1);
        decoded = int_n(encoded1, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 4;
        }

        /** Testing with n = 1 and i > 0 */
        i = 1;
        n = 1;
        int1_char(i, encoded1);
        decoded = int_n(encoded1, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 4;
        }

        /** Testing with n = 2 and i < 0 */
        i = -1;
        n = 2;
        int2_char(i, encoded2);
        decoded = int_n(encoded2, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 4;
        }

        /** Testing with n = 2 and i > 0 */
        i = 1;
        n = 2;
        int2_char(i, encoded2);
        decoded = int_n(encoded2, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 4;
        }

        /** Testing with n = 4 and i < 0 */
        i = -1;
        n = 4;
        int_char(i, encoded4);
        decoded = int_n(encoded4, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 4;
        }

        /** Testing with n = 4 and i > 0 */
        i = 1;
        n = 4;
        int_char(i, encoded4);
        decoded = int_n(encoded4, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 4;
        }

        /** Testing with n = 0 (should return 0) */
        n = 0;
        decoded = int_n(encoded1, n);
        if (decoded != 0) {
            printf("Failed: expected %d, got %d\n", 0, decoded);
            return 4;
        }
    }
    printf("Testing uint2() and uint2_char()...\n");
    {
        int i;
        unsigned char encoded[2];
        int decoded;

        /** Testing with i = 0 */
        i = 0;
        uint2_char(i, encoded);
        decoded = uint2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 5;
        }

        /** Testing with 255 < i < 65535 */
        i = 500;
        uint2_char(i, encoded);
        decoded = uint2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 5;
        }

        /** Testing with i = 65535 */
        i = 65535;
        uint2_char(i, encoded);
        decoded = uint2(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 5;
        }

        /** Testing with i > 65535 */
        i = 65536;
        uint2_char(i, encoded);
        if (encoded[0] != 0x00 || encoded[1] != 0x00) {
            printf("uint2_char failed for i > 65535\n");
            return 5;
        }
    }
    printf("Testing uint4() and uint_char()...\n");
    {
        int i;
        unsigned char encoded[4];
        int decoded;

        /** Testing with i = 0 */
        i = 0;
        uint_char(i, encoded);
        decoded = uint4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 6;
        }

        /** Testing with 65535 < i < 4294967295 */
        i = 70000;
        uint_char(i, encoded);
        decoded = uint4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 6;
        }

        /** Testing with i = 4294967295 */
        i = 4294967295;
        uint_char(i, encoded);
        decoded = uint4(encoded);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 6;
        }
#if UINT_MAX > 4294967295ULL
        /** Testing with i > 4294967295 */
        i = 4294967296ULL;
        uint_char(i, encoded);
        if (encoded[0] != 0x00 || encoded[1] != 0x00 || encoded[2] != 0x00 || encoded[3] != 0x00) {
            printf("uint4_char failed for i > 4294967295\n");
            return 6;
        }
#endif
    }
    printf("Testing uint8() and uint8_char()...\n");
    {
        unsigned long int i;
        unsigned char encoded[8];
        unsigned long int decoded;

        /** Testing with i = 0 */
        i = 0;
        uint8_char(i, encoded);
        decoded = uint8(encoded);
        if (decoded != i) {
            printf("Failed: expected %lu, got %lu\n", i, decoded);
            return 7;
        }

        /** Testing with 65535 < i < 4294967295 */
        i = 70000;
        uint8_char(i, encoded);
        decoded = uint8(encoded);
        if (decoded != i) {
            printf("Failed: expected %lu, got %lu\n", i, decoded);
            return 7;
        }

        /** Testing with i = 4294967295 */
        i = 4294967295;
        uint8_char(i, encoded);
        decoded = uint8(encoded);
        if (decoded != i) {
            printf("Failed: expected %lu, got %lu\n", i, decoded);
            return 7;
        }

#if (ULONG_MAX == 4294967295UL) 
        /** Testing with i > 4294967295 (should throw fatal_error) */
        i = 4294967296;
        if (setjmp(fatal_err) == 0) {
            uint8_char(i, encoded);
            printf("Failed: expected fatal_error for i = %lu\n", i);
            return 7;
        }
#else
        /** Testing with i > 4294967295 for systems where ULONG_MAX > 4294967295 */
        i = 4294967296;
        uint8_char(i, encoded);
        decoded = uint8(encoded);
        if (decoded != i) {
            printf("Failed: expected %lu, got %lu\n", i, decoded);
            return 7;
        }

        /** Testing with i = ULONG_MAX */
        i = ULONG_MAX;
        uint8_char(i, encoded);
        decoded = uint8(encoded);
        if (decoded != i) {
            printf("Failed: expected %lu, got %lu\n", i, decoded);
            return 7;
        }

        /** Testing with i > ULONG_MAX */
        i = ULONG_MAX + 1;
        uint8_char(i, encoded);
        if (encoded[0] != 0x00 || encoded[1] != 0x00 || encoded[2] != 0x00 || encoded[3] != 0x00 ||
            encoded[4] != 0x00 || encoded[5] != 0x00 || encoded[6] != 0x00 || encoded[7] != 0x00) {
            printf("uint8_char failed for i > ULONG_MAX\n");
            return 7;
        }
#endif
    }
    printf("Testing uint_n()...\n");
    {
        int i, n;
        unsigned char encoded2[2];
        unsigned char encoded4[4];
        int decoded;

        /** Testing with i = 0 and n = 2 */
        i = 0;
        n = 2;
        uint2_char(i, encoded2);
        decoded = uint_n(encoded2, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 8;
        }

        /** Testing with i > 0 and n = 2 */
        i = 300;
        n = 2;
        uint2_char(i, encoded2);
        decoded = uint_n(encoded2, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 8;
        }

        /** Testing with i = 0 and n = 4 */
        i = 0;
        n = 4;
        uint_char(i, encoded4);
        decoded = uint_n(encoded4, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 8;
        }
        
        /** Testing with i > 0 and n = 4 */
        i = 70000;
        n = 4;
        uint_char(i, encoded4);
        decoded = uint_n(encoded4, n);
        if (decoded != i) {
            printf("Failed: expected %d, got %d\n", i, decoded);
            return 8;
        }

        /** Testing with n = 0 (should return 0) */
        n = 0;
        decoded = uint_n(encoded2, n);
        if (decoded != 0) {
            printf("Failed: expected %d, got %d\n", 0, decoded);
            return 4;
        }

    }
    printf("Testing is_uint()...\n");
    {
        int ret;
        const char *p;

        /** Testing with empty string. Returns 0 */
        p = "";
        ret = is_uint(p);
        if (ret != 0) {
            printf("is_uint() returned 1 for empty string\n");
            return 9;
        }

        /** Testing with string of unsigned integer. Returns 1 */
        p = "12345";
        ret = is_uint(p);
        if (ret != 1) {
            printf("is_uint() returned 0 for unsigned integer string\n");
            return 9;
        }

        /** Testing with string containing non-digit characters. Returns 0 */
        p = "123a45";
        ret = is_uint(p);
        if (ret != 0) {
            printf("is_uint() returned 1 for string with non-digit characters\n");
            return 9;
        }

        /** Testying with string representing signed integer. Returns 0 */
        p = "-12345";
        ret = is_uint(p);
        if (ret != 0) {
            printf("is_uint() returned 1 for string representing signed integer\n");
            return 9;
        }

    }
    printf("Testing is_missing()...\n");
    {
        int ret;
        int len = 3;
        unsigned const char p1[3] = {1, 1, 1};
        unsigned const char p2[3] = {255, 255, 1};
        unsigned const char p3[3] = {255, 255, 255};

        /** Testing with all bytes present. Returns 0 */
        ret = is_missing(p1, len);
        if (ret != 0) {
            printf("is_missing() returned 1 for all bytes present\n");
            return 10;
        }

        /** Testing with some bytes missing. Returns 0 */
        ret = is_missing(p2, len);
        if (ret != 0) {
            printf("is_missing() returned 0 for some bytes missing\n");
            return 10;
        }

        /** Testing with all bytes missing. Returns 1 */
        ret = is_missing(p3, len);
        if (ret != 1) {
            printf("is_missing() returned 0 for all bytes missing\n");
            return 10;
        }
    }
    printf("Testing uint4_missing()...\n");
    {
        int ret;
        unsigned char missing[4] = {0xff, 0xff, 0xff, 0xff};
        unsigned char present[4] = {0x00, 0x00, 0x00, 0x01};

        /** Testing with all bytes missing. */
        ret = uint4_missing(missing);
        if (ret != 0) {
            printf("uint4_missing() returned %d for all bytes missing\n", ret);
            return 11;
        }

        /** Testing with some bytes present. */
        ret = uint4_missing(present);
        if (ret != 1) {
            printf("uint4_missing() returned %d, expected 1\n", ret);
            return 11;
        }
    }
    printf("Testing int4_comp()...\n");
    {
        unsigned const char p1[4] = {0xff, 0xff, 0xff, 0xff};
        unsigned const char p2[4] = {0x00, 0x00, 0x00, 0x01};
        unsigned const char p3[4]     = {0x00, 0x00, 0x00, 0x00};
        int decoded;

        /** Testing with i < 0 */
        decoded = int4_comp(p1);
        if (decoded != -1) {
            printf("Failed: expected -1, got %d\n", decoded);
            return 12;
        }

        /** Testing with i > 0 */
        decoded = int4_comp(p2);
        if (decoded != 1) {
            printf("Failed: expected 1, got %d\n", decoded);
            return 12;
        }

        /** Testing with i = 0 */
        decoded = int4_comp(p3);
        if (decoded != 0) {
            printf("Failed: expected 0, got %d\n", decoded);
            return 12;
        }
    }
    printf("Testing nx_str()...\n");
    {
        const char *ret;

        /** Testing with nx = 0 */
        ret = nx_str(0);
        if (strcmp(ret, "-1") != 0) {
            printf("Expected -1, got %s\n", ret);
            return 13;
        }

        /** Testing with nx > 0 */
        ret = nx_str(300);
        if (strcmp(ret, "300") != 0) {
            printf("Expected 300, got %s\n", ret);
            return 13;
        }
    }
    printf("Testing ny_str()...\n");
    {
        const char *ret;

        /** Testing with ny = 0 */
        ret = ny_str(0);
        if (strcmp(ret, "-1") != 0) {
            printf("Expected -1, got %s\n", ret);
            return 14;
        }

        /** Testing with ny > 0 */
        ret = ny_str(300);
        if (strcmp(ret, "300") != 0) {
            printf("Expected 300, got %s\n", ret);
            return 14;
        }
    }
    printf("Testing sub_angle()...\n");
    {
        unsigned char zero[4] = {0, 0, 0, 0};
        unsigned char missing[4] = {255, 255, 255, 255};
        unsigned char positive[4] = {0, 0, 0, 60};
        unsigned char negative[4] = {0, 0, 0, -60};
        int ret;

        /** Testing with all zeros. */
        ret = sub_angle(zero);
        if (ret != 1) {
            printf("Expected 1, got %d\n", ret);
            return 15;
        }

        /** Testing with all missing. */
        ret = sub_angle(missing);
        if (ret != 1000000) {
            printf("Expected 1000000, got %d\n", ret);
            return 15;
        }

        /** Testing with positive value. */
        ret = sub_angle(positive);
        if (ret != 60) {
            printf("Expected 60, got %d\n", ret);
            return 15;
        }

        /** Testing with negative value. */
        ret = sub_angle(negative);
        if (ret != 196) {
            printf("Expected 196, got %d\n", ret);
            return 15;
        }
    }
    printf("Testing Int_Power()...\n");
    {
        double x;
        int y;
        double ret;
        

        /** Testing with y > 0 (odd) */
        x = 2.10;
        y = 3;

        ret = Int_Power(x, y);
        if (fabs(ret - 9.261) > ERR_TOL) {
            printf("Expected 9.261000, but got  %.6f\n", ret);
            return 16;
        }

        /** Testing with  y > 0 (even) */
        x = 3.0;
        y = 2;
        ret = Int_Power(x, y);
        if (fabs(ret - 9.0) > ERR_TOL) {
            printf("Expected 9.000000, but got  %.6f\n", ret);
            return 16;
        }

        /** Testing with y < 0 */
        x = 2.0;
        y = -2;
        ret = Int_Power(x, y);
        if (fabs(ret - 0.25) > ERR_TOL) {
            printf("Expected 0.250000, but got  %.6f\n", ret);
            return 16;
        }

        /** Testing with y == 0 */
        x = 2.0;
        y = 0;
        ret = Int_Power(x, y);
        if (fabs(ret - 1.0) > ERR_TOL) {
            printf("Expected 1.000000, but got  %.6f\n", ret);
            return 16;
        }

    }
    printf("Testing scaled2flt() and flt2scaled()...\n");
    {
        float input, decoded;
        int scale_factor;
        int scaled;

        /** Testing with non-zero scale factor. */
        scale_factor = 2;
        input = 1.25f;

        scaled = flt2scaled(scale_factor, input);
        decoded = scaled2flt(scale_factor, scaled);

        if (fabsf(decoded - input) > ERR_TOL) {
            printf("Expected %f, got %.6f\n", input, decoded);
            return 17;
        }

        /** Testing with scale_factor = 0 */
        scale_factor = 0;
        input = 125.0f;

        scaled = flt2scaled(scale_factor, input);
        decoded = scaled2flt(scale_factor, scaled);

        if (fabsf(decoded - input) > ERR_TOL) {
            printf("Expected %f, got %.6f\n", input, decoded);
            return 17;
        }

    }
    printf("Testing scaled2dbl()...\n");
    {
        int scale_factor, scale_value;
        double decoded;

        /** Testing with non-zero scale factor. */
        scale_factor = 2;
        scale_value = 9;

        decoded = scaled2dbl(scale_factor, scale_value);
        if (fabsf(decoded - 0.09) > ERR_TOL) {
            printf("Expected 0.09, got %.6f\n", decoded);
            return 18;
        }

        /** Testing with scale_factor = 0 */
        scale_factor = 0;
        scale_value = 6;

        decoded = scaled2dbl(scale_factor, scale_value);
        if (fabsf(decoded - 6.0) > ERR_TOL) {
            printf("Expected 6.0, got %.6f\n", decoded);
            return 18;
        }
    }
    printf("Testing scaled_char()...\n");
    {
        int scale_factor, scale_value;
        unsigned char p1[4];
        unsigned char p2[5];

        /** Testing with undefined scale_factor */
        scale_factor = 255;
        scale_value = 1;

        scaled_char(scale_factor, scale_value, p1);

        if (p1[0] != 255 || p1[1] != 255 || p1[2] != 255 || p1[3] != 255) {
            printf("scaled_char() failed for scale_factor = 255\n");
            return 19;
        }

        /** Testing with defined scale_factor */
        scale_factor = 2;
        scale_value = 125;

        scaled_char(scale_factor, scale_value, p2);

        if (p2[0] != 0x02 || p2[1] != 0x00 || p2[2] != 0x00 || p2[3] != 0x00 || p2[4] != 0x7d) {
            printf("scaled_char failed for scale factor 2 and value 125\n");
            return 19;
        }
    }
    printf("Testing best_scaled_value()...\n");
    {
        double val;
        int scale_factor, scale_value;
        int ret;

        /** Testing happy path. */
        val = 12.5;
        ret = best_scaled_value(val, &scale_factor, &scale_value);

        if (ret != 0) {
            printf("best_scaled_value() returned %d, expected 0.\n", ret);
            return 20;
        }
        if (scale_factor != 1 || scale_value != 125) {
            printf("Expected scale_factor = 1, scale_value = 125\n");
            printf("Got scale_factor = %d, scale_value = %d\n", scale_factor, scale_value);
            return 20;
        }

        /** Testing with val > INT_MAX */
        val = (double)INT_MAX * 2.0;
        int expected = (int)floor(val * 0.1 + 0.5);
        ret = best_scaled_value(val, &scale_factor, &scale_value);

        if (ret != 0) {
            printf("best_scaled_value() returned %d, expected 0.\n", ret);
            return 20;
        }
        if (scale_factor != -1 || scale_value != expected) {
            printf("Expected scale_factor = -1, scale_value = %d\n", expected);
            printf("Got scale_factor = %d, scale_value = %d\n", scale_factor, scale_value);
            return 20;
        }

        /** Testing with val = 0.0 */
        val = 0.0;
        ret = best_scaled_value(val, &scale_factor, &scale_value);

        if (ret != 0) {
            printf("best_scaled_value() returned %d, expected 0.\n", ret);
            return 20;
        }
        if (scale_factor != 0 || scale_value != 0) {
            printf("Expected scale_factor = 0, scale_value = 0\n");
            printf("Got scale_factor = %d, scale_value = %d\n", scale_factor, scale_value);
            return 20;
        }

        /** Testign with val = INFINITY */
        if (setjmp(fatal_err) == 0) {
            best_scaled_value(INFINITY, &scale_factor, &scale_value);
            printf("Expected fatal_error for infinity\n");
            return 20;
        }
    }
    printf("SUCCESS!\n");
    return 0;
}