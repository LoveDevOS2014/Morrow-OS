#ifndef MORROW_MEMORY_H
#define MORROW_MEMORY_H

#include <stdbool.h>
#include <stdint.h>

#include "morrow/limine.h"

#define MEMORY_PAGE_SIZE 4096ULL
#define PMM_TRACKED_LIMIT (1ULL << 30)
#define PMM_TRACKED_PAGES (PMM_TRACKED_LIMIT / MEMORY_PAGE_SIZE)

struct memory_statistics {
    uint64_t map_entries;
    uint64_t usable_bytes_below_limit;
    uint64_t free_pages;
    uint64_t allocated_pages;
};

bool memory_range_to_pages(uint64_t base, uint64_t length,
                           uint64_t *first_page, uint64_t *page_count);
bool memory_init(const struct limine_memmap_response *response,
                 uint64_t hhdm_offset);
void memory_get_statistics(struct memory_statistics *statistics);
void memory_print_info(void);
void *memory_allocate_page(void);

#endif
