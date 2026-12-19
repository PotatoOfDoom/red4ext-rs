#include "bridge.hpp"

#include <bit>
#include <cstddef>
#include <memory>
#include <type_traits>

#include <RED4ext/Memory/Vault.hpp>
#include <RED4ext/ResourceReference.hpp>
#include <RED4ext/Scripting/Functions.hpp>

namespace
{
using ErasedResourceRef = RED4ext::ResourceReference<RED4ext::CResource>;
using ErasedToken = RED4ext::ResourceToken<RED4ext::CResource>;

// ResourceToken<T> is NOT polymorphic. Its only T-dependent members are self
// (WeakPtr) and resource (Handle). The SDK already erases token types in
// ResourceLoader::tokens and ResourceToken::dependencies. Handle destruction
// uses ISerializable's virtual destructor and dynamic allocator. See README.md.
struct DerivedResource : RED4ext::CResource
{
};
using DerivedToken = RED4ext::ResourceToken<DerivedResource>;
static_assert(!std::is_polymorphic_v<ErasedToken>);
static_assert(std::has_virtual_destructor_v<RED4ext::ISerializable>);
static_assert(sizeof(ErasedResourceRef) == 0x18);
static_assert(alignof(ErasedResourceRef) == alignof(RED4ext::ResourceReference<DerivedResource>));
static_assert(sizeof(ErasedResourceRef) == sizeof(RED4ext::ResourceReference<DerivedResource>));
static_assert(offsetof(ErasedResourceRef, token) == 0x8);
static_assert(sizeof(ErasedToken) == sizeof(DerivedToken));
static_assert(alignof(ErasedToken) == alignof(DerivedToken));
static_assert(offsetof(ErasedToken, resource) == offsetof(DerivedToken, resource));
static_assert(offsetof(ErasedToken, self) == offsetof(DerivedToken, self));
}

extern "C" void red4ext_rs_destroy_resource_ref(void* resource_ref) noexcept
{
    std::destroy_at(static_cast<ErasedResourceRef*>(resource_ref));
}

extern "C" void red4ext_rs_release_weak(void* reference) noexcept
{
    // Only the shared control block is accessed during a weak release.
    static_assert(sizeof(RED4ext::WeakPtr<void>) == 0x10);
    std::destroy_at(static_cast<RED4ext::WeakPtr<void>*>(reference));
}

extern "C" void red4ext_rs_vault_free(void* vault, void* allocation) noexcept
{
    static_cast<RED4ext::Memory::Vault*>(vault)->Free(*static_cast<RED4ext::Memory::AllocationResult*>(allocation));
}

extern "C" void* red4ext_rs_create_global(const char* full_name, const char* short_name, void* handler) noexcept
{
    return RED4ext::CGlobalFunction::Create(full_name, short_name,
                                          reinterpret_cast<RED4ext::NativeFunction<void*>>(handler));
}

extern "C" void* red4ext_rs_create_static(void* parent, const char* full_name, const char* short_name,
                                         void* handler, unsigned flags) noexcept
{
    return RED4ext::CClassStaticFunction::Create(static_cast<RED4ext::CClass*>(parent), full_name, short_name,
                                               reinterpret_cast<RED4ext::NativeFunction<void*>>(handler),
                                               std::bit_cast<RED4ext::CBaseFunction::Flags>(flags));
}

extern "C" const void* red4ext_rs_class_of(const void* instance) noexcept
{
    return const_cast<RED4ext::ISerializable*>(static_cast<const RED4ext::ISerializable*>(instance))->GetType();
}
