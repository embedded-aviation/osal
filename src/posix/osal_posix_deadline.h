/* osal_posix_deadline.h - absolute CLOCK_REALTIME deadline for timed POSIX waits */

/* All Rights Reserved */

#ifndef INC_OSAL_POSIX_DEADLINE_H
#define INC_OSAL_POSIX_DEADLINE_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes */
#include <stdint.h>
#include <time.h>

/* Definitions */

/* The absolute time timeout_ms from now, as pthread_*_timedwait and sem_timedwait expect it. */
static inline struct timespec osalDeadlineFromNow (uint32_t timeout_ms)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (long)(timeout_ms % 1000) * 1000000L;
    if (ts.tv_nsec >= 1000000000L)
    {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000L;
    }
    return ts;
}

#ifdef __cplusplus
}
#endif
#endif
