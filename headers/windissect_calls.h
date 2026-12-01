// Windissect exact-build RVA call helpers. DO NOT EDIT.
// Configure set_resolver() with a loader that validates the expected build.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdlib>

#if defined(_M_IX86) || defined(__i386__)
#error "Windissect typed direct calls currently require the Windows x64 ABI"
#endif

namespace windissect_calls {
using ResolveRva = const void* (*)(std::uint32_t);
#if defined(_WIN32)
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t*);
[[nodiscard]] inline const void* default_resolver(std::uint32_t rva) {
static constexpr wchar_t module_name[11] = {0x0072, 0x0070, 0x0063, 0x0072, 0x0074, 0x0034, 0x002E, 0x0064, 0x006C, 0x006C, 0x0000};
const auto base = static_cast<const std::uint8_t*>(GetModuleHandleW(module_name));
if (base == nullptr) return nullptr;
const auto pe = *reinterpret_cast<const std::uint32_t*>(base + 0x3c);
const auto live_timestamp = *reinterpret_cast<const std::uint32_t*>(base + pe + 8);
const auto image_size = *reinterpret_cast<const std::uint32_t*>(base + pe + 80);
if (live_timestamp != 3598429018U || rva >= image_size) return nullptr;
return base + rva;
}
inline ResolveRva resolver = nullptr; // Explicit identity/lifetime-validating resolver required.
#else
inline ResolveRva resolver = nullptr;
#endif
inline void set_resolver(ResolveRva value) noexcept { resolver = value; }
[[nodiscard]] inline const void* require(std::uint32_t rva) {
if (resolver == nullptr) std::abort();
const void* address = resolver(rva);
if (address == nullptr) std::abort();
return address;
}
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "d25b9992dc57456e0430ad5ace944da6393c9c22679c3d16979b5e0fc059db7f"; }

// RVA 0x2090; ?NdrpInitializeAsyncMsg@@YAJPEAXPEAU_NDR_ASYNC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpInitializeAsyncMsg(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2090U)));
    return target(p0, p1);
}

// RVA 0x2290; ?NdrpValidateAsyncHandle@@YAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateAsyncHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2290U)));
    return target(p0);
}

// RVA 0x22C0; ?NdrAsyncSend@@YAXPEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
inline void global_NdrAsyncSend(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22C0U)));
    target(p0, p1);
}

// RVA 0x23DC; ?NdrValidateBoth@@YAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrValidateBoth(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23DCU)));
    return target(p0);
}

// RVA 0x242C; ?Ndr64pCompleteAsyncCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x242CU)));
    return target(p0, p1, p2);
}

// RVA 0x259C; ?NdrpCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x259CU)));
    return target(p0, p1, p2);
}

// RVA 0x27B4; ?NdrpCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27B4U)));
    return target(p0, p1, p2);
}

// RVA 0x294C; ?NdrLastAsyncReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrLastAsyncReceive(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x294CU)));
    target(p0);
}

// RVA 0x2B2C; ?NdrpFreeAsyncHandleAndMessage@@YAXPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
inline void global_NdrpFreeAsyncHandleAndMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B2CU)));
    target(p0);
}

// RVA 0x2B60; ?NdrpFreeAsyncMsg@@YAXPEAU_NDR_ASYNC_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeAsyncMsg(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B60U)));
    target(p0);
}

// RVA 0x2CBC; ?NdrpAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CBCU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x39C0; ?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39C0U)));
    target(self, p0);
}

// RVA 0x3BC0; ?Ndr64ConformantArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BC0U)));
    target(p0, p1, p2);
}

// RVA 0x3DB0; ?NdrFullPointerFree@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerFree(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DB0U)));
    return target(p0, p1);
}

// RVA 0x3E80; ?Ndr64UnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E80U)));
    target(p0, p1, p2);
}

// RVA 0x3FE0; ?Ndr64SupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FE0U)));
    target(p0, p1, p2);
}

// RVA 0x4060; ?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4060U)));
    target(self, p0);
}

// RVA 0x4110; ?Ndr64EmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4110U)));
    target(p0, p1, p2);
}

// RVA 0x42E0; ?Ndr64ComplexStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42E0U)));
    target(p0, p1, p2);
}

// RVA 0x4F20; ?Ndr64TopLevelPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F20U)));
    target(p0, p1, p2);
}

// RVA 0x50F0; ?Ndr64SimpleStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50F0U)));
    target(p0, p1, p2);
}

// RVA 0x5230; ?Ndr64ComplexArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5230U)));
    target(p0, p1, p2);
}

// RVA 0x57D0; ?Ndr64ComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57D0U)));
    target(p0, p1, p2);
}

// RVA 0x5DB0; ?Ndr64pMemoryIncrement@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXH@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pMemoryIncrement(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DB0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6350; ?Ndr64PointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6350U)));
    target(p0, p1, p2);
}

// RVA 0x6660; ?Ndr64PointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6660U)));
    target(p0, p1, p2);
}

// RVA 0x6A34; ?Ndr64EnquePointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EnquePointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A34U)));
    target(p0, p1, p2);
}

// RVA 0x6C70; ?Ndr64ComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C70U)));
    target(p0, p1, p2);
}

// RVA 0x7250; ?Ndr64ComplexStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7250U)));
    target(p0, p1, p2);
}

// RVA 0x7930; ?Ndr64UnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7930U)));
    target(p0, p1, p2);
}

// RVA 0x7BB0; ?Ndr64UDTSimpleTypeMarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BB0U)));
    target(p0, p1, p2);
}

// RVA 0x7C00; ?NdrpSimpleTypeLongMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeLongMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C00U)));
    target(p0, p1);
}

// RVA 0x7C30; ?NdrpSimpleTypeShortMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeShortMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C30U)));
    target(p0, p1);
}

// RVA 0x7C64; ?Ndr64pFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C64U)));
    target(p0, p1, p2);
}

// RVA 0x7DD8; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__f0ecb8b24690d07c(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DD8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8004; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__b018809f79af3e48(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8004U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8230; ?Ndr64pEnquePointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8230U)));
    target(p0, p1, p2);
}

// RVA 0x8460; ?Ndr64pEnquePointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8460U)));
    target(p0, p1, p2, p3);
}

// RVA 0x86A0; ?Dispatch@NDR_POINTER_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_POINTER_QUEUE_Dispatch(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86A0U)));
    target(self);
}

// RVA 0x8C90; ?Ndr64SimpleStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C90U)));
    target(p0, p1, p2);
}

// RVA 0x9490; ?NdrpComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9490U)));
    target(p0, p1, p2);
}

// RVA 0x9CD0; ?Ndr64pCommonStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBUNDR64_STRING_HEADER_FORMAT@@_NI@Z; PDB internal.
inline void global_Ndr64pCommonStringUnmarshall(void* p0, void* p1, const void* p2, bool p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, bool, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CD0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA020; ?Ndr64ConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA020U)));
    target(p0, p1, p2);
}

// RVA 0xA2E0; ?Ndr64ConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA410; ?NdrpConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA410U)));
    target(p0, p1, p2);
}

// RVA 0xA580; ?NdrpConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA580U)));
    target(p0, p1, p2);
}

// RVA 0xA6F0; ?NdrpComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6F0U)));
    target(p0, p1, p2);
}

// RVA 0xB050; ?Ndr64ConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB050U)));
    target(p0, p1, p2);
}

// RVA 0xB1C0; ?Ndr64UnionMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UnionMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C0U)));
    target(p0, p1);
}

// RVA 0xB700; ?Ndr64UnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB700U)));
    target(p0, p1, p2);
}

// RVA 0xBA00; ?Ndr64UDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA00U)));
    target(p0, p1, p2);
}

// RVA 0xBA60; ?NdrpConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA60U)));
    target(p0, p1, p2);
}

// RVA 0xDF70; ?Ndr64pPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF70U)));
    target(p0, p1, p2, p3);
}

// RVA 0xE168; ?Ndr64pPointerLayoutBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutBufferSize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE168U)));
    target(p0, p1, p2, p3);
}

// RVA 0xE3F0; ?ULongAdd@@YAJKKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ULongAdd(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE3F0U)));
    return target(p0, p1, p2);
}

// RVA 0xE410; ?Ndr64pPointerLayoutMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE410U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xE950; ?NdrpPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_NdrpPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE950U)));
    target(p0, p1, p2, p3);
}

// RVA 0xECD0; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__197cd76b05addfb4(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xECD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xEFB0; ?Ndr64ConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEFB0U)));
    target(p0, p1, p2);
}

// RVA 0xF2B0; ?Ndr64SimpleStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF2B0U)));
    target(p0, p1, p2);
}

// RVA 0xF660; ?Ndr64ConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF660U)));
    target(p0, p1, p2);
}

// RVA 0xF9C0; ?NdrpEmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF9C0U)));
    target(p0, p1, p2);
}

// RVA 0xFA90; ?Ndr64TopLevelPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFA90U)));
    target(p0, p1, p2);
}

// RVA 0xFD24; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_2147b9b75482b5d1(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFD24U)));
    target(p0, p1, p2, p3);
}

// RVA 0x10040; ?Ndr64SupplementMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10040U)));
    target(p0, p1, p2);
}

// RVA 0x100C0; ?Ndr64TopLevelPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x100C0U)));
    target(p0, p1, p2);
}

// RVA 0x10588; ?NdrpUnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionMarshall(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10588U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x10770; ?NdrSupplementMarshal@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementMarshal(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10770U)));
    return target(p0, p1, p2);
}

// RVA 0x10A00; ?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10A00U)));
    target(self, p0);
}

// RVA 0x11370; ?NdrpEmbeddedPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11370U)));
    return target(p0, p1, p2);
}

// RVA 0x11450; ?Ndr64RangeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64RangeUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11450U)));
    target(p0, p1, p2, p3);
}

// RVA 0x131EC; ?NdrpValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_NdrpValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x131ECU)));
    target(p0);
}

// RVA 0x1322C; ?NdrpCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1322CU)));
    target(p0);
}

// RVA 0x13B90; ?NdrpConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13B90U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x14470; ?NdrpComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpComplexArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14470U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x158C8; ?NdrpCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x158C8U)));
    target(p0, p1);
}

// RVA 0x15AE8; ?GetVarianceDescriptor@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_GetVarianceDescriptor(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15AE8U)));
    return target(p0, p1);
}

// RVA 0x15C0C; ?NdrpUnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE2@Z; PDB internal.
inline void global_NdrpUnionUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, const void* p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15C0CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x163C0; ?NdrpClientMiniComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpClientMiniComputeConformanceSetup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x163C0U)));
    target(p0);
}

// RVA 0x16650; ?NdrConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16650U)));
    target(p0, p1, p2);
}

// RVA 0x16770; ?NdrPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16770U)));
    target(p0, p1, p2);
}

// RVA 0x16848; ?NdrSimpleTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@E@Z; PDB internal.
inline void global_NdrSimpleTypeConvert(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16848U)));
    target(p0, p1);
}

// RVA 0x16CA0; ?NdrGetPartialBuffer@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrGetPartialBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16CA0U)));
    target(p0);
}

// RVA 0x1A6F0; ?NdrSupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A6F0U)));
    target(p0, p1, p2);
}

// RVA 0x1B2BC; ?Ndr64OutInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAPEAE@Z; PDB internal.
inline void global_Ndr64OutInit(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B2BCU)));
    target(p0, p1, p2);
}

// RVA 0x1B780; ?NdrUnmarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUnmarshallHandle(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B780U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x1BBC4; ?NdrSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BBC4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x1BDC0; ?Init@?$NDRHash@U_CONTEXT_HANDLE_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__CONTEXT_HANDLE_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BDC0U)));
    return target(self);
}

// RVA 0x1BECC; ?NDRCContextUnmarshallInternal@@YAXPEAPEAXPEAX11K@Z; PDB internal.
inline void global_NDRCContextUnmarshallInternal(void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BECCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x1C1A8; ?Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__FULL_PTR_TO_REFID_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C1A8U)));
    return target(self);
}

// RVA 0x1C2A4; ?Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__REFID_TO_FULLPTR_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C2A4U)));
    return target(self);
}

// RVA 0x1C508; ?NdrpFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C508U)));
    target(p0, p1, p2);
}

// RVA 0x1C564; ?FreeOldLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_FreeOldLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C564U)));
    target(self);
}

// RVA 0x1CE6C; ?DereferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_DereferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CE6CU)));
    target(self);
}

// RVA 0x1CEE8; ?FindOrCreateToken@OSF_CASSOCIATION@@QEAAJPEAXPEAU_LUID@@PEAPEAVRPC_TOKEN@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_FindOrCreateToken(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CEE8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x1D01C; ?AcquireTokenForTransport@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireTokenForTransport(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D01CU)));
    return target(self, p0);
}

// RVA 0x1D0C0; ?AcquireCredentialsForTokenIfNecessary@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireCredentialsForTokenIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D0C0U)));
    return target(self, p0);
}

// RVA 0x1D220; ?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D220U)));
    return target(self, p0);
}

// RVA 0x1D4DC; ?AllocateCCall@OSF_BINDING_HANDLE@@QEAAJPEAPEAVOSF_CCALL@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D4DCU)));
    return target(self, p0, p1, p2);
}

// RVA 0x1DEF8; ?InitCCallWithAssociation@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InitCCallWithAssociation(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DEF8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x1E0DC; ?AllocateOrInitCCall@OSF_CASSOCIATION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_AllocateOrInitCCall(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E0DCU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x1EC28; ?AddReference@OSF_BINDING@@QEAAXXZ; PDB internal.
inline void OSF_BINDING_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EC28U)));
    target(self);
}

// RVA 0x1EFF4; ?IsCertBasedAuthnService@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCertBasedAuthnService(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EFF4U)));
    return target(p0);
}

// RVA 0x1F010; ?CreateConnection@OSF_CASSOCIATION@@AEAAJPEAVOSF_BINDING_HANDLE@@HHHPEAPEAVOSF_CCALL@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CreateConnection(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3, void* p4, void* p5, std::int32_t p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F010U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x1F610; ?IsHttpTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsHttpTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F610U)));
    return target(self);
}

// RVA 0x1F640; ?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F640U)));
    return target(self, p0, p1);
}

// RVA 0x1F70C; ?IsNamedPipeTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNamedPipeTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F70CU)));
    return target(self);
}

// RVA 0x1F73C; ?IsNullEndpoint@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNullEndpoint(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F73CU)));
    return target(self);
}

// RVA 0x1FCB4; ?SupportedPContext@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContext(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FCB4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1FE54; ?Lock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FE54U)));
    target(self);
}

// RVA 0x1FF90; ?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FF90U)));
    return target(self, p0, p1);
}

// RVA 0x20504; ?SetActivityIDFromThread@CALL@@QEAAXXZ; PDB internal.
inline void CALL_SetActivityIDFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20504U)));
    target(self);
}

// RVA 0x2053C; ?InitializeServerDLL@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerDLL() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2053CU)));
    return target();
}

// RVA 0x20584; ?InitializeRpcProtocolOfsClient@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolOfsClient() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20584U)));
    return target();
}

// RVA 0x20634; ?GetMaxRpcSize@@YAXXZ; PDB internal.
inline void global_GetMaxRpcSize() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20634U)));
    target();
}

// RVA 0x206E0; ?InitializeObjectDictionary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeObjectDictionary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x206E0U)));
    return target();
}

// RVA 0x20748; ?RpcpLookupAccountName@@YAJPEBGPEAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountName(const void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20748U)));
    return target(p0, p1, p2);
}

// RVA 0x207EC; ?Query@SID_CACHE@@QEAAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Query(void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x207ECU)));
    return target(self, p0, p1);
}

// RVA 0x20904; ?RpcpLookupAccountNameDirect@@YAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountNameDirect(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20904U)));
    return target(p0, p1);
}

// RVA 0x20A70; ?InitializeRpcServer@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcServer() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20A70U)));
    return target();
}

// RVA 0x20C58; ?Add@SID_CACHE@@QEAAJPEBGPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Add(void* self, const void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20C58U)));
    return target(self, p0, p1, p2);
}

// RVA 0x215C0; ?InitializeRpcProtocolLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x215C0U)));
    return target();
}

// RVA 0x216A4; ?IntLogBase2@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_IntLogBase2(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x216A4U)));
    return target(p0);
}

// RVA 0x21A58; ?ReferenceCredentials@CLIENT_AUTH_INFO@@QEBAXXZ; PDB internal.
inline void CLIENT_AUTH_INFO_ReferenceCredentials(const void* self) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21A58U)));
    target(self);
}

// RVA 0x21A70; ?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21A70U)));
    return target(self, p0);
}

// RVA 0x21B64; ?RpcpAsyncSetRuntimeInfo@@YAXPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
inline void global_RpcpAsyncSetRuntimeInfo(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21B64U)));
    target(p0, p1);
}

// RVA 0x21BC0; ?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21BC0U)));
    target(self, p0, p1);
}

// RVA 0x21C20; ?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21C20U)));
    target(self, p0, p1);
}

// RVA 0x21CC0; ?AbortAssociation@LRPC_CASSOCIATION@@QEAAXJ@Z; PDB internal.
inline void LRPC_CASSOCIATION_AbortAssociation(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21CC0U)));
    target(self, p0);
}

// RVA 0x21D4C; ?ResetBindState@LRPC_FAST_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_ResetBindState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21D4CU)));
    target(self, p0);
}

// RVA 0x21F34; ?ProcessCausalFlowGapSingle@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOW_ELEMENT@@HPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapSingle(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21F34U)));
    target(self, p0, p1, p2);
}

// RVA 0x22008; ?RecordGapInFlow@LRPC_SCAUSAL_FLOW@@QEAAJKPEAVLRPC_SASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordGapInFlow(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22008U)));
    return target(self, p0, p1);
}

// RVA 0x2223C; ?FailQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXJH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_FailQueuedCalls(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2223CU)));
    target(self, p0, p1);
}

// RVA 0x22404; ?SaveAsyncEpResolutionData@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SaveAsyncEpResolutionData(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22404U)));
    return target(self, p0, p1, p2);
}

// RVA 0x22650; ?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22650U)));
    target(self, p0);
}

// RVA 0x226B0; ?ProcessCausalFlowGapThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessCausalFlowGapThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x226B0U)));
    target(p0, p1);
}

// RVA 0x22800; ?DispatchQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXHKPEAH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_DispatchQueuedCalls(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22800U)));
    target(self, p0, p1, p2);
}

// RVA 0x22A80; ?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22A80U)));
    return target(self, p0);
}

// RVA 0x22B2C; ?AsyncSendFailureAndAbort@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailureAndAbort(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22B2CU)));
    target(self, p0);
}

// RVA 0x22B5C; ?AsyncSendFailure@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailure(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22B5CU)));
    target(self, p0);
}

// RVA 0x22C84; ?PrepareViewDataForFreeing@LRPC_SCALL@@AEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareViewDataForFreeing(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22C84U)));
    return target(self, p0);
}

// RVA 0x22CC8; ?RpcpErrorAddRecord@@YAXKJGKFK@Z; PDB internal.
inline void global_RpcpErrorAddRecord(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22CC8U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x22D48; ?NukeStaleEEInfoIfNecessary@@YAXJ@Z; PDB internal.
inline void global_NukeStaleEEInfoIfNecessary(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22D48U)));
    target(p0);
}

// RVA 0x22DEC; ?NormalizeAccountSid@@YAJPEAXPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NormalizeAccountSid(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22DECU)));
    return target(p0, p1, p2);
}

// RVA 0x22E88; ?NormalizeServerSid@LRPC_BASE_BINDING_HANDLE@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_NormalizeServerSid(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22E88U)));
    return target(self, p0);
}

// RVA 0x23124; ?RpcpIsWellKnownSid@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsWellKnownSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23124U)));
    return target(p0);
}

// RVA 0x2319C; ?LrpcPrepareMachineAccountSid@@YAJHPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcPrepareMachineAccountSid(std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2319CU)));
    return target(p0, p1, p2);
}

// RVA 0x23440; ?FullReinitSync@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitSync(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23440U)));
    target(self);
}

// RVA 0x2346C; ?WaitForStopServerListening@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitForStopServerListening(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2346CU)));
    return target(self);
}

// RVA 0x2355C; ?SyncWait@CLIENT_IO_PROVIDER@@QEAAJKPEAVLRPC_CLIENT_IO@@PEAVMUTEX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_SyncWait(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2355CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x2365C; ?Wait@EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2365CU)));
    return target(self, p0);
}

// RVA 0x23690; ?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23690U)));
    target(self, p0, p1);
}

// RVA 0x23834; ?Send@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_ASYNC_STATE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_Send(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23834U)));
    return target(p0, p1, p2);
}

// RVA 0x239C8; ?CheckAsyncEpResolutionProgress@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckAsyncEpResolutionProgress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x239C8U)));
    return target(self, p0, p1);
}

// RVA 0x23BA0; ?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23BA0U)));
    target(self, p0, p1);
}

// RVA 0x23C88; ?VerifyValidCall@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_VerifyValidCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23C88U)));
    target(self);
}

// RVA 0x23CB4; ?SendData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23CB4U)));
    return target(self, p0);
}

// RVA 0x23F40; ?SendMoreData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendMoreData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23F40U)));
    return target(self, p0);
}

// RVA 0x241AC; ?UpdateBufferSize@OSF_CCALL@@AEAAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_UpdateBufferSize(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x241ACU)));
    return target(self, p0, p1);
}

// RVA 0x24284; ?SendHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24284U)));
    return target(self, p0, p1);
}

// RVA 0x2484C; ?RegisterCallForCancels@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_RegisterCallForCancels(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2484CU)));
    return target(self);
}

// RVA 0x248AC; ?AddCall@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x248ACU)));
    return target(self, p0);
}

// RVA 0x24990; ?ProcessResponse@OSF_CCALL@@AEAAJPEAUrpcconn_response@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24990U)));
    return target(self, p0, p1, p2);
}

// RVA 0x24D44; ?PutOnQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24D44U)));
    return target(self, p0, p1);
}

// RVA 0x24E38; ?CallFailed@OSF_CCALL@@AEAAXJHH@Z; PDB internal.
inline void OSF_CCALL_CallFailed(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24E38U)));
    target(self, p0, p1, p2);
}

// RVA 0x25100; ?AdvanceToNextCall@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_AdvanceToNextCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25100U)));
    target(self);
}

// RVA 0x25264; ?UnregisterCallForCancels@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25264U)));
    target(self);
}

// RVA 0x25288; ?TransAsyncSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXI1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncSend(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25288U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x25410; ?ImpersonateClient@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25410U)));
    return target(self, p0);
}

// RVA 0x254C4; ?ImpersonateClient@OSF_SCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x254C4U)));
    return target(self);
}

// RVA 0x25518; ?SetThreadSecurityContext@@YAJPEAVSECURITY_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetThreadSecurityContext(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25518U)));
    return target(p0);
}

// RVA 0x25548; ?ImpersonateClient@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25548U)));
    return target(self);
}

// RVA 0x25608; ?TurnOnOffKeepAlives@OSF_CCONNECTION@@QEAAJHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25608U)));
    return target(self, p0, p1);
}

// RVA 0x25660; ?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25660U)));
    return target(self);
}

// RVA 0x256E0; ?AbortConnection@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x256E0U)));
    target(self);
}

// RVA 0x257A8; ?Delete@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_Delete(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x257A8U)));
    target(self);
}

// RVA 0x25818; ?Unlock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Unlock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25818U)));
    target(self);
}

// RVA 0x25878; ?SwapToken@OSF_BINDING_HANDLE@@QEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SwapToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25878U)));
    return target(self, p0);
}

// RVA 0x258B0; ?SetLastSecurityContext@OSF_SCONNECTION@@AEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCONNECTION_SetLastSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x258B0U)));
    target(self, p0);
}

// RVA 0x258F8; ?SetSecurityContext@OSF_SCALL@@QEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCALL_SetSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x258F8U)));
    target(self, p0);
}

// RVA 0x25944; ?AddReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25944U)));
    target(self);
}

// RVA 0x25990; ?RpcpPurgeAndSetEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpPurgeAndSetEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25990U)));
    target(p0);
}

// RVA 0x259D4; ?DeleteSecurityContext@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_DeleteSecurityContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x259D4U)));
    target(self);
}

// RVA 0x25B54; ?NotifyConnectionClosed@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionClosed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25B54U)));
    target(self);
}

// RVA 0x25C10; ?ResetAssociation@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ResetAssociation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25C10U)));
    target(self);
}

// RVA 0x25C98; ?ProcessBindAckOrNak@OSF_CASSOCIATION@@AEAAJPEAUrpcconn_common@@IPEAVOSF_CCONNECTION@@PEAVOSF_CCALL@@PEAPEAVOSF_BINDING@@PEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ProcessBindAckOrNak(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25C98U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x26140; ?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26140U)));
    target(self, p0);
}

// RVA 0x26384; ?FreeCCall@OSF_CCALL@@QEAAXJ@Z; PDB internal.
inline void OSF_CCALL_FreeCCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26384U)));
    target(self, p0);
}

// RVA 0x2662C; ?FreeAsyncEpResolutionDataIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeAsyncEpResolutionDataIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2662CU)));
    target(self);
}

// RVA 0x26734; ?FreeCCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@JK@Z; PDB internal.
inline void OSF_CCONNECTION_FreeCCall(void* self, void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26734U)));
    target(self, p0, p1, p2);
}

// RVA 0x269D4; ?FindAndTakeOffQueue@QUEUE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_FindAndTakeOffQueue(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x269D4U)));
    return target(self, p0);
}

// RVA 0x26B58; ?ReleaseBindingListWithException@@YAXPEAVOSF_BINDING@@0@Z; PDB internal.
inline void global_ReleaseBindingListWithException(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26B58U)));
    target(p0, p1);
}

// RVA 0x26B98; ?BindCompleteNotify@OSF_CCALL@@QEAAJPEAUp_result_t@@HPEAPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindCompleteNotify(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26B98U)));
    return target(self, p0, p1, p2);
}

// RVA 0x26CD4; ?FreeAllBindings@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_FreeAllBindings(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26CD4U)));
    target(self);
}

// RVA 0x26D44; ?RemoveReference@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26D44U)));
    return target(self);
}

// RVA 0x26DC0; ?DestroyBinding@OSF_CASSOCIATION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DestroyBinding(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26DC0U)));
    target(self, p0);
}

// RVA 0x26E30; ?RemoveReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26E30U)));
    target(self);
}

// RVA 0x26EC8; ?SwapTokenOnThread@@YAHPEAVRPC_TOKEN@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenOnThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26EC8U)));
    return target(p0, p1);
}

// RVA 0x26F58; ?ReplaceToken@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ReplaceToken(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26F58U)));
    return target(p0);
}

// RVA 0x26FD8; ?TransAbortConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransAbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26FD8U)));
    target(self);
}

// RVA 0x27258; ?TransCheckForShutdown@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransCheckForShutdown(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27258U)));
    return target(self);
}

// RVA 0x27614; ?TransClose@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransClose(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27614U)));
    target(self);
}

// RVA 0x27650; ?TransInitComplete@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransInitComplete(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27650U)));
    target(self);
}

// RVA 0x276B4; ?UnregisterForCancels@THREAD@@QEAAXXZ; PDB internal.
inline void THREAD_UnregisterForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x276B4U)));
    target(self);
}

// RVA 0x276D4; ?BindToServer@OSF_CCALL@@QEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindToServer(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x276D4U)));
    return target(self, p0);
}

// RVA 0x27A3C; ?GetEffectiveTimeoutForBind@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetEffectiveTimeoutForBind(void* self, void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27A3CU)));
    return target(self, p0, p1);
}

// RVA 0x27A88; ?GetBindingHandleTimeout@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetBindingHandleTimeout(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27A88U)));
    return target(self, p0);
}

// RVA 0x27AAC; ?OpenConnectionAndBind@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@KHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_OpenConnectionAndBind(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27AACU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x283D8; ?TransOpen@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAG111PEAXHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransOpen(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x283D8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x28548; ?TransSendReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIPEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSendReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28548U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x287EC; ?RestoreTokenIfNecessary@@YAXHPEAX@Z; PDB internal.
inline void global_RestoreTokenIfNecessary(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x287ECU)));
    target(p0, p1);
}

// RVA 0x28824; ?SendReceive@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_SendReceive(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28824U)));
    return target(p0, p1);
}

// RVA 0x28930; ?FreeBufferDo@OSF_CCALL@@QEAAXPEAX@Z; PDB internal.
inline void OSF_CCALL_FreeBufferDo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28930U)));
    target(self, p0);
}

// RVA 0x28964; ?AddVerificationTrailer@OSF_CCALL@@AEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_AddVerificationTrailer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28964U)));
    target(self, p0);
}

// RVA 0x28BB4; ?SendReceiveHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceiveHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28BB4U)));
    return target(self, p0, p1);
}

// RVA 0x28C8C; ?FastSendReceive@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_FastSendReceive(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28C8CU)));
    return target(self, p0, p1);
}

// RVA 0x292DC; ?SetSendBufferSizeIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x292DCU)));
    target(self);
}

// RVA 0x29324; ?GetAuthenticationService@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationService(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29324U)));
    return target(self);
}

// RVA 0x29368; ?GetAuthenticationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29368U)));
    return target(self);
}

// RVA 0x293AC; ?SendNextFragment@OSF_CCALL@@AEAAJEHPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendNextFragment(void* self, std::uint8_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint8_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x293ACU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x29874; ?SizeVerificationTrailer@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SizeVerificationTrailer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29874U)));
    return target(self);
}

// RVA 0x29940; ?IsVerificationTrailerNecessary@OSF_CCONNECTION@@QEAAHPEAVCSECURITY_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_IsVerificationTrailerNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29940U)));
    return target(self, p0);
}

// RVA 0x29974; ?ActuallyDoBinding@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@HKPEAPEAVOSF_BINDING@@PEAHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ActuallyDoBinding(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29974U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x29EE8; ?ActuallyProcessPDU@OSF_CCALL@@AEAAJPEAUrpcconn_common@@IPEAU_RPC_MESSAGE@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ActuallyProcessPDU(void* self, void* p0, std::uint32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29EE8U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x2A3E4; ?SendBindPacket@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@HPEAVOSF_CCALL@@EKPEAW4AssocGroupIdLockMode@@HPEAPEAUrpcconn_common@@PEAIPEAU5@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendBindPacket(void* self, void* p0, std::int32_t p1, void* p2, std::uint8_t p3, std::uint32_t p4, void* p5, std::int32_t p6, void* p7, void* p8, void* p9, std::uint32_t p10) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, std::uint8_t, std::uint32_t, void*, std::int32_t, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A3E4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x2B138; ?SendFragment@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@PEAVOSF_CCALL@@IIIIIPEAEHPEAXKPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendFragment(void* self, void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, std::uint32_t p10, void* p11, void* p12) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B138U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

// RVA 0x2B6B4; ?GetCallSecurityContext@OSF_CCALL@@QEAAPEAVCSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetCallSecurityContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B6B4U)));
    return target(self);
}

// RVA 0x2B6E8; ?ProcessRequestOrResponse@OSF_CCALL@@AEAAJPEAUrpcconn_request@@IHPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessRequestOrResponse(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B6E8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2B8AC; ?EatAuthInfoFromPacket@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B8ACU)));
    return target(self, p0, p1);
}

// RVA 0x2BAA0; ?ConstructPContextList@@YAXPEAUp_cont_list_t@@PEAVOSF_BINDING@@H@Z; PDB internal.
inline void global_ConstructPContextList(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BAA0U)));
    target(p0, p1, p2);
}

// RVA 0x2BAFC; ?FindUniquePContextId@@YAGPEAUp_cont_list_t@@H@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_FindUniquePContextId(void* p0, std::int32_t p1) {
    using Fn = std::uint16_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BAFCU)));
    return target(p0, p1);
}

// RVA 0x2BB60; ?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BB60U)));
    return target(self, p0, p1);
}

// RVA 0x2BC94; ?UpdateObjectUUIDInfo@OSF_CCALL@@AEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_CCALL_UpdateObjectUUIDInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BC94U)));
    target(self, p0);
}

// RVA 0x2BD14; ?GetBufferWithoutCleanup@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferWithoutCleanup(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BD14U)));
    return target(self, p0, p1);
}

// RVA 0x2BE00; ?TransGetBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BE00U)));
    return target(self, p0, p1);
}

// RVA 0x2BE00; ?TransGetBuffer@OSF_SCALL@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BE00U)));
    return target(self, p0, p1);
}

// RVA 0x2BE30; ?ReserveSpaceForSecurityIfNecessary@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReserveSpaceForSecurityIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BE30U)));
    return target(self);
}

// RVA 0x2BEF8; ?UpdateMaxFragLength@OSF_CCALL@@AEAAXK@Z; PDB internal.
inline void OSF_CCALL_UpdateMaxFragLength(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BEF8U)));
    target(self, p0);
}

// RVA 0x2C044; ?IsBindTimeFeatureNegotiationDisabled@@YAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsBindTimeFeatureNegotiationDisabled(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C044U)));
    return target(p0);
}

// RVA 0x2C0C4; ?GetAdditionalSpaceForSecurityBestEffort@SECURITY_CONTEXT@@QEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t SECURITY_CONTEXT_GetAdditionalSpaceForSecurityBestEffort(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C0C4U)));
    return target(self);
}

// RVA 0x2C0EC; ?ValidateHeader@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ValidateHeader(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C0ECU)));
    return target(self, p0, p1);
}

// RVA 0x2C1AC; ?ProcessReceiveComplete@OSF_SCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_SCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C1ACU)));
    target(self, p0, p1, p2);
}

// RVA 0x2C9A0; ?BeginRpcCall@OSF_SCALL@@QEAAHPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_BeginRpcCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C9A0U)));
    return target(self, p0, p1);
}

// RVA 0x2CB34; ?ActivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_ActivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CB34U)));
    target(self);
}

// RVA 0x2CC98; ?ValidatePacket@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CC98U)));
    return target(p0, p1);
}

// RVA 0x2CD14; ?LookupBinding@OSF_SCONNECTION@@QEAAPEAVOSF_SBINDING@@G@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_LookupBinding(void* self, std::uint16_t p0) {
    using Fn = void* (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CD14U)));
    return target(self, p0);
}

// RVA 0x2CD88; ?ProcessReceivedPDU@OSF_SCALL@@QEAAHPEAUrpcconn_common@@IH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessReceivedPDU(void* self, void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CD88U)));
    return target(self, p0, p1, p2);
}

// RVA 0x2D5D4; ?AssociationRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AssociationRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D5D4U)));
    return target(self, p0, p1);
}

// RVA 0x2E12C; ?ProcessPContextList@OSF_SCONNECTION@@AEAAJPEAVOSF_ADDRESS@@PEAUp_cont_list_t@@PEAIHPEAUp_result_list_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ProcessPContextList(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E12CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x2E68C; ?FindInterfaceTransfer@RPC_SERVER@@QEAAJPEAU_RPC_SYNTAX_IDENTIFIER@@0I0PEAPEAVRPC_INTERFACE@@PEAH22@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_FindInterfaceTransfer(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E68CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x2E944; ?CanPContextBeAdded@OSF_SCONNECTION@@AEAAHGPEAVRPC_INTERFACE@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_CanPContextBeAdded(void* self, std::uint16_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E944U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2EEB0; ?NMP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EEB0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x2F810; ?NMP_IsLocalAlias@@YAHQEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_IsLocalAlias(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F810U)));
    return target(p0);
}

// RVA 0x2F8BC; ?NMP_CreateFile@@YAJPEAGKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateFile(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F8BCU)));
    return target(p0, p1, p2);
}

// RVA 0x2FAE0; ?EnableAsync@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_EnableAsync(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FAE0U)));
    return target(self);
}

// RVA 0x2FBF4; ?CreateIoEx@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@00K_KPEAU_TP_IO@@@Z0HPEAPEAVRPC_THREAD_POOL_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateIoEx(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FBF4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x2FCC8; ?CreateAlpc@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@0PEAU_TP_ALPC@@0@Z0PEAPEAVRPC_THREAD_POOL_ALPC@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateAlpc(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FCC8U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x2FD98; ?CreateTimer@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z1PEAPEAVRPC_THREAD_POOL_TIMER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateTimer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FD98U)));
    return target(p0, p1, p2);
}

// RVA 0x2FE30; ?TrySubmitWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_TrySubmitWork(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FE30U)));
    return target(p0, p1);
}

// RVA 0x2FE80; ?InitializeCallbackEnvironmentIfNecessary@RPC_THREAD_POOL@@CAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_InitializeCallbackEnvironmentIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FE80U)));
    return target();
}

// RVA 0x30000; ?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30000U)));
    return target(self, p0, p1);
}

// RVA 0x30068; ?ObjectUuidCompose@DCE_BINDING@@QEAAPEAGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_ObjectUuidCompose(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30068U)));
    return target(self, p0);
}

// RVA 0x301AC; ?IsNullUuid@RPC_UUID@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_IsNullUuid(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x301ACU)));
    return target(self);
}

// RVA 0x301CC; ?AllocateEmptyString@@YAPEAGXZ; PDB internal.
[[nodiscard]] inline void* global_AllocateEmptyString() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x301CCU)));
    return target();
}

// RVA 0x30A5C; ?CreateWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z1PEAPEAVRPC_THREAD_POOL_WORK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateWork(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30A5CU)));
    return target(p0, p1, p2);
}

// RVA 0x30D68; ?RpcpCopyInterfaceTemplate@@YAJPEAURPC_INTERFACE_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyInterfaceTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30D68U)));
    return target(p0, p1);
}

// RVA 0x30ED4; ?CreateInterfaceGroup@RPC_SERVER@@QEAAJPEAURPC_INTERFACE_TEMPLATEW@@KPEAURPC_ENDPOINT_TEMPLATEW@@KKP6AXPEAX2K@Z2PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CreateInterfaceGroup(void* self, void* p0, std::uint32_t p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30ED4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x310DC; ?ObjectSetType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectSetType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x310DCU)));
    return target(p0, p1);
}

// RVA 0x311EC; ?Insert@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAXPEAVOBJECT_ENTRY@@@Z; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_d55cf0c8aa626525(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x311ECU)));
    target(self, p0);
}

// RVA 0x31270; ?RpcpCopyEndpointTemplate@@YAJPEAURPC_ENDPOINT_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyEndpointTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31270U)));
    return target(p0, p1);
}

// RVA 0x3132C; ?RpcpErrorAddRecord@@YAXKJGPEAG@Z; PDB internal.
inline void global_RpcpErrorAddRecord_2(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3132CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x313A4; ?WS_OpenEx@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_OpenEx(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x313A4U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x31CA0; ?WS_Initialize_Internal@@YAJPEAVWS_CLIENT_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize_Internal(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31CA0U)));
    return target(p0);
}

// RVA 0x31D1C; ?IsHTTPv1Protocol@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsHTTPv1Protocol(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31D1CU)));
    return target(p0);
}

// RVA 0x320C0; ?Abort@WS_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x320C0U)));
    return target(self);
}

// RVA 0x32210; ?AddObjectToProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32210U)));
    target(p0);
}

// RVA 0x32284; ?ShiftRecordBy@LRPC_SCROLLING_RECORD@@IEAAHKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCROLLING_RECORD_ShiftRecordBy(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32284U)));
    return target(self, p0, p1);
}

// RVA 0x32330; ?WS_CheckForShutdowns@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CheckForShutdowns(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32330U)));
    return target(p0);
}

// RVA 0x32530; ?WS_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32530U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x327E0; ?WS_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x327E0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x32A60; ?NMP_SyncSendRecv@@YAJPEAXIPEAEPEAIPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSendRecv(void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32A60U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x32D40; ?CO_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32D40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x32EB0; ?NMP_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32EB0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x33020; ?UTIL_WriteFile@@YAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_WriteFile(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33020U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x330D8; ?UTIL_GetOverlappedResultEx@@YAJPEAXPEAU_OVERLAPPED@@PEAKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_GetOverlappedResultEx(void* p0, void* p1, void* p2, std::int32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x330D8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x331C8; ?CO_SubmitSyncRead@@YAJPEAVBASE_CONNECTION@@PEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitSyncRead(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x331C8U)));
    return target(p0, p1, p2);
}

// RVA 0x33328; ?UTIL_WaitForSyncIO@@YAKPEAU_OVERLAPPED@@HK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_UTIL_WaitForSyncIO(void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = std::uint32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33328U)));
    return target(p0, p1, p2);
}

// RVA 0x333A0; ?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x333A0U)));
    return target(self, p0);
}

// RVA 0x33718; ?IsClientLocal@OSF_SCONNECTION@@QEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33718U)));
    return target(self, p0);
}

// RVA 0x337F0; ?IsServerNullSession@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsServerNullSession(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x337F0U)));
    return target(self);
}

// RVA 0x3382C; ?GetWireIdForSnego@SECURITY_CONTEXT@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetWireIdForSnego(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3382CU)));
    return target(self, p0);
}

// RVA 0x33948; ?ProcessConnectionClientReceiveEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessConnectionClientReceiveEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33948U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x33A7C; ?Delete@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Delete(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33A7CU)));
    return target(self, p0);
}

// RVA 0x33AB8; ?Insert@SIMPLE_DICT2@@QEAAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SIMPLE_DICT2_Insert(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33AB8U)));
    return target(self, p0, p1);
}

// RVA 0x33BE0; ?ProcessReceivedPDU@OSF_CCALL@@AEAAHPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessReceivedPDU(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33BE0U)));
    return target(self, p0, p1);
}

// RVA 0x33CD8; ?TransferActivityId@CALL@@QEAAHAEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_TransferActivityId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33CD8U)));
    return target(self, p0);
}

// RVA 0x33D5C; ?ProcessReceiveComplete@OSF_CCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33D5CU)));
    target(self, p0, p1, p2);
}

// RVA 0x33FCC; ?TransAsyncReceive@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33FCCU)));
    return target(self);
}

// RVA 0x34080; ?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34080U)));
    return target(self, p0, p1);
}

// RVA 0x34190; ?HandleCancelMessage@LRPC_SASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34190U)));
    target(self, p0);
}

// RVA 0x342B0; ?CallIsCanceled@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_CallIsCanceled(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x342B0U)));
    target(self, p0, p1);
}

// RVA 0x343DC; ?COMMON_ResubmitListen@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_COMMON_ResubmitListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x343DCU)));
    target(p0);
}

// RVA 0x3447C; ?NMP_ConnectNamedPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectNamedPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3447CU)));
    return target(p0);
}

// RVA 0x34530; ?NMP_FlushPipe@@YAJPEAVNMP_PIPE_INSTANCE@@PEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_FlushPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34530U)));
    return target(p0, p1);
}

// RVA 0x346B0; ?NMP_SubmitConnect@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_NMP_SubmitConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x346B0U)));
    target(p0);
}

// RVA 0x34770; ?AbortCall@LRPC_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34770U)));
    target(self, p0);
}

// RVA 0x3483C; ?DoAbortStateTransitions@LRPC_BASE_CCALL@@IEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAbortStateTransitions(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3483CU)));
    return target(self, p0);
}

// RVA 0x34920; ?RpcpAddEEInfoToChain@@YAXPEAPEAUtagExtendedErrorInfo@@PEAU1@@Z; PDB internal.
inline void global_RpcpAddEEInfoToChain(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34920U)));
    target(p0, p1);
}

// RVA 0x34950; ?NMP_CreatePipeInstance@@YAJPEAUNMP_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreatePipeInstance(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34950U)));
    return target(p0, p1);
}

// RVA 0x34B74; ?NMP_FreePipeInstance@@YAXPEAUNMP_ADDRESS@@PEAVNMP_PIPE_INSTANCE@@H@Z; PDB internal.
inline void global_NMP_FreePipeInstance(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34B74U)));
    target(p0, p1, p2);
}

// RVA 0x34C20; ?NMP_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34C20U)));
    return target(p0, p1);
}

// RVA 0x34F20; ?NMP_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34F20U)));
    return target(p0, p1);
}

// RVA 0x34F5C; ?NMP_AbortHelper@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_AbortHelper(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34F5CU)));
    return target(p0, p1);
}

// RVA 0x35250; ?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35250U)));
    return target(self, p0);
}

// RVA 0x354C0; ?DoesAsyncCallHavePipe@@YAHPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesAsyncCallHavePipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x354C0U)));
    return target(p0);
}

// RVA 0x35730; ?Find@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Find(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35730U)));
    return target(self, p0);
}

// RVA 0x35C84; ?Lock@CSpinLock@@QEAAXXZ; PDB internal.
inline void CSpinLock_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35C84U)));
    target(self);
}

// RVA 0x35CF0; ?CleanupPartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_CleanupPartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35CF0U)));
    target(self);
}

// RVA 0x35DF8; ?NewConnection@OSF_ADDRESS@@QEAAPEAVOSF_SCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_NewConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35DF8U)));
    return target(self);
}

// RVA 0x36150; ?CO_SubmitRead@@YAJPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitRead(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36150U)));
    return target(p0);
}

// RVA 0x366C0; ?PerformGarbageCollection@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_PerformGarbageCollection(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x366C0U)));
    target(p0, p1, p2);
}

// RVA 0x369F0; ?RpcpSetThreadpoolCallbackInstance@@YAXPEAU_TP_CALLBACK_INSTANCE@@@Z; PDB internal.
inline void global_RpcpSetThreadpoolCallbackInstance(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x369F0U)));
    target(p0);
}

// RVA 0x36B70; ?Flush@BCACHE@@QEAAXXZ; PDB internal.
inline void BCACHE_Flush(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36B70U)));
    target(self);
}

// RVA 0x36C10; ?DispatchIOHelper@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_DispatchIOHelper(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36C10U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x36CCC; ?LrpcDeleteLingeringAssociations@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36CCCU)));
    target();
}

// RVA 0x36DFC; ?RemoveAssociationDictionaryReference@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveAssociationDictionaryReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36DFCU)));
    target(self);
}

// RVA 0x36E5C; ?OsfDeleteLingeringAssociations@OSF_CASSOCIATION@@SAXXZ; PDB internal.
inline void OSF_CASSOCIATION_OsfDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36E5CU)));
    target();
}

// RVA 0x37238; ?WaitForCalls@RPC_INTERFACE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void RPC_INTERFACE_WaitForCalls(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37238U)));
    target(self, p0);
}

// RVA 0x37350; ?UnregisterManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UnregisterManagerEpv(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37350U)));
    return target(self, p0, p1);
}

// RVA 0x3751C; ?UnregisterIf@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@IPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UnregisterIf(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3751CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x3773C; ?RegisterTypeManager@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_RegisterTypeManager(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3773CU)));
    return target(self, p0, p1);
}

// RVA 0x37948; ?RegisterInterface@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAXIIIP6AJ22@Z2PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterInterface(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37948U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x37BB0; ?AstLogRpcRegisterInterface@@YAXPEAU_RPC_SERVER_INTERFACE@@IP6AJPEAX1@Z1@Z; PDB internal.
inline void global_AstLogRpcRegisterInterface(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37BB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x37ED0; ?LogEtwDebugRpcInterfaceRegistrationEvent@@YAXPEAU_GUID@@0IIPEAX@Z; PDB internal.
inline void global_LogEtwDebugRpcInterfaceRegistrationEvent(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37ED0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x37FAC; ?FindOrCreateInterfaceInternal@RPC_SERVER@@AEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAJPEAHPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterfaceInternal(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6, void* p7, void* p8) {
    using Fn = void* (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37FACU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x383A8; ?FindInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindInterface(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x383A8U)));
    return target(self, p0);
}

// RVA 0x385E8; ?NewConnectionRequest@LRPC_ADDRESS@@AEAAJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_NewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x385E8U)));
    return target(self, p0, p1);
}

// RVA 0x389E8; ?CopyAssociationDictionary@LRPC_ADDRESS@@AEAAJPEAVLRPC_SASSOCIATION_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CopyAssociationDictionary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x389E8U)));
    return target(self, p0);
}

// RVA 0x38AF0; ?Insert@SIMPLE_DICT@@QEAAIPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_Insert(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38AF0U)));
    return target(self, p0);
}

// RVA 0x38B7C; ?AddReferenceIfNotZero@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReferenceIfNotZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38B7CU)));
    return target(self);
}

// RVA 0x38BC4; ?LoadFirewallExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38BC4U)));
    return target();
}

// RVA 0x38C94; ?CheckForRobust@@YAJPEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckForRobust(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38C94U)));
    return target(p0);
}

// RVA 0x38D04; ?UpdateRpcInterfaceInformation@RPC_INTERFACE@@QEAAJPEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UpdateRpcInterfaceInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38D04U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x38FB8; ?RpcpNormalizeSecurityDescriptor@@YAJPEAXKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNormalizeSecurityDescriptor(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38FB8U)));
    return target(p0, p1, p2);
}

// RVA 0x392EC; ?RpcpCopySecurityDescriptor@@YAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopySecurityDescriptor(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x392ECU)));
    return target(p0, p1);
}

// RVA 0x39400; ?AlpcConnect@LRPC_CASSOCIATION@@AEAAJHKHPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcConnect(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39400U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x39BA0; ?TransformLrpcEndpointToAlpcPortName@@YAJPEAGPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransformLrpcEndpointToAlpcPortName(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39BA0U)));
    return target(p0, p1);
}

// RVA 0x39C60; ?DuplicateString3@@YAPEAGPEBG00@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString3(const void* p0, const void* p1, const void* p2) {
    using Fn = void* (*)(const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39C60U)));
    return target(p0, p1, p2);
}

// RVA 0x39D64; ?ExpandToSize@SIMPLE_DICT@@QEAAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_ExpandToSize(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39D64U)));
    return target(self, p0);
}

// RVA 0x39E00; ?FindOrCreateBinding@MTSyntaxBinding@@SAJPEAU_RPC_CLIENT_INTERFACE@@PEAVSIMPLE_DICT@@P6APEAV1@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@ZP6AHPEAV1@PEAX@Z6PEAHQEAPEAV1@QEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTSyntaxBinding_FindOrCreateBinding(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, const void* p6, const void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39E00U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x3A0FC; ?CreateAndSetActivityId@CALL@@QEAAXXZ; PDB internal.
inline void CALL_CreateAndSetActivityId(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A0FCU)));
    target(self);
}

// RVA 0x3A15C; ?NdrpSetTracingActivityIDIfEnabled@@YAHAEAU_GUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpSetTracingActivityIDIfEnabled(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A15CU)));
    return target(p0, p1);
}

// RVA 0x3A1F0; ?NdrMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A1F0U)));
    return target(p0, p1, p2);
}

// RVA 0x3A560; ?Ndr64MarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64MarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A560U)));
    target(p0, p1, p2);
}

// RVA 0x3B02C; ?DoPostDispatchProcessing@SCALL@@QEAAXXZ; PDB internal.
inline void SCALL_DoPostDispatchProcessing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B02CU)));
    target(self);
}

// RVA 0x3B1F8; ?FinishUsingContextHandle@@YAXPEAVSCALL@@PEAVServerContextHandle@@H@Z; PDB internal.
inline void global_FinishUsingContextHandle(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B1F8U)));
    target(p0, p1, p2);
}

// RVA 0x3B4A4; ?RemoveReference@ServerContextHandle@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t ServerContextHandle_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B4A4U)));
    return target(self);
}

// RVA 0x3B5B0; ?GetContextCollection@@YAPEAVContextCollection@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GetContextCollection(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B5B0U)));
    return target(p0);
}

// RVA 0x3B648; ?AddToActiveContextHandles@SCALL@@QEAAJPEAVServerContextHandle@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_AddToActiveContextHandles(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B648U)));
    return target(self, p0);
}

// RVA 0x3B7B0; ?Ndr64ContextHandleInitialize@@YAPEAU_NDR_SCONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ContextHandleInitialize(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B7B0U)));
    return target(p0, p1);
}

// RVA 0x3B868; ?UpdateTargetResource@@YAGPECJG@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_UpdateTargetResource(void* p0, std::uint16_t p1) {
    using Fn = std::uint16_t (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B868U)));
    return target(p0, p1);
}

// RVA 0x3B8D8; ?CompleteBind@LRPC_CASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@PEAUtagLRPC_BIND_DATA@@PEAPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_CompleteBind(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B8D8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3BB70; ?LrpcBHDriveStateForwardRoutine@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBHDriveStateForwardRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BB70U)));
    target(p0);
}

// RVA 0x3BC28; ?DeleteCausalFlowEntry@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@H@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteCausalFlowEntry(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BC28U)));
    target(self, p0, p1);
}

// RVA 0x3BCB8; ?CompleteOnePart@LRPC_CASSOCIATION@@QEAAXJJPEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
inline void LRPC_CASSOCIATION_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BCB8U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x3C098; ?SignalAllIos@CLIENT_IO_PROVIDER@@QEAAXJPEAVMUTEX@@H@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_SignalAllIos(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C098U)));
    target(self, p0, p1, p2);
}

// RVA 0x3C20C; ?HandleConnectionClose@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleConnectionClose(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C20CU)));
    target(self, p0);
}

// RVA 0x3C268; ?NotifyAllActiveCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_NotifyAllActiveCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C268U)));
    target(self);
}

// RVA 0x3C308; ?NotifyAssociationClosePending@LRPC_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NotifyAssociationClosePending(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C308U)));
    return target(self);
}

// RVA 0x3C814; ?FreeOldSid@LPC_NORMALIZED_SID@@AEAAXXZ; PDB internal.
inline void LPC_NORMALIZED_SID_FreeOldSid(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C814U)));
    target(self);
}

// RVA 0x3C858; ?FreeAllCausalFlows@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeAllCausalFlows(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C858U)));
    target(self);
}

// RVA 0x3C958; ?DestroyContextHandlesForGuard@@YAXPEAXH0@Z; PDB internal.
inline void global_DestroyContextHandlesForGuard(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C958U)));
    target(p0, p1, p2);
}

// RVA 0x3CA90; ?RpcpCreateThreadIfThreadPoolIsRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateThreadIfThreadPoolIsRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CA90U)));
    return target();
}

// RVA 0x3CAC0; ?RemoveFromAddressDictionary@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_RemoveFromAddressDictionary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CAC0U)));
    target(self);
}

// RVA 0x3CB6C; ?Delete@SIMPLE_DICT@@QEAAPEAXI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Delete(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CB6CU)));
    return target(self, p0);
}

// RVA 0x3CB94; ?BlockForcedRundown@ASSOCIATION_HANDLE@@QEAAXXZ; PDB internal.
inline void ASSOCIATION_HANDLE_BlockForcedRundown(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CB94U)));
    target(self);
}

// RVA 0x3CBB4; ?Remove@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAEAEA_K@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_048e1720361c878c(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CBB4U)));
    return target(self, p0);
}

// RVA 0x3CC38; ?SetFlagInterlockedConditional@CompositeFlags@@QEAAHII@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedConditional(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CC38U)));
    return target(self, p0, p1);
}

// RVA 0x3CC60; ?FreeCachedCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CC60U)));
    target(self);
}

// RVA 0x3CCE0; ?RpcpCloneAndAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpCloneAndAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CCE0U)));
    target(p0);
}

// RVA 0x3CD14; ?SignalAsync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalAsync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CD14U)));
    target(self, p0);
}

// RVA 0x3CD50; ?DecrementPeriodicGarbageCollectItems@@YAXXZ; PDB internal.
inline void global_DecrementPeriodicGarbageCollectItems() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CD50U)));
    target();
}

// RVA 0x3CD90; ?RpcpAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CD90U)));
    target(p0);
}

// RVA 0x3CDD4; ?DriveStateForwardAsyncCallback@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForwardAsyncCallback(void* self, std::int32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CDD4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x3CF10; ?TrimCachedViews@LRPC_CASSOCIATION@@AEAAXH@Z; PDB internal.
inline void LRPC_CASSOCIATION_TrimCachedViews(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CF10U)));
    target(self, p0);
}

// RVA 0x3CF94; ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_FetchViewsForFreeing(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CF94U)));
    target(self, p0, p1);
}

// RVA 0x3D25C; ?SanitizeErrorCodeFromServer@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SanitizeErrorCodeFromServer(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D25CU)));
    return target(p0);
}

// RVA 0x3D280; ?UnpickleEEInfoFromFault@LRPC_CASSOCIATION@@QEAAPEAUtagExtendedErrorInfo@@PEAU_LRPC_FAULT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_UnpickleEEInfoFromFault(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D280U)));
    return target(self, p0);
}

// RVA 0x3D2E0; ?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D2E0U)));
    target(self);
}

// RVA 0x3D3B8; ?BlockForcedRundownOnContextCollection@@YAXPEAX@Z; PDB internal.
inline void global_BlockForcedRundownOnContextCollection(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D3B8U)));
    target(p0);
}

// RVA 0x3D490; ?RpcpIsFatalError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsFatalError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D490U)));
    return target(p0);
}

// RVA 0x3D4C0; ?LrpcTrimCachedViews@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcTrimCachedViews() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D4C0U)));
    target();
}

// RVA 0x3D84C; ?AlpcFreeSection@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D84CU)));
    target(self, p0);
}

// RVA 0x3D8A0; ?AlpcFreeView@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D8A0U)));
    target(self, p0);
}

// RVA 0x3D8F4; ?Remove@ContextCollection@@QEAAXPEAVServerContextHandle@@@Z; PDB internal.
inline void ContextCollection_Remove(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D8F4U)));
    target(self, p0);
}

// RVA 0x3D9C8; ?NDRSRundownContextHandle@@YAXPEAVServerContextHandle@@@Z; PDB internal.
inline void global_NDRSRundownContextHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D9C8U)));
    target(p0);
}

// RVA 0x3D9F4; ?ConnectionAborted@OSF_CASSOCIATION@@QEAAHPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ConnectionAborted(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D9F4U)));
    return target(self, p0);
}

// RVA 0x3DAB0; ?DeleteFlowsFromRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_DELETE_FLOW_INFO@@K@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteFlowsFromRequest(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DAB0U)));
    target(self, p0, p1);
}

// RVA 0x3DBA4; ?UnBind@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_UnBind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DBA4U)));
    target(self);
}

// RVA 0x3DEE0; ?RemoveReference@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DEE0U)));
    target(self);
}

// RVA 0x3E1D8; ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9333db21cba5a947(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E1D8U)));
    return target(self, p0);
}

// RVA 0x3E250; ?RemoveReference@HashedSecurityCacheEntry@@QEAAXXZ; PDB internal.
inline void HashedSecurityCacheEntry_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E250U)));
    target(self);
}

// RVA 0x3E290; ?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PDB internal.
inline void LRPC_SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E290U)));
    target(self, p0);
}

// RVA 0x3E2F4; ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f3101102c9e23700(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E2F4U)));
    return target(self, p0);
}

// RVA 0x3E324; ?CleanupIdleSContexts@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E324U)));
    target(self);
}

// RVA 0x3E41C; ?InitializeProcCount@SecurityCacheEntry@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SecurityCacheEntry_InitializeProcCount(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E41CU)));
    return target(self, p0);
}

// RVA 0x3E4D0; ?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E4D0U)));
    return target(self, p0, p1);
}

// RVA 0x3E7E4; ?GetCurrentModifiedId@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetCurrentModifiedId(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E7E4U)));
    return target(self, p0, p1);
}

// RVA 0x3E8F8; ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9f39c8e540f1d4ca(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E8F8U)));
    target(self, p0);
}

// RVA 0x3E96C; ?PostDispatchCleanup@LRPC_SCALL@@AEAAXJH@Z; PDB internal.
inline void LRPC_SCALL_PostDispatchCleanup(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E96CU)));
    target(self, p0, p1);
}

// RVA 0x3ED7C; ?Insert@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_301f53b4f91f7039(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3ED7CU)));
    target(self, p0);
}

// RVA 0x3EDFC; ?SingleThreadedAddMultipleReferences@REFERENCED_OBJECT@@QEAAXJ@Z; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddMultipleReferences(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EDFCU)));
    target(self, p0);
}

// RVA 0x3EE3C; ?MessageReceivedWithClosePending@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EE3CU)));
    target(self);
}

// RVA 0x3EED4; ?RemoveActiveCall@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_RemoveActiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EED4U)));
    target(self, p0);
}

// RVA 0x3F060; ?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F060U)));
    target(self);
}

// RVA 0x3F190; ?MaybeQueueCall@LRPC_SCAUSAL_FLOW@@QEAAJPEAVLRPC_SCALL@@PEAH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F190U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3F3D4; ?MaybeQueueCall@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAHPEAPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F3D4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3F5FC; ?KillPipe@LRPC_SCALL@@QEAAXJHH@Z; PDB internal.
inline void LRPC_SCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F5FCU)));
    target(self, p0, p1, p2);
}

// RVA 0x3F980; ?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F980U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3FB70; ?QueueOrDispatchCall@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_QueueOrDispatchCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FB70U)));
    target(self);
}

// RVA 0x40580; ?IsEEInfoEtwEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsEEInfoEtwEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40580U)));
    return target();
}

// RVA 0x405C0; ?AlpcSendWaitReceivePort@LRPC_CASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x405C0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x40770; ?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40770U)));
    return target(self, p0);
}

// RVA 0x40A50; ?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40A50U)));
    target(self, p0);
}

// RVA 0x40DC0; ?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40DC0U)));
    return target(self, p0);
}

// RVA 0x41070; ?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41070U)));
    target(self, p0);
}

// RVA 0x411F0; ?DoSendReceive@LRPC_BASE_CCALL@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoSendReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x411F0U)));
    return target(self);
}

// RVA 0x415D0; ?InitializeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeRequestAndAttributes(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x415D0U)));
    return target(self, p0);
}

// RVA 0x41900; ?UnpackResponse@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_UnpackResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41900U)));
    return target(self, p0, p1, p2);
}

// RVA 0x41CC0; ?CleanupSystemHandles@LRPC_SYSTEM_HANDLE_DATA@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41CC0U)));
    return target(self, p0);
}

// RVA 0x41E60; ?MessageReceived@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41E60U)));
    target(self);
}

// RVA 0x41FA0; ?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41FA0U)));
    target(self);
}

// RVA 0x421B4; ?ToAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAXPEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
inline void LRPC_SYSTEM_HANDLE_DATA_ToAlpcHandleAttribute(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x421B4U)));
    target(self, p0);
}

// RVA 0x421F8; ?DropMsgAttributes@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@K@Z; PDB internal.
inline void LRPC_CASSOCIATION_DropMsgAttributes(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x421F8U)));
    target(self, p0, p1);
}

// RVA 0x42360; ?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42360U)));
    return target(self, p0, p1, p2);
}

// RVA 0x42720; ?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42720U)));
    return target(self, p0, p1, p2);
}

// RVA 0x42990; ?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42990U)));
    return target(self, p0);
}

// RVA 0x42AF0; ?DoAsyncSend@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAsyncSend(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42AF0U)));
    return target(self, p0);
}

// RVA 0x430A0; ?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x430A0U)));
    return target(self, p0, p1);
}

// RVA 0x43364; ?AskForReservedMessage@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AskForReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43364U)));
    return target(self);
}

// RVA 0x43520; ?AlpcNonPipeSend@LRPC_BASE_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcNonPipeSend(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43520U)));
    return target(self);
}

// RVA 0x43588; ?AlpcSend@LRPC_BASE_CCALL@@QEAAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcSend(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43588U)));
    return target(self, p0, p1);
}

// RVA 0x43898; ?RpcpLogCorrelation@@YAXAEBU_GUID@@0@Z; PDB internal.
inline void global_RpcpLogCorrelation(const void* p0, const void* p1) {
    using Fn = void (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43898U)));
    target(p0, p1);
}

// RVA 0x438C0; ?MessageReceivedWithClosePending@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x438C0U)));
    target(self);
}

// RVA 0x43984; ?SendCausalFlowListForCleanup@LRPC_CASSOCIATION@@QEAAXPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SendCausalFlowListForCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43984U)));
    target(self, p0);
}

// RVA 0x43A44; ?Complete@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Complete(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43A44U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x43C68; ?InvokeCallback@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_InvokeCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43C68U)));
    target(self);
}

// RVA 0x43C8C; ?AddEEInfoFromThread@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_AddEEInfoFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43C8CU)));
    target(self);
}

// RVA 0x43CD4; ?CompleteOnePart@CLIENT_IO_PROVIDER@@QEAAXXZ; PDB internal.
inline void CLIENT_IO_PROVIDER_CompleteOnePart(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43CD4U)));
    target(self);
}

// RVA 0x43D4C; ?RpcpCloneCurrentEEInfoChain@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpCloneCurrentEEInfoChain() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43D4CU)));
    return target();
}

// RVA 0x43D9C; ?FindOrCreateCausalFlow@LRPC_BINDING_HANDLE@@AEAAJPEAPEAVLRPC_CAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_FindOrCreateCausalFlow(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43D9CU)));
    return target(self, p0);
}

// RVA 0x43F08; ?InitializeAsyncLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeAsyncLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43F08U)));
    return target();
}

// RVA 0x43FC0; ?AllocateCall@LRPC_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_CAUSAL_FLOW@@PEAPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43FC0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x44590; ?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44590U)));
    return target(self, p0);
}

// RVA 0x45970; ?DriveStateForward@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForward(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45970U)));
    return target(self, p0, p1, p2);
}

// RVA 0x46798; ?RegisterCallForCancels@LRPC_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_RegisterCallForCancels(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46798U)));
    return target(self);
}

// RVA 0x46854; ?FullReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46854U)));
    target(self);
}

// RVA 0x46890; ?EnableAsyncIfNecessary@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_EnableAsyncIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46890U)));
    return target(self);
}

// RVA 0x4694C; ?CloneEEInfoChain@@YAJPEAUtagExtendedErrorInfo@@KPEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoChain(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4694CU)));
    return target(p0, p1, p2);
}

// RVA 0x46C18; ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_b92637d6c3bf3f1b(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46C18U)));
    return target(self, p0);
}

// RVA 0x46C90; ?PickAssociation@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PickAssociation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46C90U)));
    return target(self);
}

// RVA 0x47490; ?DispatchToStubWithObject@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@PEAVRPC_UUID@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWithObject(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47490U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x47B88; ?AllocateExtendedErrorInfoRecord@@YAPEAUtagExtendedErrorInfo@@K@Z; PDB internal.
[[nodiscard]] inline void* global_AllocateExtendedErrorInfoRecord(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47B88U)));
    return target(p0);
}

// RVA 0x47C08; ?InitializePrivateEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_InitializePrivateEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47C08U)));
    target(p0);
}

// RVA 0x47C58; ?AddPrivateRecord@@YAJPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AddPrivateRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47C58U)));
    return target(p0);
}

// RVA 0x47CA0; ?FreeObject@LRPC_SCALL@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47CA0U)));
    target(self);
}

// RVA 0x48140; ?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48140U)));
    return target(self, p0);
}

// RVA 0x481D8; ?BeginNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_BeginNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x481D8U)));
    target(self);
}

// RVA 0x48310; ?AddReference@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48310U)));
    return target(self);
}

// RVA 0x48428; ?Increment@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Increment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48428U)));
    return target(self);
}

// RVA 0x48680; ?RpcpErrorAddRecord@@YAXKJGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_3(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48680U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x487A4; ?ConvertPublicStringToPrivateString@@YAJPEAGPEAUtagEEUString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x487A4U)));
    return target(p0, p1);
}

// RVA 0x48850; ?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48850U)));
    return target(self, p0);
}

// RVA 0x48B88; ?Connect@LRPC_CASSOCIATION@@QEAAJPEAVLRPC_CLIENT_IO@@HKPEAVLPC_NORMALIZED_SID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_Connect(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48B88U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x49100; ?GetShutdownError@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_GetShutdownError(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49100U)));
    return target(self);
}

// RVA 0x4914C; ?ImpersonateClient@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClient(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4914CU)));
    return target(self, p0);
}

// RVA 0x493C8; ?EndCall@RPC_INTERFACE@@QEAAXIH@Z; PDB internal.
inline void RPC_INTERFACE_EndCall(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x493C8U)));
    target(self, p0, p1);
}

// RVA 0x49410; ?EndNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_EndNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49410U)));
    target(self);
}

// RVA 0x49548; ?SetAssociation@LRPC_BASE_CCALL@@QEAAXPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_SetAssociation(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49548U)));
    target(self, p0);
}

// RVA 0x495C4; ?RpcpSetEEInfoUnsafe@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpSetEEInfoUnsafe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x495C4U)));
    target(p0);
}

// RVA 0x49600; ?RpcpGetAndClearEEInfoFromThread@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndClearEEInfoFromThread() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49600U)));
    return target();
}

// RVA 0x49630; ?RpcpGetThreadPointer@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadPointer() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49630U)));
    return target();
}

// RVA 0x49674; ?BaseBindingCopy@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BaseBindingCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49674U)));
    return target(self, p0);
}

// RVA 0x49CA0; ?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49CA0U)));
    return target(self, p0, p1);
}

// RVA 0x4A1D0; ?NdrSend@@YAJPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrSend(void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A1D0U)));
    return target(p0, p1, p2);
}

// RVA 0x4A6B8; ?GarbageCollectionNeeded@@YAHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GarbageCollectionNeeded(std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A6B8U)));
    return target(p0, p1);
}

// RVA 0x4A800; ?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A800U)));
    return target(self, p0, p1);
}

// RVA 0x4A8A0; ?TriggerCloseClientPort@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_TriggerCloseClientPort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A8A0U)));
    target(self);
}

// RVA 0x4A958; ?DeleteElement@HANDLE_TABLE@@QEAAXK@Z; PDB internal.
inline void HANDLE_TABLE_DeleteElement(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A958U)));
    target(self, p0);
}

// RVA 0x4A97C; ?DuplicateSID@@YAPEAXQEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateSID(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A97CU)));
    return target(p0);
}

// RVA 0x4AD70; ?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AD70U)));
    target(self, p0);
}

// RVA 0x4B0D0; ?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B0D0U)));
    target(self);
}

// RVA 0x4B4BC; ?BaseUnbind@LRPC_BASE_BINDING_HANDLE@@QEAAXHPEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BaseUnbind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B4BCU)));
    target(self, p0, p1);
}

// RVA 0x4B780; ?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B780U)));
    target(self);
}

// RVA 0x4B7B0; ?FreeCachedCalls@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B7B0U)));
    target(self);
}

// RVA 0x4B8D0; ?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B8D0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x4BD70; ?SetAuthInformation@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BD70U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x4C894; ?CreateBindingHandle@DCE_BINDING@@QEAAPEAVBINDING_HANDLE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_CreateBindingHandle(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C894U)));
    return target(self, p0);
}

// RVA 0x4CA10; ?LrpcCreateBindingHandle@@YAJPEAPEAVBINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcCreateBindingHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CA10U)));
    return target(p0);
}

// RVA 0x4D010; ?DuplicateString@@YAPEAGPEBG@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D010U)));
    return target(p0);
}

// RVA 0x4D790; ?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D790U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x4DD2C; ?CleanupBindingsUsedForBind@LRPC_CASSOCIATION@@AEAAXHPEAPEAVLRPC_BINDING@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CleanupBindingsUsedForBind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DD2CU)));
    target(self, p0, p1);
}

// RVA 0x4DDD8; ?CreateLrpcBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateLrpcBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DDD8U)));
    return target(p0, p1, p2);
}

// RVA 0x4F7A0; ?FreeWrapper@@YAXPEAX@Z; PDB internal.
inline void global_FreeWrapper(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F7A0U)));
    target(p0);
}

// RVA 0x50A80; ?DispatchToStub@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStub(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50A80U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x51920; ?DispatchToStubWorker@RPC_INTERFACE@@AEAAJPEAU_RPC_MESSAGE@@IHPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWorker(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51920U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x51FC4; ?ClearThreadSecurityContext@@YAPEAVSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_ClearThreadSecurityContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51FC4U)));
    return target();
}

// RVA 0x51FF4; ?RpcpGetThreadContext@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51FF4U)));
    return target();
}

// RVA 0x52020; ?DispatchRequest@LRPC_SCALL@@QEAAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_DispatchRequest(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52020U)));
    return target(self, p0);
}

// RVA 0x534A0; ?ThreadSelf@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_ThreadSelf() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x534A0U)));
    return target();
}

// RVA 0x53F30; ?RpcpPurgeEEInfoFromThreadIfNecessary@@YAXPEAVTHREAD@@@Z; PDB internal.
inline void global_RpcpPurgeEEInfoFromThreadIfNecessary(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53F30U)));
    target(p0);
}

// RVA 0x54080; ?LrpcIoComplete@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_ALPC@@1@Z; PDB internal.
inline void global_LrpcIoComplete(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54080U)));
    target(p0, p1, p2, p3);
}

// RVA 0x54720; ?Free@BCACHE@@QEAAXPEAX@Z; PDB internal.
inline void BCACHE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54720U)));
    target(self, p0);
}

// RVA 0x54A50; ?RevertToSelf@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54A50U)));
    return target(self);
}

// RVA 0x54ABC; ?RpcFreeLrpcAddressBuffer@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_RpcFreeLrpcAddressBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54ABCU)));
    target(self, p0);
}

// RVA 0x54EB0; ?ProcessIO@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_ProcessIO(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54EB0U)));
    target(self, p0);
}

// RVA 0x55C70; ?HandleRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@0H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRequest(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55C70U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x565C0; ?RpcFreeBuffer@@YAXPEAX@Z; PE export.
inline void global_RpcFreeBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x565C0U)));
    target(p0);
}

// RVA 0x565E0; ?RpcpConvertToLongRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpConvertToLongRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x565E0U)));
    return target();
}

// RVA 0x567C0; ?SingleThreadedAddReference@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x567C0U)));
    target(self);
}

// RVA 0x568C0; ?DoSyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x568C0U)));
    return target(self, p0);
}

// RVA 0x56AD0; ?DoSecurityCallbackHelper@RPC_INTERFACE@@QEAAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSecurityCallbackHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56AD0U)));
    return target(self, p0, p1);
}

// RVA 0x56CD4; ?AllocateCall@LRPC_SASSOCIATION@@AEAAJPEAPEAVLRPC_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56CD4U)));
    return target(self, p0, p1);
}

// RVA 0x57258; ?UnlockCompletionListZone@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_UnlockCompletionListZone(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57258U)));
    target(self);
}

// RVA 0x57370; ?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57370U)));
    return target(self, p0);
}

// RVA 0x576A4; ?RpcpErrorAddRecord@@YAXKJGHPEAUtagParam@@@Z; PDB internal.
inline void global_RpcpErrorAddRecord_4(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x576A4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x577E8; ?DoCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x577E8U)));
    target(self, p0, p1);
}

// RVA 0x57848; ?RememberCall@SecurityCacheEntry@@QEAAXKK@Z; PDB internal.
inline void SecurityCacheEntry_RememberCall(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57848U)));
    target(self, p0, p1);
}

// RVA 0x57BFC; ?SetFaultPacket@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetFaultPacket(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57BFCU)));
    target(p0, p1, p2, p3);
}

// RVA 0x57CC0; ?MessageReceived@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57CC0U)));
    target(self);
}

// RVA 0x57DF0; ?IsBufferInCompletionList@LRPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_IsBufferInCompletionList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57DF0U)));
    return target(self, p0);
}

// RVA 0x57E1C; ?ProcessCausalFlowGapBatch@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapBatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57E1CU)));
    target(self, p0);
}

// RVA 0x57F2C; ?FreeEmergencyOrNormalMessage@@YAXPEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57F2CU)));
    target(p0);
}

// RVA 0x57F54; ?SendReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57F54U)));
    target(self);
}

// RVA 0x58130; ?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58130U)));
    return target(self, p0);
}

// RVA 0x581C0; ?RpcpAlpcpGetHeaderSize@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RpcpAlpcpGetHeaderSize(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x581C0U)));
    return target(p0);
}

// RVA 0x5822C; ?ReplyWithLargeData@LRPC_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithLargeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5822CU)));
    return target(self);
}

// RVA 0x58370; ?IoCompleted@LRPC_CASSOCIATION@@QEAAXPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_IoCompleted(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58370U)));
    target(self, p0);
}

// RVA 0x58B88; ?IsPortWithSharedSection@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsPortWithSharedSection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58B88U)));
    return target(p0);
}

// RVA 0x58BE4; ?RpcpPurgeEEInfo@@YAXXZ; PDB internal.
inline void global_RpcpPurgeEEInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58BE4U)));
    target();
}

// RVA 0x58C60; ?HandleReply@LRPC_CASSOCIATION@@QEAAHJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58C60U)));
    return target(self, p0, p1, p2);
}

// RVA 0x58CE4; ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_FAST_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@PEAPEAVLRPC_FAST_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58CE4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x591A4; ?PrepareIterationInternal@LPC_NORMALIZED_SID@@AEAAJPEAV1@PEAVLRPC_CASSOCIATION@@HPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_PrepareIterationInternal(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x591A4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x59270; ?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59270U)));
    return target(self, p0, p1);
}

// RVA 0x594B4; ?AsyncCliCallStateInCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateInCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x594B4U)));
    return target(p0);
}

// RVA 0x59508; ?HandleBindRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleBindRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59508U)));
    target(self, p0, p1, p2);
}

// RVA 0x595FC; ?AddBinding@LRPC_SASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x595FCU)));
    return target(self, p0);
}

// RVA 0x59C14; ?SetDropMsgAttributes@@YAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@K@Z; PDB internal.
inline void global_SetDropMsgAttributes(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59C14U)));
    target(p0, p1);
}

// RVA 0x59CB0; ?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59CB0U)));
    return target(self, p0);
}

// RVA 0x59D7C; ?ReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_ReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59D7CU)));
    target(self);
}

// RVA 0x59DC8; ?ResolveEndpoint@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAVLRPC_CLIENT_IO@@PEAU_RPC_CLIENT_INTERFACE@@HK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveEndpoint(void* self, void* p0, void* p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59DC8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5A164; ?SubmitResolveEndpointRequest@LRPC_BASE_BINDING_HANDLE@@QEAAJHPEAUCLIENT_AUTH_INFO@@PEAVRPC_UUID@@PEAU_RPC_CLIENT_INTERFACE@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SubmitResolveEndpointRequest(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A164U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x5A438; ?Register@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Register(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A438U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5A6A8; ?ResetLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_ResetLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A6A8U)));
    target(self);
}

// RVA 0x5A8A8; ?ResolveEndpoint@EP_LOOKUP_DATA@@QEAAJPEAG00IKKPEAVRPC_HTTP_RDR_DATA@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ResolveEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A8A8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x5ABE0; ?LookupNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_LookupNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5ABE0U)));
    return target(self);
}

// RVA 0x5B4D8; ?ProcessNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ProcessNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B4D8U)));
    return target(self);
}

// RVA 0x5BA5C; ?CompleteOnePart@LRPC_BASE_BINDING_HANDLE@@QEAAXJJPEAVLRPC_CLIENT_IO@@HHPEAG@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BA5CU)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x5BBA0; ?CommonInit@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_CommonInit(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BBA0U)));
    target(self);
}

// RVA 0x5BE44; ?ValidateSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@HPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSecurityQOS(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BE44U)));
    return target(p0, p1, p2);
}

// RVA 0x5C528; ?SetObjectUuid@BINDING_HANDLE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void BINDING_HANDLE_SetObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C528U)));
    target(self, p0);
}

// RVA 0x5C568; ?ReturnLookupValues@EP_LOOKUP_DATA@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ReturnLookupValues(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C568U)));
    return target(self, p0);
}

// RVA 0x5CA10; ?RpcpErrorAddRecord@@YAXKJGPEAG0KK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_5(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CA10U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x5CB20; ?ResolveEndpointComplete@LRPC_BASE_BINDING_HANDLE@@QEAAXJ@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_ResolveEndpointComplete(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CB20U)));
    target(self, p0);
}

// RVA 0x5CCA8; ?SetAuthInformation@@YAJPEAXPEAGPEAUCLIENT_AUTH_INFO@@KPEAVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetAuthInformation(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CCA8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x5D0E8; ?LookupNotifyRoutine@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupNotifyRoutine(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D0E8U)));
    target(self);
}

// RVA 0x5D53C; ?Attach@CHeapUnicode@@QEAAJPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapUnicode_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D53CU)));
    return target(self, p0);
}

// RVA 0x5D590; ?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D590U)));
    return target(self, p0);
}

// RVA 0x5D5F0; ?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D5F0U)));
    return target(self, p0);
}

// RVA 0x5D770; ?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D770U)));
    return target(self, p0);
}

// RVA 0x5D810; ?InquireBinding@RPC_ADDRESS@@QEAAPEAVBINDING_HANDLE@@PEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_InquireBinding(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D810U)));
    return target(self, p0);
}

// RVA 0x5D9E0; ?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D9E0U)));
    return target(self, p0);
}

// RVA 0x5DA40; ?StringCopyEscapeCharacters@@YAPEAGPEAG0@Z; PDB internal.
[[nodiscard]] inline void* global_StringCopyEscapeCharacters(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DA40U)));
    return target(p0, p1);
}

// RVA 0x5DAB0; ?StringLengthWithEscape@@YAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StringLengthWithEscape(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DAB0U)));
    return target(p0);
}

// RVA 0x5DB08; ?EnforceInterfaceSecurityDescriptor@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_EnforceInterfaceSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DB08U)));
    return target(self, p0);
}

// RVA 0x5DF0C; ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_ConvertFromString(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DF0CU)));
    return target(self, p0);
}

// RVA 0x5E510; ?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E510U)));
    return target(self, p0);
}

// RVA 0x5E544; ?DuplicateDceBinding@DCE_BINDING@@QEAAPEAV1@XZ; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_DuplicateDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E544U)));
    return target(self);
}

// RVA 0x5E6C0; ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_UUID_ConvertToString(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E6C0U)));
    return target(self, p0);
}

// RVA 0x5EB70; ?StringBindingCompose@DCE_BINDING@@QEAAPEAGPEAVRPC_UUID@@H@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_StringBindingCompose(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EB70U)));
    return target(self, p0, p1);
}

// RVA 0x60100; ?NdrpValidateMesHandleReturnStatus@@YAJPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateMesHandleReturnStatus(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60100U)));
    return target(p0);
}

// RVA 0x60150; ?NdrpHandleAllocate@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpHandleAllocate(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60150U)));
    return target(p0);
}

// RVA 0x602F4; ?PerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x602F4U)));
    return target();
}

// RVA 0x60C78; ?RpcpGetDefaultSecurityProviderInfo@@YAXXZ; PDB internal.
inline void global_RpcpGetDefaultSecurityProviderInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60C78U)));
    target();
}

// RVA 0x61030; ?W2AAttachHelper@@YAJPEBGPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_W2AAttachHelper(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61030U)));
    return target(p0, p1);
}

// RVA 0x610F0; ?I_NdrMesMessageInit@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_I_NdrMesMessageInit(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x610F0U)));
    target(p0);
}

// RVA 0x617B0; ?CreateDummyResourceManagerIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_CreateDummyResourceManagerIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x617B0U)));
    return target();
}

// RVA 0x61808; ?RpcpCreateResourceManager@@YAJPEAPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateResourceManager(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61808U)));
    return target(p0);
}

// RVA 0x61B38; ?Convert@CNlDelUnicodeAnsi@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CNlDelUnicodeAnsi_Convert(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61B38U)));
    return target(self);
}

// RVA 0x6200C; ?A2WAttachHelper@@YAJPEADPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_A2WAttachHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6200CU)));
    return target(p0, p1);
}

// RVA 0x620B0; ?GetDefaultLevel@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultLevel() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x620B0U)));
    return target();
}

// RVA 0x62208; ?NDRSConvertUserContextToContextHandle@@YAPEAVServerContextHandle@@PEAVSCALL@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NDRSConvertUserContextToContextHandle(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62208U)));
    return target(p0, p1);
}

// RVA 0x62450; ?InvalidHandle@GENERIC_OBJECT@@QEAAIH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t GENERIC_OBJECT_InvalidHandle(void* self, std::int32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62450U)));
    return target(self, p0);
}

// RVA 0x62478; ?InquirePrincipalName@RPC_SERVER@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquirePrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62478U)));
    return target(self, p0, p1);
}

// RVA 0x62524; ?IsStdCredsSecurityProvider@CLIENT_AUTH_INFO@@SAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsStdCredsSecurityProvider(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62524U)));
    return target(p0);
}

// RVA 0x628C0; ?I_RpcOpenClientThread@@YAJPEAXKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcOpenClientThread(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x628C0U)));
    return target(p0, p1, p2);
}

// RVA 0x62AA0; ?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62AA0U)));
    return target(self, p0);
}

// RVA 0x62BD0; ?BindingAndIfToTower@@YAJPEAX0PEAPEAU_twr_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BindingAndIfToTower(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62BD0U)));
    return target(p0, p1, p2);
}

// RVA 0x630C4; ?CancelCall@LRPC_BASE_CCALL@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_CancelCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x630C4U)));
    target(self);
}

// RVA 0x63200; ?AlpcSendCancelMessage@LRPC_CASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcSendCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63200U)));
    target(self, p0);
}

// RVA 0x639C8; ?InterfaceExported@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InterfaceExported(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x639C8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x63A24; ?FindOrCreateInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterface(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63A24U)));
    return target(self, p0, p1);
}

// RVA 0x63C90; ?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_TransSecondary(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63C90U)));
    return target(self, p0, p1);
}

// RVA 0x63CF4; ?UnicodeToAnsiString@@YAPEAEPEBGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* global_UnicodeToAnsiString(const void* p0, void* p1) {
    using Fn = void* (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63CF4U)));
    return target(p0, p1);
}

// RVA 0x63DB0; ?InterfaceExported@RPC_INTERFACE@@QEAAJPEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InterfaceExported(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63DB0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x63F2C; ?DeactivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXHHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroup(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63F2CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x644BC; ?ActivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ActivateInterfaceGroup(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x644BCU)));
    return target(self, p0, p1);
}

// RVA 0x64A54; ?UseRpcProtocolSequence@RPC_SERVER@@QEAAJPEAG0I0PEAXKKPEAPEAGHPEAVMTMLinkSymmetric@@PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UseRpcProtocolSequence(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64A54U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x653F4; ?AstLogRpcUseProtocolSequence@@YAXPEAGPEAX00@Z; PDB internal.
inline void global_AstLogRpcUseProtocolSequence(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x653F4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x65550; ?LrpcCreateRpcAddress@@YAPEAVRPC_ADDRESS@@XZ; PDB internal.
[[nodiscard]] inline void* global_LrpcCreateRpcAddress() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65550U)));
    return target();
}

// RVA 0x655E4; ?SetEndpointAndStuff@RPC_ADDRESS@@QEAAJPEAG00IIPEAXKKPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SetEndpointAndStuff(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6, std::uint32_t p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x655E4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x65678; ?AddAddress@RPC_SERVER@@QEAAHPEAVRPC_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AddAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65678U)));
    return target(self, p0);
}

// RVA 0x65934; ?SameEndpointAndProtocolSequence@RPC_ADDRESS@@QEAAHPEAG00@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameEndpointAndProtocolSequence(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65934U)));
    return target(self, p0, p1, p2);
}

// RVA 0x65D58; ?IdlePeriodInSeconds@RPCP_INTERFACE_GROUP@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t RPCP_INTERFACE_GROUP_IdlePeriodInSeconds(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65D58U)));
    return target(self);
}

// RVA 0x65DD4; ?CloseInterfaceGroup@RPC_SERVER@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CloseInterfaceGroup(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65DD4U)));
    return target(self, p0);
}

// RVA 0x65F90; ?CancelIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_CancelIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65F90U)));
    target(self);
}

// RVA 0x66034; ?InquireBindings@RPC_SERVER@@QEAAJPEAPEAU_RPC_BINDING_VECTOR@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireBindings(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66034U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6620C; ?InquireBindingSkipRpcAddress@@YAHPEAVRPC_ADDRESS@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InquireBindingSkipRpcAddress(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6620CU)));
    return target(p0, p1, p2);
}

// RVA 0x6644C; ?GetCurrentUserSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetCurrentUserSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6644CU)));
    return target(p0);
}

// RVA 0x665F4; ?InitializeServerSideCellHeapIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerSideCellHeapIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x665F4U)));
    return target();
}

// RVA 0x6661C; ?EquivalentDynamicEndpoint@RPC_ADDRESS@@QEAAJPEAG0PEAU_SECURITY_DESCRIPTOR@@KPEAVRPCP_INTERFACE_GROUP@@IPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_EquivalentDynamicEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6661CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x66FC0; ?LoadableTransportInfo@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadableTransportInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66FC0U)));
    return target(p0, p1);
}

// RVA 0x67064; ?MapProtocol@LOADABLE_TRANSPORT@@QEAAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LOADABLE_TRANSPORT_MapProtocol(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67064U)));
    return target(self, p0, p1);
}

// RVA 0x67330; ?NMP_ConnectionQueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67330U)));
    return target(p0, p1);
}

// RVA 0x6746C; ?MapProtseq@@YAHPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6746CU)));
    return target(p0);
}

// RVA 0x67538; ?WS_TransportLoad@@YAPEBURPC_CONNECTION_TRANSPORT@@H@Z; PDB internal.
[[nodiscard]] inline const void* global_WS_TransportLoad(std::int32_t p0) {
    using Fn = const void* (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67538U)));
    return target(p0);
}

// RVA 0x675D0; ?RPC_WSAStartup@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_WSAStartup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x675D0U)));
    return target();
}

// RVA 0x6763C; ?SetDebugClientCallInformation@CCALL@@IEAAJPEAPEAUtagDebugClientCallInfo@@PEAHPEAPEAUtagDebugCallTargetInfo@@1PEAU_RPC_MESSAGE@@PEAUtagDebugThreadInfo@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CCALL_SetDebugClientCallInformation(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6763CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6777C; ?AllocateCell@CellHeap@@QEAAPEAUtagDebugFreeCell@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* CellHeap_AllocateCell(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6777CU)));
    return target(self, p0);
}

// RVA 0x67910; ?TCP_ServerListenEx@@YAJPEAXPEAGPEAPEAGI0KKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListenEx(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::int32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67910U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x680D0; ?WS_ServerListenCommon@@YAJPEAUWS_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ServerListenCommon(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x680D0U)));
    return target(p0, p1);
}

// RVA 0x684E0; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_6f0ae0ce6e728599(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x684E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x68600; ?Ndr64ConformantStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68600U)));
    target(p0, p1, p2, p3);
}

// RVA 0x68914; ?Ndr64pPointerLayoutUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutUnmarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68914U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x68CE0; ?NdrpConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantStringUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68CE0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x696B4; ?NdrpEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x696B4U)));
    target(p0);
}

// RVA 0x69874; ?EndContextIfNecessary@NDR_MINICOMPUTE_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_EndContextIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69874U)));
    target(self);
}

// RVA 0x69AC0; ?NdrpGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69AC0U)));
    return target(p0, p1);
}

// RVA 0x69BD4; ?NdrpUnionMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpUnionMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = std::uint32_t (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69BD4U)));
    return target(p0, p1, p2);
}

// RVA 0x69F10; ?NdrSupplementMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSupplementMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69F10U)));
    return target(p0, p1);
}

// RVA 0x69FB0; ?NdrpPointerMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69FB0U)));
    return target(p0, p1, p2);
}

// RVA 0x6A230; ?NdrTypeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrTypeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A230U)));
    return target(p0, p1);
}

// RVA 0x6A5A0; ?NdrpArrayDimensions@@YAJPEAU_MIDL_STUB_MESSAGE@@PEBEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayDimensions(void* p0, const void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A5A0U)));
    return target(p0, p1, p2);
}

// RVA 0x6A780; ?NdrpConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A780U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6AC2C; ?NdrpCheckBound@@YAXKI@Z; PDB internal.
inline void global_NdrpCheckBound(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC2CU)));
    target(p0, p1);
}

// RVA 0x6AD10; ?NdrpComplexArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD10U)));
    return target(p0, p1);
}

// RVA 0x6B534; ?FixWireRepForDComVerGTE54@@YAHPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixWireRepForDComVerGTE54(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B534U)));
    return target(p0);
}

// RVA 0x6CEC4; ?NdrpLoadNdrOleExtension@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpLoadNdrOleExtension() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CEC4U)));
    return target();
}

// RVA 0x6D244; ?NdrpCheckPossibleIncorrectWireFormat@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEPEAW4UDTAlignmentWorkaroundAction@@@Z; PDB internal.
inline void global_NdrpCheckPossibleIncorrectWireFormat(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D244U)));
    target(p0, p1, p2);
}

// RVA 0x6D4C0; ?NdrpUnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionBufferSize(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D4C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6D9C4; ?NdrpPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D9C4U)));
    target(p0, p1, p2);
}

// RVA 0x6DBA4; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_180cb70d44ae65c5(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DBA4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6DE20; ?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DE20U)));
    target(self, p0);
}

// RVA 0x6E4C0; ?Ndr64ComplexStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E4C0U)));
    target(p0, p1, p2);
}

// RVA 0x6EBB0; ?Ndr64SupplementMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SupplementMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EBB0U)));
    target(p0, p1);
}

// RVA 0x6EC2C; ?Ndr64pGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EC2CU)));
    return target(p0, p1);
}

// RVA 0x6EE10; ?Ndr64ConformantVaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EE10U)));
    target(p0, p1);
}

// RVA 0x6EFA0; ?Ndr64ComplexStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EFA0U)));
    target(p0, p1);
}

// RVA 0x6F6C0; ?Ndr64ComplexArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F6C0U)));
    target(p0, p1);
}

// RVA 0x6FFC0; ?Ndr64MesTypeEncode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBEPEBX@Z; PDB internal.
inline void global_Ndr64MesTypeEncode(void* p0, const void* p1, const void* p2, const void* p3, const void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FFC0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x70340; ?Ndr64pCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70340U)));
    target(p0);
}

// RVA 0x70530; ?Ndr64pCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70530U)));
    target(p0);
}

// RVA 0x70700; ?Ndr64pMesTypeInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PROC_CONTEXT@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64pMesTypeInit(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70700U)));
    target(p0, p1, p2);
}

// RVA 0x70A00; ?Ndr64MesTypeDecode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeDecode(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70A00U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x70C30; ?NdrpReadPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpReadPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70C30U)));
    target(p0, p1);
}

// RVA 0x70D70; ?Ndr64pValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_Ndr64pValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70D70U)));
    target(p0);
}

// RVA 0x70DC0; ?Ndr64SupplementUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SupplementUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70DC0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x70E40; ?Ndr64TopLevelPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70E40U)));
    target(p0, p1, p2, p3);
}

// RVA 0x71550; ?Ndr64ComplexStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71550U)));
    target(p0, p1, p2, p3);
}

// RVA 0x71F40; ?GenericHandleUnbind@@YAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
inline void global_GenericHandleUnbind(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71F40U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x71F68; ?NdrpAllocPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpAllocPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71F68U)));
    target(p0, p1);
}

// RVA 0x721F0; ?Ndr64EmbeddedPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x721F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x728C0; ?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x728C0U)));
    return target(self, p0, p1);
}

// RVA 0x72D70; ?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72D70U)));
    return target(self, p0, p1);
}

// RVA 0x730D0; ?FreeObject@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x730D0U)));
    target(self);
}

// RVA 0x73310; ?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73310U)));
    target(self);
}

// RVA 0x73498; ?FreeAlpcSectionAndView@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeAlpcSectionAndView(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73498U)));
    target(self, p0);
}

// RVA 0x736D0; ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_InsertView(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x736D0U)));
    target(self, p0, p1);
}

// RVA 0x73788; ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_IncreaseNumberOfItemsInCache(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73788U)));
    target(self);
}

// RVA 0x7385C; ?CloseSecurityContext@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_C_SECURITY_CONTEXT@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CloseSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7385CU)));
    target(self, p0);
}

// RVA 0x73900; ?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73900U)));
    return target(self, p0);
}

// RVA 0x73CD0; ?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73CD0U)));
    return target(self, p0);
}

// RVA 0x742F8; ?PrepareForCallbackIfNecessary@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x742F8U)));
    return target(self);
}

// RVA 0x743B8; ?AlpcSendWaitReceivePort@LRPC_SASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x743B8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x7444C; ?SendReceiveLoop@LRPC_CALLBACK@@QEAAJHPEAU_RPC_SYNTAX_IDENTIFIER@@PEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@KHPEAVRPC_UUID@@PEAVLRPC_SBINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CALLBACK_SendReceiveLoop(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7444CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x74AA0; ?Wait@SEMAPHORE_EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t SEMAPHORE_EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74AA0U)));
    return target(self, p0);
}

// RVA 0x74AD0; ?DispatchCallback@@YAJPEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DispatchCallback(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74AD0U)));
    return target(p0, p1, p2);
}

// RVA 0x74D20; ?PrepareForCallbackIfNecessary@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74D20U)));
    return target(self);
}

// RVA 0x74DC4; ?PrepareForCallbackIfNecessary@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74DC4U)));
    return target(self);
}

// RVA 0x74E64; ?PrepareForCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74E64U)));
    return target(self);
}

// RVA 0x7501C; ?SaveClientToken@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SaveClientToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7501CU)));
    return target(self, p0);
}

// RVA 0x75208; ?EnableCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_EnableCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75208U)));
    return target(self);
}

// RVA 0x7526C; ?EnableCallbacksIfNecessary@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_EnableCallbacksIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7526CU)));
    target(self);
}

// RVA 0x75850; ?CaptureThreadToken@@YAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureThreadToken(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75850U)));
    return target(p0, p1);
}

// RVA 0x75908; ?AddToFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_AddToFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75908U)));
    target(self, p0);
}

// RVA 0x75A2C; ?RestoreOldThreadToken@@YAXPEAX@Z; PDB internal.
inline void global_RestoreOldThreadToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75A2CU)));
    target(p0);
}

// RVA 0x75AB8; ?AddRecursiveCall@LRPC_BINDING_HANDLE@@QEAAHPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AddRecursiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75AB8U)));
    return target(self, p0);
}

// RVA 0x75B20; ?Ndr64NonConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75B20U)));
    target(p0, p1, p2);
}

// RVA 0x75BE0; ?Ndr64NonConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75BE0U)));
    target(p0, p1, p2);
}

// RVA 0x75C40; ?Ndr64pCommonStringSize@@YAIPEAU_MIDL_STUB_MESSAGE@@PEAEPEBUNDR64_STRING_HEADER_FORMAT@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_Ndr64pCommonStringSize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75C40U)));
    return target(p0, p1, p2);
}

// RVA 0x762B0; ?Ndr64SimpleTypeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEE@Z; PDB internal.
inline void global_Ndr64SimpleTypeUnmarshall(void* p0, void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x762B0U)));
    target(p0, p1, p2);
}

// RVA 0x76420; ?Ndr64UDTSimpleTypeUnmarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76420U)));
    target(p0, p1, p2, p3);
}

// RVA 0x766F0; ?Ndr64ComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x766F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x76CE0; ?StringCharSearchWithEscape@@YAPEAGPEAGI@Z; PDB internal.
[[nodiscard]] inline void* global_StringCharSearchWithEscape(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76CE0U)));
    return target(p0, p1);
}

// RVA 0x76D20; ?Ndr64UDTSimpleTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76D20U)));
    target(p0, p1);
}

// RVA 0x76DE0; ?Ndr64EmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76DE0U)));
    target(p0, p1);
}

// RVA 0x770D0; ?Ndr64EmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x770D0U)));
    target(p0, p1, p2);
}

// RVA 0x773C0; ?Ndr64SimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64SimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x773C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x77444; ?Ndr64pEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_Ndr64pEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77444U)));
    target(p0, p1, p2);
}

// RVA 0x77550; ?NdrComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77550U)));
    target(p0, p1, p2);
}

// RVA 0x77950; ?Ndr64ComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77950U)));
    target(p0, p1, p2, p3);
}

// RVA 0x77CAC; ?NewContext@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVMINICOMPUTE_QUEUE_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_NewContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77CACU)));
    return target(self);
}

// RVA 0x77D00; ?Ndr64pClientMiniComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pClientMiniComputeConformanceSetup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77D00U)));
    target(p0);
}

// RVA 0x77F30; ?Ndr64PointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64PointerComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77F30U)));
    target(p0, p1, p2, p3);
}

// RVA 0x77FE0; ?Ndr64ComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77FE0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x780F8; ?SendBindNak@OSF_SCONNECTION@@QEAAHGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendBindNak(void* self, std::uint16_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x780F8U)));
    return target(self, p0, p1);
}

// RVA 0x78224; ?FinishSecurityContextSetup@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAIPEAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_FinishSecurityContextSetup(void* self, void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78224U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x78570; ?AlterContextRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AlterContextRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78570U)));
    return target(self, p0, p1);
}

// RVA 0x78E34; ?AcceptFirstTime@OSF_SCONNECTION@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78E34U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x78F38; ?UpdateAdditionalSpaceForSecurity@SECURITY_CONTEXT@@QEAAXH@Z; PDB internal.
inline void SECURITY_CONTEXT_UpdateAdditionalSpaceForSecurity(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78F38U)));
    target(self, p0);
}

// RVA 0x78F94; ?SendFault@OSF_SCONNECTION@@QEAAXJHKG@Z; PDB internal.
inline void OSF_SCONNECTION_SendFault(void* self, std::int32_t p0, std::int32_t p1, std::uint32_t p2, std::uint16_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78F94U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x791F4; ?CheckForFailedThirdLeg@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CheckForFailedThirdLeg(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x791F4U)));
    return target(self);
}

// RVA 0x79284; ?ConnectionAborted@OSF_CCONNECTION@@QEAAXJH@Z; PDB internal.
inline void OSF_CCONNECTION_ConnectionAborted(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79284U)));
    target(self, p0, p1);
}

// RVA 0x794B4; ?UnBlockNewCallsIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_UnBlockNewCallsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x794B4U)));
    target(self);
}

// RVA 0x794E0; ?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_SCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x794E0U)));
    target(self, p0, p1);
}

// RVA 0x79830; ?DispatchRPCCall@OSF_SCALL@@QEAAHE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DispatchRPCCall(void* self, std::uint8_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79830U)));
    return target(self, p0);
}

// RVA 0x799D8; ?DispatchHelper@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DispatchHelper(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x799D8U)));
    target(self);
}

// RVA 0x79DF0; ?RevertToSelf@OSF_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79DF0U)));
    return target(self);
}

// RVA 0x79E60; ?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79E60U)));
    return target(self, p0, p1);
}

// RVA 0x79F20; ?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79F20U)));
    return target(self, p0);
}

// RVA 0x7A38C; ?SetSendBufferSizeIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A38CU)));
    target(self);
}

// RVA 0x7A408; ?SendNextFragment@OSF_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendNextFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A408U)));
    return target(self);
}

// RVA 0x7A764; ?GetAdditionalSpaceForSecurity@OSF_SCALL@@QEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAdditionalSpaceForSecurity(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A764U)));
    return target(self);
}

// RVA 0x7A788; ?CleanupCallAndSendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_CleanupCallAndSendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A788U)));
    target(self, p0, p1);
}

// RVA 0x7A808; ?SendFragment@OSF_SCONNECTION@@QEAAJPEAUrpcconn_common@@IIIPEAEHPEAXPEAVOSF_SCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendFragment(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, std::int32_t p5, void* p6, void* p7, std::int32_t p8) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A808U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x7AC54; ?IsSecureSendFragment@OSF_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSecureSendFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AC54U)));
    return target(self);
}

// RVA 0x7AC88; ?GetAuthLevel@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAuthLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AC88U)));
    return target(self);
}

// RVA 0x7ACA8; ?CleanupCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7ACA8U)));
    target(self);
}

// RVA 0x7AEAC; ?DeactivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DeactivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AEACU)));
    target(self);
}

// RVA 0x7AED4; ?SignOrSeal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SignOrSeal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AED4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x7B010; ?DeletePac@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_DeletePac(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B010U)));
    target(self);
}

// RVA 0x7B070; ?RpcpErrorAddRecord@@YAXKJGKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_6(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B070U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x7B0B4; ?RevertToSelf@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_RevertToSelf(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B0B4U)));
    target(self);
}

// RVA 0x7B2C4; ?NdrReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@KH@Z; PDB internal.
inline void global_NdrReceive(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B2C4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7B4D4; ?NdrpRaisePipeException@@YAXPEAU_NDR_PIPE_DESC@@J@Z; PDB internal.
inline void global_NdrpRaisePipeException(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B4D4U)));
    target(p0, p1);
}

// RVA 0x7B964; ?GetImpersonationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetImpersonationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B964U)));
    return target(self);
}

// RVA 0x7BB28; ?LogEEInfoToEtw@@YAXXZ; PDB internal.
inline void global_LogEEInfoToEtw() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BB28U)));
    target();
}

// RVA 0x7BC88; ?RemoveCredentialsFromCache@@YAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RemoveCredentialsFromCache(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BC88U)));
    return target(p0);
}

// RVA 0x7BD1C; ?RegisterAuthInformation@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInformation(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BD1CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x7BE48; ?FindServerCredentials@@YAJP6AXPEAXPEAGKPEAPEAXPEAJ@Z0KK1PEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindServerCredentials(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BE48U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x7C0B0; ?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C0B0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x7C8FC; ?AcquireCredentialsForClient@SECURITY_CREDENTIALS@@QEAAJPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_AcquireCredentialsForClient(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C8FCU)));
    return target(self, p0, p1, p2);
}

// RVA 0x7CB00; ?RegisterAuthInfoHelper@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInfoHelper(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CB00U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x7CD4C; ?FindSecurityPackage@@YAJKKPEAI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindSecurityPackage(std::uint32_t p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CD4CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7D1C4; ?InsureSecuritySupportLoaded@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InsureSecuritySupportLoaded() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D1C4U)));
    return target();
}

// RVA 0x7D354; ?RpcGetSecurityProviderInfo@@YAJKPEAPEAGPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcGetSecurityProviderInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D354U)));
    return target(p0, p1, p2);
}

// RVA 0x7D584; ?ReferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_ReferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D584U)));
    target(self);
}

// RVA 0x7D5DC; ?InitSecurityFunctionTable@@YAXPEAU_SECURITY_FUNCTION_TABLE_W@@0PEAVDLL@@@Z; PDB internal.
inline void global_InitSecurityFunctionTable(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D5DCU)));
    target(p0, p1, p2);
}

// RVA 0x7D8CC; ?AutoRegisterAuthSvc@RPC_SERVER@@QEAAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AutoRegisterAuthSvc(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D8CCU)));
    return target(self, p0, p1);
}

// RVA 0x7D97C; ?InquireDefaultPrincName@SECURITY_CREDENTIALS@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_InquireDefaultPrincName(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D97CU)));
    return target(self, p0);
}

// RVA 0x7DAD0; ?LogEEInfoRecordToEtw@@YAJPEAUtagRPC_ERROR_ENUM_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LogEEInfoRecordToEtw(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DAD0U)));
    return target(p0);
}

// RVA 0x7DE20; ?DuplicateAuthIdentity@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DE20U)));
    return target(p0);
}

// RVA 0x7DEB4; ?ConvertPrivateEEInfoToPublicEEInfo@@YAJPEAUtagExtendedErrorInfo@@HPEAUtagRPC_EXTENDED_ERROR_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateEEInfoToPublicEEInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DEB4U)));
    return target(p0, p1, p2);
}

// RVA 0x7E078; ?ConvertPrivateParamToPublicParam@@YAJPEAUtagParam@@HPEAUtagRPC_EE_INFO_PARAM@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateParamToPublicParam(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E078U)));
    return target(p0, p1, p2);
}

// RVA 0x7E114; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEUString@@HPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E114U)));
    return target(p0, p1, p2);
}

// RVA 0x7E1A0; ?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E1A0U)));
    return target(self);
}

// RVA 0x7E330; ?CaptureModifiedId@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedId(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E330U)));
    return target(p0);
}

// RVA 0x7E398; ?GetTokenStats@@YAJPEAU_TOKEN_STATISTICS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetTokenStats(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E398U)));
    return target(p0);
}

// RVA 0x7E450; ?CompareAuthIdentity@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CompareAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E450U)));
    return target(p0, p1);
}

// RVA 0x7E640; ?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E640U)));
    target(self, p0);
}

// RVA 0x7F210; ?Next@SIMPLE_DICT@@QEAAPEAXAEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Next(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F210U)));
    return target(self, p0);
}

// RVA 0x7F240; ?Ndr64ConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F240U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7F6F0; ?NdrpPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpPointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F6F0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x7FC60; ?NdrUDTSimpleTypeUnmarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FC60U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7FF80; ?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* OICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FF80U)));
    return target(self);
}

// RVA 0x80040; ?Ndr64ConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80040U)));
    target(p0, p1, p2);
}

// RVA 0x80250; ?Ndr64pRangeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80250U)));
    target(p0, p1, p2);
}

// RVA 0x802A0; ?NdrpSimpleTypeHyperMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeHyperMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x802A0U)));
    target(p0, p1);
}

// RVA 0x80360; ?Ndr64UnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnionUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80360U)));
    target(p0, p1, p2, p3);
}

// RVA 0x809C8; ?NdrpEnquePointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpEnquePointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x809C8U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x80EC0; ?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80EC0U)));
    return target(self);
}

// RVA 0x80F8C; ?BasePrepareCallForCaching@LRPC_BIND_CCALL@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_BasePrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80F8CU)));
    return target(self);
}

// RVA 0x8112C; ?RemoveFromCausalFlowNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_RemoveFromCausalFlowNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8112CU)));
    target(self);
}

// RVA 0x8118C; ?RemoveFromFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_RemoveFromFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8118CU)));
    target(self, p0);
}

// RVA 0x81210; ?Ndr64SimpleStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SimpleStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81210U)));
    target(p0, p1, p2, p3);
}

// RVA 0x81680; ?EndAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_EndAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81680U)));
    target(self, p0);
}

// RVA 0x817E0; ?LookupBinding@LRPC_SASSOCIATION@@QEAAPEAVLRPC_SBINDING@@K@Z; PDB internal.
[[nodiscard]] inline void* LRPC_SASSOCIATION_LookupBinding(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x817E0U)));
    return target(self, p0);
}

// RVA 0x818C0; ?Ndr64EmbeddedUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x818C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x818E0; ?Ndr64TopLevelUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x818E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x818FC; ?Ndr64UserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64UserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x818FCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x81EFC; ?NdrpUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalUnmarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81EFCU)));
    target(p0, p1, p2);
}

// RVA 0x82020; ?NdrpRecordCustomUnmarshal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEBEE@Z; PDB internal.
inline void global_NdrpRecordCustomUnmarshal(void* p0, void* p1, void* p2, const void* p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82020U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x82118; ?Ndr64UserMarshallUnmarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallUnmarshallInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82118U)));
    target(p0, p1, p2);
}

// RVA 0x82220; ?StringCopyWithEscape@@YAXPEAG0@Z; PDB internal.
inline void global_StringCopyWithEscape(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82220U)));
    target(p0, p1);
}

// RVA 0x822A0; ?BeginAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_BeginAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x822A0U)));
    target(self, p0);
}

// RVA 0x82410; ?Ndr64EmbeddedPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82410U)));
    target(p0, p1, p2);
}

// RVA 0x82640; ?Ndr64UnmarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnmarshallHandle(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82640U)));
    target(p0, p1, p2, p3);
}

// RVA 0x82DE0; ?ObjectInqType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectInqType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82DE0U)));
    return target(p0, p1);
}

// RVA 0x82F30; ?Ndr64pPointerLayoutMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMemorySize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82F30U)));
    target(p0, p1, p2, p3);
}

// RVA 0x830B0; ?Ndr64ConformantArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x830B0U)));
    target(p0, p1);
}

// RVA 0x83340; ?Ndr64SimpleStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83340U)));
    target(p0, p1);
}

// RVA 0x83740; ?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83740U)));
    return target(self, p0);
}

// RVA 0x83890; ?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83890U)));
    target(self, p0);
}

// RVA 0x83CD0; ?NdrpConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83CD0U)));
    target(p0, p1, p2);
}

// RVA 0x83E00; ?NdrpConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83E00U)));
    target(p0, p1, p2);
}

// RVA 0x83EE8; ?NdrpComputeVariance@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComputeVariance(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83EE8U)));
    target(p0, p1, p2);
}

// RVA 0x85440; ?SafeReferenceFromDictionary@LRPC_CASSOCIATION@@CAPEAV1@PEAVHANDLE_TABLE_VERIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_SafeReferenceFromDictionary(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85440U)));
    return target(p0);
}

// RVA 0x85480; ?Ndr64FixedArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85480U)));
    target(p0, p1, p2);
}

// RVA 0x85768; ?Ndr64pPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85768U)));
    target(p0, p1, p2);
}

// RVA 0x85980; ?Ndr64ConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85980U)));
    target(p0, p1, p2, p3);
}

// RVA 0x85F40; ?Ndr64pCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85F40U)));
    target(p0, p1);
}

// RVA 0x86090; ?FindAndAddRefContextHandle@@YAPEAVServerContextHandle@@PEAVContextCollection@@PEAVWIRE_CONTEXT@@PEAXPEAH@Z; PDB internal.
[[nodiscard]] inline void* global_FindAndAddRefContextHandle(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86090U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x861C4; ?AddReference@ServerContextHandle@@QEAAXXZ; PDB internal.
inline void ServerContextHandle_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x861C4U)));
    target(self);
}

// RVA 0x86550; ?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86550U)));
    return target(self);
}

// RVA 0x86600; ?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86600U)));
    target(self, p0);
}

// RVA 0x868C0; ?NdrMesTypeFree@@YAXPEAXPEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_NdrMesTypeFree(void* p0, const void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x868C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x86ED8; ?GetAssociationContextCollection@ASSOCIATION_HANDLE@@QEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ASSOCIATION_HANDLE_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86ED8U)));
    return target(self, p0);
}

// RVA 0x86F20; ?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86F20U)));
    return target(self, p0);
}

// RVA 0x86F7C; ?NDRSContextInitializeCollection@@YAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NDRSContextInitializeCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86F7CU)));
    return target(p0);
}

// RVA 0x86FC8; ?AllocateContextCollection@ContextCollection@@SAJPEAPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ContextCollection_AllocateContextCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86FC8U)));
    return target(p0);
}

// RVA 0x87090; ?Decrement@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Decrement(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87090U)));
    return target(self);
}

// RVA 0x870D0; ?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x870D0U)));
    return target(self);
}

// RVA 0x87270; ?NdrpUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEPEAK@Z; PDB internal.
inline void global_NdrpUserMarshalMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87270U)));
    target(p0, p1, p2, p3);
}

// RVA 0x873E8; ?AddActiveCall@LRPC_SASSOCIATION@@QEAAHPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddActiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x873E8U)));
    return target(self, p0);
}

// RVA 0x874B0; ?Ndr64FixedArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64FixedArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x874B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x875A0; ?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x875A0U)));
    return target(self);
}

// RVA 0x87638; ?BasePrepareCallForCaching@LRPC_BASE_CCALL@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_BasePrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87638U)));
    return target(self);
}

// RVA 0x876A0; ?Ndr64ConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x876A0U)));
    target(p0, p1, p2);
}

// RVA 0x879F0; ?ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x879F0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x87B80; ?Ndr64ConformantStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87B80U)));
    target(p0, p1, p2);
}

// RVA 0x87D60; ?Ndr64FixedArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87D60U)));
    target(p0, p1);
}

// RVA 0x87F50; ?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void OICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87F50U)));
    target(self, p0);
}

// RVA 0x87F74; ?CheckForCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckForCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87F74U)));
    return target(self, p0, p1);
}

// RVA 0x88080; ?CheckLrpcBinding@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBinding(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88080U)));
    return target(p0, p1);
}

// RVA 0x8815C; ?Ndr64pPointerMemorySizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8815CU)));
    target(p0, p1, p2);
}

// RVA 0x88320; ?Ndr64ConformantStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88320U)));
    target(p0, p1, p2);
}

// RVA 0x884A4; ?GetSelectedTransferSyntaxAndDispatchTable@RPC_INTERFACE@@QEAAXHPEAPEAU_RPC_SYNTAX_IDENTIFIER@@PEAPEAURPC_DISPATCH_TABLE@@@Z; PDB internal.
inline void RPC_INTERFACE_GetSelectedTransferSyntaxAndDispatchTable(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x884A4U)));
    target(self, p0, p1, p2);
}

// RVA 0x884F0; ?I_RpcBindingInqCurrentModifiedId@@YAJPEAXPEAU_LUID@@@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcBindingInqCurrentModifiedId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x884F0U)));
    return target(p0, p1);
}

// RVA 0x88580; ?NdrpConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88580U)));
    target(p0, p1, p2);
}

// RVA 0x89140; ?GetLoadedClientTransportInfoFromId@@YAPEAVTRANS_INFO@@G@Z; PDB internal.
[[nodiscard]] inline void* global_GetLoadedClientTransportInfoFromId(std::uint16_t p0) {
    using Fn = void* (*)(std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89140U)));
    return target(p0);
}

// RVA 0x891D0; ?Ndr64VaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x891D0U)));
    target(p0, p1, p2);
}

// RVA 0x892C0; ?Ndr64TopLevelUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x892C0U)));
    target(p0, p1, p2);
}

// RVA 0x89408; ?Ndr64UserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89408U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8956C; ?Ndr64UserMarshallMarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallMarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8956CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x896D0; ?Ndr64FixedArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x896D0U)));
    target(p0, p1, p2);
}

// RVA 0x8978C; ?_LockSpin@CSpinLock@@AEAAXXZ; PDB internal.
inline void CSpinLock__LockSpin(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8978CU)));
    target(self);
}

// RVA 0x898A0; ?SleepTime@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SleepTime(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x898A0U)));
    return target(p0);
}

// RVA 0x898C0; ?SwitchOrSleep@@YAXK@Z; PDB internal.
inline void global_SwitchOrSleep(std::uint32_t p0) {
    using Fn = void (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x898C0U)));
    target(p0);
}

// RVA 0x898F8; ?NdrFreeTypeMemory@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrFreeTypeMemory(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x898F8U)));
    target(p0, p1);
}

// RVA 0x89988; ?AdvanceRecord@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_AdvanceRecord(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89988U)));
    target(self, p0, p1);
}

// RVA 0x89B30; ?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89B30U)));
    target(self, p0);
}

// RVA 0x89DD0; ?Ndr64pRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89DD0U)));
    target(p0, p1, p2);
}

// RVA 0x89F10; ?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89F10U)));
    return target(self, p0, p1);
}

// RVA 0x89F40; ?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89F40U)));
    return target(self, p0, p1);
}

// RVA 0x89F60; ?NdrpUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89F60U)));
    target(p0, p1, p2);
}

// RVA 0x8A148; ?CloseCapturedToken@@YAXPEAX@Z; PDB internal.
inline void global_CloseCapturedToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A148U)));
    target(p0);
}

// RVA 0x8A180; ?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A180U)));
    target(self, p0);
}

// RVA 0x8A1F8; ?Ndr64CorrelationPass@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64CorrelationPass(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A1F8U)));
    target(p0);
}

// RVA 0x8A390; ?Ndr64pRangeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pRangeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A390U)));
    target(p0, p1);
}

// RVA 0x8A444; ?DoAsyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoAsyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A444U)));
    return target(self, p0);
}

// RVA 0x8A558; ?RpcpSetThreadContext@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSetThreadContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A558U)));
    target(p0);
}

// RVA 0x8A5A4; ?GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A5A4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x8A750; ?Ndr64VaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64VaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A750U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8A8D0; ?Ndr64VaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A8D0U)));
    target(p0, p1, p2);
}

// RVA 0x8AAB4; ?NdrpGetLHBackwardCompatOption@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpGetLHBackwardCompatOption(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AAB4U)));
    return target(p0);
}

// RVA 0x8ACD0; ?Ndr64ConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8ACD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8AE50; ?Ndr64FixedArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AE50U)));
    target(p0, p1, p2);
}

// RVA 0x8AF70; ?NMP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AF70U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x8B4F4; ?DuplicateString2@@YAPEAGPEBG0@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString2(const void* p0, const void* p1) {
    using Fn = void* (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B4F4U)));
    return target(p0, p1);
}

// RVA 0x8B5C8; ?NMP_SetSecurity@@YAJPEAUNMP_ADDRESS@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SetSecurity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B5C8U)));
    return target(p0, p1);
}

// RVA 0x8B8B0; ?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B8B0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x8B928; ?GetClientName@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetClientName(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B928U)));
    return target(self, p0, p1, p2);
}

// RVA 0x8BC58; ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_GetUserNameW(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BC58U)));
    return target(self, p0, p1);
}

// RVA 0x8BD30; ?GetClientSid@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetClientSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BD30U)));
    return target(self, p0);
}

// RVA 0x8BE60; ?GetClientSid@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetClientSid(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BE60U)));
    return target(self, p0, p1);
}

// RVA 0x8C054; ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_LookupUser(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C054U)));
    return target(p0, p1);
}

// RVA 0x8C354; ?NMP_CreateDisconnectPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateDisconnectPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C354U)));
    return target(p0);
}

// RVA 0x8C5B0; ?NdrpRangeMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C5B0U)));
    return target(p0, p1, p2);
}

// RVA 0x8C5DC; ?CaptureModifiedIdEx@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedIdEx(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C5DCU)));
    return target(p0);
}

// RVA 0x8C77C; ?IsSecurityCallbackReqd@RPC_INTERFACE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecurityCallbackReqd(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C77CU)));
    return target(self, p0);
}

// RVA 0x8C7C4; ?Ndr64GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C7C4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x8C960; ?Ndr64ConformantVaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C960U)));
    target(p0, p1, p2);
}

// RVA 0x8CAF0; ?GenerateRandomNumber@@YAJPEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GenerateRandomNumber(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CAF0U)));
    return target(p0, p1);
}

// RVA 0x8CB18; ?DeactivateInterfaceGroupEndpoints@RPC_SERVER@@AEAAJPEAVRPCP_INTERFACE_GROUP@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroupEndpoints(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CB18U)));
    return target(self, p0, p1, p2);
}

// RVA 0x8CC8C; ?ShutdownAddress@LRPC_ADDRESS@@AEAAXH@Z; PDB internal.
inline void LRPC_ADDRESS_ShutdownAddress(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CC8CU)));
    target(self, p0);
}

// RVA 0x8CE8C; ?DisconnectAlpcPort@LRPC_ADDRESS@@AEAAXPEAXPEAK@Z; PDB internal.
inline void LRPC_ADDRESS_DisconnectAlpcPort(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CE8CU)));
    target(self, p0, p1);
}

// RVA 0x8CEF0; ?DeleteAddressIfNecessary@RPC_SERVER@@QEAAXPEAVRPC_ADDRESS@@@Z; PDB internal.
inline void RPC_SERVER_DeleteAddressIfNecessary(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CEF0U)));
    target(self, p0);
}

// RVA 0x8CF38; ?DeleteItemByBruteForce@SIMPLE_DICT@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_DeleteItemByBruteForce(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CF38U)));
    return target(self, p0);
}

// RVA 0x8D190; ?GetEndpoint@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D190U)));
    return target(self);
}

// RVA 0x8D190; ?GetEndpointUnsafe@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D190U)));
    return target(self);
}

// RVA 0x8D1A4; ?NdrpCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D1A4U)));
    target(p0);
}

// RVA 0x8D1E0; ?GetSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D1E0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x8D37C; ?RpcpSystemHandleAccessRightsCheck@@YAJKKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpSystemHandleAccessRightsCheck(std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D37CU)));
    return target(p0, p1, p2);
}

// RVA 0x8D3FC; ?AddSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_AddSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D3FCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x8D828; ?RpcpGetFileDeviceType@@YAJPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpGetFileDeviceType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D828U)));
    return target(p0, p1);
}

// RVA 0x8D880; ?RpcpNamedPipeHandleDisableImpersonation@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNamedPipeHandleDisableImpersonation(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D880U)));
    return target(p0);
}

// RVA 0x8D994; ?Ndr64UserMarshallPointeeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D994U)));
    target(p0, p1, p2);
}

// RVA 0x8DB40; ?COMMON_TowerExplode@@YAJPEAE0KPEAPEAD11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerExplode(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8DB40U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x8E050; ?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E050U)));
    target(self);
}

// RVA 0x8E090; ?NdrpSimpleTypeCharMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeCharMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E090U)));
    target(p0, p1);
}

// RVA 0x8E0B0; ?Ndr64ConformantStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E0B0U)));
    target(p0, p1, p2);
}

// RVA 0x8E1F8; ?Remove@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAEAEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_f3478632e4fc2128(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E1F8U)));
    return target(self, p0);
}

// RVA 0x8E270; ?ListFind@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_8e29ca01721fcfa3(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E270U)));
    return target(self, p0);
}

// RVA 0x8E2A0; ?Ndr64VaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E2A0U)));
    target(p0, p1);
}

// RVA 0x8E390; ?Ndr64ConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E390U)));
    target(p0, p1);
}

// RVA 0x8E51C; ?DeQue@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVNDR_MINICOMPUTE_QUEUE_ELEMENT@@H@Z; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_DeQue(void* self, std::int32_t p0) {
    using Fn = void* (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E51CU)));
    return target(self, p0);
}

// RVA 0x8E5A0; ?Ndr64ConformantStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E5A0U)));
    target(p0, p1);
}

// RVA 0x8E6C0; ?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E6C0U)));
    return target(self);
}

// RVA 0x8E8A0; ?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E8A0U)));
    target(self, p0);
}

// RVA 0x8E8D0; ?NdrpConformantStringMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E8D0U)));
    return target(p0, p1);
}

// RVA 0x8EB90; ?MatchInterfaceIdentifier@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_MatchInterfaceIdentifier(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EB90U)));
    return target(self, p0);
}

// RVA 0x8EBE8; ?AlpcVerifyServerSid@LRPC_CASSOCIATION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcVerifyServerSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EBE8U)));
    return target(self, p0);
}

// RVA 0x8ECC4; ?IterateAndVerify@LPC_NORMALIZED_SID@@QEAAJPEAV1@PEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_IterateAndVerify(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8ECC4U)));
    return target(self, p0, p1);
}

// RVA 0x8ED90; ?NdrpConformantArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8ED90U)));
    return target(p0, p1);
}

// RVA 0x8F1A0; ?Ndr64ConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F1A0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8F324; ?Ndr64pEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F324U)));
    target(p0);
}

// RVA 0x8F480; ?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F480U)));
    return target(self);
}

// RVA 0x8F4A0; ?Ndr64TopLevelTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F4A0U)));
    target(p0, p1);
}

// RVA 0x8F640; ?Ndr64UserMarshalFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshalFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F640U)));
    target(p0, p1, p2);
}

// RVA 0x8FA10; ?Ndr64VaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FA10U)));
    target(p0, p1, p2);
}

// RVA 0x8FC90; ?DuplicatePrivateString@@YAJPEAUtagEEUString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FC90U)));
    return target(p0, p1);
}

// RVA 0x8FD00; ?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FD00U)));
    return target(self, p0);
}

// RVA 0x8FD98; ?SetAsyncHandle@CALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FD98U)));
    return target(self, p0);
}

// RVA 0x8FE4C; ?NdrpUnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJ@Z; PDB internal.
inline void global_NdrpUnionFree(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FE4CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x8FF30; ?GlobalMutexRequest@@YAXXZ; PDB internal.
inline void global_GlobalMutexRequest() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF30U)));
    target();
}

// RVA 0x90050; ?NdrSupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90050U)));
    target(p0, p1, p2);
}

// RVA 0x900E0; ?GetPresentationContext@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x900E0U)));
    return target(self);
}

// RVA 0x90100; ?NdrSupplementUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90100U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x90260; ?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90260U)));
    target(self, p0);
}

// RVA 0x90260; ?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90260U)));
    target(self, p0);
}

// RVA 0x90280; ?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void LRPC_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90280U)));
    target(self, p0);
}

// RVA 0x90290; ?Ndr64UserMarshallBufferSizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallBufferSizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90290U)));
    target(p0, p1, p2);
}

// RVA 0x90360; ?SelectTransferSyntax@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@I0PEAH11@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_SelectTransferSyntax(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::uint32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90360U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x904C0; ?NdrpSimpleTypeEnum16Marshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeEnum16Marshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x904C0U)));
    target(p0, p1);
}

// RVA 0x9050C; ?Ndr64UserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9050CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x9058C; ?MatchSyntaxIdentifiers@@YAIPEAU_RPC_SYNTAX_IDENTIFIER@@0@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MatchSyntaxIdentifiers(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9058CU)));
    return target(p0, p1);
}

// RVA 0x905D4; ?ImpersonateClientEx@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientEx(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x905D4U)));
    return target(self, p0);
}

// RVA 0x90690; ?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90690U)));
    return target(self, p0, p1);
}

// RVA 0x9091C; ?Clone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Clone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9091CU)));
    return target(self, p0);
}

// RVA 0x90A2C; ?BaseClone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_BaseClone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90A2CU)));
    return target(self, p0);
}

// RVA 0x90AE8; ?FindOrCreateAssociation@OSF_BINDING_HANDLE@@QEAAPEAVOSF_CASSOCIATION@@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_FindOrCreateAssociation(void* self, void* p0, void* p1, void* p2) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90AE8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x91018; ?CompareWithDceBinding@OSF_CASSOCIATION@@QEAAHPEAVDCE_BINDING@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CompareWithDceBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91018U)));
    return target(self, p0, p1);
}

// RVA 0x910A4; ?IncrementCount@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_IncrementCount(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x910A4U)));
    target(self);
}

// RVA 0x910E0; ?CompareWithoutSecurityOptions@DCE_BINDING@@QEAAHPEAV1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_CompareWithoutSecurityOptions(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x910E0U)));
    return target(self, p0, p1);
}

// RVA 0x911D0; ?Ndr64TopLevelUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x911D0U)));
    target(p0, p1, p2);
}

// RVA 0x91240; ?Ndr64SystemHandleMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91240U)));
    target(p0, p1, p2);
}

// RVA 0x91330; ?Ndr64SystemHandleUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SystemHandleUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91330U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91450; ?FromAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_FromAlpcHandleAttribute(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91450U)));
    return target(self, p0, p1, p2);
}

// RVA 0x91610; ?LrpcServerIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcServerIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91610U)));
    target(p0, p1);
}

// RVA 0x91630; ?NdrConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91630U)));
    target(p0, p1, p2);
}

// RVA 0x91750; ?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91750U)));
    return target(self, p0);
}

// RVA 0x91820; ?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91820U)));
    target(self);
}

// RVA 0x91850; ?NdrpRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91850U)));
    target(p0, p1, p2);
}

// RVA 0x91A24; ?AttemptRetry@LRPC_BIND_CCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AttemptRetry(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91A24U)));
    return target(self, p0);
}

// RVA 0x91BB0; ?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91BB0U)));
    return target(self, p0);
}

// RVA 0x91BD0; ?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91BD0U)));
    target(self);
}

// RVA 0x91C10; ?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91C10U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x91CF0; ?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91CF0U)));
    return target(self);
}

// RVA 0x91D50; ?NdrSystemHandleMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91D50U)));
    return target(p0, p1, p2);
}

// RVA 0x91D74; ?NdrpSystemHandleMarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EKPEAE@Z; PDB internal.
inline void global_NdrpSystemHandleMarshallCommon(void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91D74U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91F30; ?NdrSystemHandleUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91F30U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x91FA8; ?NdrpSystemHandleUnmarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEEK@Z; PDB internal.
inline void global_NdrpSystemHandleUnmarshallCommon(void* p0, void* p1, std::uint8_t p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91FA8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x920D0; ?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x920D0U)));
    return target(self, p0, p1);
}

// RVA 0x92240; ?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92240U)));
    return target(self);
}

// RVA 0x9225C; ?NdrCheckAsyncPipeStatus@@YAJPEAXPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrCheckAsyncPipeStatus(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9225CU)));
    return target(p0, p1);
}

// RVA 0x924B0; ?IsSyncCall@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x924B0U)));
    return target(self);
}

// RVA 0x924B0; ?IsSyncCall@OSF_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x924B0U)));
    return target(self);
}

// RVA 0x924D0; ?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x924D0U)));
    target(self, p0);
}

// RVA 0x92560; ?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92560U)));
    target(self, p0);
}

// RVA 0x927C0; ?TCP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x927C0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x92888; ?EndpointToPortNumber@@YAJPEAGAEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EndpointToPortNumber(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92888U)));
    return target(p0, p1);
}

// RVA 0x928F0; ?TCPOrHTTP_Open@@YAJPEAVWS_CONNECTION@@PEAGGIIIPEAVTCPResolverHint@@HKHP6AJ11K@Z@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCPOrHTTP_Open(void* p0, void* p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, std::int32_t p7, std::uint32_t p8, std::int32_t p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x928F0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x92F70; ?NextAddress@IP_ADDRESS_RESOLVER@@QEAAJPEAUsockaddr_storage@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t IP_ADDRESS_RESOLVER_NextAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92F70U)));
    return target(self, p0);
}

// RVA 0x93190; ?CompRpcpErrorAddRecord@@YAXKKG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93190U)));
    target(p0, p1, p2);
}

// RVA 0x93218; ?CompRpcpErrorAddRecord@@YAXKKGPEAG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_2(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93218U)));
    target(p0, p1, p2, p3);
}

// RVA 0x933AC; ?ConvertPublicEEInfoToPrivateEEInfo@@YAJPEAUtagRPC_EXTENDED_ERROR_INFO@@PEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicEEInfoToPrivateEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x933ACU)));
    return target(p0, p1);
}

// RVA 0x934A8; ?ConvertPublicParamToPrivateParam@@YAJPEAUtagRPC_EE_INFO_PARAM@@PEAUtagParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicParamToPrivateParam(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x934A8U)));
    return target(p0, p1);
}

// RVA 0x93598; ?RpcpGetAndLockEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndLockEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93598U)));
    return target();
}

// RVA 0x935C0; ?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x935C0U)));
    target(self, p0);
}

// RVA 0x935E0; ?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x935E0U)));
    target(self, p0);
}

// RVA 0x93698; ?RpcpShouldFreeHandle@@YAHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpShouldFreeHandle(std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93698U)));
    return target(p0, p1);
}

// RVA 0x93720; ?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93720U)));
    return target(self, p0, p1);
}

// RVA 0x937D0; ?SafeAllocFreeProc@@YAXPEAX@Z; PE export.
inline void global_SafeAllocFreeProc(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x937D0U)));
    target(p0);
}

// RVA 0x93918; ?AsyncCliCallStartVerify@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStartVerify(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93918U)));
    return target(p0);
}

// RVA 0x93960; ?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BASE_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93960U)));
    return target(self);
}

// RVA 0x93970; ?NdrpPerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93970U)));
    return target();
}

// RVA 0x93980; ?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93980U)));
    return target(self);
}

// RVA 0x939EC; ?AlpcGetDirectMessageStatus@LRPC_CASSOCIATION@@QEAAJPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcGetDirectMessageStatus(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x939ECU)));
    return target(self, p0);
}

// RVA 0x93ABC; ?AlpcFreeSection@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93ABCU)));
    target(self, p0);
}

// RVA 0x93B50; ?Ndr64SystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93B50U)));
    target(p0, p1, p2);
}

// RVA 0x93C70; ?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93C70U)));
    return target(self);
}

// RVA 0x93DB8; ?Ndr64pCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64pCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93DB8U)));
    target(p0, p1, p2);
}

// RVA 0x93E50; ?NdrpRangeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpRangeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E50U)));
    return target(p0, p1);
}

// RVA 0x93F34; ?AsyncCliCallStateTransitionCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateTransitionCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93F34U)));
    return target(p0);
}

// RVA 0x93F70; ?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93F70U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x94000; ?Ndr64SystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94000U)));
    target(p0, p1, p2);
}

// RVA 0x94000; ?NdrSystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94000U)));
    target(p0, p1, p2);
}

// RVA 0x94040; ?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94040U)));
    return target(self, p0);
}

// RVA 0x94150; ?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94150U)));
    return target(self, p0, p1, p2);
}

// RVA 0x94368; ?RequestPartialReceiveQuota@BASE_CONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RequestPartialReceiveQuota(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94368U)));
    return target(self, p0);
}

// RVA 0x94480; ?ReleasePartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94480U)));
    target(self);
}

// RVA 0x944E0; ?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x944E0U)));
    return target(self, p0, p1);
}

// RVA 0x94518; ?BasePrepareForRetry@LRPC_BASE_BINDING_HANDLE@@QEAAJJPEAVLRPC_BIND_CCALL@@PEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BasePrepareForRetry(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94518U)));
    return target(self, p0, p1, p2);
}

// RVA 0x94580; ?NdrpCheckMIDLRobust@@YAKPEBU_MIDL_SERVER_INFO_@@KH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpCheckMIDLRobust(const void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(const void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94580U)));
    return target(p0, p1, p2);
}

// RVA 0x94680; ?I_RpcAPCRoutine@@YAXPEAX00@Z; PDB internal.
inline void global_I_RpcAPCRoutine(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94680U)));
    target(p0, p1, p2);
}

// RVA 0x94750; ?Ndr64SupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94750U)));
    target(p0, p1, p2);
}

// RVA 0x947D0; ?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_BROKEN_FLOW_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x947D0U)));
    target(self);
}

// RVA 0x947D0; ?FreeObject@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x947D0U)));
    target(self);
}

// RVA 0x9482C; ?Attach@CHeapAnsi@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapAnsi_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9482CU)));
    return target(self, p0);
}

// RVA 0x94938; ?ActivateCallWithoutConnection@OSF_CCALL@@QEAAXPEAVOSF_BINDING_HANDLE@@H@Z; PDB internal.
inline void OSF_CCALL_ActivateCallWithoutConnection(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94938U)));
    target(self, p0, p1);
}

// RVA 0x94BE0; ?AddActiveCall@OSF_CCONNECTION@@QEAAJKPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddActiveCall(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94BE0U)));
    return target(self, p0, p1);
}

// RVA 0x94C90; ?ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94C90U)));
    return target(p0, p1, p2);
}

// RVA 0x94CFC; ?MakePartiallyBound@DCE_BINDING@@QEAAXXZ; PDB internal.
inline void DCE_BINDING_MakePartiallyBound(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94CFCU)));
    target(self);
}

// RVA 0x94D6C; ?InitializeRpcAllocator@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcAllocator() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94D6CU)));
    return target();
}

// RVA 0x95058; ?RecordDispatchedCall@LRPC_SCAUSAL_FLOW@@QEAAXXZ; PDB internal.
inline void LRPC_SCAUSAL_FLOW_RecordDispatchedCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95058U)));
    target(self);
}

// RVA 0x95454; ?CancelAndWaitToDisappear@CLIENT_IO_PROVIDER@@IEAAXPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_CancelAndWaitToDisappear(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95454U)));
    target(self, p0, p1);
}

// RVA 0x954E0; ?IsClientIoInList@CLIENT_IO_PROVIDER@@IEAAHPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_IsClientIoInList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x954E0U)));
    return target(self, p0);
}

// RVA 0x9550C; ?UnregisterWithHandleLastIo@CLIENT_IO_PROVIDER@@QEAAHPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_UnregisterWithHandleLastIo(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9550CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x955EC; ?SignalBrokenFlow@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x955ECU)));
    target(self, p0);
}

// RVA 0x956C0; ?HandleReservedMessageReply@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleReservedMessageReply(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x956C0U)));
    target(self, p0);
}

// RVA 0x9578C; ?SetReservedMessageAvailable@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SetReservedMessageAvailable(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9578CU)));
    target(self);
}

// RVA 0x957C0; ?SendReservedMessage@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SendReservedMessage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957C0U)));
    target(self);
}

// RVA 0x95E30; ?AckCallsWithPendingBrokenFlowAck@LRPC_CASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@PEAH@Z; PDB internal.
inline void LRPC_CASSOCIATION_AckCallsWithPendingBrokenFlowAck(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95E30U)));
    target(self, p0, p1);
}

// RVA 0x96030; ?HandleReservedMessageRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReservedMessageRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96030U)));
    target(self, p0, p1);
}

// RVA 0x960B0; ?ParseReservedMessage@@YAHPEAXPEAU_PORT_MESSAGE@@PEBU_LRPC_PARSE_RESERVED_MSG_CALLBACK_IF@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseReservedMessage(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x960B0U)));
    return target(p0, p1, p2);
}

// RVA 0x96200; ?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96200U)));
    return target(self);
}

// RVA 0x96220; ?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96220U)));
    target(self);
}

// RVA 0x96240; ?GetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96240U)));
    return target(self);
}

// RVA 0x96240; ?GetEndpointUnsafe@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96240U)));
    return target(self);
}

// RVA 0x96250; ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_ce6d86b7f9ff7052(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96250U)));
    return target(self, p0);
}

// RVA 0x962B4; ?OsfDeleteIdleConnections@OSF_CCONNECTION@@SAXXZ; PDB internal.
inline void OSF_CCONNECTION_OsfDeleteIdleConnections() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x962B4U)));
    target();
}

// RVA 0x963BC; ?FindIdleConnection@OSF_CASSOCIATION@@QEAAPEAVOSF_CCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CASSOCIATION_FindIdleConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x963BCU)));
    return target(self);
}

// RVA 0x965D4; ?ShutdownRequested@OSF_CASSOCIATION@@QEAAXJPEAVOSF_CCONNECTION@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ShutdownRequested(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x965D4U)));
    target(self, p0, p1);
}

// RVA 0x96730; ?DereferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DereferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96730U)));
    target(self, p0);
}

// RVA 0x967F0; ?CleanupConnectionList@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_CleanupConnectionList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x967F0U)));
    target(self, p0);
}

// RVA 0x968B0; ?IsIdle@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_IsIdle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x968B0U)));
    return target(self);
}

// RVA 0x968E4; ?DeleteConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_DeleteConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x968E4U)));
    target(self);
}

// RVA 0x96910; ?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96910U)));
    target(self);
}

// RVA 0x96AE0; ?NMP_ConnectionQueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96AE0U)));
    return target(p0, p1);
}

// RVA 0x96BCC; ?NMP_GetClientProcessBuffer@@YAJPEAXPEAU_FILE_PIPE_CLIENT_PROCESS_BUFFER_V2@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_GetClientProcessBuffer(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96BCCU)));
    return target(p0, p1);
}

// RVA 0x96CB0; ?CleanupOrphanedCasaulFlowEntries@LRPC_BINDING_HANDLE@@AEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_CleanupOrphanedCasaulFlowEntries(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96CB0U)));
    target(self);
}

// RVA 0x96D98; ?Ndr64UserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96D98U)));
    target(p0, p1, p2);
}

// RVA 0x96EB0; ?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96EB0U)));
    target(self, p0, p1);
}

// RVA 0x96EC0; ?ValidatePacketBasic@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacketBasic(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96EC0U)));
    return target(p0, p1);
}

// RVA 0x96F00; ?MinPacketLength@@YAIPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MinPacketLength(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96F00U)));
    return target(p0);
}

// RVA 0x96F5C; ?Ndr64UserMarshallPointeeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXE@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96F5CU)));
    target(p0, p1, p2);
}

// RVA 0x970E0; ?NdrSystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x970E0U)));
    target(p0, p1, p2);
}

// RVA 0x97124; ?NdrFreeSystemHandleCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EPEAX@Z; PDB internal.
inline void global_NdrFreeSystemHandleCommon(void* p0, std::uint8_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97124U)));
    target(p0, p1, p2);
}

// RVA 0x97180; ?GetCurrentInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97180U)));
    return target(self);
}

// RVA 0x97180; ?GetCurrentInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97180U)));
    return target(self);
}

// RVA 0x97180; ?GetInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97180U)));
    return target(self);
}

// RVA 0x97180; ?GetInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97180U)));
    return target(self);
}

// RVA 0x971E0; ?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_FAST_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x971E0U)));
    target(self, p0);
}

// RVA 0x97268; ?UTIL_ReadFile@@YAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_ReadFile(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97268U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x97320; ?Ndr64ContextHandleSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97320U)));
    target(p0, p1, p2);
}

// RVA 0x97370; ?Ndr64ConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97370U)));
    target(p0, p1, p2, p3);
}

// RVA 0x97470; ?AddEndpoint@DCE_BINDING@@QEAAXPEAG@Z; PDB internal.
inline void DCE_BINDING_AddEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97470U)));
    target(self, p0);
}

// RVA 0x974B0; ?LrpcBaseProviderComplete@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBaseProviderComplete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x974B0U)));
    target(p0);
}

// RVA 0x97510; ?LrpcCAssociationConnectIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcCAssociationConnectIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97510U)));
    target(p0, p1);
}

// RVA 0x97530; ?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSend(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97530U)));
    return target(self, p0, p1);
}

// RVA 0x97660; ?Ndr64pDcomClientExceptionHandling@@YAXPEAU_MIDL_STUB_MESSAGE@@KJPEAT_CLIENT_CALL_RETURN@@@Z; PDB internal.
inline void global_Ndr64pDcomClientExceptionHandling(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97660U)));
    target(p0, p1, p2, p3);
}

// RVA 0x97810; ?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97810U)));
    target(self);
}

// RVA 0x97B38; ?RpcpErrorAddRecord@@YAXKJGKFKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_7(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97B38U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x97BD0; ?BindingHandleIsDestroyed@CCALL@@UEAAXXZ; PE export.
inline void CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PE export.
inline void NDR_PIPE_HELPER32_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?CheckCompletionListUsage@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?CleanupIdleSContexts@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?CleanupSparsePipes@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?CompleteConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER64_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0, p1);
}

// RVA 0x97BD0; ?CopyBindingHandleWithoutFailurePath@LRPC_BASE_BINDING_HANDLE@@UEAAXPEAV1@@Z; PE export.
inline void LRPC_BASE_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?DoNothing@BASE_ASYNC_OBJECT@@UEAAXXZ; PE export.
inline void BASE_ASYNC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?DoNothing@GENERIC_OBJECT@@UEAAXXZ; PE export.
inline void GENERIC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?EncourageCallCleanup@RPC_ADDRESS@@UEAAXPEAVRPC_INTERFACE@@@Z; PE export.
inline void RPC_ADDRESS_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_499222f9cfd4d9a1(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1);
}

// RVA 0x97BD0; ?Free@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_6d32c59b5c8552f2(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1);
}

// RVA 0x97BD0; ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ce4de7d63e742dee(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1);
}

// RVA 0x97BD0; ?Free@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_62b0d623fce98144(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1);
}

// RVA 0x97BD0; ?FreeAPCInfo@CALL@@UEAAXPEAURPC_APC_INFO@@@Z; PE export.
inline void CALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?FreeBuffer@BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_FAST_BIND_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?FreePipeBuffer@MESSAGE_OBJECT@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void MESSAGE_OBJECT_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?GlobalMutexVerifyOwned@@YAXXZ; PE export.
inline void global_GlobalMutexVerifyOwned() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target();
}

// RVA 0x97BD0; ?LockUnlockMachineAccountProvider@@YAXHPEAX@Z; PE export.
inline void global_LockUnlockMachineAccountProvider(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1);
}

// RVA 0x97BD0; ?MarshallChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER32_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0, p1);
}

// RVA 0x97BD0; ?Ndr64NoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64NoopComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x97BD0; ?Ndr64VaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64VaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x97BD0; ?Ndr64pNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BD0; ?Ndr64pRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BD0; ?NdrNoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrNoopComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BD0; ?NdrVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BD0; ?NdrpNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BD0; ?NdrpRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BD0; ?NdrpSimpleTypeIgnoreMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PE export.
inline void global_NdrpSimpleTypeIgnoreMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0, p1);
}

// RVA 0x97BD0; ?NullAddressChangeFn@@YAXPEAX@Z; PE export.
inline void global_NullAddressChangeFn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0);
}

// RVA 0x97BD0; ?PnpNotify@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?PostDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?PreDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?PrepareConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?ProcessEvent@CALL@@UEAAXXZ; PE export.
inline void CALL_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?ProcessResponse@CALL@@UEAAXH@Z; PE export.
inline void CALL_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?ProcessSendComplete@REFERENCED_OBJECT@@UEAAXJPEAE@Z; PE export.
inline void REFERENCED_OBJECT_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0, p1);
}

// RVA 0x97BD0; ?ReleaseAuditCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?ReleaseCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self, p0);
}

// RVA 0x97BD0; ?TransportProtocol__AssertProtocolListIntegrity@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PE export.
inline void global_TransportProtocol__AssertProtocolListIntegrity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(p0);
}

// RVA 0x97BD0; ?Unbind@BINDING_HANDLE@@UEAAXXZ; PE export.
inline void BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?UnregisterCallForCancels@LRPC_BASE_CCALL@@UEAAXXZ; PE export.
inline void LRPC_BASE_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BD0; ?WaitForCalls@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BD0U)));
    target(self);
}

// RVA 0x97BE0; ?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BE0U)));
    return target(self, p0);
}

// RVA 0x97C70; ?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97C70U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x97E08; ?ActuallySetupAddress@LRPC_ADDRESS@@AEAAJPEAGPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ActuallySetupAddress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97E08U)));
    return target(self, p0, p1);
}

// RVA 0x9808C; ?Next@SIMPLE_DICT2@@QEAAPEAXAEAIH@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Next(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9808CU)));
    return target(self, p0, p1);
}

// RVA 0x980E0; ?Ndr64ContextHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x980E0U)));
    target(p0, p1);
}

// RVA 0x98160; ?FreeObject@OSF_SCONNECTION@@UEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98160U)));
    target(self);
}

// RVA 0x981B4; ?RemoveConnection@OSF_ASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_ASSOCIATION_RemoveConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x981B4U)));
    target(self);
}

// RVA 0x9824C; ?RemoveConnectionUnsafe@OSF_ASSOCIATION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ASSOCIATION_RemoveConnectionUnsafe(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9824CU)));
    return target(self);
}

// RVA 0x9829C; ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_c934374ccab1d2ba(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9829CU)));
    return target(self);
}

// RVA 0x982D0; ?CreateOsfBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateOsfBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x982D0U)));
    return target(p0, p1, p2);
}

// RVA 0x98540; ?AddAssociation@OSF_ADDRESS@@QEAAHPEAVOSF_ASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_AddAssociation(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98540U)));
    return target(self, p0);
}

// RVA 0x98600; ?ReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAV1@@Z@Z; PDB internal.
inline void LRPC_CLIENT_IO_ReinitAsync(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98600U)));
    target(self, p0);
}

// RVA 0x98640; ?TestCancel@LRPC_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98640U)));
    return target(self);
}

// RVA 0x98654; ?LrpcMapRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcMapRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98654U)));
    return target(p0);
}

// RVA 0x988EC; ?UuidGetValues@@YAJPEAU_UUID_CACHED_VALUES_STRUCT@@PECE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UuidGetValues(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x988ECU)));
    return target(p0, p1);
}

// RVA 0x98BA0; ?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98BA0U)));
    return target(self, p0);
}

// RVA 0x98BA0; ?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98BA0U)));
    return target(self, p0);
}

// RVA 0x98BA0; ?IsServerLocal@LRPC_BASE_BINDING_HANDLE@@MEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98BA0U)));
    return target(self, p0);
}

// RVA 0x98BB0; ?SwitchToTree@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_76ca0977688f4ef9(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98BB0U)));
    target(self);
}

// RVA 0x98CC0; ?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98CC0U)));
    target(self);
}

// RVA 0x98DF0; ?GetCallBatchesPerUnitOfTime@LRPC_ADDRESS@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_ADDRESS_GetCallBatchesPerUnitOfTime(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98DF0U)));
    return target(self);
}

// RVA 0x98F4C; ?VerifyOrUnseal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@HHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyOrUnseal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98F4CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x992D0; ?ThreadPoolInvokeCallback@LRPC_CLIENT_IO@@SAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void LRPC_CLIENT_IO_ThreadPoolInvokeCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x992D0U)));
    target(p0, p1);
}

// RVA 0x99300; ?CallBound@LRPC_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99300U)));
    return target(self, p0);
}

// RVA 0x9937C; ?NdrCleanupAllSystemHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrCleanupAllSystemHandles(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9937CU)));
    target(p0);
}

// RVA 0x993B8; ?IsRetryErrorCode@LRPC_BASE_RETRY_THUNK@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_RETRY_THUNK_IsRetryErrorCode(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x993B8U)));
    return target(self, p0);
}

// RVA 0x993F0; ?Ndr64NonConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x993F0U)));
    target(p0, p1);
}

// RVA 0x994B4; ?ReadPolicySettings@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPolicySettings() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x994B4U)));
    return target();
}

// RVA 0x99A70; ?CredentialsMatch@CLIENT_AUTH_INFO@@QEBAHPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CredentialsMatch(const void* self, void* p0) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99A70U)));
    return target(self, p0);
}

// RVA 0x99A9C; ?SetCommonFaultFields@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetCommonFaultFields(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99A9CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x99AE0; ?NMP_ConnectionImpersonateClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionImpersonateClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99AE0U)));
    return target(p0);
}

// RVA 0x99C30; ?InitializeDefaultSecurityDescriptor@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeDefaultSecurityDescriptor() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99C30U)));
    return target();
}

// RVA 0x99D90; ?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_BASE_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99D90U)));
    return target(self);
}

// RVA 0x99DA0; ?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99DA0U)));
    return target(self, p0);
}

// RVA 0x99ED0; ?Ndr64ContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99ED0U)));
    target(p0, p1, p2);
}

// RVA 0x99FC0; ?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99FC0U)));
    return target(self);
}

// RVA 0x9A0B0; ?InquireProcNum@LRPC_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A0B0U)));
    return target(self);
}

// RVA 0x9A0C0; ?CheckOsfBindingForDestruction@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckOsfBindingForDestruction(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A0C0U)));
    return target(p0, p1);
}

// RVA 0x9A110; ?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A110U)));
    target(self, p0);
}

// RVA 0x9A130; ?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_ADDRESS_TransSecondarySize(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A130U)));
    return target(self);
}

// RVA 0x9A150; ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f6a27e623d3d3b40(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A150U)));
    return target(p0, p1);
}

// RVA 0x9A150; ?Allocate@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_4e3a749fbfcb3e9b(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A150U)));
    return target(p0, p1);
}

// RVA 0x9A150; ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_0ed4a4229381f5c7(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A150U)));
    return target(p0, p1);
}

// RVA 0x9A150; ?Allocate@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_f070c8eeea27e795(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A150U)));
    return target(p0, p1);
}

// RVA 0x9A164; ?SwitchToTree@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_86cde7e7414cb9af(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A164U)));
    target(self);
}

// RVA 0x9A2E0; ?NdrComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A2E0U)));
    target(p0, p1, p2);
}

// RVA 0x9A400; ?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A400U)));
    return target(self);
}

// RVA 0x9A430; ?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A430U)));
    return target(self);
}

// RVA 0x9A460; ?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A460U)));
    return target(self);
}

// RVA 0x9A488; ?GetDceBinding@OSF_BINDING_HANDLE@@AEAAPEAVDCE_BINDING@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A488U)));
    return target(self);
}

// RVA 0x9A4AC; ?TransQueryClientProcess@OSF_SCONNECTION@@QEAAHPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientProcess(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A4ACU)));
    return target(self, p0);
}

// RVA 0x9A500; ?NMP_ConnectionRevertToSelf@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionRevertToSelf(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A500U)));
    return target(p0);
}

// RVA 0x9A590; ?CO_Recv@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Recv(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A590U)));
    return target(p0);
}

// RVA 0x9A5D0; ?GetAssociationID@LRPC_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A5D0U)));
    return target(self);
}

// RVA 0x9A5E4; ?NotifyConnectionBindCompleted@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionBindCompleted(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A5E4U)));
    target(self);
}

// RVA 0x9A67C; ?GetBasicSystemInfo@@YAHPEAUtagBasicSystemInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetBasicSystemInfo(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A67CU)));
    return target(p0);
}

// RVA 0x9A760; ?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void SVR_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A760U)));
    target(self);
}

// RVA 0x9A7B0; ?RpcpStrictAlpcToRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpStrictAlpcToRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A7B0U)));
    return target(p0);
}

// RVA 0x9A804; ?Insert@BITSET@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BITSET_Insert(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A804U)));
    return target(self, p0);
}

// RVA 0x9A8E4; ?EnableGCOnCounter@@YAJKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableGCOnCounter(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A8E4U)));
    return target(p0, p1);
}

// RVA 0x9A920; ?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A920U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A9A0; ?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A9A0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A9C0; ?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A9C0U)));
    target(self);
}

// RVA 0x9A9E0; ?NMP_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A9E0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9AA54; ?NdrpCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AA54U)));
    target(p0, p1, p2);
}

// RVA 0x9AB94; ?Cleanup@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AB94U)));
    target(self);
}

// RVA 0x9AD50; ?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD50U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9AD70; ?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD70U)));
    target(self, p0, p1);
}

// RVA 0x9AD80; ?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD80U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9AD80; ?Receive@WS_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD80U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9AD80; ?WS_CONNECTION__Receive@@YAJPEAVWS_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Receive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD80U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9ADB0; ?Cancel@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0);
}

// RVA 0x9ADB0; ?CancelAsyncCall@CALL@@UEAAJH@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0);
}

// RVA 0x9ADB0; ?CleanupSystemHandles@CALL@@UEAAHK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0);
}

// RVA 0x9ADB0; ?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetBindingOptions@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetBindingOptions@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetCallStatus@LRPC_SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetDefaultEffectiveOnly@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetEndpointUnsafe@SVR_BINDING_HANDLE@@UEAAPEAGXZ; PE export.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetNetworkAddress@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetNetworkAddress@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?GetProtSeq@SVR_BINDING_HANDLE@@UEAAKXZ; PE export.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?HandleCallbackSequence@LRPC_BASE_CCALL@@MEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0);
}

// RVA 0x9ADB0; ?HandlePipeAckBuffer@LRPC_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0);
}

// RVA 0x9ADB0; ?IsCallbackDataPresent@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?IsClientReceiver@LRPC_PIPE_RECEIVER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?IsClientSender@LRPC_SERVER_PIPE_SENDER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?IsFastBindingHandle@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?IsSystemHandleSet@CALL@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t CALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?PrepareBindingHandle@SVR_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PE export.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0, p1);
}

// RVA 0x9ADB0; ?PrepareCallForCaching@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?RestoreKeepAlivesIfNecessary@BASE_CONNECTION@@UEAAJPEAXH@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0, p1);
}

// RVA 0x9ADB0; ?TestCancel@CALL@@UEAAIXZ; PE export.
[[nodiscard]] inline std::uint32_t CALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self);
}

// RVA 0x9ADB0; ?TurnOnKeepAlivesTemp@BASE_CONNECTION@@UEAAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADB0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9AE20; ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_5e43a2661d3569aa(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AE20U)));
    target(self);
}

// RVA 0x9AF30; ?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AF30U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9B000; ?SwapTokenIfNecessary@@YAHPEAVOSF_BINDING_HANDLE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenIfNecessary(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B000U)));
    return target(p0, p1);
}

// RVA 0x9B040; ?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B040U)));
    target(self, p0);
}

// RVA 0x9B080; ?IsIoStarting@BASE_CONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_IsIoStarting(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B080U)));
    return target(self);
}

// RVA 0x9B0B0; ?NdrpFreeMemoryList@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeMemoryList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B0B0U)));
    target(p0);
}

// RVA 0x9B214; ?RpcpApplyIFEOConfigurations@@YAXXZ; PDB internal.
inline void global_RpcpApplyIFEOConfigurations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B214U)));
    target();
}

// RVA 0x9B274; ?HandleConnectionClose@LRPC_CASSOCIATION@@AEAAXKH@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleConnectionClose(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B274U)));
    target(self, p0, p1);
}

// RVA 0x9B338; ?AddPContext@OSF_CCONNECTION@@QEAAHPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddPContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B338U)));
    return target(self, p0);
}

// RVA 0x9B380; ?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B380U)));
    target(self, p0);
}

// RVA 0x9B3AC; ?FreeSCall@OSF_SCONNECTION@@QEAAXPEAVOSF_SCALL@@H@Z; PDB internal.
inline void OSF_SCONNECTION_FreeSCall(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B3ACU)));
    target(self, p0, p1);
}

// RVA 0x9B4F4; ?IsRpcProtocolSequenceSupported@@YAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsRpcProtocolSequenceSupported(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B4F4U)));
    return target(p0);
}

// RVA 0x9B62C; ?RpcConfigInquireProtocolSequences@@YAJPEAPEAU_RPC_PROTSEQ_VECTORW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcConfigInquireProtocolSequences(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B62CU)));
    return target(p0);
}

// RVA 0x9B80C; ?HandlePipeAck@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandlePipeAck(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B80CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9B8C4; ?HandlePipeAckOrPull@LRPC_SASSOCIATION@@QEAAJPEAPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B8C4U)));
    return target(self, p0);
}

// RVA 0x9B9E4; ?HandleCommonFailure@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCommonFailure(void* self, std::int32_t p0, void* p1, void* p2, std::int32_t p3, std::int32_t p4, std::int32_t p5) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B9E4U)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x9BA50; ?HandleFailureNoAssociation@LRPC_ADDRESS@@QEAAXJPEAU_PORT_MESSAGE@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleFailureNoAssociation(void* self, std::int32_t p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BA50U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9BB20; ?NdrConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BB20U)));
    target(p0, p1, p2);
}

// RVA 0x9BC80; ?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BC80U)));
    target(self, p0);
}

// RVA 0x9BC90; ?CheckLrpcBindingAndUseNDR20@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBindingAndUseNDR20(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BC90U)));
    return target(p0, p1);
}

// RVA 0x9BE2C; ?TransferDefaultSecurityContextToCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransferDefaultSecurityContextToCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BE2CU)));
    target(self, p0);
}

// RVA 0x9BE74; ?AlpcCreateReservedMessage@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcCreateReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BE74U)));
    return target(self);
}

// RVA 0x9BFD0; ?FreeObject@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BFD0U)));
    target(self);
}

// RVA 0x9C008; ?Free@BCache2@@QEAAXPEAX@Z; PDB internal.
inline void BCache2_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C008U)));
    target(self, p0);
}

// RVA 0x9C0F0; ?GetRpcIdleTimerWindow@@YAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetRpcIdleTimerWindow() {
    using Fn = std::uint32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C0F0U)));
    return target();
}

// RVA 0x9C160; ?CompleteListen@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C160U)));
    return target(self);
}

// RVA 0x9C230; ?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C230U)));
    target(self);
}

// RVA 0x9C380; ?CancelCallIfThere@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_CancelCallIfThere(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C380U)));
    target(self, p0);
}

// RVA 0x9C418; ?TakeOffQueue@QUEUE@@QEAAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline void* QUEUE_TakeOffQueue(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C418U)));
    return target(self, p0);
}

// RVA 0x9C4CC; ?AlpcFreeView@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C4CCU)));
    target(self, p0);
}

// RVA 0x9C520; ?ReceiveReply@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReceiveReply(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C520U)));
    return target(self, p0, p1);
}

// RVA 0x9C7D0; ?TransReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReceive(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C7D0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9C88C; ?SignalSync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalSync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C88CU)));
    target(self, p0);
}

// RVA 0x9C8E0; ?I_RpcInitNdrImports@@YAXPEAPEBU_NDR_CALLBACK_ROUTINES_TABLE@@@Z; PE export.
inline void global_I_RpcInitNdrImports(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C8E0U)));
    target(p0);
}

// RVA 0x9C930; ?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C930U)));
    return target(self);
}

// RVA 0x9C960; ?CompareSPNAndSID@CLIENT_AUTH_INFO@@QEBAJPEBU1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CompareSPNAndSID(const void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C960U)));
    return target(self, p0, p1);
}

// RVA 0x9CAA0; ?CO_Send@@YAJPEAXIPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Send(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CAA0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9CBE0; ?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CBE0U)));
    return target(self, p0);
}

// RVA 0x9CCC8; ?RetryCall@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_RetryCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CCC8U)));
    return target(self);
}

// RVA 0x9CDC0; ?Ndr64EmbeddedUserMarshallBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshallBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CDC0U)));
    target(p0, p1, p2);
}

// RVA 0x9CDD0; ?Ndr64NonConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64NonConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CDD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x9CE40; ?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncSend(void* self, void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CE40U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9CFD8; ?GetListOfAvaialbleBindings@OSF_CCALL@@QEAAPEAVOSF_BINDING@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetListOfAvaialbleBindings(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CFD8U)));
    return target(self, p0);
}

// RVA 0x9D000; ?EndActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_EndActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D000U)));
    target(self);
}

// RVA 0x9D08C; ?RestartIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_RestartIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D08CU)));
    target(self);
}

// RVA 0x9D0D0; ?RpcpInterfaceGroupIdleTimerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_RpcpInterfaceGroupIdleTimerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D0D0U)));
    target(p0, p1, p2);
}

// RVA 0x9D11C; ?BeginActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_BeginActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D11CU)));
    target(self);
}

// RVA 0x9D1CC; ?PostIdleChangeNotification@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PostIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D1CCU)));
    target(self);
}

// RVA 0x9D20C; ?HandleReply@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D20CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9D2A0; ?HandleCallbackReply@LRPC_SCALL@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SCALL_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D2A0U)));
    target(self, p0, p1, p2);
}

// RVA 0x9D2FC; ?ValidateCallbackReply@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@PEAPEAVCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackReply(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D2FCU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x9D478; ?FreePeerResponseIfNecessary@LRPC_CALLBACK@@QEAAXXZ; PDB internal.
inline void LRPC_CALLBACK_FreePeerResponseIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D478U)));
    target(self);
}

// RVA 0x9D4C0; ?FatalLookupErrorEncountered@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_FatalLookupErrorEncountered(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D4C0U)));
    return target(self);
}

// RVA 0x9D690; ?HandleCallbackRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCallbackRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D690U)));
    target(self, p0, p1, p2);
}

// RVA 0x9D71C; ?HandleCallbackRequest@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D71CU)));
    target(self, p0, p1);
}

// RVA 0x9D82C; ?ValidateCallbackRequest@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@HPEAPEAU_LRPC_RESPONSE_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackRequest(void* p0, void* p1, void* p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D82CU)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9D97C; ?HandleCallbackRequest@LRPC_CALLBACK@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D97CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9D9F0; ?FreeEmergencyOrNormalMessageWithCompletionList@@YAXPEAVLRPC_ADDRESS@@PEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessageWithCompletionList(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D9F0U)));
    target(p0, p1);
}

// RVA 0x9DA20; ?IsSecure@RPC_INTERFACE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecure(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DA20U)));
    return target(self);
}

// RVA 0x9DAD8; ?TransQueryClientNetworkAddress@OSF_SCONNECTION@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientNetworkAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DAD8U)));
    return target(self, p0);
}

// RVA 0x9DB00; ?GetRpcVerifierSettings@@YAPEAU_tRpcVerifierSettings@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetRpcVerifierSettings() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DB00U)));
    return target();
}

// RVA 0x9DB10; ?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DB10U)));
    return target(self);
}

// RVA 0x9DB48; ?FindInterfaceManager@RPC_INTERFACE@@QEAAPEAVRPC_INTERFACE_MANAGER@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_FindInterfaceManager(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DB48U)));
    return target(self, p0);
}

// RVA 0x9DB90; ?I_RpcMgmtQueryDedicatedThreadPool@@YAEXZ; PE export.
[[nodiscard]] inline std::uint8_t global_I_RpcMgmtQueryDedicatedThreadPool() {
    using Fn = std::uint8_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DB90U)));
    return target();
}

// RVA 0x9DC58; ?RemoveAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@HPEAV2@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_RemoveAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DC58U)));
    return target(self, p0, p1);
}

// RVA 0x9DCC0; ?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DCC0U)));
    return target(self, p0, p1);
}

// RVA 0x9DE2C; ?GetCoalescedBuffer@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetCoalescedBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DE2CU)));
    return target(self, p0);
}

// RVA 0x9E060; ?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E060U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9E060; ?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E060U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9E060; ?WS_CONNECTION__Send@@YAJPEAVWS_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Send(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E060U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9E090; ?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E090U)));
    return target(self, p0);
}

// RVA 0x9E0B0; ?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E0B0U)));
    return target(self, p0);
}

// RVA 0x9E100; ?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void OSF_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E100U)));
    target(self, p0);
}

// RVA 0x9E118; ?CompletionListNeedsActivating@LRPC_ADDRESS@@QEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompletionListNeedsActivating(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E118U)));
    target(self);
}

// RVA 0x9E378; ?AddAddressToLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_AddAddressToLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E378U)));
    target(self);
}

// RVA 0x9E3EC; ?FindAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@KPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_FindAssociation(void* self, std::uint32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E3ECU)));
    return target(self, p0, p1);
}

// RVA 0x9E4B4; ?IsMyAssocGroupId@OSF_ASSOCIATION@@QEAAHKPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ASSOCIATION_IsMyAssocGroupId(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E4B4U)));
    return target(self, p0, p1);
}

// RVA 0x9E590; ?ServerListen@RPC_SERVER@@QEAAJIII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ServerListen(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E590U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9E6F0; ?NdrSupplementComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E6F0U)));
    target(p0, p1, p2);
}

// RVA 0x9E770; ?Ndr64EmbeddedUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E770U)));
    target(p0, p1);
}

// RVA 0x9E7C8; ?WS_TurnOnOffKeepAlivesWorker@@YAJPEAXHHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_TurnOnOffKeepAlivesWorker(void* p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E7C8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x9E950; ?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E950U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9EB28; ?IsSupportedHttpTransAuthInfo@CLIENT_AUTH_INFO@@QEBAHPEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsSupportedHttpTransAuthInfo(const void* self, const void* p0) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EB28U)));
    return target(self, p0);
}

// RVA 0x9EB90; ?TransConnectionAllocatePacket@@YAPEAEPEAXI@Z; PE export.
[[nodiscard]] inline void* global_TransConnectionAllocatePacket(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EB90U)));
    return target(p0, p1);
}

// RVA 0x9EBB4; ?InitializeThirdLeg@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@KPEAU_SecBufferDesc@@1@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeThirdLeg(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EBB4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9EF70; ?InitializeFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAGKPEAU_SecBufferDesc@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeFirstTime(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EF70U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9F3D8; ?SetMaximumLengths@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SetMaximumLengths(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F3D8U)));
    return target(self);
}

// RVA 0x9F590; ?PerformIdleChangeNotification@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PerformIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F590U)));
    target(self);
}

// RVA 0x9F660; ?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F660U)));
    return target(self);
}

// RVA 0x9F670; ?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F670U)));
    target(self, p0);
}

// RVA 0x9F760; ?NdrContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F760U)));
    target(p0, p1, p2);
}

// RVA 0x9F850; ?Ndr64EmbeddedUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F850U)));
    target(p0, p1, p2);
}

// RVA 0x9F860; ?HandleCallbackReply@LRPC_CALLBACK@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F860U)));
    target(self, p0, p1, p2);
}

// RVA 0x9FA00; ?RemoveAddressFromLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RemoveAddressFromLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA00U)));
    target(self);
}

// RVA 0x9FA80; ?GetDefaultEffectiveOnly@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA80U)));
    return target(self);
}

// RVA 0x9FA80; ?IsClientReceiver@LRPC_CLIENT_PIPE_RECEIVER@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CLIENT_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA80U)));
    return target(self);
}

// RVA 0x9FA80; ?IsClientSender@LRPC_PIPE_SENDER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA80U)));
    return target(self);
}

// RVA 0x9FA80; ?IsFastBindingHandle@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA80U)));
    return target(self);
}

// RVA 0x9FA80; ?IsSyncCall@MESSAGE_OBJECT@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA80U)));
    return target(self);
}

// RVA 0x9FAA0; ?SaveHeader@@YAHPEAPEAXPEAKPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SaveHeader(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FAA0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9FB30; ?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z; PE export.
inline void OSF_SCALL_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FB30U)));
    target(self, p0);
}

// RVA 0x9FB30; ?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z; PE export.
inline void OSF_SCONNECTION_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FB30U)));
    target(self, p0);
}

// RVA 0x9FB40; ?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FB40U)));
    return target(self, p0);
}

// RVA 0x9FC00; ?GlobalMutexClear@@YAXXZ; PDB internal.
inline void global_GlobalMutexClear() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FC00U)));
    target();
}

// RVA 0x9FC1C; ?EnableLrpcSecurityCacheCleanup@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableLrpcSecurityCacheCleanup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FC1CU)));
    return target();
}

// RVA 0x9FC70; ?Ndr64SystemHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FC70U)));
    target(p0, p1);
}

// RVA 0x9FD70; ?LrpcEpResolveCompleteRoutine@@YAXPEAVEP_LOOKUP@@@Z; PDB internal.
inline void global_LrpcEpResolveCompleteRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FD70U)));
    target(p0);
}

// RVA 0x9FD88; ?FindSecurityContext@OSF_SCONNECTION@@QEAAPEAVSSECURITY_CONTEXT@@KKK@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindSecurityContext(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void* (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FD88U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9FE20; ?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FE20U)));
    return target(self, p0);
}

// RVA 0x9FF00; ?ResolveBindingWorker@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBindingWorker(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FF00U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA0098; ?Server2003NegotiateDisable@@YAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Server2003NegotiateDisable(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0098U)));
    return target(p0);
}

// RVA 0xA0158; ?HandleRumpMessage@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0158U)));
    target(self, p0);
}

// RVA 0xA02E0; ?RpcpSignalEventRundownRoutine@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSignalEventRundownRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA02E0U)));
    target(p0);
}

// RVA 0xA06C8; ?FreeCell@CellHeap@@QEAAXPEAXPEAH@Z; PDB internal.
inline void CellHeap_FreeCell(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA06C8U)));
    target(self, p0, p1);
}

// RVA 0xA0930; ?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0930U)));
    return target(self, p0);
}

// RVA 0xA0B40; ?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void LRPC_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B40U)));
    target(self, p0, p1);
}

// RVA 0xA0BD8; ?GetStatusForTimeout@OSF_CCALL@@AEAAJPEAVOSF_BINDING_HANDLE@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetStatusForTimeout(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0BD8U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA0C50; ?HVSOCKET_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0C50U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0xA0DD8; ?HVSOCKET_ResolveVmId@@YAJPEAGPEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveVmId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0DD8U)));
    return target(p0, p1);
}

// RVA 0xA0EC0; ?COMMON_TowerConstruct@@YAJPEAD00PEAGPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerConstruct(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0EC0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xA1198; ?MapProtseq@@YAHPEBD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq_2(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1198U)));
    return target(p0);
}

// RVA 0xA1260; ?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1260U)));
    return target(self, p0);
}

// RVA 0xA12A0; ?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA12A0U)));
    return target(self, p0, p1);
}

// RVA 0xA13A4; ?SetFlagInterlockedOnce@CompositeFlags@@QEAAHI@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedOnce(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA13A4U)));
    return target(self, p0);
}

// RVA 0xA13CC; ?FreeCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_FreeCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA13CCU)));
    target(self);
}

// RVA 0xA1580; ?RundownContextHandles@RPCP_INTERFACE_GROUP@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void RPCP_INTERFACE_GROUP_RundownContextHandles(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1580U)));
    target(self, p0, p1);
}

// RVA 0xA15F0; ?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA15F0U)));
    return target(self);
}

// RVA 0xA1680; ?OsfMapRpcProtocolSequence@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_OsfMapRpcProtocolSequence(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1680U)));
    return target(p0, p1);
}

// RVA 0xA19AC; ?HandleAckOrNackCallback@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleAckOrNackCallback(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA19ACU)));
    target(self, p0, p1);
}

// RVA 0xA1A0C; ?HandleAckOrNackCallback@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1A0CU)));
    target(self, p0);
}

// RVA 0xA1AD8; ?HandleAckOrNackCallback@LRPC_SCALL@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1AD8U)));
    target(self, p0);
}

// RVA 0xA1C00; ?TransQueryServerIpAddress@OSF_CCONNECTION@@AEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransQueryServerIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1C00U)));
    target(self, p0);
}

// RVA 0xA1D50; ?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1D50U)));
    return target(self, p0);
}

// RVA 0xA1D50; ?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1D50U)));
    return target(self, p0);
}

// RVA 0xA1D90; ?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1D90U)));
    target(self, p0);
}

// RVA 0xA1E10; ?IsSecureClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsSecureClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1E10U)));
    return target(p0);
}

// RVA 0xA1EA8; ?TransSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSend(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1EA8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA2088; ?RpcpCopyUuidVector@@YAJPEAPEAU_UUID_VECTOR@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyUuidVector(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2088U)));
    return target(p0, p1);
}

// RVA 0xA2140; ?GetMachineAccountSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetMachineAccountSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2140U)));
    return target(p0);
}

// RVA 0xA2840; ?SANSend@SAN_CONNECTION@@QEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANSend(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2840U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA28B0; ?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA28B0U)));
    return target(self, p0);
}

// RVA 0xA2920; ?WS_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2920U)));
    return target(p0, p1);
}

// RVA 0xA2DE0; ?WS_SetSocketSendBuffersize@@YAJPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SetSocketSendBuffersize(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2DE0U)));
    return target(p0, p1);
}

// RVA 0xA2FA0; ?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FA0U)));
    target(self, p0);
}

// RVA 0xA2FE0; ?Abort@NMP_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FE0U)));
    return target(self);
}

// RVA 0xA2FE0; ?NMP_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FE0U)));
    return target(p0);
}

// RVA 0xA2FE0; ?NMP_CONNECTION__Abort@@YAJPEAVNMP_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FE0U)));
    return target(p0);
}

// RVA 0xA2FF0; ?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FF0U)));
    target(self, p0);
}

// RVA 0xA31EC; ?FreeSecurityQOSThunk@@YAXPEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
inline void global_FreeSecurityQOSThunk(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA31ECU)));
    target(p0);
}

// RVA 0xA3270; ?TCP_QueryLocalAddress@@YAJPEAX0PEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryLocalAddress(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3270U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA32D8; ?MapStatusCode@@YAJJQEBJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapStatusCode(std::int32_t p0, const void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, const void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA32D8U)));
    return target(p0, p1, p2);
}

// RVA 0xA3410; ?LrpcServerHandleDeleteFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_DELETE_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleDeleteFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3410U)));
    target(p0, p1, p2);
}

// RVA 0xA3428; ?GetProtocolSequence@OSF_BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3428U)));
    return target(self);
}

// RVA 0xA3450; ?Ndr64XmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3450U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA3610; ?NdrUDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrUDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3610U)));
    target(p0, p1, p2);
}

// RVA 0xA3670; ?RpcpClearThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpClearThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3670U)));
    target();
}

// RVA 0xA3730; ?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3730U)));
    return target(self);
}

// RVA 0xA3750; ?RpcpSetThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpSetThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3750U)));
    target();
}

// RVA 0xA3814; ?AddObjectToList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3814U)));
    target(self, p0);
}

// RVA 0xA3880; ?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3880U)));
    return target(self);
}

// RVA 0xA38B0; ?InternalAllocate@NONOICF_POINTER_QUEUE_STATE@@AEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_InternalAllocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA38B0U)));
    return target(self);
}

// RVA 0xA39A0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA39A0U)));
    return target(self, p0);
}

// RVA 0xA39A0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA39A0U)));
    return target(self, p0);
}

// RVA 0xA39A0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA39A0U)));
    return target(self, p0);
}

// RVA 0xA39B0; ?GetNextNormalizedSid@@YAHPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetNextNormalizedSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA39B0U)));
    return target(p0, p1);
}

// RVA 0xA3A00; ?NdrUDTSimpleTypeMarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3A00U)));
    return target(p0, p1, p2);
}

// RVA 0xA3A40; ?OsfCreateRpcAddress@@YAPEAVRPC_ADDRESS@@PEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline void* global_OsfCreateRpcAddress(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3A40U)));
    return target(p0);
}

// RVA 0xA3D30; ?WS_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3D30U)));
    return target(p0, p1);
}

// RVA 0xA3DAC; ?GetEntryPoint@DLL@@QEAAPEAXPEAD@Z; PDB internal.
[[nodiscard]] inline void* DLL_GetEntryPoint(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3DACU)));
    return target(self, p0);
}

// RVA 0xA3DD0; ?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3DD0U)));
    return target(self, p0, p1);
}

// RVA 0xA3E6C; ?NMP_BuildDefaultDaclForPipe@@YAJPEAXPEAPEAU_ACL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_BuildDefaultDaclForPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3E6CU)));
    return target(p0, p1);
}

// RVA 0xA4300; ?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4300U)));
    return target(self, p0);
}

// RVA 0xA4320; ?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4320U)));
    return target(self, p0, p1);
}

// RVA 0xA4390; ?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4390U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA4440; ?SANReceive@SAN_CONNECTION@@QEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4440U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA44D0; ?HandlePipeFault@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeFault(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA44D0U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA45E0; ?AsyncPipeReceive@LRPC_BASE_CCALL@@IEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncPipeReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA45E0U)));
    return target(self, p0, p1);
}

// RVA 0xA48E4; ?KillPipe@LRPC_BASE_CCALL@@QEAAXJH@Z; PDB internal.
inline void LRPC_BASE_CCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA48E4U)));
    target(self, p0, p1);
}

// RVA 0xA4CAC; ?KillPipe@LRPC_C_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_OUT_PIPE_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4CACU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA4DE0; ?AckAndFreePipeBuffers@LRPC_BASE_CCALL@@IEAAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AckAndFreePipeBuffers(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4DE0U)));
    return target(self, p0);
}

// RVA 0xA4FE0; ?KillPipe@LRPC_PIPE_ERROR_INFO@@QEAAXJPEAUtagExtendedErrorInfo@@H@Z; PDB internal.
inline void LRPC_PIPE_ERROR_INFO_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4FE0U)));
    target(self, p0, p1, p2);
}

// RVA 0xA505C; ?KillPipe@LRPC_S_OUT_PIPE@@QEAAXJHPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_S_OUT_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA505CU)));
    target(self, p0, p1, p2);
}

// RVA 0xA5140; ?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5140U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA5320; ?ConvertRuntimeTimeoutToWSTimeout@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_ConvertRuntimeTimeoutToWSTimeout(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5320U)));
    return target(p0);
}

// RVA 0xA5334; ?DestroyContextHandlesForInterface@ASSOCIATION_HANDLE@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void ASSOCIATION_HANDLE_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5334U)));
    target(self, p0, p1);
}

// RVA 0xA5360; ?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5360U)));
    return target(self, p0, p1);
}

// RVA 0xA5388; ?GetActualAuthService@OSF_SCALL@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetActualAuthService(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5388U)));
    return target(self, p0);
}

// RVA 0xA53D0; ?TCP_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA53D0U)));
    return target(p0, p1);
}

// RVA 0xA5474; ?AlpcSetPortFlags@@YAXPEAXK@Z; PDB internal.
inline void global_AlpcSetPortFlags(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5474U)));
    target(p0, p1);
}

// RVA 0xA5508; ?ResolveEndpointWithEpMapper@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveEndpointWithEpMapper(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5508U)));
    return target(self, p0);
}

// RVA 0xA5560; ?ValidateAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5560U)));
    return target(p0);
}

// RVA 0xA558C; ?COMMON_ListenForPNPNotifications@@YAXXZ; PDB internal.
inline void global_COMMON_ListenForPNPNotifications() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA558CU)));
    target();
}

// RVA 0xA57D4; ?AllocateCCall@OSF_CCONNECTION@@QEAAJPEAPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AllocateCCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA57D4U)));
    return target(self, p0);
}

// RVA 0xA58E0; ?IfgroupIdleChangeNotificationWorkerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z; PDB internal.
inline void global_IfgroupIdleChangeNotificationWorkerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA58E0U)));
    target(p0, p1, p2);
}

// RVA 0xA58F0; ?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA58F0U)));
    return target(self);
}

// RVA 0xA5940; ?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5940U)));
    return target(self, p0);
}

// RVA 0xA5960; ?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5960U)));
    return target(self, p0, p1);
}

// RVA 0xA5974; ?HandlePnPStateChange@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_HandlePnPStateChange() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5974U)));
    return target();
}

// RVA 0xA5A5C; ?HandleProtocolChange@TransportProtocol@@QEAAXPEAU_WSAPROTOCOL_INFOW@@HH@Z; PDB internal.
inline void TransportProtocol_HandleProtocolChange(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5A5CU)));
    target(self, p0, p1, p2);
}

// RVA 0xA5D20; ?WS_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5D20U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA5D30; ?NdrpConformantVaryingArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5D30U)));
    return target(p0, p1);
}

// RVA 0xA5ED0; ?NMP_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5ED0U)));
    return target(p0);
}

// RVA 0xA5ED0; ?WS_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_WS_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5ED0U)));
    return target(p0);
}

// RVA 0xA5EE0; ?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5EE0U)));
    return target(self, p0);
}

// RVA 0xA5F00; ?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5F00U)));
    target(self, p0);
}

// RVA 0xA6020; ?WS_SubmitAccept@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_WS_SubmitAccept(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6020U)));
    target(p0);
}

// RVA 0xA620C; ?NdrPipesInitialize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAVNDR_PIPE_HELPER@@PEAU_NDR_ALLOCA_CONTEXT@@@Z; PDB internal.
inline void global_NdrPipesInitialize(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA620CU)));
    target(p0, p1, p2);
}

// RVA 0xA6750; ?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6750U)));
    target(self);
}

// RVA 0xA676C; ?HandleCallbackReplyResponse@LRPC_CCALL@@QEAAHJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackReplyResponse(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA676CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xA67E4; ?GetSelectiveBindingSettings@@YAKPEAW4SB_VER@@PEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSettings(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA67E4U)));
    return target(p0, p1, p2);
}

// RVA 0xA688C; ?GetSelectiveBindingBuffer@@YAKPEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingBuffer(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA688CU)));
    return target(p0, p1);
}

// RVA 0xA6B04; ?ValidateHttpCredentialsCommon@@YAJPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateHttpCredentialsCommon(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6B04U)));
    return target(p0);
}

// RVA 0xA6BE0; ?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6BE0U)));
    return target(self, p0);
}

// RVA 0xA6BF4; ?ThunkSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@PEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ThunkSecurityQOS(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6BF4U)));
    return target(p0, p1);
}

// RVA 0xA6F80; ?FreeObject@OSF_CCALL@@UEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6F80U)));
    target(self);
}

// RVA 0xA6FA0; ?AsyncPipeSend@LRPC_SCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncPipeSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6FA0U)));
    return target(self, p0);
}

// RVA 0xA7200; ?FreePipeChunk@LRPC_SCALL@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1K@Z; PDB internal.
inline void LRPC_SCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7200U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA726C; ?HandlePipeAck@LRPC_BASE_CCALL@@QEAAXPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeAck(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA726CU)));
    target(self, p0, p1, p2);
}

// RVA 0xA7468; ?PipeAckReceived@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@PEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@PEA_KPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_PipeAckReceived(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7468U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA76E8; ?ClearPipeMutex@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_ClearPipeMutex(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA76E8U)));
    target(self);
}

// RVA 0xA7708; ?RequestPipeMutex@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_RequestPipeMutex(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7708U)));
    target(self);
}

// RVA 0xA7728; ?RpcpErrorAddRecord@@YAXKJGPEAG0@Z; PDB internal.
inline void global_RpcpErrorAddRecord_8(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7728U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA7870; ?NdrTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7870U)));
    target(p0, p1, p2);
}

// RVA 0xA7A40; ?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void NONOICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7A40U)));
    target(self, p0);
}

// RVA 0xA7A60; ?WS_Open@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Open(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7A60U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA7AC8; ?CFCallDispatchFailure@LRPC_SASSOCIATION@@QEAAHPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_CFCallDispatchFailure(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7AC8U)));
    return target(self, p0);
}

// RVA 0xA7B30; ?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7B30U)));
    target(self);
}

// RVA 0xA7B6C; ?RemoveObjectFromList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_RemoveObjectFromList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7B6CU)));
    target(self, p0);
}

// RVA 0xA7BE0; ?NdrpPipesInitialize32@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize32(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7BE0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA7CB4; ?NdrpPipesInitialize64@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize64(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7CB4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA7F3C; ?HandlePipeChunk@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeChunk(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7F3CU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA824C; ?CleanupFailedCall@OSF_SCALL@@QEAAHJPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CleanupFailedCall(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA824CU)));
    return target(self, p0, p1);
}

// RVA 0xA8380; ?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8380U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA83A0; ?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA83A0U)));
    return target(self, p0);
}

// RVA 0xA83B0; ?NdrMarkNextActivePipe@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrMarkNextActivePipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA83B0U)));
    target(p0);
}

// RVA 0xA8550; ?RemoveRecursiveCall@LRPC_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RemoveRecursiveCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8550U)));
    target(self, p0);
}

// RVA 0xA85B0; ?COMMON_ResubmitListenCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_COMMON_ResubmitListenCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA85B0U)));
    target(p0, p1, p2);
}

// RVA 0xA85DC; ?SendAlterContextPDU@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendAlterContextPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA85DCU)));
    return target(self);
}

// RVA 0xA8710; ?RpcpGetEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8710U)));
    return target();
}

// RVA 0xA878C; ?NdrPartialSend@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrPartialSend(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA878CU)));
    target(p0, p1);
}

// RVA 0xA882C; ?ReleaseCausalOrder@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_ReleaseCausalOrder(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA882CU)));
    target(self);
}

// RVA 0xA8888; ?HandlePipePull@LRPC_BASE_CCALL@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipePull(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8888U)));
    target(self, p0, p1, p2);
}

// RVA 0xA8954; ?GetSelectiveBindingVersion@@YAKKPEAXPEAW4SB_VER@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingVersion(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8954U)));
    return target(p0, p1, p2);
}

// RVA 0xA89B4; ?AckAndFreePipeBuffers@LRPC_SCALL@@AEAAXPEAU_LIST_ENTRY@@HJ@Z; PDB internal.
inline void LRPC_SCALL_AckAndFreePipeBuffers(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA89B4U)));
    target(self, p0, p1, p2);
}

// RVA 0xA8C38; ?NdrpProcHeaderUnmarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8C38U)));
    target(p0);
}

// RVA 0xA8D50; ?CompleteSecurityToken@SECURITY_CONTEXT@@QEAAJPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CompleteSecurityToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8D50U)));
    return target(self, p0);
}

// RVA 0xA8ED0; ?RejectNewConnectionRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_RejectNewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8ED0U)));
    target(self, p0, p1);
}

// RVA 0xA8F80; ?InquireProcNum@OSF_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t OSF_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8F80U)));
    return target(self);
}

// RVA 0xA935C; ?InitializeCellHeap@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeCellHeap() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA935CU)));
    return target();
}

// RVA 0xA95E0; ?OsfBindToServer@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfBindToServer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA95E0U)));
    target(p0, p1);
}

// RVA 0xA9610; ?NdrpLogAllocateLeakEvent@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpLogAllocateLeakEvent(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9610U)));
    target(p0);
}

// RVA 0xA96E4; ?SqmCallRecv@@YAXHKHK@Z; PDB internal.
inline void global_SqmCallRecv(std::int32_t p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA96E4U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA9860; ?NdrSystemHandleMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9860U)));
    return target(p0, p1);
}

// RVA 0xA98AC; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_195a20b003b6b8fb(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA98ACU)));
    target(p0, p1, p2, p3);
}

// RVA 0xA9AF0; ?SqmCallRecvNdr@@YAXHH@Z; PDB internal.
inline void global_SqmCallRecvNdr(std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9AF0U)));
    target(p0, p1);
}

// RVA 0xA9B64; ?UpdateDataPoint@@YAXPECKK@Z; PDB internal.
inline void global_UpdateDataPoint(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9B64U)));
    target(p0, p1);
}

// RVA 0xA9BA4; ?ProcessFaultPacket@@YAJPEAUrpcconn_fault@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ProcessFaultPacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9BA4U)));
    return target(p0, p1);
}

// RVA 0xA9D54; ?ProcessComplexTSend@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTSend(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9D54U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA9DD0; ?IsAsyncPipeCallBeforePull@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePull(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9DD0U)));
    return target(self);
}

// RVA 0xA9E5C; ?InqRemoteConnAddress@OSF_SCONNECTION@@QEAAJPEAXPEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_InqRemoteConnAddress(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9E5CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xA9F28; ?GetCreateAllocationContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetCreateAllocationContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9F28U)));
    return target();
}

// RVA 0xA9FF4; ?GetAllocContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetAllocContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9FF4U)));
    return target();
}

// RVA 0xAA084; ?RecordCausalFlowOOMDispatchFailure@LRPC_SCAUSAL_FLOW@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordCausalFlowOOMDispatchFailure(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA084U)));
    return target(self, p0);
}

// RVA 0xAA194; ?MakeSureWeHaveNonPipeArgs@@YAXPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_MakeSureWeHaveNonPipeArgs(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA194U)));
    target(p0, p1);
}

// RVA 0xAA220; ?AcquireCredentials@RPC_SERVER@@QEAAJKKPEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AcquireCredentials(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA220U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAA2E4; ?DeletePContext@OSF_CCONNECTION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CCONNECTION_DeletePContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA2E4U)));
    target(self, p0);
}

// RVA 0xAA350; ?NdrOiSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrOiSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA350U)));
    target(p0, p1, p2, p3);
}

// RVA 0xAA4AC; ?RpcpLookupAccountSid@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA4ACU)));
    return target(p0, p1);
}

// RVA 0xAA768; ?NdrIsAppDoneWithPipes@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrIsAppDoneWithPipes(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA768U)));
    target(p0);
}

// RVA 0xAA7C0; ?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA7C0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAA8E0; ?RpcpErrorAddRecord@@YAXKJGKKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_9(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA8E0U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xAA968; ?ShouldSkipLogging@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ShouldSkipLogging(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA968U)));
    return target(p0);
}

// RVA 0xAA9B0; ?SendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA9B0U)));
    target(self, p0, p1);
}

// RVA 0xAAA00; ?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA00U)));
    return target(self);
}

// RVA 0xAAA0C; ?FreeSendContextFromReceive@LRPC_BASE_CCALL@@IEAAXPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeSendContextFromReceive(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA0CU)));
    target(self, p0);
}

// RVA 0xAAA48; ?MaybeQueueThisCall@OSF_SCONNECTION@@QEAAHPEAVOSF_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_MaybeQueueThisCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA48U)));
    return target(self, p0);
}

// RVA 0xAAB04; ?RpcpErrorAddRecord@@YAXKJGKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_10(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAB04U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xAAB7C; ?SameSecurityDescriptor@RPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAB7CU)));
    return target(self, p0);
}

// RVA 0xAAC38; ?NdrpGetDisableClientHardeningAndLog@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpGetDisableClientHardeningAndLog() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAC38U)));
    return target();
}

// RVA 0xAAC84; ?NdrpLogMCCPEvent@@YAXXZ; PDB internal.
inline void global_NdrpLogMCCPEvent() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAC84U)));
    target();
}

// RVA 0xAAD18; ?GetAnonymousToken@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_GetAnonymousToken() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAD18U)));
    return target();
}

// RVA 0xAAD88; ?AbortCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_AbortCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAD88U)));
    target(self);
}

// RVA 0xAAE90; ?LrpcServerHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAE90U)));
    target(p0, p1, p2);
}

// RVA 0xAAEA0; ?Ndr64ConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAEA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xAAF44; ?AnsiToUnicodeString@@YAJPEAEPEAU_UNICODE_STRING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AnsiToUnicodeString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAF44U)));
    return target(p0, p1);
}

// RVA 0xAAF9C; ?RemoveInterface@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RemoveInterface(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAF9CU)));
    return target(self, p0);
}

// RVA 0xAAFC4; ?NotifyAssociationClosePendingForCallback@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_NotifyAssociationClosePendingForCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAFC4U)));
    target(self);
}

// RVA 0xAB02C; ?DoesBindingForInterfaceExist@OSF_CASSOCIATION@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_DoesBindingForInterfaceExist(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB02CU)));
    return target(self, p0);
}

// RVA 0xAB124; ?SetExtendedError@@YAXJ@Z; PDB internal.
inline void global_SetExtendedError(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB124U)));
    target(p0);
}

// RVA 0xAB15C; ?WaitServerListen@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitServerListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB15CU)));
    return target(self);
}

// RVA 0xAB1D8; ?FullReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAX@Z0@Z; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitAsync(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB1D8U)));
    target(self, p0, p1);
}

// RVA 0xAB224; ?TransQueryClientIpAddress@OSF_SCONNECTION@@QEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_SCONNECTION_TransQueryClientIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB224U)));
    target(self, p0);
}

// RVA 0xAB254; ?Cleanup@RPCP_ALPC_HANDLE_ATTR@@QEAAXXZ; PDB internal.
inline void RPCP_ALPC_HANDLE_ATTR_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB254U)));
    target(self);
}

// RVA 0xAB290; ?TransConnectionReallocPacket@@YAJPEAXPEAPEAEII@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransConnectionReallocPacket(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB290U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xAB29C; ?NdrpDisableClientHarden@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpDisableClientHarden() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB29CU)));
    return target();
}

// RVA 0xAB3A0; ?NMP_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_NMP_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB3A0U)));
    target(p0);
}

// RVA 0xAB44C; ?DoWork@BCache2@@QEAAXXZ; PDB internal.
inline void BCache2_DoWork(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB44CU)));
    target(self);
}

// RVA 0xAB4A0; ?InitRpcTLS@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitRpcTLS() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB4A0U)));
    return target();
}

// RVA 0xAB4C0; ?PrepareMachineAccountSid@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareMachineAccountSid() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB4C0U)));
    return target();
}

// RVA 0xAB4F8; ?ImpersonateFromCallbackData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateFromCallbackData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB4F8U)));
    return target(self);
}

// RVA 0xAB540; ?ThreadHandle@THREAD@@QEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* THREAD_ThreadHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB540U)));
    return target(self);
}

// RVA 0xAB578; ?RemoveObjectFromProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB578U)));
    target(p0);
}

// RVA 0xAB5D8; ?NdrpCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrpCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB5D8U)));
    target(p0, p1, p2);
}

// RVA 0xAB6A0; ?DecryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DecryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB6A0U)));
    return target(p0);
}

// RVA 0xAB6C8; ?Ndr64pIsStructStringTerminator@@YAHPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pIsStructStringTerminator(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB6C8U)));
    return target(p0, p1);
}

// RVA 0xAB6F0; ?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB6F0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB710; ?NdrGetPipeBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@KPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NdrGetPipeBuffer(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB710U)));
    return target(p0, p1, p2);
}

// RVA 0xAB794; ?TransSetSendBufferSize@OSF_SCONNECTION@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSetSendBufferSize(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB794U)));
    return target(self, p0);
}

// RVA 0xAB7B8; ?CheckVerificationTrailer@OSF_SCALL@@QEAAHPEAE0PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CheckVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB7B8U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB814; ?NdrpUserMemoryValidate@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpUserMemoryValidate(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB814U)));
    target(p0, p1, p2);
}

// RVA 0xAB860; ?AcceptThirdLeg@OSF_SCONNECTION@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB860U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB94C; ?DuplicateHttpTransportCredentials@@YAPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_V3_W@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateHttpTransportCredentials(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB94CU)));
    return target(p0);
}

// RVA 0xAB970; ?SAN_CONNECTION__SANSend@@YAJPEAVSAN_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANSend(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB970U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xAB970; ?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB970U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAB970; ?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB970U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAC648; ?InitializeRpcVerifier@@YAXXZ; PDB internal.
inline void global_InitializeRpcVerifier() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC648U)));
    target();
}

// RVA 0xACEF4; ?LoadRpcShim@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadRpcShim() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACEF4U)));
    return target();
}

// RVA 0xADB68; ?AgeOldestCachedSContext@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_AgeOldestCachedSContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADB68U)));
    target(self);
}

// RVA 0xADDD0; ?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADDD0U)));
    return target(self, p0, p1);
}

// RVA 0xADFB0; ?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADFB0U)));
    target(self);
}

// RVA 0xADFE8; ?CleanupSparsePipes@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADFE8U)));
    target(self);
}

// RVA 0xAE1CC; ?FaultAlpcPipeAck@LRPC_ADDRESS@@QEAAXPEAU_LRPC_PIPE_ACK@@J@Z; PDB internal.
inline void LRPC_ADDRESS_FaultAlpcPipeAck(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE1CCU)));
    target(self, p0, p1);
}

// RVA 0xAE2B0; ?AbortAsyncCall@CALL@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?AbortAsyncCall@MESSAGE_OBJECT@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?AsyncReceive@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1);
}

// RVA 0xAE2B0; ?AsyncSend@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?Bind@BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1);
}

// RVA 0xAE2B0; ?FindOrCreateAuditCacheEntry@SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1);
}

// RVA 0xAE2B0; ?GetCallStatus@MESSAGE_OBJECT@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self);
}

// RVA 0xAE2B0; ?GetSystemHandle@CALL@@UEAAJKEKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xAE2B0; ?ImpersonateClientContainer@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self);
}

// RVA 0xAE2B0; ?InqClientTransportIdentity@SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?InqSecurityContext@CALL@@UEAAJPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?InqSecurityContextKeyInfo@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?IsServerLocal@BINDING_HANDLE@@UEAAJPEAI@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?MarshalBindingHandleAndInterfaceForNDF@BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAE2B0; ?ReallocPipeBuffer@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1);
}

// RVA 0xAE2B0; ?RevertContainerImpersonation@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self);
}

// RVA 0xAE2B0; ?SetAsyncHandle@MESSAGE_OBJECT@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?TurnOnOffKeepAlives@SCALL@@UEAAJHKK@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAE2C0; ?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2C0U)));
    target(self, p0);
}

// RVA 0xAE300; ?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE300U)));
    return target(self, p0, p1);
}

// RVA 0xAE360; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE360U)));
    return target(self, p0);
}

// RVA 0xAE360; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE360U)));
    return target(self, p0);
}

// RVA 0xAE39C; ?HandleBrokenPipeMessage@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleBrokenPipeMessage(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE39CU)));
    target(self, p0, p1);
}

// RVA 0xAE46C; ?HandlePipeAckOrPull@LRPC_SCALL@@QEAAJPEAPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE46CU)));
    return target(self, p0);
}

// RVA 0xAE578; ?HandleRumpMessage@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE578U)));
    target(self, p0);
}

// RVA 0xAE600; ?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE600U)));
    return target(self, p0);
}

// RVA 0xAE6AC; ?ImpersonateClientContainer@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientContainer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE6ACU)));
    return target(self, p0);
}

// RVA 0xAE760; ?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE760U)));
    return target(self);
}

// RVA 0xAE77C; ?InitOutPipeData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InitOutPipeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE77CU)));
    return target(self);
}

// RVA 0xAE990; ?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void LRPC_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE990U)));
    target(self, p0);
}

// RVA 0xAE9B0; ?LrpcSAssociationIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcSAssociationIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE9B0U)));
    target(p0, p1);
}

// RVA 0xAE9D0; ?LrpcServerHandleBrokenPipeMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenPipeMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE9D0U)));
    target(p0, p1, p2);
}

// RVA 0xAEA80; ?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEA80U)));
    target(self, p0);
}

// RVA 0xAEB20; ?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB20U)));
    return target(self, p0, p1);
}

// RVA 0xAED20; ?Receive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAED20U)));
    return target(self, p0, p1);
}

// RVA 0xAED20; ?Send@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAED20U)));
    return target(self, p0);
}

// RVA 0xAEE24; ?RecordSuccessfulPipeSend@LRPC_SCALL@@AEAAXH@Z; PDB internal.
inline void LRPC_SCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEE24U)));
    target(self, p0);
}

// RVA 0xAEE94; ?ReplyWithPipeFault@LRPC_SCALL@@AEAAJPEAU_LRPC_FAULT_MESSAGE@@HJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithPipeFault(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEE94U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAEF60; ?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF60U)));
    return target(self);
}

// RVA 0xAEF90; ?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF90U)));
    target(self);
}

// RVA 0xAEFB0; ?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEFB0U)));
    target(self);
}

// RVA 0xAEFD0; ?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEFD0U)));
    target(self);
}

// RVA 0xAEFE0; ?SparsePipeDetected@LRPC_SASSOCIATION@@AEAAJPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_SparsePipeDetected(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEFE0U)));
    return target(self, p0);
}

// RVA 0xAF200; ?I_RpcFixTransferSyntax@@YAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void global_I_RpcFixTransferSyntax(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF200U)));
    target(p0);
}

// RVA 0xAF364; ?FwExtCliConnectToBFEIfNecessary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtCliConnectToBFEIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF364U)));
    return target();
}

// RVA 0xAF404; ?FwExtGetLogonIdFromCurrentThread@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtGetLogonIdFromCurrentThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF404U)));
    return target(p0);
}

// RVA 0xAF420; ?I_RpcFwThisIsTheManager@@YAXXZ; PE export.
inline void global_I_RpcFwThisIsTheManager() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF420U)));
    target();
}

// RVA 0xAF44C; ?LoadFirewallExtensionInternal@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionInternal() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF44CU)));
    return target();
}

// RVA 0xAF4A0; ?I_RpcInitFwImports@@YAXPEAU_RPC_HELPER_FW_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitFwImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF4A0U)));
    target(p0);
}

// RVA 0xAF530; ?I_RpcInitImports@@YAXPEAU_RPC_HELPER_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF530U)));
    target(p0);
}

// RVA 0xAF5F0; ?I_RpcServerTurnOnOffKeepalives@@YAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcServerTurnOnOffKeepalives(void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF5F0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xB0710; ?I_RpcVerifierCorruptionExpected@@YAHXZ; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcVerifierCorruptionExpected() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0710U)));
    return target();
}

// RVA 0xB0720; ?IsCurrentUserAdmin@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCurrentUserAdmin() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0720U)));
    return target();
}

// RVA 0xB0804; ?IsInterfaceExempt@@YAHPEAU_GUID@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsInterfaceExempt(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0804U)));
    return target(p0, p1);
}

// RVA 0xB0850; ?NDRVerifierGetExtendedRpcMessageBufferLength@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NDRVerifierGetExtendedRpcMessageBufferLength(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0850U)));
    return target(p0);
}

// RVA 0xB0890; ?PrintCurrentStackTrace@@YAXII@Z; PDB internal.
inline void global_PrintCurrentStackTrace(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0890U)));
    target(p0, p1);
}

// RVA 0xB0A30; ?RpcCertMatchPrincipalName@@YAJPEBU_CERT_CONTEXT@@PEAG@Z; PE export.
[[nodiscard]] inline std::int32_t global_RpcCertMatchPrincipalName(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0A30U)));
    return target(p0, p1);
}

// RVA 0xB0DF4; ?ValidateSChannelFullAuthIdentity@@YAJKPEAU_SEC_WINNT_AUTH_IDENTITY_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSChannelFullAuthIdentity(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0DF4U)));
    return target(p0, p1);
}

// RVA 0xB1294; ?AcquireCausalOrder@OSF_CCONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AcquireCausalOrder(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1294U)));
    return target(self, p0);
}

// RVA 0xB131C; ?AddRecursiveEntry@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AddRecursiveEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB131CU)));
    return target(self, p0, p1);
}

// RVA 0xB1420; ?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1420U)));
    target(self);
}

// RVA 0xB1484; ?AddToSequenceForThisThread@OsfCCallSequence@@SAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OsfCCallSequence_AddToSequenceForThisThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1484U)));
    return target(p0);
}

// RVA 0xB1548; ?AllocateCCallAsync@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCallAsync(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1548U)));
    return target(self, p0);
}

// RVA 0xB16B0; ?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB16B0U)));
    return target(self, p0);
}

// RVA 0xB16F8; ?AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@HPEAVOSF_BINDING_HANDLE@@JPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_AutoRetryCall(void* p0, std::int32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB16F8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xB1850; ?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1850U)));
    return target(self);
}

// RVA 0xB1944; ?CalculateSendLength@OSF_CCALL@@AEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_CalculateSendLength(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1944U)));
    return target(self);
}

// RVA 0xB19A4; ?CallCancelled@OSF_CCONNECTION@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_CallCancelled(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB19A4U)));
    return target(self, p0);
}

// RVA 0xB1A10; ?Cancel@OSF_CCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1A10U)));
    return target(self, p0);
}

// RVA 0xB1A30; ?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1A30U)));
    return target(self, p0);
}

// RVA 0xB1CE8; ?CheckPipeSendForIncompleteBuffer@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckPipeSendForIncompleteBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1CE8U)));
    return target(self, p0);
}

// RVA 0xB1D50; ?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1D50U)));
    return target(self, p0);
}

// RVA 0xB1DD0; ?DealWithAlterContextResp@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAH2@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_DealWithAlterContextResp(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1DD0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB2024; ?DealWithCallback@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_DealWithCallback(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2024U)));
    return target(self, p0, p1);
}

// RVA 0xB21C8; ?EatAuthInfoFromDroppedPacket@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_EatAuthInfoFromDroppedPacket(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB21C8U)));
    return target(self, p0, p1);
}

// RVA 0xB23B4; ?EpResolve@OSF_CCALL@@QEAAXXZ; PDB internal.
inline void OSF_CCALL_EpResolve(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB23B4U)));
    target(self);
}

// RVA 0xB25F4; ?ForceIdleLeastEfficientConnection@OSF_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ForceIdleLeastEfficientConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB25F4U)));
    target(self);
}

// RVA 0xB26E0; ?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB26E0U)));
    target(self, p0);
}

// RVA 0xB2710; ?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void CALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2710U)));
    target(self, p0);
}

// RVA 0xB2730; ?AsyncReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?AsyncSend@LRPC_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?BindingCopy@MESSAGE_OBJECT@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?ConstructSPN@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?GetBuffer@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?GetBuffer@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?HandleAsyncSendFailure@LRPC_BASE_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?HandleReinitSecurityAttributes@LRPC_BASE_CCALL@@MEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?HandleSendReceiveFailure@LRPC_BASE_CCALL@@MEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?NegotiateTransferSyntax@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?PrepareBindingHandle@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?Receive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0, p1);
}

// RVA 0xB2730; ?Send@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?SendReceive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2730; ?SendReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2730U)));
    return target(self, p0);
}

// RVA 0xB2740; ?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2740U)));
    return target(self, p0, p1);
}

// RVA 0xB2C38; ?GetBufferDo@OSF_CCALL@@QEAAJIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferDo(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2C38U)));
    return target(self, p0, p1);
}

// RVA 0xB2CA0; ?GetCallStatus@CALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2CA0U)));
    return target(self);
}

// RVA 0xB2CB0; ?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2CB0U)));
    return target(self, p0);
}

// RVA 0xB2CD0; ?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2CD0U)));
    return target(self, p0);
}

// RVA 0xB2CEC; ?InqSecurityContextKeyInfo@SECURITY_CONTEXT@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2CECU)));
    return target(self, p0);
}

// RVA 0xB2DC8; ?IsAsyncPipeCallBeforePush@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePush(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2DC8U)));
    return target(self);
}

// RVA 0xB2DE8; ?IsBindingReset@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsBindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2DE8U)));
    return target(self);
}

// RVA 0xB2E20; ?IsEndpointResolved@OSF_BINDING_HANDLE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsEndpointResolved(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E20U)));
    return target(self);
}

// RVA 0xB2E7C; ?IsLoopback@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsLoopback(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E7CU)));
    return target(self);
}

// RVA 0xB2ED0; ?IsRefCountZero@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_IsRefCountZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2ED0U)));
    return target(self);
}

// RVA 0xB2F30; ?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2F30U)));
    return target(self, p0);
}

// RVA 0xB2F7C; ?KeepConnectionOnAccessDenied@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_KeepConnectionOnAccessDenied(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2F7CU)));
    return target(self);
}

// RVA 0xB2FF0; ?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2FF0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB3510; ?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3510U)));
    return target(self, p0);
}

// RVA 0xB352C; ?NegotiateTransferSyntaxAndGetBuffer@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_NegotiateTransferSyntaxAndGetBuffer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB352CU)));
    return target(p0, p1, p2);
}

// RVA 0xB3620; ?OsfEpResolve@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfEpResolve(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3620U)));
    target(p0, p1);
}

// RVA 0xB3738; ?PacketMissedNotification@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_PacketMissedNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3738U)));
    target(self);
}

// RVA 0xB3760; ?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3760U)));
    return target(self, p0, p1);
}

// RVA 0xB3850; ?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3850U)));
    return target(self, p0, p1);
}

// RVA 0xB39E8; ?ReferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ReferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB39E8U)));
    target(self, p0);
}

// RVA 0xB3A48; ?RemoveRecursiveCall@OSF_BINDING_HANDLE@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_BINDING_HANDLE_RemoveRecursiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3A48U)));
    target(self, p0);
}

// RVA 0xB3AE0; ?ResetCallId@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ResetCallId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3AE0U)));
    return target(self, p0);
}

// RVA 0xB3B60; ?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3B60U)));
    return target(self, p0);
}

// RVA 0xB3BA8; ?SendCancelPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendCancelPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3BA8U)));
    return target(self);
}

// RVA 0xB3C3C; ?SendFault@OSF_CCALL@@AEAAXJH@Z; PDB internal.
inline void OSF_CCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3C3CU)));
    target(self, p0, p1);
}

// RVA 0xB3D00; ?SendOrphanPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendOrphanPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3D00U)));
    return target(self);
}

// RVA 0xB3D90; ?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3D90U)));
    return target(self, p0);
}

// RVA 0xB3EB4; ?SetRdrData@OSF_BINDING_HANDLE@@QEAAJPEBVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SetRdrData(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3EB4U)));
    return target(self, p0);
}

// RVA 0xB3F30; ?SetSystemHandle@CALL@@UEAAJPEAXEKPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3F30U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB3F48; ?SupportedPContextLocked@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContextLocked(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3F48U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB3FD0; ?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ToStringBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3FD0U)));
    return target(self, p0, p1);
}

// RVA 0xB4008; ?TransReallocBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReallocBuffer(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4008U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB407C; ?TransSetSendBufferSize@OSF_CCONNECTION@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSetSendBufferSize(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB407CU)));
    return target(self, p0);
}

// RVA 0xB40A4; ?TransferEEInfoToThread@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_TransferEEInfoToThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB40A4U)));
    target(self);
}

// RVA 0xB40EC; ?WaitForSend@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_WaitForSend(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB40ECU)));
    target(self);
}

// RVA 0xB4CB0; ?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4CB0U)));
    return target(self, p0);
}

// RVA 0xB4D54; ?AbortQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4D54U)));
    target(self);
}

// RVA 0xB4E10; ?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4E10U)));
    return target(self, p0, p1);
}

// RVA 0xB4F70; ?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4F70U)));
    return target(self, p0);
}

// RVA 0xB5088; ?AuditInboundRpcCall@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5088U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB5118; ?AuditInboundRpcCall_new@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall_new(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5118U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB53B0; ?AuditInboundRpcCall_old@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall_old(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB53B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB565C; ?AuditRemoteRpcCall@OSF_SCALL@@QEAAXPEAUrpcconn_request@@KI@Z; PDB internal.
inline void OSF_SCALL_AuditRemoteRpcCall(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB565CU)));
    target(self, p0, p1, p2);
}

// RVA 0xB57D8; ?AuditRemoteRpcCallBlocked@OSF_SCALL@@QEAAXJI@Z; PDB internal.
inline void OSF_SCALL_AuditRemoteRpcCallBlocked(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB57D8U)));
    target(self, p0, p1);
}

// RVA 0xB5940; ?Cancel@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5940U)));
    return target(self, p0);
}

// RVA 0xB5960; ?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5960U)));
    target(self);
}

// RVA 0xB59C0; ?CompleteListen@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB59C0U)));
    return target(self);
}

// RVA 0xB5B50; ?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5B50U)));
    target(self);
}

// RVA 0xB5B90; ?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void OSF_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5B90U)));
    target(self, p0, p1);
}

// RVA 0xB5CF4; ?DispatchQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_DispatchQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5CF4U)));
    target(self);
}

// RVA 0xB5DA4; ?DoSecurityCallbackAndAccessCheck@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DoSecurityCallbackAndAccessCheck(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5DA4U)));
    return target(self, p0, p1);
}

// RVA 0xB61B4; ?EatAuthInfoFromPacket@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB61B4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB621C; ?EatAuthInfoFromPacket_new@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket_new(void* self, void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB621CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB6838; ?EatAuthInfoFromPacket_old@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket_old(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6838U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB6E44; ?ExtractIpFromString@@YAHPEAGPEAVRPC_CLIENT_IP_ADDRESS@@PEAU_FwRpcAddr@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ExtractIpFromString(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6E44U)));
    return target(p0, p1, p2);
}

// RVA 0xB6F60; ?FindCall@OSF_SCONNECTION@@QEAAPEAVOSF_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindCall(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6F60U)));
    return target(self, p0);
}

// RVA 0xB6FE0; ?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6FE0U)));
    return target(self, p0, p1);
}

// RVA 0xB70A0; ?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB70A0U)));
    target(self, p0);
}

// RVA 0xB70B4; ?FwFilter@OSF_SCALL@@QEAAJPEAU_GUID@@GPEAGPEAHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FwFilter(void* self, void* p0, std::uint16_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB70B4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB7520; ?GetAssociationID@OSF_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7520U)));
    return target(self);
}

// RVA 0xB7540; ?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7540U)));
    return target(self, p0, p1);
}

// RVA 0xB759C; ?GetBufferDo@OSF_SCALL@@QEAAJPEAPEAXIHIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBufferDo(void* self, void* p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB759CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB7620; ?GetCoalescedBuffer@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetCoalescedBuffer(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7620U)));
    return target(self, p0, p1);
}

// RVA 0xB783C; ?GetProtocolSequence@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB783CU)));
    return target(self);
}

// RVA 0xB7874; ?GetRpcCallAuditParmeters@OSF_SCALL@@QEAAHPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetRpcCallAuditParmeters(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7874U)));
    return target(self, p0);
}

// RVA 0xB7930; ?GetRpcCallConnectionAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
inline void OSF_SCALL_GetRpcCallConnectionAuditParmeters(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7930U)));
    target(self, p0);
}

// RVA 0xB7A74; ?GetServerPrincipalName@OSF_SCALL@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetServerPrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7A74U)));
    return target(self, p0, p1);
}

// RVA 0xB7B00; ?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B00U)));
    return target(self, p0);
}

// RVA 0xB7B40; ?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B40U)));
    return target(self, p0);
}

// RVA 0xB7B60; ?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B60U)));
    return target(self, p0);
}

// RVA 0xB7B80; ?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B80U)));
    target(self, p0);
}

// RVA 0xB7BA0; ?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCONNECTION_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7BA0U)));
    target(self, p0);
}

// RVA 0xB7BB0; ?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7BB0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB7CA0; ?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7CA0U)));
    target(self, p0);
}

// RVA 0xB7CC4; ?IsExemptCall@OSF_SCALL@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsExemptCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7CC4U)));
    return target(self, p0);
}

// RVA 0xB7D00; ?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z; PDB internal.
inline void OSF_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7D00U)));
    target(self, p0);
}

// RVA 0xB7D60; ?PnpNotify@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7D60U)));
    target(self);
}

// RVA 0xB7D80; ?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7D80U)));
    return target(self);
}

// RVA 0xB7E30; ?ProcessVerificationTrailer@OSF_SCALL@@QEAAHPEAUrpc_sec_verification_trailer_command@@PEAEPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7E30U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB7FB0; ?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7FB0U)));
    return target(self, p0, p1);
}

// RVA 0xB8070; ?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8070U)));
    return target(self, p0, p1);
}

// RVA 0xB8168; ?ReleaseRpcCallAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
inline void OSF_SCALL_ReleaseRpcCallAuditParmeters(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8168U)));
    target(self, p0);
}

// RVA 0xB81B0; ?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB81B0U)));
    target(self);
}

// RVA 0xB8210; ?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8210U)));
    return target(self, p0);
}

// RVA 0xB848C; ?SendRequestOrResponse@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@E@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendRequestOrResponse(void* self, void* p0, std::uint8_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB848CU)));
    return target(self, p0, p1);
}

// RVA 0xB86A0; ?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB86A0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB8700; ?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8700U)));
    target(self);
}

// RVA 0xB8740; ?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8740U)));
    target(self);
}

// RVA 0xB8750; ?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8750U)));
    return target(self, p0);
}

// RVA 0xB87F0; ?TestCancel@OSF_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB87F0U)));
    return target(self);
}

// RVA 0xB8800; ?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8800U)));
    return target(self, p0);
}

// RVA 0xB8890; ?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8890U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB8904; ?ValidateUpgradeCriteria@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_ValidateUpgradeCriteria(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8904U)));
    target(self);
}

// RVA 0xB8930; ?WakeUpPipeThreadIfNecessary@OSF_SCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_WakeUpPipeThreadIfNecessary(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8930U)));
    return target(self, p0);
}

// RVA 0xB8FD8; ?CancelCall@THREAD@@QEAAJHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_CancelCall(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8FD8U)));
    return target(self, p0, p1);
}

// RVA 0xB9070; ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_LrpcCancelThread(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9070U)));
    return target(p0, p1);
}

// RVA 0xB91DC; ?ThreadFreed@OsfCCallSequence@@QEAAXXZ; PDB internal.
inline void OsfCCallSequence_ThreadFreed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB91DCU)));
    target(self);
}

// RVA 0xB93A0; ?DoesThisProcessCmdLineStartWithThisString@@YAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesThisProcessCmdLineStartWithThisString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB93A0U)));
    return target(p0, p1);
}

// RVA 0xB93F0; ?EpAddError@@YAXKPEAG0PEAU_GUID@@J@Z; PDB internal.
inline void global_EpAddError(std::uint32_t p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB93F0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xB9470; ?GetDefaultSecurityDll@@YAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultSecurityDll(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9470U)));
    return target(p0, p1);
}

// RVA 0xB9570; ?IsThisProcessAnException@@YAJPEAUHKEY__@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsThisProcessAnException(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9570U)));
    return target(p0, p1);
}

// RVA 0xB97A4; ?ReadPackageLegInfo@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPackageLegInfo() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB97A4U)));
    return target();
}

// RVA 0xB9E94; ?CheckAuditCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckAuditCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9E94U)));
    return target(self, p0, p1);
}

// RVA 0xB9EEC; ?CompleteAsyncSecurityCallback@SCALL@@QEAAXJ@Z; PDB internal.
inline void SCALL_CompleteAsyncSecurityCallback(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9EECU)));
    target(self, p0);
}

// RVA 0xBA018; ?CreateOrUpdateAddresses@RPC_SERVER@@QEAAXXZ; PDB internal.
inline void RPC_SERVER_CreateOrUpdateAddresses(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA018U)));
    target(self);
}

// RVA 0xBA2C0; ?DelayedDispatch@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_DelayedDispatch(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA2C0U)));
    target(p0, p1);
}

// RVA 0xBA320; ?DoAuditCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoAuditCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA320U)));
    target(self, p0, p1);
}

// RVA 0xBA364; ?EpAdd@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAdd(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA364U)));
    target(self, p0);
}

// RVA 0xBA45C; ?FwEpEndpoint@@YAPEAGPEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* global_FwEpEndpoint(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA45CU)));
    return target(p0);
}

// RVA 0xBA474; ?FwEpEndpointFlags@@YAKPEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_FwEpEndpointFlags(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA474U)));
    return target(p0);
}

// RVA 0xBA488; ?GetEpAddAddrForEp@RPC_INTERFACE@@QEAAPEAVRPC_ADDRESS@@PEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_GetEpAddAddrForEp(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA488U)));
    return target(self, p0);
}

// RVA 0xBA560; ?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA560U)));
    return target(self);
}

// RVA 0xBA570; ?InquireInterfaceId@RPC_INTERFACE@@QEAAPEAU_RPC_IF_ID@@XZ; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_InquireInterfaceId(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA570U)));
    return target(self);
}

// RVA 0xBA5BC; ?InquireInterfaceIds@RPC_SERVER@@QEAAJPEAPEAURPC_IF_ID_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireInterfaceIds(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA5BCU)));
    return target(self, p0);
}

// RVA 0xBA6C0; ?InquireManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InquireManagerEpv(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA6C0U)));
    return target(self, p0, p1);
}

// RVA 0xBA784; ?IsAuditCacheEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditCacheEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA784U)));
    return target();
}

// RVA 0xBA7B8; ?IsEndpointRegistered@RPC_SERVER@@QEAAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_IsEndpointRegistered(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA7B8U)));
    return target(self, p0, p1);
}

// RVA 0xBA8B0; ?Link@MTMLinkSymmetric@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLinkSymmetric_Link(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA8B0U)));
    return target(self, p0);
}

// RVA 0xBA904; ?LinkToInterfaceIfNecessary@RPC_ADDRESS@@QEAAHPEAVMTMLinkSymmetric@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_LinkToInterfaceIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA904U)));
    return target(self, p0);
}

// RVA 0xBA93C; ?NeedsUnregistration@RPC_INTERFACE@@QEAAHPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_NeedsUnregistration(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA93CU)));
    return target(self, p0);
}

// RVA 0xBA9D8; ?OutLink@MTMLink@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLink_OutLink(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA9D8U)));
    return target(self, p0);
}

// RVA 0xBAA04; ?PruneForEpRegistration@RPCP_INTERFACE_GROUP@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPCP_INTERFACE_GROUP_PruneForEpRegistration(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAA04U)));
    return target(self);
}

// RVA 0xBABFC; ?ReadAuditPolicySetting@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadAuditPolicySetting() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBABFCU)));
    return target();
}

// RVA 0xBACDC; ?RestartAddress@RPC_ADDRESS@@QEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_RestartAddress(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBACDCU)));
    return target(self, p0, p1);
}

// RVA 0xBADBC; ?UnLink@MTMLinkSymmetric@@QEAAXPEAV1@@Z; PDB internal.
inline void MTMLinkSymmetric_UnLink(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBADBCU)));
    target(self, p0);
}

// RVA 0xBADEC; ?WaitForValue@WAITABLE_INTERLOCKED_INTEGER@@QEAAXJ@Z; PDB internal.
inline void WAITABLE_INTERLOCKED_INTEGER_WaitForValue(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBADECU)));
    target(self, p0);
}

// RVA 0xBAF10; ?AddComputerNameToChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_AddComputerNameToChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAF10U)));
    target(p0);
}

// RVA 0xBB070; ?ConvertPrivateBlobToPublicBlob@@YAJPEAUtagBinaryEEInfo@@HPEAUtagBinaryParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateBlobToPublicBlob(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB070U)));
    return target(p0, p1, p2);
}

// RVA 0xBB0D8; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEAString@@HPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString_2(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB0D8U)));
    return target(p0, p1, p2);
}

// RVA 0xBB13C; ?ConvertPublicBlobToPrivateBlob@@YAJPEAUtagBinaryParam@@PEAUtagBinaryEEInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicBlobToPrivateBlob(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB13CU)));
    return target(p0, p1);
}

// RVA 0xBB18C; ?ConvertPublicStringToPrivateString@@YAJPEBDPEAUtagEEAString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString_2(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB18CU)));
    return target(p0, p1);
}

// RVA 0xBB21C; ?DuplicateBlob@@YAJPEAXFPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicateBlob(void* p0, std::int16_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB21CU)));
    return target(p0, p1, p2);
}

// RVA 0xBB280; ?DuplicatePrivateString@@YAJPEAUtagEEAString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString_2(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB280U)));
    return target(p0, p1);
}

// RVA 0xBB2D4; ?FreePublicInfoMemory@@YAXPEAX@Z; PDB internal.
inline void global_FreePublicInfoMemory(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB2D4U)));
    target(p0);
}

// RVA 0xBB2F8; ?GetLengthOfPickledEEInfo@@YAJPEAUtagExtendedErrorInfo@@PEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLengthOfPickledEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB2F8U)));
    return target(p0, p1);
}

// RVA 0xBB444; ?KnockOffLastButOneEEInfoRecord@@YAHPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_KnockOffLastButOneEEInfoRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB444U)));
    return target(p0);
}

// RVA 0xBB64C; ?RpcpErrorAddRecord@@YAXKJGKKPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_11(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB64CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBB70C; ?RpcpErrorAddRecord@@YAXKJGPEAD0G@Z; PDB internal.
inline void global_RpcpErrorAddRecord_12(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint16_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB70CU)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xBB7FC; ?RpcpErrorAddRecord@@YAXKJGPEAD@Z; PDB internal.
inline void global_RpcpErrorAddRecord_13(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB7FCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xBB858; ?RpcpErrorAddRecord@@YAXKJGPEAG000@Z; PDB internal.
inline void global_RpcpErrorAddRecord_14(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB858U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBBA64; ?StripComputerNameIfRedundant@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_StripComputerNameIfRedundant(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBA64U)));
    target(p0);
}

// RVA 0xBC17C; ?LookupFailedCleanup@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupFailedCleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC17CU)));
    target(self);
}

// RVA 0xBC1A8; ?SqmPortAllocation@@YAXXZ; PDB internal.
inline void global_SqmPortAllocation() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC1A8U)));
    target();
}

// RVA 0xBD298; ?CommonConstructor@RPC_HTTP_RDR_DATA@@AEAAJPEBU_GUID@@PEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@0H@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_CommonConstructor(void* self, const void* p0, const void* p1, const void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD298U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBD330; ?ConvertAuthIdentity@@YAPEAU_SEC_WINNT_AUTH_IDENTITY_W@@PEAU_SEC_WINNT_AUTH_IDENTITY_A@@@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD330U)));
    return target(p0);
}

// RVA 0xBD4D0; ?EncodeAuthIdentityAsStrings@@YAJPEAXPEAPEBG11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncodeAuthIdentityAsStrings(void* p0, const void* p1, const void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD4D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBD590; ?EncryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD590U)));
    return target(p0);
}

// RVA 0xBD5C0; ?FreeAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_FreeAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD5C0U)));
    target(p0);
}

// RVA 0xBD5E4; ?GetDecryptedAuthIdentity@BINDING_HANDLE@@KAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_GetDecryptedAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD5E4U)));
    return target(p0, p1);
}

// RVA 0xBD640; ?InqPrivateOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD640U)));
    return target(self, p0, p1);
}

// RVA 0xBD650; ?IsEqual@RPC_HTTP_RDR_DATA@@QEAAHPEBV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_IsEqual(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD650U)));
    return target(self, p0);
}

// RVA 0xBD71C; ?IsGetMachineAccountErrorFatal@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsGetMachineAccountErrorFatal(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD71CU)));
    return target(p0);
}

// RVA 0xBD750; ?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD750U)));
    return target(self, p0);
}

// RVA 0xBD75C; ?SetCookieAuth@RPC_HTTP_RDR_DATA@@QEAAJPEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetCookieAuth(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD75CU)));
    return target(self, p0);
}

// RVA 0xBD820; ?SetResourceTypeUuid@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetResourceTypeUuid(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD820U)));
    return target(self, p0);
}

// RVA 0xBD880; ?SetSessionId@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetSessionId(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD880U)));
    return target(self, p0);
}

// RVA 0xBD8E4; ?TestForEmptyAuthIdentity@@YAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TestForEmptyAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD8E4U)));
    return target(p0, p1);
}

// RVA 0xBD9C0; ?WipeAndFreeEncodedString@@YAXPEBG@Z; PDB internal.
inline void global_WipeAndFreeEncodedString(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD9C0U)));
    target(p0);
}

// RVA 0xBD9F0; ?WipeOutAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_WipeOutAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD9F0U)));
    target(p0);
}

// RVA 0xBDA14; ?SqmCallMade@@YAXHHHKK@Z; PDB internal.
inline void global_SqmCallMade(std::int32_t p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDA14U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xBDB60; ?UploadAllSqmData@@YAXXZ; PDB internal.
inline void global_UploadAllSqmData() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDB60U)));
    target();
}

// RVA 0xBDED0; ?ProcessDeferredNotifyThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessDeferredNotifyThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDED0U)));
    target(p0, p1);
}

// RVA 0xBDF00; ?SbFilterProcedure_AeNamespace@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_AeNamespace(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDF00U)));
    return target(p0);
}

// RVA 0xBE0F0; ?AllocateCellSection@CellHeap@@AEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_AllocateCellSection(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE0F0U)));
    return target(self, p0);
}

// RVA 0xBE140; ?AllocateCellSection@CellSection@@SAPEAV1@PEAJHPEAU_SECURITY_DESCRIPTOR@@PEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline void* CellSection_AllocateCellSection(void* p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE140U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBE3EC; ?CreateSecurityDescriptor@CellHeap@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_CreateSecurityDescriptor(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE3ECU)));
    return target(self);
}

// RVA 0xBE4D8; ?ExtendSection@CellSection@@AEAAJPEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellSection_ExtendSection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE4D8U)));
    return target(self, p0);
}

// RVA 0xBE580; ?InitializeNewPage@CellSection@@AEAAXPEAX@Z; PDB internal.
inline void CellSection_InitializeNewPage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE580U)));
    target(self, p0);
}

// RVA 0xBE5DC; ?InitializeServerSideCellHeap@CellHeap@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_InitializeServerSideCellHeap(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE5DCU)));
    return target(self);
}

// RVA 0xBE650; ?SectionCreatedNotify@CellHeap@@QEAAJPEAVCellSection@@PEAKPEAUtagDebugFreeCell@@2@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_SectionCreatedNotify(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE650U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBE900; ?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE900U)));
    return target(self, p0);
}

// RVA 0xBE930; ?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE930U)));
    return target(self, p0);
}

// RVA 0xBE960; ?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE960U)));
    return target(self, p0);
}

// RVA 0xBE9A4; ?KillPipe@LRPC_C_IN_PIPE@@QEAAXJHPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE9A4U)));
    target(self, p0, p1, p2);
}

// RVA 0xBEA60; ?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEA60U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBEAE0; ?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEAE0U)));
    target(self, p0);
}

// RVA 0xBEB00; ?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEB00U)));
    target(self, p0);
}

// RVA 0xBEB78; ?PullData@LRPC_PIPE_RECEIVER@@QEAAJKPEAKPEAPEAX0PEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_PullData(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEB78U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBED68; ?RequestBufferReceived@LRPC_PIPE_RECEIVER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAXKPEAU_PORT_MESSAGE@@PEAH3@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_RequestBufferReceived(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBED68U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBEF80; ?RequestBufferSend@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KKH1PEA_KPEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_RequestBufferSend(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEF80U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xBF168; ?ResetSenderState@LRPC_PIPE_SENDER@@QEAAXXZ; PDB internal.
inline void LRPC_PIPE_SENDER_ResetSenderState(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF168U)));
    target(self);
}

// RVA 0xBF1DC; ?UpdateSequentialSegment@LRPC_PIPE_RECEIVER@@AEAAXPEAVLRPC_RECV_PIPE_BUFFER_DESCRIPTOR@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_UpdateSequentialSegment(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF1DCU)));
    target(self, p0);
}

// RVA 0xBF234; ?LogFwRejectEvent@@YAXPEAU_GUID@@0@Z; PDB internal.
inline void global_LogFwRejectEvent(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF234U)));
    target(p0, p1);
}

// RVA 0xBF440; ?ContinueAlpcConnectAfterSidNormalize@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_ContinueAlpcConnectAfterSidNormalize(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF440U)));
    target(self);
}

// RVA 0xBF5C0; ?LockUnlockAssociation@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociation(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF5C0U)));
    target(p0, p1);
}

// RVA 0xBF610; ?LockUnlockAssociationConnectParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociationConnectParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF610U)));
    target(p0, p1);
}

// RVA 0xBF670; ?LrpcClientHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcClientHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF670U)));
    target(p0, p1, p2);
}

// RVA 0xBF690; ?LrpcRetryAlpcConnect@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryAlpcConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF690U)));
    target(p0);
}

// RVA 0xBF6D0; ?LrpcRetryConnectFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryConnectFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF6D0U)));
    return target(p0, p1, p2);
}

// RVA 0xBF74C; ?SignalBrokenPipe@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BROKEN_PIPE_DATA@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenPipe(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF74CU)));
    target(self, p0);
}

// RVA 0xBF7D4; ?CallbackSendReceive@LRPC_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallbackSendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF7D4U)));
    return target(self, p0);
}

// RVA 0xBFA00; ?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFA00U)));
    return target(self, p0);
}

// RVA 0xBFB40; ?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB40U)));
    return target(self, p0);
}

// RVA 0xBFB80; ?HandleCallbackRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB80U)));
    target(self, p0, p1, p2);
}

// RVA 0xBFC40; ?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFC40U)));
    return target(self);
}

// RVA 0xBFC60; ?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFC60U)));
    return target(self, p0);
}

// RVA 0xBFD50; ?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFD50U)));
    return target(self, p0);
}

// RVA 0xBFD64; ?AddNetworkOption@DCE_BINDING@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_AddNetworkOption(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFD64U)));
    return target(self, p0);
}

// RVA 0xBFDD4; ?MaybeMakePartiallyBound@DCE_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_MaybeMakePartiallyBound(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFDD4U)));
    return target(self, p0, p1);
}

// RVA 0xBFE30; ?ProcessComplexTReceive@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTReceive(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFE30U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBFECC; ?ProcessNewAddressEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessNewAddressEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFECCU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC0240; ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0240U)));
    return target(self, p0);
}

// RVA 0xC0290; ?AsyncSend@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0290U)));
    return target(self, p0);
}

// RVA 0xC0290; ?SendReceive@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0290U)));
    return target(self, p0);
}

// RVA 0xC02D0; ?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC02D0U)));
    return target(self, p0);
}

// RVA 0xC0318; ?ForceCallFailure@LRPC_FAST_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_FAST_CCALL_ForceCallFailure(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0318U)));
    target(self);
}

// RVA 0xC0420; ?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0420U)));
    target(self, p0);
}

// RVA 0xC0440; ?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0440U)));
    target(self, p0);
}

// RVA 0xC0510; ?FreePipeChunk@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0510U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC0590; ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0590U)));
    return target(self, p0, p1);
}

// RVA 0xC0590; ?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0590U)));
    return target(self, p0, p1);
}

// RVA 0xC05F0; ?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC05F0U)));
    return target(self);
}

// RVA 0xC0824; ?InitializeInPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeInPipeRequestAndAttributes(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4, std::int32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0824U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC0A34; ?InitializeOutPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_InitializeOutPipeRequestAndAttributes(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0A34U)));
    target(self, p0, p1);
}

// RVA 0xC0AE0; ?LrpcSyncCancelCallback@@YAXPEAXE@Z; PDB internal.
inline void global_LrpcSyncCancelCallback(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0AE0U)));
    target(p0, p1);
}

// RVA 0xC0B50; ?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0B50U)));
    return target(self, p0);
}

// RVA 0xC0B74; ?ProcessDeferredNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_ProcessDeferredNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0B74U)));
    target(self);
}

// RVA 0xC0C40; ?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0C40U)));
    return target(self, p0, p1);
}

// RVA 0xC0E50; ?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0E50U)));
    return target(self, p0, p1);
}

// RVA 0xC0F2C; ?RecordSuccessfulPipeSend@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0F2CU)));
    target(self, p0);
}

// RVA 0xC0FE0; ?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0FE0U)));
    return target(self, p0);
}

// RVA 0xC10C0; ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC10C0U)));
    return target(self, p0);
}

// RVA 0xC10C0; ?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC10C0U)));
    return target(self, p0);
}

// RVA 0xC10C0; ?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC10C0U)));
    return target(self, p0);
}

// RVA 0xC1110; ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1110U)));
    return target(self, p0);
}

// RVA 0xC1160; ?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1160U)));
    return target(self, p0);
}

// RVA 0xC1420; ?FwRtBindToFwMan@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtBindToFwMan(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1420U)));
    return target(p0);
}

// RVA 0xC1470; ?FwRtDisableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtDisableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1470U)));
    target(p0);
}

// RVA 0xC16D0; ?FwRtEnableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtEnableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC16D0U)));
    target(p0);
}

// RVA 0xC16F0; ?FwRtEpAdd@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAdd(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC16F0U)));
    target(p0);
}

// RVA 0xC1710; ?FwRtEpAddOn@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAddOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1710U)));
    target(p0);
}

// RVA 0xC1730; ?FwRtEpDelete@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpDelete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1730U)));
    target(p0);
}

// RVA 0xC1750; ?FwRtGetServerMutex@@YAPEAVMUTEX@@XZ; PDB internal.
[[nodiscard]] inline void* global_FwRtGetServerMutex() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1750U)));
    return target();
}

// RVA 0xC1760; ?FwRtRegisterAllInterfaces@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtRegisterAllInterfaces() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1760U)));
    return target();
}

// RVA 0xC17B0; ?FwRtSyncEpAddAddresses@@YAXXZ; PDB internal.
inline void global_FwRtSyncEpAddAddresses() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC17B0U)));
    target();
}

// RVA 0xC17D0; ?FwRtSyncInterfaceFiltering@@YAXXZ; PDB internal.
inline void global_FwRtSyncInterfaceFiltering() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC17D0U)));
    target();
}

// RVA 0xC17F0; ?FwRtUmFilteringForInterfaceOn@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtUmFilteringForInterfaceOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC17F0U)));
    target(p0);
}

// RVA 0xC1810; ?FwRtUpdateIfDictCopy@@YAXXZ; PDB internal.
inline void global_FwRtUpdateIfDictCopy() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1810U)));
    target();
}

// RVA 0xC18DC; ?UnLockIfDictIfNecessary@@YAXXZ; PDB internal.
inline void global_UnLockIfDictIfNecessary() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC18DCU)));
    target();
}

// RVA 0xC1910; ?UpdateIfDictCopy@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UpdateIfDictCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1910U)));
    return target(self, p0);
}

// RVA 0xC19E4; ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ba922ccafa68bdb5(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC19E4U)));
    target(self);
}

// RVA 0xC1B14; ?AcceptFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1B14U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xC1E6C; ?AcceptThirdLeg@SECURITY_CONTEXT@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1E6CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC2234; ?GetAccessToken@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetAccessToken(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2234U)));
    return target(self, p0, p1);
}

// RVA 0xC2348; ?GetDceInfo@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetDceInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2348U)));
    return target(self, p0, p1);
}

// RVA 0xC2410; ?InqMarshalledTargetInfo@SECURITY_CONTEXT@@QEAAJPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqMarshalledTargetInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2410U)));
    return target(self, p0, p1);
}

// RVA 0xC24A8; ?VerifyCertificate@SECURITY_CONTEXT@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyCertificate(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC24A8U)));
    return target(self);
}

// RVA 0xC2580; ?Remove@SID_CACHE@@QEAAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Remove(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2580U)));
    return target(self, p0);
}

// RVA 0xC2630; ?FreeHttpTransportCredentials@@YAXPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_V3_W@@@Z; PDB internal.
inline void global_FreeHttpTransportCredentials(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2630U)));
    target(p0);
}

// RVA 0xC2648; ?LoadHttpExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2648U)));
    return target();
}

// RVA 0xC26AC; ?LoadHttpTransportInterface@@YAJPEAPEBURPC_CONNECTION_TRANSPORT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpTransportInterface(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC26ACU)));
    return target(p0);
}

// RVA 0xC26E0; ?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC26E0U)));
    return target(self);
}

// RVA 0xC2720; ?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void SVR_BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2720U)));
    target(self, p0);
}

// RVA 0xC2760; ?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2760U)));
    return target(self, p0, p1);
}

// RVA 0xC27C0; ?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC27C0U)));
    return target(self, p0);
}

// RVA 0xC2804; ?InsureRealBindingHandle@SVR_BINDING_HANDLE@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InsureRealBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2804U)));
    return target(self);
}

// RVA 0xC2870; ?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2870U)));
    return target(self, p0);
}

// RVA 0xC28C0; ?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC28C0U)));
    return target(self, p0);
}

// RVA 0xC2910; ?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2910U)));
    return target(self, p0);
}

// RVA 0xC2954; ?ToStaticStringBinding@SVR_BINDING_HANDLE@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStaticStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2954U)));
    return target(self, p0);
}

// RVA 0xC2A70; ?EnableAuditPrivilege@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableAuditPrivilege(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2A70U)));
    return target(p0);
}

// RVA 0xC2B90; ?GetLogonIdFromToken@@YAHPEAXPEA_J@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLogonIdFromToken(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2B90U)));
    return target(p0, p1);
}

// RVA 0xC2C5C; ?GetSidFromToken@@YAHPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetSidFromToken(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2C5CU)));
    return target(p0, p1);
}

// RVA 0xC2D50; ?IsAuditPrivilegeEnabled@@YAHHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditPrivilegeEnabled(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2D50U)));
    return target(p0, p1);
}

// RVA 0xC2EB4; ?PrepareForAuditEvent@@YAHHPEAW4_AuditEventPrepareActions@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareForAuditEvent(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2EB4U)));
    return target(p0, p1);
}

// RVA 0xC3020; ?RpcpGenerateInboundRpcCallAudit@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXG11H@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, void* p9, void* p10, std::int32_t p11) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3020U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

// RVA 0xC3124; ?RpcpGenerateInboundRpcCallAudit_new@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXG11H@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit_new(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, void* p9, void* p10, std::int32_t p11) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3124U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

// RVA 0xC33C8; ?RpcpGenerateInboundRpcCallAudit_old@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXGH@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit_old(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, std::int32_t p9) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC33C8U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

// RVA 0xC362C; ?RpcpGenerateIntegrityViolationAudit@@YAXPEAG0JH@Z; PDB internal.
inline void global_RpcpGenerateIntegrityViolationAudit(void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC362CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC3804; ?RpcpGetSidAndLogonIdFromCurrentThread@@YAHPEAPEAXPEA_J@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpGetSidAndLogonIdFromCurrentThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3804U)));
    return target(p0, p1);
}

// RVA 0xC3894; ?PrepareCaching@BCache2@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BCache2_PrepareCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3894U)));
    return target(self);
}

// RVA 0xC3948; ?PurgeBucket@BCache2Cache@@QEAAXI@Z; PDB internal.
inline void BCache2Cache_PurgeBucket(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3948U)));
    target(self, p0);
}

// RVA 0xC398C; ?UpdateStatsIfNecessary@BCache2Stats@@QEAAXXZ; PDB internal.
inline void BCache2Stats_UpdateStatsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC398CU)));
    target(self);
}

// RVA 0xC3BC0; ?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3BC0U)));
    return target(self);
}

// RVA 0xC3C00; ?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3C00U)));
    return target(self);
}

// RVA 0xC3CC0; ?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3CC0U)));
    return target(self);
}

// RVA 0xC3CD0; ?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3CD0U)));
    return target(self, p0, p1);
}

// RVA 0xC3CF0; ?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3CF0U)));
    return target(self, p0);
}

// RVA 0xC3D00; ?LrpcRetryEpResolve@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryEpResolve(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3D00U)));
    target(p0);
}

// RVA 0xC3D40; ?LrpcRetryEpResolveFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryEpResolveFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3D40U)));
    return target(p0, p1, p2);
}

// RVA 0xC3DB0; ?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3DB0U)));
    target(self, p0);
}

// RVA 0xC3DD0; ?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3DD0U)));
    target(self, p0);
}

// RVA 0xC3DF0; ?SafeFreeNormalizedIo@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_SafeFreeNormalizedIo(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3DF0U)));
    target(self);
}

// RVA 0xC3F10; ?GetMachineAccountSidWorker@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_GetMachineAccountSidWorker(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3F10U)));
    target(p0);
}

// RVA 0xC3FB0; ?LockUnlockMachineAccountParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockMachineAccountParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3FB0U)));
    target(p0, p1);
}

// RVA 0xC4020; ?LrpcCompleteVerify@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcCompleteVerify(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4020U)));
    target(p0);
}

// RVA 0xC40E0; ?LrpcpMachineAccountProviderInit@@YAKPEAT_RTL_RUN_ONCE@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_LrpcpMachineAccountProviderInit(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC40E0U)));
    return target(p0, p1, p2);
}

// RVA 0xC4190; ?MachineAccountRetryFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MachineAccountRetryFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4190U)));
    return target(p0, p1, p2);
}

// RVA 0xC41E0; ?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC41E0U)));
    target(self, p0);
}

// RVA 0xC4240; ?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_FAST_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4240U)));
    target(self, p0);
}

// RVA 0xC4284; ?NDRSContextEmergencyCleanup@@YAXPEAXPEAU_NDR_SCONTEXT@@P6AX0@Z0H@Z; PDB internal.
inline void global_NDRSContextEmergencyCleanup(void* p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4284U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xC4570; ?NdrFullPointerInsertRefId@@YAXPEAU_FULL_PTR_XLAT_TABLES@@KPEAEPEAX@Z; PE export.
inline void global_NdrFullPointerInsertRefId(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4570U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC4620; ?NdrFullPointerQueryPointer@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAXPEAEEPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryPointer(void* p0, void* p1, void* p2, std::uint8_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4620U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC47F0; ?NdrFullPointerQueryRefId@@YAHPEAU_FULL_PTR_XLAT_TABLES@@KEPEAPEAXPEAPEAE@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryRefId(void* p0, std::uint32_t p1, std::uint8_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC47F0U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC4904; ?NdrpEmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4904U)));
    target(p0, p1, p2);
}

// RVA 0xC4998; ?NdrpEmbeddedRepeatPointerFree@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4998U)));
    return target(p0, p1, p2);
}

// RVA 0xC4A90; ?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Print(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4A90U)));
    target(self);
}

// RVA 0xC4D30; ?NdrpSimpleTypeInvalidMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeInvalidMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4D30U)));
    target(p0, p1);
}

// RVA 0xC5100; ?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5100U)));
    target(self, p0);
}

// RVA 0xC511C; ?NdrpEmbeddedRepeatPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC511CU)));
    target(p0, p1, p2);
}

// RVA 0xC54F0; ?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC54F0U)));
    target(self, p0);
}

// RVA 0xC5B70; ?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5B70U)));
    target(self, p0);
}

// RVA 0xC5B8C; ?NdrpAreFullPointerFormatsEquivalent@@YAEPEBE0@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_NdrpAreFullPointerFormatsEquivalent(const void* p0, const void* p1) {
    using Fn = std::uint8_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5B8CU)));
    return target(p0, p1);
}

// RVA 0xC5BE8; ?NdrpXmitOrRepAsPtrUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpXmitOrRepAsPtrUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5BE8U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xC7294; ?NdrpDataBufferInit@@YAXPEAU_MIDL_ES_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpDataBufferInit(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7294U)));
    target(p0, p1);
}

// RVA 0xC72D0; ?NdrpProcHeaderMarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC72D0U)));
    target(p0);
}

// RVA 0xC73B4; ?NdrpProcHeaderMarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC73B4U)));
    target(p0);
}

// RVA 0xC74A8; ?NdrpProcHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC74A8U)));
    target(p0);
}

// RVA 0xC8150; ?NdrpLogIIDMisMatchEvent@@YAXPEFAU_GUID@@PEAU1@@Z; PDB internal.
inline void global_NdrpLogIIDMisMatchEvent(const void* p0, void* p1) {
    using Fn = void (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8150U)));
    target(p0, p1);
}

// RVA 0xC8274; ?NdrpPrivateAllocate@@YAPEAXPEAU_NDR_ALLOCA_CONTEXT@@I@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpPrivateAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8274U)));
    return target(p0, p1);
}

// RVA 0xC86A0; ?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC86A0U)));
    target(self, p0);
}

// RVA 0xC8910; ?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8910U)));
    target(self, p0);
}

// RVA 0xC89A0; ?NdrUDTSimpleTypeMemsize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrUDTSimpleTypeMemsize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC89A0U)));
    return target(p0, p1);
}

// RVA 0xC8A2C; ?NdrpEmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8A2CU)));
    target(p0, p1);
}

// RVA 0xC8B10; ?NdrpEmbeddedRepeatPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8B10U)));
    target(p0, p1);
}

// RVA 0xC9018; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_04f2c75c2090d51a(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9018U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9124; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__15686ca7946e9323(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9124U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9240; ?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_CONVERT_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9240U)));
    target(self, p0);
}

// RVA 0xC9280; ?NdrByteCountPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrByteCountPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9280U)));
    target(p0, p1, p2);
}

// RVA 0xC92C0; ?NdrComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC92C0U)));
    target(p0, p1, p2);
}

// RVA 0xC9360; ?NdrComplexStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9360U)));
    target(p0, p1, p2);
}

// RVA 0xC95D0; ?NdrConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC95D0U)));
    target(p0, p1, p2);
}

// RVA 0xC9640; ?NdrConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9640U)));
    target(p0, p1, p2);
}

// RVA 0xC96B0; ?NdrConformantStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC96B0U)));
    target(p0, p1, p2);
}

// RVA 0xC9850; ?NdrConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9850U)));
    target(p0, p1, p2);
}

// RVA 0xC98C0; ?NdrContextHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrContextHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC98C0U)));
    target(p0, p1, p2);
}

// RVA 0xC9900; ?NdrEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9900U)));
    target(p0, p1, p2);
}

// RVA 0xC9920; ?NdrFixedArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrFixedArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9920U)));
    target(p0, p1, p2);
}

// RVA 0xC99E0; ?NdrInterfacePointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrInterfacePointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC99E0U)));
    target(p0, p1, p2);
}

// RVA 0xC9AC0; ?NdrNonConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9AC0U)));
    target(p0, p1, p2);
}

// RVA 0xC9CA0; ?NdrNonEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9CA0U)));
    target(p0, p1, p2);
}

// RVA 0xC9CD0; ?NdrPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9CD0U)));
    target(p0, p1, p2);
}

// RVA 0xC9D40; ?NdrSimpleStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSimpleStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9D40U)));
    target(p0, p1, p2);
}

// RVA 0xC9DD0; ?NdrSupplementConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSupplementConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9DD0U)));
    target(p0, p1, p2);
}

// RVA 0xC9E20; ?NdrUDTSimpeTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUDTSimpeTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9E20U)));
    target(p0, p1, p2);
}

// RVA 0xC9E70; ?NdrUserMarshalConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUserMarshalConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9E70U)));
    target(p0, p1, p2);
}

// RVA 0xC9F80; ?NdrVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9F80U)));
    target(p0, p1, p2);
}

// RVA 0xCA070; ?NdrXmitOrRepAsConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrXmitOrRepAsConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA070U)));
    target(p0, p1, p2);
}

// RVA 0xCA0C8; ?NdrpArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEJE@Z; PDB internal.
inline void global_NdrpArrayConvert(void* p0, const void* p1, std::int32_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA0C8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCA330; ?NdrpComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA330U)));
    target(p0, p1, p2);
}

// RVA 0xCA590; ?NdrpConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA590U)));
    target(p0, p1, p2);
}

// RVA 0xCA640; ?NdrpConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA640U)));
    target(p0, p1, p2);
}

// RVA 0xCA724; ?NdrpEmbeddedPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerConvert(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA724U)));
    target(p0, p1);
}

// RVA 0xCA7D8; ?NdrpEmbeddedRepeatPointerConvert@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerConvert(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA7D8U)));
    return target(p0, p1);
}

// RVA 0xCA8A0; ?NdrpPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvert(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA8A0U)));
    target(p0, p1, p2);
}

// RVA 0xCA8D0; ?NdrpPointerConvertInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvertInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA8D0U)));
    target(p0, p1, p2);
}

// RVA 0xCA9A0; ?NdrpRangeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpRangeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA9A0U)));
    target(p0, p1, p2);
}

// RVA 0xCA9CC; ?NdrpStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE1E@Z; PDB internal.
inline void global_NdrpStructConvert(void* p0, const void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA9CCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xCAC10; ?NdrpSystemHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpSystemHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAC10U)));
    target(p0, p1, p2);
}

// RVA 0xCAC48; ?NdrpUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEEE@Z; PDB internal.
inline void global_NdrpUnionConvert(void* p0, const void* p1, std::uint8_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAC48U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCB054; ?NdrShallowCopyInterpreterInfo@@YAJKPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrShallowCopyInterpreterInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB054U)));
    return target(p0, p1, p2);
}

// RVA 0xCB504; ?SetAllocContext@@YAXPEAU_ALLOCATION_CONTEXT@@@Z; PDB internal.
inline void global_SetAllocContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB504U)));
    target(p0);
}

// RVA 0xCBAF0; ?NdrpArrayElements@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayElements(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBAF0U)));
    return target(p0, p1, p2);
}

// RVA 0xCBBD0; ?NdrpSkipPointerLayout@@YAPEBEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpSkipPointerLayout(const void* p0) {
    using Fn = const void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBBD0U)));
    return target(p0);
}

// RVA 0xCBC24; ?NdrpStringStructLen@@YAJPEAEJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpStringStructLen(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBC24U)));
    return target(p0, p1);
}

// RVA 0xCBCB0; ?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBCB0U)));
    target(self, p0);
}

// RVA 0xCBCF0; ?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBCF0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCBDD0; ?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBDD0U)));
    target(self, p0, p1);
}

// RVA 0xCBE80; ?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBE80U)));
    return target(self);
}

// RVA 0xCBEA0; ?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER32_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBEA0U)));
    return target(self);
}

// RVA 0xCBF00; ?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER32_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF00U)));
    return target(self);
}

// RVA 0xCBF20; ?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF20U)));
    return target(self);
}

// RVA 0xCBF20; ?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF20U)));
    return target(self);
}

// RVA 0xCBF30; ?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF30U)));
    return target(self);
}

// RVA 0xCBF60; ?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF60U)));
    return target(self);
}

// RVA 0xCBF70; ?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF70U)));
    return target(self);
}

// RVA 0xCBF70; ?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF70U)));
    return target(self);
}

// RVA 0xCBF90; ?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF90U)));
    target(self, p0);
}

// RVA 0xCC050; ?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC050U)));
    target(self, p0, p1);
}

// RVA 0xCC0A0; ?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC0A0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCC170; ?NdrAsyncPipeAlloc@@YAJPEADKPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC170U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCC1B0; ?NdrAsyncPipePull@@YAJPEADPEAXKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC1B0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCC220; ?NdrAsyncPipePush@@YAJPEADPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC220U)));
    return target(p0, p1, p2);
}

// RVA 0xCC254; ?NdrPartialReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_NdrPartialReceive(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC254U)));
    target(p0, p1, p2);
}

// RVA 0xCC2E0; ?NdrPipeAlloc@@YAXPEADKPEAPEAXPEAK@Z; PDB internal.
inline void global_NdrPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC2E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC390; ?NdrPipePull@@YAXPEADPEAXKPEAK@Z; PDB internal.
inline void global_NdrPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC390U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC4D0; ?NdrPipePush@@YAXPEADPEAXK@Z; PDB internal.
inline void global_NdrPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC4D0U)));
    target(p0, p1, p2);
}

// RVA 0xCC704; ?NdrPipeSendReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrPipeSendReceive(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC704U)));
    target(p0, p1);
}

// RVA 0xCC870; ?NdrReadPipeElements@@YAHPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrReadPipeElements(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC870U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCCA40; ?NdrpAsyncHandlePipeError@@YAXPEAXJ@Z; PDB internal.
inline void global_NdrpAsyncHandlePipeError(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCA40U)));
    target(p0, p1);
}

// RVA 0xCCB08; ?NdrpPipeElementBufferSize@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpPipeElementBufferSize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCB08U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCCBA4; ?NdrpPipeElementConvertAndUnmarshal@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpPipeElementConvertAndUnmarshal(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCBA4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCCCA4; ?NdrpPullPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPullPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCCA4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xCCE3C; ?NdrpPushPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPushPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCE3CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCD178; ?NdrpReadPipeElementsFromBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpReadPipeElementsFromBuffer(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD178U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCD5A0; ?NdrpVerifyPipe@@YAXPEAX@Z; PDB internal.
inline void global_NdrpVerifyPipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD5A0U)));
    target(p0);
}

// RVA 0xCD630; ?ResetToDispatchBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_ResetToDispatchBuffer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD630U)));
    target(p0, p1);
}

// RVA 0xCD650; ?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD650U)));
    return target(self, p0, p1);
}

// RVA 0xCD6F0; ?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD6F0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCD7C0; ?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD7C0U)));
    return target(self);
}

// RVA 0xCD7C0; ?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD7C0U)));
    return target(self, p0, p1);
}

// RVA 0xCD7CC; ?NdrpEmbeddedRepeatPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD7CCU)));
    return target(p0, p1, p2);
}

// RVA 0xCD8D0; ?NdrConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD8D0U)));
    target(p0, p1, p2);
}

// RVA 0xCD950; ?NdrConformantVaryingStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD950U)));
    target(p0, p1, p2);
}

// RVA 0xCDA10; ?NdrSimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDA10U)));
    target(p0, p1, p2);
}

// RVA 0xCDA74; ?NdrpEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDA74U)));
    target(p0, p1, p2);
}

// RVA 0xCDB0C; ?NdrpEmbeddedPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDB0CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCDC44; ?NdrpEmbeddedRepeatPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDC44U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCDDA0; ?cvt_vax_f_to_ieee_single@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_f_to_ieee_single(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDDA0U)));
    target(p0, p1, p2);
}

// RVA 0xCDFFC; ?cvt_ibm_d_to_ieee_double@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_d_to_ieee_double(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDFFCU)));
    target(p0);
}

// RVA 0xCE0D4; ?cvt_ibm_f_to_ieee_single@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_f_to_ieee_single(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE0D4U)));
    target(p0);
}

// RVA 0xCE160; ?cvt_vax_g_to_ieee_double@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_g_to_ieee_double(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE160U)));
    target(p0, p1, p2);
}

// RVA 0xCE440; ?BASE_CONNECTION__Initialize@@YAXPEAVBASE_CONNECTION@@@Z; PDB internal.
inline void global_BASE_CONNECTION__Initialize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE440U)));
    target(p0);
}

// RVA 0xCE490; ?BASE_CONNECTION__ProcessRead@@YAJPEAVBASE_CONNECTION@@KPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BASE_CONNECTION__ProcessRead(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE490U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCE4A0; ?I_RpcInitHttpImports@@YAXPEAU_RUNTIME_IMPORT_TABLE@@@Z; PE export.
inline void global_I_RpcInitHttpImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE4A0U)));
    target(p0);
}

// RVA 0xCEA00; ?InitializeIfNecessaryExp@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeIfNecessaryExp() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA00U)));
    return target();
}

// RVA 0xCEA20; ?RpcpErrorAddRecord_LPWSTR_ULONG@@YAXKKGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_LPWSTR_ULONG(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA20U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCEA30; ?RpcpTestThreadHoldsParentLock@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpTestThreadHoldsParentLock() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA30U)));
    return target();
}

// RVA 0xCEA50; ?SAN_CONNECTION__SANReceive@@YAJPEAVSAN_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANReceive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA50U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xCEA60; ?TransportProtocol__AddObjectToProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA60U)));
    target(p0);
}

// RVA 0xCEA70; ?TransportProtocol__RemoveObjectFromProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA70U)));
    target(p0);
}

// RVA 0xCEA80; ?WS_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA80U)));
    return target(p0);
}

// RVA 0xCEA80; ?WS_CONNECTION__Abort@@YAJPEAVWS_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA80U)));
    return target(p0);
}

// RVA 0xCEA8C; ?FunctionalProtocolDetected@TransportProtocol@@SAXH@Z; PDB internal.
inline void TransportProtocol_FunctionalProtocolDetected(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEA8CU)));
    target(p0);
}

// RVA 0xCEB98; ?HVSOCKET_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_BuildAddressVector(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEB98U)));
    return target(p0);
}

// RVA 0xCED10; ?HVSOCKET_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCED10U)));
    return target(p0, p1);
}

// RVA 0xCED30; ?HVSOCKET_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCED30U)));
    return target(p0, p1);
}

// RVA 0xCED7C; ?HVSOCKET_ResolveServerEndpoint@@YAJPEAGPEATWS_SOCKADDR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveServerEndpoint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCED7CU)));
    return target(p0, p1);
}

// RVA 0xCEE70; ?HVSOCKET_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEE70U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xCEF64; ?IP_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@KPEAGPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IP_BuildAddressVector(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEF64U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCF1DC; ?Lock@KASettings@@QEAAXXZ; PDB internal.
inline void KASettings_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF1DCU)));
    target(self);
}

// RVA 0xCF220; ?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF220U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xCF240; ?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF240U)));
    return target(self, p0, p1);
}

// RVA 0xCF340; ?TCP_CompareResolverHint@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_CompareResolverHint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF340U)));
    return target(p0, p1);
}

// RVA 0xCF390; ?TCP_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF390U)));
    return target(p0, p1);
}

// RVA 0xCF3B0; ?TCP_QueryClientIpAddress@@YAJPEAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientIpAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF3B0U)));
    return target(p0, p1);
}

// RVA 0xCF3F0; ?TCP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF3F0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xCF430; ?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF430U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xCF460; ?WS_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF460U)));
    target(p0);
}

// RVA 0xCF4B0; ?WS_ConvertClientAddress@@YAJPEBUsockaddr@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ConvertClientAddress(const void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF4B0U)));
    return target(p0, p1, p2);
}

// RVA 0xCF604; ?WS_DeactivateAddress@@YAXPEAUWS_ADDRESS@@@Z; PDB internal.
inline void global_WS_DeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF604U)));
    target(p0);
}

// RVA 0xCF760; ?WS_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_WS_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF760U)));
    return target(p0);
}

// RVA 0xCF780; ?WS_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF780U)));
    return target(p0);
}

// RVA 0xCF8A4; ?WS_ReactivateAddress@@YAJPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ReactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF8A4U)));
    return target(p0);
}

// RVA 0xCF960; ?WS_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF960U)));
    target(p0);
}

// RVA 0xCF9D0; ?WS_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF9D0U)));
    target(p0);
}

// RVA 0xCFAC0; ?WS_ServerCompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerCompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFAC0U)));
    target(p0);
}

// RVA 0xCFC10; ?CO_RecvInlineCompletion@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_RecvInlineCompletion(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFC10U)));
    target(p0, p1);
}

// RVA 0xCFC40; ?ReleasePartialReceiveReserveIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveReserveIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFC40U)));
    target(self);
}

// RVA 0xCFC80; ?CO_NmpDirectConnectThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_NmpDirectConnectThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFC80U)));
    target(p0, p1);
}

// RVA 0xCFCB0; ?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCB0U)));
    target(self);
}

// RVA 0xCFD10; ?NMP_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFD10U)));
    target(p0);
}

// RVA 0xCFD40; ?NMP_CompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFD40U)));
    target(p0);
}

// RVA 0xCFF20; ?NMP_ConnectionQueryClientTransportSecId@@YAJPEAXPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientTransportSecId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF20U)));
    return target(p0, p1);
}

// RVA 0xCFF50; ?NMP_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF50U)));
    return target(p0);
}

// RVA 0xCFF60; ?NMP_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF60U)));
    return target(p0);
}

// RVA 0xD0060; ?NMP_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0060U)));
    target(p0);
}

// RVA 0xD0080; ?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0080U)));
    target(self);
}

// RVA 0xD0160; ?COMMON_ServerCompleteListen@@YAXPEAX@Z; PDB internal.
inline void global_COMMON_ServerCompleteListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0160U)));
    target(p0);
}

// RVA 0xD0190; ?ConvertAndSaveHelper@@YAHPEAUVER_INDICES_SETTINGS@@PEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertAndSaveHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0190U)));
    return target(p0, p1);
}

// RVA 0xD02C0; ?GetIpAddrTableHelper@@YAKPEAPEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetIpAddrTableHelper(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD02C0U)));
    return target(p0);
}

// RVA 0xD03CC; ?CancelAddressChangeRequestIfNecessary@TransportProtocol@@AEAAXHH@Z; PDB internal.
inline void TransportProtocol_CancelAddressChangeRequestIfNecessary(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD03CCU)));
    target(self, p0, p1);
}

// RVA 0xD0450; ?DoesAddressSocketHaveAddress@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_DoesAddressSocketHaveAddress(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0450U)));
    return target(self, p0);
}

// RVA 0xD0544; ?FirewallTableNeedsUpdating@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_FirewallTableNeedsUpdating(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0544U)));
    return target(self);
}

// RVA 0xD0564; ?InitNewAddresses@TransportProtocol@@QEAAXH@Z; PDB internal.
inline void TransportProtocol_InitNewAddresses(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0564U)));
    target(self, p0);
}

// RVA 0xD0670; ?IsAddressChangeFnDefined@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeFnDefined(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0670U)));
    return target(self);
}

// RVA 0xD0698; ?IsAddressChangeMonitoringOn@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeMonitoringOn(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0698U)));
    return target(self, p0);
}

// RVA 0xD06CC; ?MirrorProtocolState@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_MirrorProtocolState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD06CCU)));
    target(self, p0);
}

// RVA 0xD0720; ?MonitorFunctionalProtocolForAddressChange@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_MonitorFunctionalProtocolForAddressChange(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0720U)));
    return target(self, p0);
}

// RVA 0xD0788; ?OpenAddressChangeRequestSocket@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_OpenAddressChangeRequestSocket(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0788U)));
    return target(self, p0);
}

// RVA 0xD0850; ?RestartProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_RestartProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0850U)));
    target(self, p0);
}

// RVA 0xD08B8; ?ResubmitQueriesIfNecessary@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_ResubmitQueriesIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD08B8U)));
    return target();
}

// RVA 0xD0A08; ?SetStateToLoadedAndMonitorProtocolIfNecessary@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_SetStateToLoadedAndMonitorProtocolIfNecessary(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0A08U)));
    target(self, p0);
}

// RVA 0xD0A44; ?SubmitAddressChangeQuery@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_SubmitAddressChangeQuery(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0A44U)));
    return target(self);
}

// RVA 0xD0B14; ?UnloadProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_UnloadProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0B14U)));
    target(self, p0);
}

// RVA 0xD0BBC; ?VerifyProtocolIsFunctional@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_VerifyProtocolIsFunctional(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0BBCU)));
    return target(self, p0);
}

// RVA 0xD0C70; ?FixupFloorForMac@@YAJPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixupFloorForMac(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0C70U)));
    return target(p0, p1);
}

// RVA 0xD0D48; ?GenerateSectionName@@YAXPEAGHKPEAK@Z; PDB internal.
inline void global_GenerateSectionName(void* p0, std::int32_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0D48U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD0EB0; ?CloseDbgSection@@YAXPEAX0@Z; PDB internal.
inline void global_CloseDbgSection(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0EB0U)));
    target(p0, p1);
}

// RVA 0xD0EF0; ?Ndr64MesTypeFree@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeFree(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0EF0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD1A50; ?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1A50U)));
    target(self, p0);
}

// RVA 0xD1A90; ?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1A90U)));
    target(self, p0);
}

// RVA 0xD1AF0; ?Ndr64EmbeddedXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1AF0U)));
    target(p0, p1);
}

// RVA 0xD1B00; ?Ndr64TopLevelPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1B00U)));
    target(p0, p1);
}

// RVA 0xD1B70; ?Ndr64TopLevelUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1B70U)));
    target(p0, p1);
}

// RVA 0xD1B80; ?Ndr64TopLevelXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1B80U)));
    target(p0, p1);
}

// RVA 0xD1B90; ?Ndr64XmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1B90U)));
    target(p0, p1, p2);
}

// RVA 0xD1C64; ?Ndr64pEnquePointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1C64U)));
    target(p0, p1, p2);
}

// RVA 0xD1D90; ?Ndr64XmitOrRepAsFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1D90U)));
    target(p0, p1, p2);
}

// RVA 0xD1DE0; ?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1DE0U)));
    target(self, p0);
}

// RVA 0xD1E20; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1E20U)));
    target(self, p0);
}

// RVA 0xD1E40; ?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1E40U)));
    target(self, p0, p1, p2);
}

// RVA 0xD1F10; ?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1F10U)));
    return target(self);
}

// RVA 0xD1F30; ?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER64_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1F30U)));
    return target(self);
}

// RVA 0xD1F90; ?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER64_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1F90U)));
    return target(self);
}

// RVA 0xD1FA0; ?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1FA0U)));
    return target(self);
}

// RVA 0xD1FD0; ?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1FD0U)));
    target(self, p0);
}

// RVA 0xD2050; ?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2050U)));
    target(self, p0, p1);
}

// RVA 0xD20A0; ?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD20A0U)));
    target(self, p0, p1);
}

// RVA 0xD20F0; ?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD20F0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD21B0; ?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD21B0U)));
    return target(self, p0, p1);
}

// RVA 0xD2210; ?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2210U)));
    target(self, p0, p1, p2);
}

// RVA 0xD22D0; ?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD22D0U)));
    return target(self, p0, p1);
}

// RVA 0xD2350; ?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2350U)));
    target(self, p0);
}

// RVA 0xD2370; ?Ndr64EmbeddedXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2370U)));
    target(p0, p1, p2);
}

// RVA 0xD2380; ?Ndr64TopLevelXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2380U)));
    target(p0, p1, p2);
}

// RVA 0xD2390; ?Ndr64XmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2390U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2510; ?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2510U)));
    target(self, p0);
}

// RVA 0xD2530; ?Ndr64EmbeddedXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2530U)));
    target(p0, p1, p2);
}

// RVA 0xD2540; ?Ndr64TopLevelXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2540U)));
    target(p0, p1, p2);
}

// RVA 0xD2550; ?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2550U)));
    target(self, p0);
}

// RVA 0xD2570; ?Ndr64EmbeddedXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2570U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2590; ?Ndr64TopLevelXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2590U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD25AC; ?Ndr64XmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD25ACU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD2870; ?Ndr64pAreFullPointerFormatsEquivalent@@YAEPEBX0@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_Ndr64pAreFullPointerFormatsEquivalent(const void* p0, const void* p1) {
    using Fn = std::uint8_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2870U)));
    return target(p0, p1);
}

// RVA 0xD28C0; ?Ndr64ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD28C0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2960; ?Ndr64ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2960U)));
    return target(p0, p1, p2);
}

// RVA 0xD2B54; ?GetSelectiveBindingIndices@@YAKKPEAXPEAKPEAPEAUVER_INDICES_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingIndices(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2B54U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2BEC; ?GetSelectiveBindingSubnets@@YAKKPEAXPEAKPEAPEAUVER_SUBNETS_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSubnets(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2BECU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2C5C; ?NextIndex@@YAKPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NextIndex(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2C5CU)));
    return target(p0);
}

// RVA 0xD2C90; ?SetSelectiveBindingBuffer@@YAKKPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingBuffer(std::uint32_t p0, void* p1) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2C90U)));
    return target(p0, p1);
}

// RVA 0xD2D44; ?SetSelectiveBindingSubnets@@YAKKPEAKH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingSubnets(std::uint32_t p0, void* p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2D44U)));
    return target(p0, p1, p2);
}

// RVA 0xD2DD4; ?SqmSelectiveBindingUsage@@YAXXZ; PDB internal.
inline void global_SqmSelectiveBindingUsage() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2DD4U)));
    target();
}

// RVA 0xD2E84; ?ConvertProtocolIdToString@@YAPEAGK@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertProtocolIdToString(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2E84U)));
    return target(p0);
}

// RVA 0xD2ED0; ?DbgPrintUUID@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_DbgPrintUUID(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2ED0U)));
    target(p0);
}

// RVA 0xD2F94; ?DuplicateStringA@@YAPEADPEBD@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateStringA(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2F94U)));
    return target(p0);
}

// RVA 0xD2FFC; ?RPC_STATUSFromHRESULT@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_STATUSFromHRESULT(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2FFCU)));
    return target(p0);
}

// RVA 0xD3068; ?PutOnFrontOfQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnFrontOfQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3068U)));
    return target(self, p0, p1);
}

// RVA 0xD3114; ?ValidatePContextList@@YAJPEAUp_cont_list_t@@KP6AJPEAXPEBU_RPC_SYNTAX_IDENTIFIER@@@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePContextList(void* p0, std::uint32_t p1, const void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3114U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD339C; ?CompRpcpErrorAddRecord@@YAXKKGK@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_3(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD339CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD73D0; ?Ndr64ServerInitializeCommon@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64ServerInitializeCommon(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD73D0U)));
    target(p0, p1, p2);
}

// RVA 0xD74DC; ?Ndr64ServerInitializePartial@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@K@Z; PDB internal.
inline void global_Ndr64ServerInitializePartial(void* p0, void* p1, const void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD74DCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD8B30; ?Ndr64GetBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GetBuffer(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8B30U)));
    return target(p0, p1);
}

// RVA 0xD9540; ?Ndr64SetupClientContextVtbl@@YAXPEAU_NDR_PROC_CONTEXT@@@Z; PDB internal.
inline void global_Ndr64SetupClientContextVtbl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9540U)));
    target(p0);
}

// RVA 0xDA070; ?Ndr64ClientInitialize@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUBLESS_PROXY_INFO@@I@Z; PDB internal.
inline void global_Ndr64ClientInitialize(void* p0, void* p1, const void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA070U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDA3D0; ?Ndr64ServerInitialize@@YAPEAEPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ServerInitialize(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA3D0U)));
    return target(p0, p1, p2);
}

// RVA 0xDA520; ?Ndr64AsyncServerWorker@@YAXPEAU_RPC_MESSAGE@@K@Z; PDB internal.
inline void global_Ndr64AsyncServerWorker(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA520U)));
    target(p0, p1);
}

// RVA 0xDAAC4; ?Ndr64pCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAAC4U)));
    return target(p0, p1, p2);
}

// RVA 0xDADE4; ?Ndr64pCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDADE4U)));
    return target(p0, p1, p2);
}

// RVA 0xDAF90; ?Ndr64pCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_Ndr64pCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAF90U)));
    target(p0, p1, p2);
}

// RVA 0xDB040; ?Ndr64ClearOutParameters@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAE@Z; PDB internal.
inline void global_Ndr64ClearOutParameters(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB040U)));
    target(p0, p1, p2);
}

// RVA 0xDB154; ?Ndr64pAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB154U)));
    return target(p0, p1, p2, p3);
}

} // namespace windissect_calls
