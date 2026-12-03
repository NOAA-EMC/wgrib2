/**
 * This is a test for the wgrib2 project. It tests command line options that
 * set various run flags.
 * 
 * Alyson Stahl, 11/2026
 */

#include <stdio.h>
#include <setjmp.h>
#include "wgrib2.h"
#include "fnlist.h"

extern jmp_buf fatal_err;

extern unsigned int last_message;
extern int run_flag;
extern int ieee_little_endian;
extern int check_pdt_size_flag;
extern int use_gctpc;
extern int header;
extern int fix_undef_flag;
extern int flush_mode;
extern int use_g2clib;
extern int use_bitmap;
extern int only_submsg;
extern int file_append;
extern int tigge;

int
main()
{
    printf("Testing f_if_delayed_error() and f_reset_delayed_error()\n");
    {
        int mode = -1;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        run_flag = -1;
        last_message = 0;

        /** f_if_delayed_error() should not set run_flag for mode < 0. */
        f_if_delayed_error(call_ARG0(inv_out,local));

        if (run_flag != -1) {
            printf("f_if_delayed_error() failed for mode < 0.\n");
            printf("Expected run_flag = -1, but got: %d\n", run_flag);
            return 1;
        }

        /** f_if_delayed_error() should set run_flag = 0 for last_message = 0. */
        mode = 0;
        f_if_delayed_error(call_ARG0(inv_out,local));

        if (run_flag != 0) {
            printf("f_if_delayed_error() failed for last_message = 0.\n");
            printf("Expected run_flag = 0, but got: %d\n", run_flag);
            return 1;
        }

        /** f_reset_delayed_error() should do nothing if last_message = 0.  */
        last_message = 0;
        f_reset_delayed_error(call_ARG0(inv_out,local));

        if (last_message != 0) {
            printf("f_reset_delayed_error() failed for last_message = 0.\n");
            printf("Expected last_message = 0, but got: %d\n", last_message);
            return 1;
        }

        /** f_if_delayed_error() should set run_flag = 1 for last_message > 0. */
        last_message = DELAYED_PDT_SIZE_ERR;
        f_if_delayed_error(call_ARG0(inv_out,local));

        if (run_flag != 1) {
            printf("f_if_delayed_error() failed for last_message > 0.\n");
            printf("Expected run_flag = 1, but got: %d\n", run_flag);
            return 1;
        }

        /** f_reset_delayed_error() should do nothing if mode < 0.  */
        mode = -1;
        f_reset_delayed_error(call_ARG0(inv_out,local));

        if (last_message != DELAYED_PDT_SIZE_ERR) {
            printf("f_reset_delayed_error() failed for mode < 0.\n");
            printf("Expected last_message = %d, but got: %d\n", DELAYED_PDT_SIZE_ERR, last_message);
            return 1;
        }

        /** f_reset_delayed_error() should reset last_message for mode >= 0. */
        mode = 0;
        f_reset_delayed_error(call_ARG0(inv_out,local));

        if (last_message != 0) {
            printf("f_reset_delayed_error() failed for mode >= 0.\n");
            printf("Expected last_message = 0, but got: %d\n", last_message);
            return 1;
        }

    }
    printf("Testing f_check_pdt_size()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value. */
        check_pdt_size_flag = 1;

        /** Calling with X = 1 should do nothing. */
        f_check_pdt_size(call_ARG1(inv_out,local,"1"));

        if (check_pdt_size_flag != 1) {
            printf("f_check_pdt_size() failed for X = 1.\n");
            printf("Expected check_pdt_size_flag = 1, but got: %d\n", check_pdt_size_flag);
            return 1;
        }

        /** Calling with X = 0 should set check_pdt_size_flag = 0. */
        f_check_pdt_size(call_ARG1(inv_out,local,"0"));

        if (check_pdt_size_flag != 0) {
            printf("f_check_pdt_size() failed for X = 0.\n");
            printf("Expected check_pdt_size_flag = 0, but got: %d\n", check_pdt_size_flag);
            return 1;
        }

        /** Calling with X = 1 should set check_pdt_size_flag = 1. */
        f_check_pdt_size(call_ARG1(inv_out,local,"1"));

        if (check_pdt_size_flag != 1) {
            printf("f_check_pdt_size() failed for X = 1.\n");
            printf("Expected check_pdt_size_flag = 1, but got: %d\n", check_pdt_size_flag);
            return 1;
        }

        /** Calling with invalid string should set check_pdt_size_flag = 0. */
        f_check_pdt_size(call_ARG1(inv_out,local,"a"));

        if (check_pdt_size_flag != 0) {
            printf("f_check_pdt_size() failed for invalid string.\n");
            printf("Expected check_pdt_size_flag = 0, but got: %d\n", check_pdt_size_flag);
            return 1;
        }
    }
    printf("Testing f_gctpc()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        use_gctpc = 1;

        /** Calling with X = 0 should set use_gctpc = 0. */
        f_gctpc(call_ARG1(inv_out,local,"0"));

        if (use_gctpc != 0) {
            printf("f_gctpc() failed for X = 0.\n");
            printf("Expected use_gctpc = 0, but got: %d\n", use_gctpc);
            return 1;
        }

        /** Calling with X = 1 should set use_gctpc = 1. */
        f_gctpc(call_ARG1(inv_out,local,"1"));

        if (use_gctpc != 1) {
            printf("f_gctpc() failed for X = 1.\n");
            printf("Expected use_gctpc = 1, but got: %d\n", use_gctpc);
            return 1;
        }

        /** Calling with invalid string should set use_gctpc = 0. */
        f_gctpc(call_ARG1(inv_out,local,"a"));

        if (use_gctpc != 0) {
            printf("f_gctpc() failed for invalid string.\n");
            printf("Expected use_gctpc = 0, but got: %d\n", use_gctpc);
            return 1;
        }

    }
    printf("Testing f_header() & f_no_header()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value */
        header = 1;

        /** Calling f_header() should not change header. */
        f_header(call_ARG0(inv_out,local));

        if (header != 1) {
            printf("f_header() failed with initial header = 1.\n");
            printf("Expected header = 1, but got: %d\n", header);
            return 1;
        }

        /** Calling f_no_header() should set header = 0. */
        f_no_header(call_ARG0(inv_out,local));

        if (header != 0) {
            printf("f_no_header() failed with initial header = 1.\n");
            printf("Expected header = 0, but got: %d\n", header);
            return 1;
        }

        /** Calling f_no_header() again should not do anything. */
        f_no_header(call_ARG0(inv_out,local));

        if (header != 0) {
            printf("f_no_header() failed with initial header = 0.\n");
            printf("Expected header = 0, but got: %d\n", header);
            return 1;
        }

        /** Calling f_header() should set header = 1. */
        f_header(call_ARG0(inv_out,local));

        if (header != 1) {
            printf("f_header() failed with initial header = 0.\n");
            printf("Expected header = 1, but got: %d\n", header);
            return 1;
        }
    }
    printf("Testing f_little_endian() & f_big_endian()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value */
        ieee_little_endian = 0;

        /** Calling f_big_endian() should not change ieee_little_endian. */
        f_big_endian(call_ARG0(inv_out,local));

        if (ieee_little_endian != 0) {
            printf("f_big_endian() failed with initial ieee_little_endian = 0.\n");
            printf("Expected ieee_little_endian = 0, but got: %d\n", ieee_little_endian);
            return 1;
        }

        /** Calling f_little_endian() should set ieee_little_endian = 1. */
        f_little_endian(call_ARG0(inv_out,local));

        if (ieee_little_endian != 1) {
            printf("f_little_endian() failed with initial ieee_little_endian = 0.\n");
            printf("Expected ieee_little_endian = 1, but got: %d\n", ieee_little_endian);
            return 1;
        }

        /** Calling f_little_endian() again should not do anything. */
        f_little_endian(call_ARG0(inv_out,local));

        if (ieee_little_endian != 1) {
            printf("f_little_endian() failed with initial ieee_little_endian = 1.\n");
            printf("Expected ieee_little_endian = 1, but got: %d\n", ieee_little_endian);
            return 1;
        }

        /** Calling f_big_endian() should set ieee_little_endian = 0. */
        f_big_endian(call_ARG0(inv_out,local));

        if (ieee_little_endian != 0) {
            printf("f_big_endian() failed with initial ieee_little_endian = 1.\n");
            printf("Expected ieee_little_endian = 0, but got: %d\n", ieee_little_endian);
            return 1;
        }
    }
    printf("Testing f_fix_undef()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value */
        fix_undef_flag = 0;

        /** Calling f_fix_undef() should set fix_undef_flag = 1. */
        f_fix_undef(call_ARG0(inv_out,local));

        if (fix_undef_flag != 1) {
            printf("f_fix_undef() failed with initial fix_undef_flag = 0.\n");
            printf("Expected fix_undef_flag = 1, but got: %d\n", fix_undef_flag);
            return 1;
        }

        /** Calling it again should not do anything. */
        f_fix_undef(call_ARG0(inv_out,local));

        if (fix_undef_flag != 1) {
            printf("f_fix_undef() failed when called again with fix_undef_flag = 1.\n");
            printf("Expected fix_undef_flag = 1, but got: %d\n", fix_undef_flag);
            return 1;
        }
    }
    printf("Testing f_flush() & f_no_flush()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value */
        flush_mode = 0;
        
        /** Calling f_flush() should set flush_mode = 1. */
        f_flush(call_ARG0(inv_out,local));

        if (flush_mode != 1) {
            printf("f_flush() failed with initial flush_mode = 0.\n");
            printf("Expected flush_mode = 1, but got: %d\n", flush_mode);
            return 1;
        }

        /** Calling f_flush() again should not do anything. */
        f_flush(call_ARG0(inv_out,local));

        if (flush_mode != 1) {
            printf("f_flush() failed with initial flush_mode = 1.\n");
            printf("Expected flush_mode = 1, but got: %d\n", flush_mode);
            return 1;
        }

        /** Calling f_no_flush() should set flush_mode = 0. */
        f_no_flush(call_ARG0(inv_out,local));

        if (flush_mode != 0) {
            printf("f_no_flush() failed with initial flush_mode = 1.\n");
            printf("Expected flush_mode = 0, but got: %d\n", flush_mode);
            return 1;
        }

        /** Calling f_no_flush() again should not do anything. */
        f_no_flush(call_ARG0(inv_out,local));

        if (flush_mode != 0) {
            printf("f_no_flush() failed with initial flush_mode = 0.\n");
            printf("Expected flush_mode = 0, but got: %d\n", flush_mode);
            return 1;
        }
    }
    printf("Testing f_g2clib()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value */
        use_g2clib = 0;

        /** Calling with X = 1 should set use_g2clib = 1. */
        f_g2clib(call_ARG1(inv_out,local,"1"));

        if (use_g2clib != 1) {
            printf("f_g2clib() failed for X = 1.\n");
            printf("Expected use_g2clib = 1, but got: %d\n", use_g2clib);
            return 1;
        }

        /** Calling with X = 0 should set use_g2clib = 0. */
        f_g2clib(call_ARG1(inv_out,local,"0"));

        if (use_g2clib != 0) {
            printf("f_g2clib() failed for X = 0.\n");
            printf("Expected use_g2clib = 0, but got: %d\n", use_g2clib);
            return 1;
        }
#ifdef USE_G2CLIB
        /** Calling with X = 2 should set use_g2clib = 2. */
        f_g2clib(call_ARG1(inv_out,local,"2"));

        if (use_g2clib != 2) {
            printf("f_g2clib() failed for X = 2.\n");
            printf("Expected use_g2clib = 2, but got: %d\n", use_g2clib);
            return 1;
        }
#else
        /** Calling with X = 2 should result in fatal error. */
        if (setjmp(fatal_err) == 0) {
            f_g2clib(call_ARG1(inv_out,local,"2"));
            printf("f_g2clib() did not result in fatal error for X = 2 and g2clib not installed.\n");
            return 1;
        }
#endif

        /** Calling with invalid option should result in fatal error. */
        if (setjmp(fatal_err) == 0) {
            f_g2clib(call_ARG1(inv_out,local,"3"));
            printf("f_g2clib() did not result in fatal error for invalid option.\n");
            return 1;
        }
    }
    printf("Testing f_set_bitmap()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        use_bitmap = 1;

        /** Calling with X = 1 should not do anything. */
        f_set_bitmap(call_ARG1(inv_out,local,"1"));

        if (use_bitmap != 1) {
            printf("f_set_bitmap() failed for X = 1.\n");
            printf("Expected use_bitmap = 1, but got: %d\n", use_bitmap);
            return 1;
        }

        /** Calling with X = 0 and mode < -1 should not do anything. */
        mode = -2;
        f_set_bitmap(call_ARG1(inv_out,local,"0"));

        if (use_bitmap != 1) {
            printf("f_set_bitmap() failed for mode < -1.\n");
            printf("Expected use_bitmap = 1, but got: %d\n", use_bitmap);
            return 1;
        }

        /** Calling with X = 0 and mode >= -1 should set use_bitmap = 0. */
        mode = 0;
        f_set_bitmap(call_ARG1(inv_out,local,"0"));

        if (use_bitmap != 0) {
            printf("f_set_bitmap() failed for X = 0.\n");
            printf("Expected use_bitmap = 0, but got: %d\n", use_bitmap);
            return 1;
        }

        /** Calling with invalid option should set use_bitmap = 0. */
        f_set_bitmap(call_ARG1(inv_out,local,"a"));

        if (use_bitmap != 0) {
            printf("f_set_bitmap() failed for invalid option.\n");
            printf("Expected use_bitmap = 0, but got: %d\n", use_bitmap);
            return 1;
        }
        
    }
    printf("Testing f_submsg()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;

        /** Default value */
        only_submsg = 0;

        /** Calling with X = 1 should set only_submsg = 1. */
        f_submsg(call_ARG1(inv_out,local,"1"));

        if (only_submsg != 1) {
            printf("f_submsg() failed for X = 1.\n");
            printf("Expected only_submsg = 1, but got: %d\n", only_submsg);
            return 1;
        }

        /** Calling with X = 0 should set only_submsg = 0. */
        f_submsg(call_ARG1(inv_out,local,"0"));

        if (only_submsg != 0) {
            printf("f_submsg() failed for X = 0.\n");
            printf("Expected only_submsg = 0, but got: %d\n", only_submsg);
            return 1;
        }

        /** Calling with X > 0 should set only_submsg = N. */
        f_submsg(call_ARG1(inv_out,local,"100"));

        if (only_submsg != 100) {
            printf("f_submsg() failed for X > 0.\n");
            printf("Expected only_submsg = 100, but got: %d\n", only_submsg);
            return 1;
        }

        /** Calling with invalid option should set only_submsg = 0. */
        f_submsg(call_ARG1(inv_out,local,"a"));

        if (only_submsg != 0) {
            printf("f_submsg() failed for invalid option.\n");
            printf("Expected only_submsg = 0, but got: %d\n", only_submsg);
            return 1;
        }
    }
    printf("Testing f_append() and f_no_append()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;   
        
        /** Default value */
        file_append = 0;

        /** Calling f_append() should not do anything if mode != -1. */
        f_append(call_ARG0(inv_out,local));

        if (file_append != 0) {
            printf("f_append() failed for mode != -1.\n");
            printf("Expected file_append = 0, but got: %d\n", file_append);
            return 1;
        }

        /** Calling f_append() should set file_append = 1 if mode = -1. */
        mode = -1;
        f_append(call_ARG0(inv_out,local));

        if (file_append != 1) {
            printf("f_append() failed for initial file_append = 0.\n");
            printf("Expected file_append = 1, but got: %d\n", file_append);
            return 1;
        }

        /** Calling f_append() again should not do anything. */
        f_append(call_ARG0(inv_out,local));

        if (file_append != 1) {
            printf("f_append() failed initial file_append = 1.\n");
            printf("Expected file_append = 1, but got: %d\n", file_append);
            return 1;
        }

        /** Calling f_no_append() should not do anything if mode != -1. */
        mode = 0;
        f_no_append(call_ARG0(inv_out,local));

        if (file_append != 1) {
            printf("f_no_append() failed for mode != -1.\n");
            printf("Expected file_append = 1, but got: %d\n", file_append);
            return 1;
        }

        /** Calling f_no_append() should set file_append = 0 if mode = -1. */
        mode = -1;
        f_no_append(call_ARG0(inv_out,local));

        if (file_append != 0) {
            printf("f_no_append() failed for initial file_append = 1.\n");
            printf("Expected file_append = 0, but got: %d\n", file_append);
            return 1;
        }

        /** Calling f_no_append() again should not do anything. */
        f_no_append(call_ARG0(inv_out,local));

        if (file_append != 0) {
            printf("f_no_append() failed for initial file_append = 0.\n");
            printf("Expected file_append = 0, but got: %d\n", file_append);
            return 1;
        }

    }
    printf("Testing f_tigge()\n");
    {
        int mode = 0;
        unsigned char **sec = NULL;
        float *data = NULL;
        unsigned int ndata = 0;
        char *inv_out = NULL;
        void **local = NULL;      
        
        /** Default value */
        tigge = 0;

        /** Calling f_tigge() should not do anything if mode != -1. */
        f_tigge(call_ARG0(inv_out,local));

        if (tigge != 0) {
            printf("f_tigge() failed for mode != -1.\n");
            printf("Expected tigge = 0, but got: %d\n", tigge);
            return 1;
        }

        /** Calling f_tigge() should set tigge = 1 if mode = -1. */
        mode = -1;
        f_tigge(call_ARG0(inv_out,local));

        if (tigge != 1) {
            printf("f_tigge() failed for initial tigge = 0.\n");
            printf("Expected tigge = 1, but got: %d\n", tigge);
            return 1;
        }

        /** Calling f_tigge() again should not do anything. */
        f_tigge(call_ARG0(inv_out,local));

        if (tigge != 1) {
            printf("f_tigge() failed for initial tigge = 1.\n");
            printf("Expected tigge = 1, but got: %d\n", tigge);
            return 1;
        }
    }
    printf("SUCCESS!\n");
    return 0;
}