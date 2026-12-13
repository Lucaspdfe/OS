// src/kernel/log.c

#include "log.h"
#include "stdio.h"
#include "vga.h"
#include "com.h"
/*
    com.h defines:
        void com_putc(char c);
        void com_puts(const char* s);
*/
#include <stdarg.h>

static const char *log_level_names[] = {
    [LOG_LOG] = "LOG",
    [LOG_INFO] = "INFO",
    [LOG_WARN] = "WARN",
    [LOG_ERR]  = "ERROR"
};

static uint32_t log_level_color[] = {
    [LOG_LOG] = RGB(0x808080),
    [LOG_INFO] = RGB(0xFFFFFF),
    [LOG_WARN] = RGB(0xFFFF00),
    [LOG_ERR]  = RGB(0xFF5555)
};

static const char* log_level_color_com[] = {
    [LOG_LOG]        = "\033[2;37m",
    [LOG_INFO]         = "\033[37m",
    [LOG_WARN]         = "\033[1;33m",
    [LOG_ERR]        = "\033[1;31m"
};

void klog_print(const char* module, log_level_t level, const char* format, ...) {
    char buffer[512];

    if (level < LOG_LOG || level > LOG_ERR)
        return;

    int offset = snprintf(
        buffer,
        sizeof(buffer),
        "[%s %s] ",
        module,
        log_level_names[level]
    );

    if (offset < 0 || (size_t)offset >= sizeof(buffer))
        return;

    va_list args;
    va_start(args, format);

    vsnprintf(
        buffer + offset,
        sizeof(buffer) - (size_t)offset,
        format,
        args
    );

    va_end(args);

    // actually print the contents
    puts_color(buffer, log_level_color[level]);

    com_puts(log_level_color_com[level]);
    com_puts(buffer);
    com_puts("\033[0m");
}
