#include "errors.h"

#include <cerrno>
#include <cstdarg>
#include <cstring>
#include <stdio.h>

NORETURN void die(const char *msg, ...)
{
    va_list args;
    va_start(args, msg);
    vfprintf(stderr, msg, args);
    va_end(args);
    fprintf(stderr, "\n");

    exit(1);
}

static std::string strprintf(const char* s, va_list args)
{
    char buf1[4096];
    va_list orig_args;
    va_copy(orig_args, args);
    size_t len = vsnprintf(buf1, sizeof buf1, s, orig_args);
    va_end(orig_args);
    if (len < sizeof buf1)
        return buf1;

    char *buf2 = (char*)malloc(len + 1);
    va_copy(orig_args, args);
    vsnprintf(buf2, len + 1, s, orig_args);
    va_end(orig_args);
    std::string ret(buf2);
    free(buf2);

    return ret;
}

NORETURN void fail(const char *msg, ...)
{
    va_list args;
    va_start(args, msg);
    std::string buf = strprintf(msg, args);
    va_end(args);

    throw ext_fail_exception(buf);
}

NORETURN void sysfail(const char *msg, ...)
{
    va_list args;
    va_start(args, msg);
    std::string buf = strprintf(msg, args);
    va_end(args);

    buf += ": ";
    buf += strerror(errno);

    throw ext_fail_exception(buf);
}

NORETURN void corrupted(const char *msg, ...)
{
    va_list args;
    va_start(args, msg);
    std::string buf = strprintf(msg, args);
    va_end(args);

    throw corrupted_save(buf);
}
