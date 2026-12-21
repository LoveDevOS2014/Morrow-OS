#include "morrow/memory.h"

bool memory_range_to_pages(uint64_t base, uint64_t length,
                           uint64_t *first_page, uint64_t *page_count)
{
    if (first_page == 0 || page_count == 0 || length == 0 ||
        base > UINT64_MAX - (MEMORY_PAGE_SIZE - 1) ||
        base > UINT64_MAX - length) {
        return false;
    }

    const uint64_t end = base + length;
    const uint64_t first = (base + MEMORY_PAGE_SIZE - 1) / MEMORY_PAGE_SIZE;
    const uint64_t last = end / MEMORY_PAGE_SIZE;
    if (last <= first) {
        return false;
    }

    *first_page = first;
    *page_count = last - first;
    return true;
}
