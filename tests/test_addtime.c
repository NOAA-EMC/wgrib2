/**
 * This is a test for the wgrib2 project. This test is for addtime.c.
 * 
 * Alyson Stahl, 12/2025
 */

#include <stdio.h>
#include "wgrib2.h"
#include "CodeTable4_4.h"

int
main()
{
    printf("Testing check_datecode()...\n");
    {
        int ret;
        /* check_datecode(int year, int month, int day) */

        /* Invalid year */
        ret = check_datecode(-1, 6, 15);
        if (ret != 1) return 10;

        /* Invalid month */
        ret = check_datecode(2024, 13, 15);
        if (ret != 2) return 11;

        ret = check_datecode(2024, 0, 15);
        if (ret != 2) return 12;

        /* Invalid day */
        ret = check_datecode(2024, 6, -1);
        if (ret != 3) return 13;

        ret = check_datecode(2024, 6, 32);
        if (ret != 3) return 14;

        /** Invalid day for non leap year. */
        ret = check_datecode(2023, 2, 29);
        if (ret != 3) return 15;

        /** Valid day for leap year. */
        ret = check_datecode(2024, 2, 29);
        if (ret != 0) return 16;

        /** Invalid day for another non leap year. 
         * Want to test all branches of static function leap(). 
         */
        ret = check_datecode(1900, 2, 29);
        if (ret != 3) return 17;
    }
    printf("ok!\n");
    printf("Testing check_time()...\n");
    {
        int ret;
        /* check_time(int year, int month, int day, int hour, int minute, int second) */

        /* Invalid hour */
        ret = check_time(2024, 6, 15, -1, 0, 0);
        if (ret != 4) return 20;

        ret = check_time(2024, 6, 15, 24, 0, 0);
        if (ret != 4) return 21;

        /* Invalid minute */
        ret = check_time(2024, 6, 15, 12, -1, 0);
        if (ret != 5) return 22;

        ret = check_time(2024, 6, 15, 12, 60, 0);
        if (ret != 5) return 23;

        /* Invalid second */
        ret = check_time(2024, 6, 15, 12, 0, -1);
        if (ret != 6) return 24;

        ret = check_time(2024, 6, 15, 12, 0, 60);
        if (ret != 6) return 25;

        /* Valid time */
        ret = check_time(2024, 6, 15, 12, 30, 45);
        if (ret != 0) return 26;
    }
    printf("ok!\n");
    printf("Testing save_time() and get_time()...\n");
    {
        int ret;
        int year = 2024, month = 6, day = 15, hour = 12, minute = 30, second = 45;
        int out_yr, out_mon, out_day, out_hr, out_min, out_sec;
        unsigned char buf[7];

        /* Save time into buffer */
        ret = save_time(year, month, day, hour, minute, second, buf);
        if (ret != 0) return 30;

        /* Get time from buffer and check result. */
        ret = get_time(buf, &out_yr, &out_mon, &out_day, &out_hr, &out_min, &out_sec);
        if (ret != 0) return 31;
        if (year != out_yr || month != out_mon || day != out_day ||
            hour != out_hr || minute != out_min || second != out_sec) return 32;
    }
    printf("ok!\n");
    printf("Testing Save_time() and Get_time()...\n");
    {
        int ret;
        struct full_date date, out_date;
        unsigned char buf[7];

        date.year = 2024;
        date.month = 6;
        date.day = 15;
        date.hour = 12;
        date.minute = 30;
        date.second = 45;

        /* Save time into buffer */
        ret = Save_time(&date, buf);
        if (ret != 0) return 32;

        /* Get time from buffer and check result. */
        ret = Get_time(buf, &out_date);
        if (ret != 0) return 33;
        if (date.year != out_date.year || date.month != out_date.month || date.day != out_date.day ||
            date.hour != out_date.hour || date.minute != out_date.minute || date.second != out_date.second) return 34;
    }
    printf("ok!\n");
    printf("Testing cmp_time()...\n");
    {
        int ret;
        int year = 2024, month = 6, day = 15, hour = 12, minute = 30, second = 45;

        /** Equal dates. */
        ret = cmp_time(year, month, day, hour, minute, second,
                       year, month, day, hour, minute, second);
        if (ret != 0) return 40;

        /** Different years. */
        ret = cmp_time(year - 1, month, day, hour, minute, second,
                       year, month, day, hour, minute, second);
        if (ret != -1) return 41;

        ret = cmp_time(year, month, day, hour, minute, second,
                       year - 1, month, day, hour, minute, second);
        if (ret != 1) return 42;

        /** Different months. */
        ret = cmp_time(year, month - 1, day, hour, minute, second,
                       year, month, day, hour, minute, second);
        if (ret != -1) return 43;

        ret = cmp_time(year, month, day, hour, minute, second,
                       year, month - 1, day, hour, minute, second);
        if (ret != 1) return 44;

        /** Different days. */
        ret = cmp_time(year, month, day - 1, hour, minute, second,
                       year, month, day, hour, minute, second);
        if (ret != -1) return 45;

        ret = cmp_time(year, month, day, hour, minute, second,
                       year, month, day - 1, hour, minute, second);
        if (ret != 1) return 46;

        /** Different hours. */
        ret = cmp_time(year, month, day, hour - 1, minute, second,
                       year, month, day, hour, minute, second);
        if (ret != -1) return 47;

        ret = cmp_time(year, month, day, hour, minute, second,
                       year, month, day, hour - 1, minute, second);
        if (ret != 1) return 48;

        /** Different minutes. */
        ret = cmp_time(year, month, day, hour, minute - 1, second,
                       year, month, day, hour, minute, second);
        if (ret != -1) return 49;

        ret = cmp_time(year, month, day, hour, minute, second,
                       year, month, day, hour, minute - 1, second);
        if (ret != 1) return 50;

        /** Different seconds. */
        ret = cmp_time(year, month, day, hour, minute, second - 1,
                       year, month, day, hour, minute, second);
        if (ret != -1) return 51;

        ret = cmp_time(year, month, day, hour, minute, second,
                       year, month, day, hour, minute, second - 1);
        if (ret != 1) return 52;
    }
    printf("ok!\n");
    printf("Testing Cmp_time()...\n");
    {
        int ret;
        struct full_date date0 = { 2024, 6, 15, 12, 30, 45 };
        struct full_date date1 = { 2024, 6, 15, 12, 30, 45 };

        /** Equal dates. */
        ret = Cmp_time(&date0, &date1);
        if (ret != 0) return 53;

        /** Different years. */
        date0.year = 2023;
        ret = Cmp_time(&date0, &date1);
        if (ret != -1) return 54;

        ret = Cmp_time(&date1, &date0);
        if (ret != 1) return 55;

        /** Different months. */
        date0.year = 2024;
        date0.month = 5;
        ret = Cmp_time(&date0, &date1);
        if (ret != -1) return 56;

        ret = Cmp_time(&date1, &date0);
        if (ret != 1) return 57;

        /** Different days. */
        date0.month = 6;
        date0.day = 14;
        ret = Cmp_time(&date0, &date1);
        if (ret != -1) return 58;

        ret = Cmp_time(&date1, &date0);
        if (ret != 1) return 59;

        /** Different hours. */
        date0.day = 15;
        date0.hour = 11;
        ret = Cmp_time(&date0, &date1);
        if (ret != -1) return 60;

        ret = Cmp_time(&date1, &date0);
        if (ret != 1) return 61;

        /** Different minutes. */
        date0.hour = 12;
        date0.minute = 29;
        ret = Cmp_time(&date0, &date1);
        if (ret != -1) return 62;

        ret = Cmp_time(&date1, &date0);
        if (ret != 1) return 63;

        /** Different seconds. */
        date0.minute = 30;
        date0.second = 44;
        ret = Cmp_time(&date0, &date1);
        if (ret != -1) return 64;

        ret = Cmp_time(&date1, &date0);
        if (ret != 1) return 65;
    }
    printf("ok!\n");
    printf("Testing add_dt()...\n");
    {
        int ret;
        int num_tests = 25;
        int exp_ret[25];
        int year[25], exp_year[25];
        int month[25], exp_month[25];
        int day[25], exp_day[25];
        int hour[25], exp_hour[25];
        int minute[25], exp_minute[25];
        int second[25], exp_second[25];
        int unit[25], dtime[25];

        for (size_t i = 0; i < num_tests; i++) {
            year[i] = 2024;
            month[i] = 6;
            day[i] = 15;
            hour[i] = 12;
            minute[i] = 30;
            second[i] = 45;
            dtime[i] = 1;
            exp_ret[i] = 0;

            exp_year[i] = year[i];
            exp_month[i] = month[i];
            exp_day[i] = day[i];
            exp_hour[i] = hour[i];
            exp_minute[i] = minute[i];
            exp_second[i] = second[i];
        }

        /** Test Case 1: No Valid Time Unit == 255 (returns 0) */
        unit[0] = 255;

        /** Test Case 2: No Valid Time Unit == -1 (returns 0) */
        unit[1] = -1;

        /** Test Case 3: Undefined Time Unit (returns 1) */
        unit[2] = 15;
        exp_ret[2] = 1;

        /** Test Case 4: Missing dtime (returns 0) */
        dtime[3] = 0xffffffff;

        /** Test Case 5: YEAR */
        unit[4] = YEAR;
        exp_year[4] = 2025;

        /** Test Case 6: DECADE */
        unit[5] = DECADE;
        exp_year[5] = 2034;

        /** Test Case 7: CENTURY */
        unit[6] = CENTURY;
        exp_year[6] = 2124;

        /** Test Case 8: NORMAL */
        unit[7] = NORMAL;
        exp_year[7] = 2054;

        /** Test Case 9: MONTH */
        unit[8] = MONTH;
        exp_month[8] = 7;

        /** Test Case 10: MONTH (advances to february in a leap year) */
        unit[9] = MONTH;
        month[9] = 1;
        day[9] = 31;
        exp_month[9] = 2;
        exp_day[9] = 29;

        /** Test Case 11: SECOND where s + dtime < 60 */
        unit[10] = SECOND;
        exp_second[10] = 46;

        /** Test Case 12: SECOND where s + dtime >= 60 */
        unit[11] = SECOND;
        dtime[11] = 16;
        exp_second[11] = 1;
        exp_minute[11] = 31;

        /** Test Case 13: MINUTE where m + dtime < 60 */
        unit[12] = MINUTE;
        exp_minute[12] = 31;

        /** Test Case 14: MINUTE where m + dtime >= 60 */
        unit[13] = MINUTE;
        minute[13] = 50;
        dtime[13] = 15;
        exp_minute[13] = 5;
        exp_hour[13] = 13;

        /** Test Case 15: HOUR3 */
        unit[14] = HOUR3;
        exp_hour[14] = 15;

        /** Test Case 16: HOUR6 */
        unit[15] = HOUR6;
        exp_hour[15] = 18;

        /** Test Case 17: HOUR12 */
        unit[16] = HOUR12;
        exp_hour[16] = 0;
        exp_day[16] = 16;

       /** Test Case 18: HOUR where h + dtime < 24 */
        unit[17] = HOUR;
        exp_hour[17] = 13;

        /** Test Case 19: HOUR where h + dtime >= 24 */
        unit[18] = HOUR;
        hour[18] = 23;
        dtime[18] = 2;
        exp_hour[18] = 1;
        exp_day[18] = 16;

        /** Test Case 20: DAY (leap year with month after February) */
        unit[19] = DAY;
        exp_day[19] = 16;

        /** Test Case 21: DAY (not a leap year) */
        unit[20] = DAY;
        year[20] = 2023;
        exp_year[20] = 2023;
        exp_day[20] = 16;

        /** Test Case 22: DAY (advances to february 29th) */
        unit[21] = DAY;
        month[21] = 2;
        day[21] = 28;
        exp_month[21] = 2;
        exp_day[21] = 29;

        /** Test Case 23: DAY (leap year, advances past February) */
        unit[22] = DAY;
        month[22] = 2;
        day[22] = 28;
        dtime[22] = 2;
        exp_day[22] = 1;
        exp_month[22] = 3;

        /** Test Case 24: DAY (leap year, advances before end of February) */
        unit[23] = DAY;
        month[23] = 2;
        day[23] = 27;
        dtime[23] = 1;
        exp_day[23] = 28;
        exp_month[23] = 2;

        /** Test Case 25: DAY (advances to next next year) */
        unit[24] = DAY;
        dtime[24] = 200;
        exp_year[24] = 2025;
        exp_month[24] = 1;
        exp_day[24] = 1;

        for (size_t i = 0; i < num_tests; i++) {
            ret = add_dt(&year[i], &month[i], &day[i], &hour[i], &minute[i], &second[i], dtime[i], unit[i]);
            if (ret != exp_ret[i]) {
                printf("add_dt() failed for test case %zu\n", i+1);
                printf("Expected return: %d\n", exp_ret[i]);
                printf("Got return: %d\n", ret);
                return 70;
            }
            if (year[i] != exp_year[i] || month[i] != exp_month[i] || day[i] != exp_day[i] || hour[i] != exp_hour[i] ||
                    minute[i] != exp_minute[i] || second[i] != exp_second[i]) {
                printf("add_dt() failed for test case %zu\n", i+1);
                printf("Expected: %04d-%02d-%02d %02d:%02d:%02d\n", exp_year[i], exp_month[i], exp_day[i], exp_hour[i], exp_minute[i], exp_second[i]);
                printf("Got:      %04d-%02d-%02d %02d:%02d:%02d\n", year[i], month[i], day[i], hour[i], minute[i], second[i]);
                return 71;
            }
        }
    }
    printf("ok!\n");
    printf("Testing sub_dt()...\n");
    {
        int ret;
        int num_tests = 22;
        int exp_ret[22];
        int year[22], exp_year[22];
        int month[22], exp_month[22];
        int day[22], exp_day[22];
        int hour[22], exp_hour[22];
        int minute[22], exp_minute[22];
        int second[22], exp_second[22];
        int unit[22], dtime[22];

        for (size_t i = 0; i < num_tests; i++) {
            year[i] = 2024;
            month[i] = 6;
            day[i] = 15;
            hour[i] = 12;
            minute[i] = 30;
            second[i] = 45;
            dtime[i] = 1;
            exp_ret[i] = 0;

            exp_year[i] = year[i];
            exp_month[i] = month[i];
            exp_day[i] = day[i];
            exp_hour[i] = hour[i];
            exp_minute[i] = minute[i];
            exp_second[i] = second[i];
        }


        /** Test Case 1: No Valid Time Unit == 255 (returns 0) */
        unit[0] = 255;

        /** Test Case 2: No Valid Time Unit == -1 (returns 0) */
        unit[1] = -1;

        /** Test Case 3: Undefined Time Unit (returns 1) */
        unit[2] = 15;
        exp_ret[2] = 1;

        /** Test Case 4: YEAR */
        unit[3] = YEAR;
        exp_year[3] = 2023;

        /** Test Case 5: DECADE */
        unit[4] = DECADE;
        exp_year[4] = 2014;

        /** Test Case 6: CENTURY */
        unit[5] = CENTURY;
        exp_year[5] = 1924;

        /** Test Case 7: NORMAL */
        unit[6] = NORMAL;
        exp_year[6] = 1994;

        /** Test Case 8: MONTH */
        unit[7] = MONTH;
        exp_month[7] = 5;

        /** Test Case 9: MONTH (returns to february in a leap year) */
        unit[8] = MONTH;
        month[8] = 3;
        day[8] = 1;
        exp_month[8] = 2;
        exp_day[8] = 1;

        /** Test Case 10: SECOND where s - dtime >= 0 */
        unit[9] = SECOND;
        exp_second[9] = 44;

        /** Test Case 11: SECOND where s - dtime < 0 */
        unit[10] = SECOND;
        dtime[10] = 46;
        exp_second[10] = 59;
        exp_minute[10] = 29;

        /** Test Case 12: MINUTE where m - dtime >= 0 */
        unit[11] = MINUTE;
        exp_minute[11] = 29;

        /** Test Case 13: MINUTE where m - dtime < 0 */
        unit[12] = MINUTE;
        dtime[12] = 31;
        exp_minute[12] = 59;
        exp_hour[12] = 11;

        /** Test Case 14: HOUR3 */
        unit[13] = HOUR3;
        exp_hour[13] = 9;

        /** Test Case 15: HOUR6 */
        unit[14] = HOUR6;
        exp_hour[14] = 6;

        /** Test Case 16: HOUR12 */
        unit[15] = HOUR12;
        exp_hour[15] = 0;

       /** Test Case 17: HOUR where h - dtime >= 0 */
        unit[16] = HOUR;
        exp_hour[16] = 11;

        /** Test Case 18: HOUR where h - dtime < 0 */
        unit[17] = HOUR;
        dtime[17] = 13;
        exp_day[17] = 14;
        exp_hour[17] = 23;

        /** Test Case 19: DAY (leap year with month after February) */
        unit[18] = DAY;
        exp_day[18] = 14;

        /** Test Case 20: DAY (not a leap year) */
        unit[19] = DAY;
        year[19] = 2023;
        exp_day[19] = 14;
        exp_year[19] = 2023;

        /** Test Case 21: DAY (returns to february 29th) */
        unit[20] = DAY;
        month[20] = 3;
        day[20] = 1;
        exp_month[20] = 2;
        exp_day[20] = 29;

        /** Test Case 22: DAY (returns to previous year) */
        unit[21] = DAY;
        month[21] = 1;
        day[21] = 1;
        exp_year[21] = 2023;
        exp_month[21] = 12;
        exp_day[21] = 31;

        for (size_t i = 0; i < num_tests; i++) {
            ret = sub_dt(&year[i], &month[i], &day[i], &hour[i], &minute[i], &second[i], dtime[i], unit[i]);
            if (ret != exp_ret[i]) {
                printf("sub_dt() failed for test case %zu\n", i+1);
                printf("Expected return: %d\n", exp_ret[i]);
                printf("Got return: %d\n", ret);
                return 80;
            }
            if (year[i] != exp_year[i] || month[i] != exp_month[i] || day[i] != exp_day[i] || hour[i] != exp_hour[i] ||
                    minute[i] != exp_minute[i] || second[i] != exp_second[i]) {
                printf("sub_dt() failed for test case %zu\n", i+1);
                printf("Expected: %04d-%02d-%02d %02d:%02d:%02d\n", exp_year[i], exp_month[i], exp_day[i], exp_hour[i], exp_minute[i], exp_second[i]);
                printf("Got:      %04d-%02d-%02d %02d:%02d:%02d\n", year[i], month[i], day[i], hour[i], minute[i], second[i]);
                return 81;
            }
        }
    }
    printf("Testing add_time()...\n");
    {
        int ret;
        int num_tests = 3;
        int exp_ret[3];
        int year[3], exp_year[3];
        int month[3], exp_month[3];
        int day[3], exp_day[3];
        int hour[3], exp_hour[3];
        int minute[3], exp_minute[3];
        int second[3], exp_second[3];
        int dtime[3];
        int unit = YEAR;
        

        for (size_t i = 0; i < num_tests; i++) {
            year[i] = 2024;
            month[i] = 6;
            day[i] = 15;
            hour[i] = 12;
            minute[i] = 30;
            second[i] = 45;

            exp_year[i] = 2024;
            exp_month[i] = 6;
            exp_day[i] = 15;
            exp_hour[i] = 12;
            exp_minute[i] = 30;
            exp_second[i] = 45;
            exp_ret[i] = 0;
        }
        
        /** Test Case 1: dtime == 0 */
        dtime[0] = 0;
        exp_year[0] = 2024;

        /** Test Case 2: dtime > 0 */
        dtime[1] = 1;
        exp_year[1] = 2025;

        /** Test Case 3: dtime < 0 */
        dtime[2] = -1;
        exp_year[2] = 2023;

        for (size_t i = 0; i < num_tests; i++) {
            ret = add_time(&year[i], &month[i], &day[i], &hour[i], &minute[i], &second[i], dtime[i], unit);
            if (ret != exp_ret[i]) {
                printf("add_time() failed for test case %zu\n", i+1);
                printf("Expected return: %d\n", exp_ret[i]);
                printf("Got return: %d\n", ret);
                return 90;
            }
            if (year[i] != exp_year[i] || month[i] != exp_month[i] || day[i] != exp_day[i] || hour[i] != exp_hour[i] ||
                    minute[i] != exp_minute[i] || second[i] != exp_second[i]) {
                printf("add_time() failed for test case %zu\n", i+1);
                printf("Expected: %04d-%02d-%02d %02d:%02d:%02d\n", exp_year[i], exp_month[i], exp_day[i], exp_hour[i], exp_minute[i], exp_second[i]);
                printf("Got:      %04d-%02d-%02d %02d:%02d:%02d\n", year[i], month[i], day[i], hour[i], minute[i], second[i]);
                return 91;
            }
        }
    }
    printf("ok!\n");
    printf("Testing Add_time()...\n");
    {
        int ret;
        int num_tests = 3;
        int exp_ret[3];
        struct full_date date[3], exp_date[3];
        int dtime[3];
        int unit = YEAR;
        
        for (size_t i = 0; i < num_tests; i++) {
            date[i] = (struct full_date){ 2024, 1, 1, 12, 30, 45 };
            exp_date[i] = (struct full_date){ 2024, 1, 1, 12, 30, 45 };
            exp_ret[i] = 0;
        }

        /** Test Case 1: dtime == 0 */
        dtime[0] = 0;

        /** Test Case 2: dtime > 0 */
        dtime[1] = 1;
        exp_date[1].year = 2025;

        /** Test Case 3: dtime < 0 */
        dtime[2] = -1;
        exp_date[2].year = 2023;

        for (size_t i = 0; i < num_tests; i++) {
            ret = Add_time(&date[i], dtime[i], unit);
            if (ret != exp_ret[i]) {
                printf("Add_time() failed for test case %zu\n", i+1);
                printf("Expected return: %d\n", exp_ret[i]);
                printf("Got return: %d\n", ret);
                return 100;
            }
            if (date[i].year != exp_date[i].year || date[i].month != exp_date[i].month || date[i].day != exp_date[i].day ||
                date[i].hour != exp_date[i].hour || date[i].minute != exp_date[i].minute || date[i].second != exp_date[i].second) {
                printf("Add_time() failed for test case %zu\n", i+1);
                printf("Expected: %04d-%02d-%02d %02d:%02d:%02d\n", exp_date[i].year, exp_date[i].month, exp_date[i].day, exp_date[i].hour, exp_date[i].minute, exp_date[i].second);
                printf("Got:      %04d-%02d-%02d %02d:%02d:%02d\n", date[i].year, date[i].month, date[i].day, date[i].hour, date[i].minute, date[i].second);
                return 101;
            }
        }
    }
    printf("ok!\n");
    printf("SUCCESS!\n");
    return 0;
}