//---------------------------------------------------------------------------
// NEOPOP : Emulator as in Dreamland
//
// Copyright (c) 2001-2002 by neopop_uk
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//      This program is free software; you can redistribute it and/or modify
//      it under the terms of the GNU General Public License as published by
//      the Free Software Foundation; either version 2 of the License, or
//      (at your option) any later version. See also the license.txt file for
//      additional informations.
//---------------------------------------------------------------------------

#include "../mednafen-types.h"
#include "../state.h"
#include "../state_helpers.h"
#include "rtc.h"
#include <time.h>

/* The CPU's ticks in a second: the clock the timers count. */
#define RTC_TICKS_PER_SECOND 6144000

static uint8 rtc_latch[7];

/* The clock starts at the local time it is given when the game loads and
 * then moves on by the CPU's ticks, never by the host clock: a frame run
 * again reads what it read the first time, two instances started on the
 * same time read the same, and a state carries the time with it. */
static int64_t rtc_start_seconds;
static uint64_t rtc_ticks;

void rtc_set_start(int64_t local_seconds)
{
   rtc_start_seconds = local_seconds;
   rtc_ticks         = 0;
}

void rtc_advance(uint32_t ticks)
{
   rtc_ticks += ticks;
}

int rtc_StateAction(void *data, int load, int data_only)
{
   SFORMAT StateRegs[] =
   {
      SFVARN(rtc_start_seconds, "Start"),
      SFVARN(rtc_ticks, "Ticks"),
      SFARRAYN(rtc_latch, 7, "Latch"),
      { 0, 0, 0, 0 }
   };

   /* A state without this section leaves the clock running as it is. */
   return MDFNSS_StateAction(data, load, data_only, StateRegs, "RTC", false);
}

static void update_rtc_latch(void)
{
   uint8 low, high;

   struct tm *localTime;
   time_t long_time;

   long_time = (time_t)(rtc_start_seconds + (int64_t)(rtc_ticks / RTC_TICKS_PER_SECOND));
   localTime = gmtime(&long_time);
   if (localTime)
   {
      low = localTime->tm_year - 100; high = low;             /* Years */
      rtc_latch[0x00] = ((high / 10) << 4) | (low % 10);

      low = localTime->tm_mon + 1; high = low;                /* Months */
      rtc_latch[0x01] = ((high / 10) << 4) | (low % 10);

      low = localTime->tm_mday; high = low;                   /* Days */
      rtc_latch[0x02] = ((high / 10) << 4) | (low % 10);

      low = localTime->tm_hour; high = low;                   /* Hours */
      rtc_latch[0x03] = ((high / 10) << 4) | (low % 10);

      low = localTime->tm_min; high = low;                    /* Minutes */
      rtc_latch[0x04] = ((high / 10) << 4) | (low % 10);

      low = localTime->tm_sec; high = low;                    /* Seconds */
      rtc_latch[0x05] = ((high / 10) << 4) | (low % 10);

      rtc_latch[0x06] = ((rtc_latch[0x00] % 4)<<4) | (localTime->tm_wday & 0x0F);
   }
}

uint8 rtc_read8(uint32 address)
{
   if(address >= 0x0091 && address <= 0x0097)
   {
      if(address == 0x0091)
         update_rtc_latch();

      return rtc_latch[address - 0x0091];
   }
   return 0;
}
