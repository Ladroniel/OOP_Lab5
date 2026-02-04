#include "memory_resource.hpp"
#include <new>
#include <cstdint>

FixedVectorMemoryResource::FixedVectorMemoryResource(std::size_t size)
    : buffer_(size) {}

void* FixedVectorMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    if (bytes == 0) bytes = 1;
    if (alignment == 0) alignment = alignof(std::max_align_t);

    std::uintptr_t base = reinterpret_cast<std::uintptr_t>(buffer_.data());
    std::uintptr_t current = base + offset_;

    std::uintptr_t aligned =
        (current + alignment - 1) & ~(alignment - 1);

    std::size_t new_offset = aligned - base;
    if (new_offset + bytes > buffer_.size()) {
        throw std::bad_alloc();
    }

    offset_ = new_offset + bytes;
    return reinterpret_cast<void*>(aligned);
}
