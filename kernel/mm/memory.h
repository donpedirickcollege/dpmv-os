#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include <stdbool.h>

#define PAGE_SIZE 0x1000
#define HEAP_START 0xC0000000
#define HEAP_INITIAL_SIZE 0x100000
#define HEAP_MAX 0xCFFFF000

typedef struct page {
    uint32_t present    : 1;
    uint32_t rw         : 1;
    uint32_t user       : 1;
    uint32_t accessed   : 1;
    uint32_t dirty      : 1;
    uint32_t unused     : 7;
    uint32_t frame      : 20;
} page_t;

typedef struct page_table {
    page_t pages[1024];
} page_table_t;

typedef struct page_directory {
    page_table_t *tables[1024];
    uint32_t tablesPhysical[1024];
    uint32_t physicalAddr;
} page_directory_t;

typedef struct heap {
    uint32_t start;
    uint32_t end;
    uint32_t max;
    uint8_t supervisor;
    uint8_t readonly;
} heap_t;

typedef struct heap_header {
    uint32_t magic;
    uint8_t is_hole;
    uint32_t size;
} heap_header_t;

typedef struct heap_footer {
    uint32_t magic;
    heap_header_t *header;
} heap_footer_t;

extern page_directory_t *kernel_directory;
extern page_directory_t *current_directory;

void init_paging(void);
void init_heap(void);

void* kmalloc(uint32_t size);
void* kmalloc_a(uint32_t size);
void* kmalloc_p(uint32_t size, uint32_t *phys);
void* kmalloc_ap(uint32_t size, uint32_t *phys);
void kfree(void *p);

void* alloc(uint32_t size, uint8_t page_align, heap_t *heap);
void* alloc_p(uint32_t size, uint8_t page_align, uint32_t *phys, heap_t *heap);
void free(void *p, heap_t *heap);

void expand_heap(heap_t *heap, uint32_t new_size);
void create_heap(heap_t *heap);

uint32_t virtual_to_physical(uint32_t virtual_addr);
page_t* get_page(uint32_t address, int make, page_directory_t *dir);

void alloc_frame(page_t *page, int is_kernel, int is_writeable);
void free_frame(page_t *page);

uint32_t find_free_frame(void);
void set_frame(uint32_t frame_addr);
void clear_frame(uint32_t frame_addr);

void load_page_directory(uint32_t *dir);
void enable_paging(void);

#endif