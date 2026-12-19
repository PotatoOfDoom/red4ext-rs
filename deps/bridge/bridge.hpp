#pragma once

#include <cstdint>

#include <RED4ext/Memory/Allocators.hpp>

// Dispatches IAllocator::AllocAligned with the SDK's C++ member ABI.
extern "C" void* red4ext_rs_allocator_alloc_aligned(
    const RED4ext::Memory::IAllocator* allocator, uint64_t size, uint32_t alignment) noexcept;

// The caller transfers one ResourceReference<T> owner, with the pinned SDK layout.
extern "C" void red4ext_rs_destroy_resource_ref(void* resource_ref) noexcept;

extern "C" void red4ext_rs_release_weak(void* reference) noexcept;
extern "C" void red4ext_rs_vault_free(void* vault, void* allocation) noexcept;
extern "C" void* red4ext_rs_create_global(const char* full_name, const char* short_name, void* handler) noexcept;
extern "C" void* red4ext_rs_create_static(void* parent, const char* full_name, const char* short_name,
                                         void* handler, unsigned flags) noexcept;
