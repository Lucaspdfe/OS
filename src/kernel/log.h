// src/kernel/log.h

#pragma once
#include <stdint.h>

#ifndef MODULE
#define MODULE "KERNEL"
#endif

typedef enum {
    LOG_LOG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERR
} log_level_t;

#define log(type, fmt, ...) \
    klog_print(MODULE, type, fmt, ##__VA_ARGS__)

#define klog(fmt, ...) \
    klog_print(MODULE, LOG_LOG, fmt, ##__VA_ARGS__)

#define kinfo(fmt, ...) \
    klog_print(MODULE, LOG_INFO, fmt, ##__VA_ARGS__)

#define kwarn(fmt, ...) \
    klog_print(MODULE, LOG_WARN, fmt, ##__VA_ARGS__)

#define kerror(fmt, ...) \
    klog_print(MODULE, LOG_ERR, fmt, ##__VA_ARGS__)

void klog_print(const char* module, log_level_t level, const char* format, ...);
