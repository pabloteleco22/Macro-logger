#ifndef __LOGER_H
#define __LOGER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>

/****+******************************************************/
//                    PRINT WITH COLOR                     //
/***********************************************************/

#ifdef COLOR_LOG
#    define TAG_TRACE_COLOR_LOG "\033[90m"
#    define TAG_DEBUG_COLOR_LOG "\033[92m"
#    define TAG_INFO_COLOR_LOG  "\033[94m"
#    define TAG_WARN_COLOR_LOG  "\033[93m"
#    define TAG_ERROR_COLOR_LOG "\033[95m"
#    define TAG_FATAL_COLOR_LOG "\033[91m"
#    define DATA_COLOR_LOG      "\033[96m"
#    define RESET_COLOR_LOG     "\033[0m"
#else
#    define TAG_TRACE_COLOR_LOG
#    define TAG_DEBUG_COLOR_LOG
#    define TAG_INFO_COLOR_LOG
#    define TAG_WARN_COLOR_LOG
#    define TAG_FATAL_COLOR_LOG
#    define DATA_COLOR_LOG
#    define RESET_COLOR_LOG
#endif // #ifdef COLOR_LOG

/*****+******************************************************/
//                SHOW LOCATION OF THE PRINT                //
/************************************************************/
#ifdef VERBOSE_LOG
#    define VERBOSE_LOG_FORMAT " %s:%s:%d"
#    define VERBOSE_LOG_DATA   , __FILE__, __FUNCTION__, __LINE__
#else
#    define VERBOSE_LOG_FORMAT
#    define VERBOSE_LOG_DATA
#endif // #ifdef VERBOSE_LOG

/*****+******************************************************/
//                  SHOW LOCAL TIME STATUS                  //
/************************************************************/
#ifdef TIME_LOG
#    include <sys/time.h>
#    include <time.h>

#    define TIME_LOG_FORMAT " | %s"
#    ifdef __cplusplus
namespace {
inline const char *get_time_log_data() {
    static char buf[16];
    struct timeval tv;
    gettimeofday(&tv, NULL);
    struct tm tm_struct;
    localtime_r(&tv.tv_sec, &tm_struct);
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d.%06ld", tm_struct.tm_hour,
             tm_struct.tm_min, tm_struct.tm_sec, tv.tv_usec);
    return buf;
}
} // namespace
#        define TIME_LOG_DATA , get_time_log_data()
#    else
#        define TIME_LOG_DATA                                                  \
            , (gettimeofday(&(struct timeval){0}, NULL), ({                    \
                   static char buf[16];                                        \
                   struct timeval tv;                                          \
                   gettimeofday(&tv, NULL);                                    \
                   struct tm *tm = localtime(&tv.tv_sec);                      \
                   sprintf(buf, "%02d:%02d:%02d.%06ld", tm->tm_hour,           \
                           tm->tm_min, tm->tm_sec, tv.tv_usec);                \
                   buf;                                                        \
               }))
#    endif
#else
#    define TIME_LOG_FORMAT
#    define TIME_LOG_DATA
#endif // #ifdef TIME_LOG

/*****+******************************************************/
//                  PRIVATE PRINTING MACRO                  //
/************************************************************/
#define __LOG(format, ...) printf(format, ##__VA_ARGS__)

#define __LOG_FORMAT(TAG, format, ...)                                         \
    __LOG(TAG_##TAG##_COLOR_LOG                                                \
          "[" #TAG TIME_LOG_FORMAT "]" DATA_COLOR_LOG VERBOSE_LOG_FORMAT       \
          " -- " RESET_COLOR_LOG format TIME_LOG_DATA VERBOSE_LOG_DATA,        \
          ##__VA_ARGS__)

/***************************************************************/
//                     APPEARANCE BEHAVIOR                     //
/***************************************************************/
#if defined TRACE || defined DEBUG || defined INFO || defined WARN ||          \
    defined ERROR || defined FATAL
#    define _FATAL
#endif

#if defined TRACE || defined DEBUG || defined INFO || defined WARN ||          \
    defined ERROR
#    define _ERROR
#endif

#if defined TRACE || defined DEBUG || defined INFO || defined WARN
#    define _WARN
#endif

#if defined TRACE || defined DEBUG || defined INFO
#    define _INFO
#endif

#if defined TRACE || defined DEBUG
#    define _DEBUG
#endif

#if defined TRACE
#    define _TRACE
#endif

/**********************************************************/
//                     LOG_DEFINITION                     //
/**********************************************************/
#ifdef _FATAL
#    define LOG_FATAL_RAW(exit_code, format, ...)                              \
        do {                                                                   \
            __LOG(format, ##__VA_ARGS__);                                      \
            exit(exit_code);                                                   \
        } while (0)

#    ifdef LOG_TAG
#        define LOG_FATAL(exit_code, format, ...)                              \
            do {                                                               \
                __LOG_FORMAT(FATAL, format, ##__VA_ARGS__);                    \
                exit(exit_code);                                               \
            } while (0)
#    else
#        define LOG_FATAL(exit_code, format, ...)                              \
            LOG_FATAL_RAW(exit_code, format, ##__VA_ARGS__)
#    endif // #ifdef LOG_TAG
#else
#    define LOG_FATAL_RAW(exit_code, format, ...) exit(exit_code)
#    define LOG_FATAL(exit_code, format, ...)     exit(exit_code)
#endif

#ifdef _ERROR
#    define LOG_ERROR_RAW(format, ...) __LOG(format, ##__VA_ARGS__)

#    ifdef LOG_TAG
#        define LOG_ERROR(format, ...)                                         \
            __LOG_FORMAT(ERROR, format, ##__VA_ARGS__)
#    else
#        define LOG_ERROR(format, ...) LOG_ERROR_RAW(format, ##__VA_ARGS__)
#    endif // #ifdef LOG_TAG
#else
#    define LOG_ERROR_RAW(format, ...)
#    define LOG_ERROR(format, ...)
#endif

#ifdef _WARN
#    define LOG_WARN_RAW(format, ...) __LOG(format, ##__VA_ARGS__)

#    ifdef LOG_TAG
#        define LOG_WARN(format, ...) __LOG_FORMAT(WARN, format, ##__VA_ARGS__)
#    else
#        define LOG_WARN(format, ...) LOG_WARN_RAW(format, ##__VA_ARGS__)
#    endif // #ifdef LOG_TAG
#else
#    define LOG_WARN_RAW(format, ...)
#    define LOG_WARN(format, ...)
#endif

#ifdef _INFO
#    define LOG_INFO_RAW(format, ...) __LOG(format, ##__VA_ARGS__)

#    ifdef LOG_TAG
#        define LOG_INFO(format, ...) __LOG_FORMAT(INFO, format, ##__VA_ARGS__)
#    else
#        define LOG_INFO(format, ...) LOG_INFO_RAW(format, ##__VA_ARGS__)
#    endif // #ifdef LOG_TAG
#else
#    define LOG_INFO_RAW(format, ...)
#    define LOG_INFO(format, ...)
#endif

#ifdef _DEBUG
#    define LOG_DEBUG_RAW(format, ...) __LOG(format, ##__VA_ARGS__)

#    ifdef LOG_TAG
#        define LOG_DEBUG(format, ...)                                         \
            __LOG_FORMAT(DEBUG, format, ##__VA_ARGS__)
#    else
#        define LOG_DEBUG(format, ...) LOG_DEBUG_RAW(format, ##__VA_ARGS__)
#    endif // #ifdef LOG_TAG
#else
#    define LOG_DEBUG_RAW(format, ...)
#    define LOG_DEBUG(format, ...)
#endif

#ifdef _TRACE
#    define LOG_TRACE_RAW(format, ...) __LOG(format, ##__VA_ARGS__)

#    ifdef LOG_TAG
#        define LOG_TRACE(format, ...)                                         \
            __LOG_FORMAT(TRACE, format, ##__VA_ARGS__)
#    else
#        define LOG_TRACE(format, ...) LOG_TRACE_RAW(format, ##__VA_ARGS__)
#    endif // #ifdef LOG_TAG
#else
#    define LOG_TRACE_RAW(format, ...)
#    define LOG_TRACE(format, ...)
#endif

#ifdef __cplusplus
}
#endif

#endif // #ifdef __LOGER_H
