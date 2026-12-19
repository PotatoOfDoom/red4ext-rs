#pragma once

// The caller transfers one ResourceReference<T> owner, with the pinned SDK layout.
extern "C" void red4ext_rs_destroy_resource_ref(void* resource_ref) noexcept;

extern "C" void red4ext_rs_release_weak(void* reference) noexcept;
extern "C" void red4ext_rs_vault_free(void* vault, void* allocation) noexcept;
extern "C" void* red4ext_rs_create_global(const char* full_name, const char* short_name, void* handler) noexcept;
extern "C" void* red4ext_rs_create_static(void* parent, const char* full_name, const char* short_name,
                                         void* handler, unsigned flags) noexcept;
extern "C" const void* red4ext_rs_class_of(const void* instance) noexcept;
