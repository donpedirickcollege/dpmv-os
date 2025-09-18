#include "dpmvfs.h"
#include "kernel.h"
#include "memory.h"
#include "security.h"

static dpmvfs_superblock_t superblock;
static dpmvfs_inode_t inode_cache[MAX_INODES];
static dpmvfs_block_t block_cache[CACHE_BLOCKS];
static encryption_key_t master_key;

void init_filesystem(void) {
    init_encryption();
    create_superblock();
    init_inode_cache();
    init_block_cache();
    mount_root_filesystem();
}

void init_encryption(void) {
    generate_filesystem_key(&master_key);
    setup_aes_encryption();
    init_secure_storage();
}

void create_superblock(void) {
    superblock.magic = DPMVFS_MAGIC;
    superblock.version = DPMVFS_VERSION;
    superblock.block_size = BLOCK_SIZE;
    superblock.inode_count = MAX_INODES;
    superblock.block_count = MAX_BLOCKS;
    superblock.free_blocks = MAX_BLOCKS - RESERVED_BLOCKS;
    superblock.free_inodes = MAX_INODES - RESERVED_INODES;
    superblock.encryption_enabled = true;
    superblock.compression_enabled = true;
    superblock.integrity_checks = true;
    
    for (int i = 0; i < 32; i++) {
        superblock.filesystem_id[i] = generate_random_byte();
    }
    
    strcpy(superblock.label, "DPMV_ROOT");
    strcpy(superblock.creator, "Don Pedrick College OS");
    
    superblock.created_time = get_system_time();
    superblock.last_mount_time = get_system_time();
    superblock.mount_count = 0;
    superblock.max_mount_count = 100;
    
    write_superblock_to_disk();
}

dpmvfs_inode_t* create_inode(inode_type_t type, uint32_t mode, uint32_t uid, uint32_t gid) {
    uint32_t inode_num = allocate_inode_number();
    if (inode_num == 0) return NULL;
    
    dpmvfs_inode_t* inode = &inode_cache[inode_num];
    inode->inode_number = inode_num;
    inode->type = type;
    inode->mode = mode;
    inode->uid = uid;
    inode->gid = gid;
    inode->size = 0;
    inode->blocks = 0;
    inode->links = 1;
    inode->flags = 0;
    
    inode->created_time = get_system_time();
    inode->accessed_time = inode->created_time;
    inode->modified_time = inode->created_time;
    inode->changed_time = inode->created_time;
    
    for (int i = 0; i < 15; i++) {
        inode->block_pointers[i] = 0;
    }
    
    if (type == INODE_DIRECTORY) {
        inode->flags |= INODE_FLAG_DIRECTORY;
        create_directory_entries(inode);
    }
    
    if (superblock.encryption_enabled) {
        inode->flags |= INODE_FLAG_ENCRYPTED;
        generate_inode_key(inode);
    }
    
    mark_inode_dirty(inode);
    return inode;
}

int dpmvfs_open(const char* path, uint32_t flags, uint32_t mode) {
    dpmvfs_inode_t* inode = path_to_inode(path);
    
    if (!inode && (flags & O_CREATE)) {
        inode = create_file_inode(path, mode);
    }
    
    if (!inode) return -ENOENT;
    
    if (!check_access_permissions(inode, flags)) {
        return -EACCES;
    }
    
    file_descriptor_t* fd = allocate_file_descriptor();
    if (!fd) return -EMFILE;
    
    fd->inode = inode;
    fd->flags = flags;
    fd->position = 0;
    fd->references = 1;
    
    if (flags & O_TRUNC && inode->type == INODE_REGULAR) {
        truncate_file(inode, 0);
    }
    
    inode->accessed_time = get_system_time();
    mark_inode_dirty(inode);
    
    return fd->fd_number;
}

int dpmvfs_read(int fd, void* buffer, uint32_t count) {
    file_descriptor_t* file_desc = get_file_descriptor(fd);
    if (!file_desc) return -EBADF;
    
    dpmvfs_inode_t* inode = file_desc->inode;
    if (!inode) return -EBADF;
    
    if (!(file_desc->flags & O_READ)) return -EACCES;
    
    if (file_desc->position >= inode->size) return 0;
    
    uint32_t bytes_to_read = min(count, inode->size - file_desc->position);
    uint32_t bytes_read = 0;
    
    while (bytes_read < bytes_to_read) {
        uint32_t block_num = file_desc->position / BLOCK_SIZE;
        uint32_t block_offset = file_desc->position % BLOCK_SIZE;
        uint32_t chunk_size = min(BLOCK_SIZE - block_offset, bytes_to_read - bytes_read);
        
        dpmvfs_block_t* block = read_file_block(inode, block_num);
        if (!block) return -EIO;
        
        if (inode->flags & INODE_FLAG_ENCRYPTED) {
            decrypt_block(block, &inode->encryption_key);
        }
        
        memcpy((char*)buffer + bytes_read, block->data + block_offset, chunk_size);
        
        bytes_read += chunk_size;
        file_desc->position += chunk_size;
    }
    
    inode->accessed_time = get_system_time();
    mark_inode_dirty(inode);
    
    return bytes_read;
}

int dpmvfs_write(int fd, const void* buffer, uint32_t count) {
    file_descriptor_t* file_desc = get_file_descriptor(fd);
    if (!file_desc) return -EBADF;
    
    dpmvfs_inode_t* inode = file_desc->inode;
    if (!inode) return -EBADF;
    
    if (!(file_desc->flags & O_WRITE)) return -EACCES;
    
    uint32_t bytes_written = 0;
    
    while (bytes_written < count) {
        uint32_t block_num = file_desc->position / BLOCK_SIZE;
        uint32_t block_offset = file_desc->position % BLOCK_SIZE;
        uint32_t chunk_size = min(BLOCK_SIZE - block_offset, count - bytes_written);
        
        dpmvfs_block_t* block = get_file_block(inode, block_num, true);
        if (!block) return -ENOSPC;
        
        memcpy(block->data + block_offset, (const char*)buffer + bytes_written, chunk_size);
        
        if (inode->flags & INODE_FLAG_ENCRYPTED) {
            encrypt_block(block, &inode->encryption_key);
        }
        
        if (inode->flags & INODE_FLAG_COMPRESSED) {
            compress_block(block);
        }
        
        mark_block_dirty(block);
        
        bytes_written += chunk_size;
        file_desc->position += chunk_size;
        
        if (file_desc->position > inode->size) {
            inode->size = file_desc->position;
        }
    }
    
    inode->modified_time = get_system_time();
    inode->changed_time = inode->modified_time;
    mark_inode_dirty(inode);
    
    return bytes_written;
}

int dpmvfs_mkdir(const char* path, uint32_t mode) {
    char parent_path[MAX_PATH_LENGTH];
    char dir_name[MAX_FILENAME_LENGTH];
    
    split_path(path, parent_path, dir_name);
    
    dpmvfs_inode_t* parent_inode = path_to_inode(parent_path);
    if (!parent_inode) return -ENOENT;
    
    if (parent_inode->type != INODE_DIRECTORY) return -ENOTDIR;
    
    if (!check_write_permission(parent_inode)) return -EACCES;
    
    if (directory_contains_entry(parent_inode, dir_name)) return -EEXIST;
    
    dpmvfs_inode_t* new_dir = create_inode(INODE_DIRECTORY, mode | S_IFDIR, 
                                          get_current_uid(), get_current_gid());
    if (!new_dir) return -ENOSPC;
    
    directory_entry_t entry;
    entry.inode_number = new_dir->inode_number;
    entry.type = DIRECTORY_ENTRY_DIR;
    strcpy(entry.name, dir_name);
    entry.name_length = strlen(dir_name);
    
    int result = add_directory_entry(parent_inode, &entry);
    if (result != 0) {
        free_inode(new_dir);
        return result;
    }
    
    create_dot_entries(new_dir, parent_inode);
    
    parent_inode->links++;
    parent_inode->modified_time = get_system_time();
    mark_inode_dirty(parent_inode);
    
    return 0;
}

void encrypt_block(dpmvfs_block_t* block, encryption_key_t* key) {
    aes_encrypt_data(block->data, BLOCK_SIZE, key->key_data, key->iv);
    block->flags |= BLOCK_FLAG_ENCRYPTED;
}

void decrypt_block(dpmvfs_block_t* block, encryption_key_t* key) {
    if (block->flags & BLOCK_FLAG_ENCRYPTED) {
        aes_decrypt_data(block->data, BLOCK_SIZE, key->key_data, key->iv);
        block->flags &= ~BLOCK_FLAG_ENCRYPTED;
    }
}

void compress_block(dpmvfs_block_t* block) {
    uint8_t compressed_data[BLOCK_SIZE];
    uint32_t compressed_size = lz4_compress(block->data, compressed_data, BLOCK_SIZE);
    
    if (compressed_size < BLOCK_SIZE - sizeof(uint32_t)) {
        *((uint32_t*)block->data) = compressed_size;
        memcpy(block->data + sizeof(uint32_t), compressed_data, compressed_size);
        block->flags |= BLOCK_FLAG_COMPRESSED;
    }
}

void decompress_block(dpmvfs_block_t* block) {
    if (block->flags & BLOCK_FLAG_COMPRESSED) {
        uint32_t compressed_size = *((uint32_t*)block->data);
        uint8_t decompressed_data[BLOCK_SIZE];
        
        lz4_decompress(block->data + sizeof(uint32_t), decompressed_data, 
                      compressed_size, BLOCK_SIZE);
        
        memcpy(block->data, decompressed_data, BLOCK_SIZE);
        block->flags &= ~BLOCK_FLAG_COMPRESSED;
    }
}

bool verify_block_integrity(dpmvfs_block_t* block) {
    uint32_t calculated_checksum = calculate_crc32(block->data, BLOCK_SIZE);
    return calculated_checksum == block->checksum;
}

void calculate_block_checksum(dpmvfs_block_t* block) {
    block->checksum = calculate_crc32(block->data, BLOCK_SIZE);
}

int dpmvfs_sync(void) {
    flush_inode_cache();
    flush_block_cache();
    sync_superblock();
    return 0;
}