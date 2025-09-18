#include "memory.h"
#include "kernel.h"

static uint32_t *page_directory;
static uint32_t *page_tables;
static uint32_t next_frame = 0x100000;
static heap_t kernel_heap;

void init_paging(void) {
    page_directory = (uint32_t*)0x9C000;
    page_tables = (uint32_t*)0x9D000;
    
    for (int i = 0; i < 1024; i++) {
        page_directory[i] = 0x00000002;
    }
    
    for (int i = 0; i < 1024 * 1024; i++) {
        page_tables[i] = (i * 0x1000) | 3;
    }
    
    page_directory[0] = ((uint32_t)page_tables) | 3;
    page_directory[768] = ((uint32_t)page_tables) | 3;
    
    load_page_directory((uint32_t*)page_directory);
    enable_paging();
}

void init_heap(void) {
    kernel_heap.start = HEAP_START;
    kernel_heap.end = HEAP_START + HEAP_INITIAL_SIZE;
    kernel_heap.max = HEAP_MAX;
    kernel_heap.supervisor = true;
    kernel_heap.readonly = false;
    
    create_heap(&kernel_heap);
}

void* kmalloc(uint32_t size) {
    return alloc(size, 0, &kernel_heap);
}

void* kmalloc_a(uint32_t size) {
    return alloc(size, 1, &kernel_heap);
}

void* kmalloc_p(uint32_t size, uint32_t *phys) {
    return alloc_p(size, 0, phys, &kernel_heap);
}

void* kmalloc_ap(uint32_t size, uint32_t *phys) {
    return alloc_p(size, 1, phys, &kernel_heap);
}

void kfree(void *p) {
    free(p, &kernel_heap);
}

void* alloc(uint32_t size, uint8_t page_align, heap_t *heap) {
    if (size == 0) return 0;
    
    if (page_align && (heap->start & 0xFFF)) {
        heap->start &= 0xFFFFF000;
        heap->start += 0x1000;
    }
    
    uint32_t addr = heap->start;
    heap->start += size;
    
    while (heap->start >= heap->end) {
        expand_heap(heap, heap->end - heap->start + 0x1000);
    }
    
    return (void*)addr;
}

void* alloc_p(uint32_t size, uint8_t page_align, uint32_t *phys, heap_t *heap) {
    void *addr = alloc(size, page_align, heap);
    if (phys) {
        *phys = virtual_to_physical((uint32_t)addr);
    }
    return addr;
}

void free(void *p, heap_t *heap) {
    if (!p) return;
    
}

void expand_heap(heap_t *heap, uint32_t new_size) {
    if (new_size <= heap->end - heap->start) return;
    if (heap->end + new_size > heap->max) {
        kernel_panic("Heap expansion exceeds maximum size");
    }
    
    uint32_t old_end = heap->end;
    heap->end = heap->start + new_size;
    
    uint32_t i = old_end;
    while (i < heap->end) {
        alloc_frame(get_page(i, 1, kernel_directory), 
                   heap->supervisor, !heap->readonly);
        i += 0x1000;
    }
}

uint32_t virtual_to_physical(uint32_t virtual_addr) {
    uint32_t page_dir_idx = virtual_addr >> 22;
    uint32_t page_table_idx = virtual_addr >> 12 & 0x03FF;
    uint32_t page_offset = virtual_addr & 0xFFF;
    
    uint32_t *page_table = (uint32_t*)(page_directory[page_dir_idx] & ~0xFFF);
    return (page_table[page_table_idx] & ~0xFFF) + page_offset;
}

page_t* get_page(uint32_t address, int make, page_directory_t *dir) {
    address /= 0x1000;
    uint32_t table_idx = address / 1024;
    
    if (dir->tables[table_idx]) {
        return &dir->tables[table_idx]->pages[address % 1024];
    } else if (make) {
        uint32_t tmp;
        dir->tables[table_idx] = (page_table_t*)kmalloc_ap(sizeof(page_table_t), &tmp);
        dir->tablesPhysical[table_idx] = tmp | 0x07;
        return &dir->tables[table_idx]->pages[address % 1024];
    }
    return 0;
}

void alloc_frame(page_t *page, int is_kernel, int is_writeable) {
    if (page->frame != 0) return;
    
    uint32_t idx = find_free_frame();
    if (idx == (uint32_t)-1) {
        kernel_panic("No free frames");
    }
    
    set_frame(idx * 0x1000);
    page->present = 1;
    page->rw = is_writeable ? 1 : 0;
    page->user = is_kernel ? 0 : 1;
    page->frame = idx;
}

void free_frame(page_t *page) {
    uint32_t frame;
    if (!(frame = page->frame)) return;
    
    clear_frame(frame);
    page->frame = 0x0;
}