#ifndef __NGP_RTC_H
#define __NGP_RTC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint8_t rtc_read8(uint32_t address);

/* Starts the clock at a local time, in seconds since 1970 read as UTC. */
void rtc_set_start(int64_t local_seconds);

/* Moves the clock on by the CPU's ticks. */
void rtc_advance(uint32_t ticks);

int rtc_StateAction(void *data, int load, int data_only);

#ifdef __cplusplus
}
#endif

#endif
