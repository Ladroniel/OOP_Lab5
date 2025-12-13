#pragma once
#include <memory_resource>
#include <vector>
#include <cstddef>

class FixedVectorMemoryResource final : public std::pmr::memory_resource {
public:
    explicit FixedVectorMemoryResource(std::size_t size);
    ~FixedVectorMemoryResource() override = default;

private:
    std::vector<std::byte> buffer_;
    std::size_t offset_ = 0;

    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void*, std::size_t, std::size_t) override {}
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }
};
