#ifndef FILE_H
#define FILE_H

typedef uint64_t ADDR;
enum FSEEK_FROM
{
  FSEEK_SET,
  FSEEK_CUR,
  FSEEK_END,
};
typedef void (*fs_read_fn)(ADDR offset, void *buf, size_t size);

typedef void (*fn_fseek)(struct FILE *file, long offset, enum FSEEK_FROM whence);
typedef int (*fn_fgetc)(struct FILE *file);
typedef int (*fn_fread)(void *buf, size_t nbytes, struct FILE *file);
typedef int (*fn_freaddir)(struct FILE *dir, struct Inode *out);
#define FS_MAX_PRIV_BUF 32
#define FS_MAX_NAME_LEN 16
struct FS {
    ADDR base;
    fs_read_fn read;
    union {
        uint8_t bytes[FS_MAX_PRIV_BUF];   /* raw storage */
        uint64_t align;                   /* alignment guarantee */
    } priv;
};
struct Inode
{
  uint8_t name[FS_MAX_NAME_LEN];
  uint8_t attr;
  ADDR begin;
  ADDR size;
};
struct FILE
{
  struct FS *fs;
  struct Inode ind;
  ADDR io_addr, file_addr;
  uint64_t priv;
};
#endif /* FILE_H */
