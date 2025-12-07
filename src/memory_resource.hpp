#pragma once
#include <cstddef>
#include <vector>
#include <memory_resource>

class FixedVectorMemoryResource : public std::pmr::memory_resource {
    std::vector<std::byte> buffer;
    std::vector<std::pair<void*, std::size_t>> used;
    std::size_t offset = 0;

public:
    FixedVectorMemoryResource(std::size_t size) : buffer(size) {}

protected:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override {
        std::size_t ptr = reinterpret_cast<std::size_t>(buffer.data()) + offset;
        std::size_t aligned = (ptr + alignment - 1) & ~(alignment - 1);
        std::size_t shift = aligned - reinterpret_cast<std::size_t>(buffer.data());

        if (shift + bytes > buffer.size())
            throw std::bad_alloc();

        void* res = buffer.data() + shift;
        used.push_back({res, bytes});
        offset = shift + bytes;
        return res;
    }

    void do_deallocate(void*, std::size_t, std::size_t) override {}

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }
};
