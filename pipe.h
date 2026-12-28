#ifndef PIPE_H
#define PIPE_H

#include "types.h"
#define PIPE_BUF_SIZE 64
typedef struct {
  uint8_t buf[PIPE_BUF_SIZE];
  size_t curr;
} SOCKET;
ssize_t read(int fildes, void *buf, size_t nbyte);
ssize_t write(int fildes, const void *buf, size_t nbyte);
int open(const char *path, int oflag, ...);   /* optional third arg: mode_t mode */
int close(int fildes);
#endif /* PIPE_H */
