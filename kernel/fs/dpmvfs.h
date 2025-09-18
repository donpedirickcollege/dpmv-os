#ifndef DPMVFS_H
#define DPMVFS_H

#include <stdint.h>
#include <stdbool.h>

#define DPMVFS_MAGIC 0x444D5056
#define DPMVFS_VERSION 0x0001
#define BLOCK_SIZE 4096
#define MAX_INODES 65536
#define MAX_BLOCKS 1048576
#define CACHE_BLOCKS 1024
#define RESERVED_BLOCKS 1024
#define RESERVED_INODES 256
#define MAX_PATH_LENGTH 4096
#define MAX_FILENAME_LENGTH 255

#define O_READ 0x01
#define O_WRITE 0x02
#define O_CREATE 0x04
#define O_TRUNC 0x08
#define O_APPEND 0x10

#define S_IFDIR 0x4000
#define S_IFREG 0x8000

#define ENOENT 2
#define EACCES 13
#define EBADF 9
#define EMFILE 24
#define EIO 5
#define ENOSPC 28
#define ENOTDIR 20
#define EEXIST 17

#define INODE_FLAG_ENCRYPTED 0x01
#define INODE_FLAG_COMPRESSED 0x02
#define INODE_FLAG_DIRECTORY 0x04
#define INODE_FLAG_IMMUTABLE 0x08

#define BLOCK_FLAG_ENCRYPTED 0x01
#define BLOCK_FLAG_COMPRESSED 0x02
#define BLOCK_FLAG_DIRTY 0x04

typedef enum {
    INODE_REGULAR = 1,
    INODE_DIRECTORY = 2,
    INODE_SYMLINK = 3,
    INODE_DEVICE = 4,
    INODE_FIFO = 5,
    INODE_SOCKET = 6
} inode_type_t;

typedef enum {
    DIRECTORY_ENTRY_FILE = 1,
    DIRECTORY_ENTRY_DIR = 2,
    DIRECTORY_ENTRY_SYMLINK = 3
} directory_entry_type_t;

typedef struct {
    uint8_t key_data[32];
    uint8_t iv[16];
    uint32_t key_length;
    uint32_t algorithm;
} encryption_key_t;

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t block_size;
    uint32_t inode_count;
    uint32_t block_count;
    uint32_t free_blocks;
    uint32_t free_inodes;
    uint32_t first_data_block;
    uint32_t log_block_size;
    uint32_t log_frag_size;
    uint32_t blocks_per_group;
    uint32_t frags_per_group;
    uint32_t inodes_per_group;
    uint64_t created_time;
    uint64_t last_mount_time;
    uint32_t mount_count;
    uint32_t max_mount_count;
    uint16_t state;
    uint16_t errors;
    uint16_t minor_rev_level;
    uint64_t last_check_time;
    uint32_t check_interval;
    uint32_t creator_os;
    uint32_t rev_level;
    uint16_t def_resuid;
    uint16_t def_resgid;
    uint8_t filesystem_id[32];
    char label[16];
    char creator[64];
    bool encryption_enabled;
    bool compression_enabled;
    bool integrity_checks;
    encryption_key_t master_key;
    uint8_t reserved[896];
} dpmvfs_superblock_t;

typedef struct {
    uint32_t inode_number;
    inode_type_t type;
    uint32_t mode;
    uint32_t uid;
    uint32_t gid;
    uint64_t size;
    uint32_t blocks;
    uint32_t links;
    uint32_t flags;
    uint64_t created_time;
    uint64_t accessed_time;
    uint64_t modified_time;
    uint64_t changed_time;
    uint32_t block_pointers[15];
    encryption_key_t encryption_key;
    uint32_t checksum;
    uint8_t reserved[64];
} dpmvfs_inode_t;

typedef struct {
    uint32_t block_number;
    uint32_t flags;
    uint32_t references;
    uint64_t accessed_time;
    uint32_t checksum;
    uint8_t data[BLOCK_SIZE];
} dpmvfs_block_t;

typedef struct {
    uint32_t inode_number;
    directory_entry_type_t type;
    uint16_t name_length;
    char name[MAX_FILENAME_LENGTH + 1];
} directory_entry_t;

typedef struct {
    int fd_number;
    dpmvfs_inode_t* inode;
    uint32_t flags;
    uint64_t position;
    uint32_t references;
} file_descriptor_t;

void init_filesystem(void);
void init_encryption(void);
void create_superblock(void);
void init_inode_cache(void);
void init_block_cache(void);
void mount_root_filesystem(void);

dpmvfs_inode_t* create_inode(inode_type_t type, uint32_t mode, uint32_t uid, uint32_t gid);
void free_inode(dpmvfs_inode_t* inode);
dpmvfs_inode_t* get_inode(uint32_t inode_number);
void mark_inode_dirty(dpmvfs_inode_t* inode);

dpmvfs_block_t* allocate_block(void);
void free_block(dpmvfs_block_t* block);
dpmvfs_block_t* get_block(uint32_t block_number);
void mark_block_dirty(dpmvfs_block_t* block);

int dpmvfs_open(const char* path, uint32_t flags, uint32_t mode);
int dpmvfs_close(int fd);
int dpmvfs_read(int fd, void* buffer, uint32_t count);
int dpmvfs_write(int fd, const void* buffer, uint32_t count);
int dpmvfs_seek(int fd, uint64_t offset, int whence);
int dpmvfs_mkdir(const char* path, uint32_t mode);
int dpmvfs_rmdir(const char* path);
int dpmvfs_unlink(const char* path);
int dpmvfs_rename(const char* old_path, const char* new_path);
int dpmvfs_stat(const char* path, struct stat* buf);
int dpmvfs_sync(void);

void encrypt_block(dpmvfs_block_t* block, encryption_key_t* key);
void decrypt_block(dpmvfs_block_t* block, encryption_key_t* key);
void compress_block(dpmvfs_block_t* block);
void decompress_block(dpmvfs_block_t* block);

bool verify_block_integrity(dpmvfs_block_t* block);
void calculate_block_checksum(dpmvfs_block_t* block);

dpmvfs_inode_t* path_to_inode(const char* path);
dpmvfs_inode_t* create_file_inode(const char* path, uint32_t mode);
bool check_access_permissions(dpmvfs_inode_t* inode, uint32_t flags);
bool check_write_permission(dpmvfs_inode_t* inode);

file_descriptor_t* allocate_file_descriptor(void);
void free_file_descriptor(file_descriptor_t* fd);
file_descriptor_t* get_file_descriptor(int fd);

dpmvfs_block_t* read_file_block(dpmvfs_inode_t* inode, uint32_t block_num);
dpmvfs_block_t* get_file_block(dpmvfs_inode_t* inode, uint32_t block_num, bool create);

uint32_t allocate_inode_number(void);
void split_path(const char* path, char* parent_path, char* filename);
bool directory_contains_entry(dpmvfs_inode_t* dir, const char* name);
int add_directory_entry(dpmvfs_inode_t* dir, directory_entry_t* entry);
void create_directory_entries(dpmvfs_inode_t* dir);
void create_dot_entries(dpmvfs_inode_t* dir, dpmvfs_inode_t* parent);

void truncate_file(dpmvfs_inode_t* inode, uint64_t size);

void flush_inode_cache(void);
void flush_block_cache(void);
void sync_superblock(void);
void write_superblock_to_disk(void);

void generate_filesystem_key(encryption_key_t* key);
void setup_aes_encryption(void);
void init_secure_storage(void);
void generate_inode_key(dpmvfs_inode_t* inode);

void aes_encrypt_data(uint8_t* data, uint32_t size, const uint8_t* key, const uint8_t* iv);
void aes_decrypt_data(uint8_t* data, uint32_t size, const uint8_t* key, const uint8_t* iv);

uint32_t lz4_compress(const uint8_t* src, uint8_t* dst, uint32_t src_size);
uint32_t lz4_decompress(const uint8_t* src, uint8_t* dst, uint32_t src_size, uint32_t dst_size);

uint32_t calculate_crc32(const uint8_t* data, uint32_t size);
uint8_t generate_random_byte(void);
uint64_t get_system_time(void);
uint32_t get_current_uid(void);
uint32_t get_current_gid(void);

uint32_t min(uint32_t a, uint32_t b);
void memcpy(void* dest, const void* src, uint32_t size);
int strlen(const char* str);
void strcpy(char* dest, const char* src);

#endif