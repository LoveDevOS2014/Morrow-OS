#include "morrow/memory.h"

#include <stddef.h>

#include "morrow/console.h"

#define BITMAP_BYTES ((PMM_TRACKED_PAGES + 7) / 8)

static uint8_t page_bitmap[BITMAP_BYTES];
static struct memory_statistics stats;
static uint64_t direct_map_offset;

static void set_page_state(uint64_t page, bool unavailable)
{
    const uint8_t mask = (uint8_t)(1U << (page % 8));
    if (unavailable) {
        page_bitmap[page / 8] |= mask;
    } else {
        page_bitmap[page / 8] &= (uint8_t)~mask;
    }
}

static bool page_is_unavailable(uint64_t page)
{
    return (page_bitmap[page / 8] & (uint8_t)(1U << (page % 8))) != 0;
}

bool memory_init(const struct limine_memmap_response *response,
                 uint64_t hhdm_offset)
{
    if (response == 0 || response->entries == 0 ||
        response->entry_count == 0 || response->entry_count > 4096 ||
        hhdm_offset > UINT64_MAX - PMM_TRACKED_LIMIT) {
        return false;
    }

    for (size_t i = 0; i < BITMAP_BYTES; ++i) {
        page_bitmap[i] = 0xff;
    }
    stats.map_entries = response->entry_count;
    stats.usable_bytes_below_limit = 0;
    stats.free_pages = 0;
    stats.allocated_pages = 0;
    direct_map_offset = hhdm_offset;

    for (uint64_t i = 0; i < response->entry_count; ++i) {
        const struct limine_memmap_entry *entry = response->entries[i];
        uint64_t first_page;
        uint64_t page_count;
        if (entry == 0 || entry->length == 0 ||
            entry->base > UINT64_MAX - entry->length) {
            return false;
        }
        if (!memory_range_to_pages(entry->base, entry->length,
                                   &first_page, &page_count)) {
            continue;
        }
        if (entry->type != LIMINE_MEMMAP_USABLE ||
            first_page >= PMM_TRACKED_PAGES) {
            continue;
        }

        uint64_t end_page = first_page + page_count;
        if (end_page < first_page || end_page > PMM_TRACKED_PAGES) {
            end_page = PMM_TRACKED_PAGES;
        }
        for (uint64_t page = first_page; page < end_page; ++page) {
            if (page_is_unavailable(page)) {
                set_page_state(page, false);
                ++stats.free_pages;
                stats.usable_bytes_below_limit += MEMORY_PAGE_SIZE;
            }
        }
    }

    return true;
}

void memory_get_statistics(struct memory_statistics *statistics)
{
    if (statistics != 0) {
        *statistics = stats;
    }
}

void memory_print_info(void)
{
    console_write("Memory-map entries: ");
    console_write_u64(stats.map_entries);
    console_write("\nUsable memory tracked (<1 GiB): ");
    console_write_u64(stats.usable_bytes_below_limit / (1024 * 1024));
    console_write(" MiB\nFree physical pages: ");
    console_write_u64(stats.free_pages);
    console_write("\nAllocated physical pages: ");
    console_write_u64(stats.allocated_pages);
    console_write("\nAllocator: 4 KiB bitmap; physical pages returned through HHDM\n");
}

void *memory_allocate_page(void)
{
    for (uint64_t page = 1; page < PMM_TRACKED_PAGES; ++page) {
        if (!page_is_unavailable(page)) {
            set_page_state(page, true);
            --stats.free_pages;
            ++stats.allocated_pages;
            const uint64_t physical_address = page * MEMORY_PAGE_SIZE;
            return (void *)(uintptr_t)(direct_map_offset + physical_address);
        }
    }
    return 0;
}
