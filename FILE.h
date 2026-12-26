typedef uint64_t ADDR;
typedef void (*fs_read_fn)(ADDR offset, void *buf, size_t size);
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
