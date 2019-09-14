#pragma once

#include <stdexcept>
#include <stdio.h>
#define NORETURN __attribute__((noreturn))

#ifndef _WIN32
# define PRINTF(x, dfmt) const char *format dfmt, ...) \
                   __attribute__((format (printf, x+1, x+2))
#else
# define PRINTF(x, dfmt) const char *format dfmt, ...
#endif

NORETURN void die(PRINTF(0, ));
NORETURN void fail(PRINTF(0, ));
NORETURN void sysfail(PRINTF(0, ));
NORETURN void corrupted(PRINTF(0, ));

struct ext_fail_exception : public std::runtime_error
{
    ext_fail_exception(const std::string &msg) : runtime_error(msg) {}
    ext_fail_exception(const char *msg) : runtime_error(msg) {}
};

struct corrupted_save : public ext_fail_exception
{
    corrupted_save(const std::string &msg) : ext_fail_exception(msg) {}
    corrupted_save(const char *msg) : ext_fail_exception(msg) {}
};

#ifdef __clang__
# define WARN_PUSH _Pragma("GCC diagnostic push")
# define WARN_POP  _Pragma("GCC diagnostic pop")
# define IGNORE_ASSERT_WARNINGS _Pragma("GCC diagnostic ignored \"-Wtautological-constant-out-of-range-compare\"")
#elif __GNUC__ * 100 + __GNUC_MINOR__ >= 406
# define WARN_PUSH _Pragma("GCC diagnostic push")
# define WARN_POP  _Pragma("GCC diagnostic pop")
# define IGNORE_ASSERT_WARNINGS _Pragma("GCC diagnostic ignored \"-Wtype-limits\"")
#else
# define WARN_PUSH
# define WARN_POP
# define IGNORE_ASSERT_WARNINGS
#endif

#define ASSERT(p)                                       \
    do {                                                \
        WARN_PUSH                                       \
        IGNORE_ASSERT_WARNINGS                          \
        if (!(p)) die("ASSERT FAILED in %s:%u : "#p "\n", __FILE__, __LINE__); \
        WARN_POP                                        \
    } while (false)
