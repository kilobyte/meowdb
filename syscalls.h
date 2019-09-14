/**
 * @file
 * @brief Wrappers for sys/libc calls, mostly for charset purposes.
**/

#pragma once

#include <sys/types.h>
#include <stdio.h>

bool lock_file(int fd, bool write, bool wait = false);
bool unlock_file(int fd);

#ifdef _WIN32
# ifndef UNIX
int mkstemp(char *dummy);
int fdatasync(int fd);
# endif
#endif

#ifndef O_BINARY
# define O_BINARY 0
#endif

int rename_u(const char *oldpath, const char *newpath);
int unlink_u(const char *pathname);
FILE *fopen_u(const char *path, const char *mode);
int mkdir_u(const char *pathname, mode_t mode);
int open_u(const char *pathname, int flags, mode_t mode);
