#ifdef _WIN32
/* This file is force-included via the Makefile (-include patch.c).
   It fixes Windows compatibility issues without touching the original source code.
*/

#define _WIN32_WINNT 0x0600 
#include <winsock2.h>       
#include <windows.h>        
#include <time.h>
#include <stdio.h>

// Fixes the missing sleep() function on Windows
#define sleep(x) Sleep((x) * 1000)

// 'static inline' ensures each file gets its own private copy 
// preventing "multiple definition" linker errors.
static inline char *strptime(const char *s, const char *format, struct tm *tm) {
    (void)format; 
    if (!s || !tm) return NULL;
    
    if (sscanf(s, "%d-%d-%d %d:%d:%d", 
               &tm->tm_year, &tm->tm_mon, &tm->tm_mday, 
               &tm->tm_hour, &tm->tm_min, &tm->tm_sec) != 6) {
        return NULL;
    }
    
    tm->tm_year -= 1900; 
    tm->tm_mon -= 1;     
    tm->tm_isdst = -1;   
    
    return (char *)(s); 
}
#endif