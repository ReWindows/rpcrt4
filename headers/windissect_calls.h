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
if (live_timestamp != 2082418815U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "286ba0686ac37894b89437d63e7b03c86f028c59048ecce360efe59f83a2fd9a"; }

// RVA 0x1008; ?NdrValidateBoth@@YAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrValidateBoth(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1008U)));
    return target(p0);
}

// RVA 0x1050; ?NdrpValidateAsyncHandle@@YAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateAsyncHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1050U)));
    return target(p0);
}

// RVA 0x1178; ?NdrpCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1178U)));
    return target(p0, p1, p2);
}

// RVA 0x1374; ?NdrpFreeAsyncHandleAndMessage@@YAXPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
inline void global_NdrpFreeAsyncHandleAndMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1374U)));
    target(p0);
}

// RVA 0x1B40; ?NdrAsyncSend@@YAXPEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
inline void global_NdrAsyncSend(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B40U)));
    target(p0, p1);
}

// RVA 0x1B68; ?NdrpRegisterAsyncHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAX@Z; PDB internal.
inline void global_NdrpRegisterAsyncHandle(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B68U)));
    target(p0, p1);
}

// RVA 0x1C94; ?NdrpFreeAsyncMsg@@YAXPEAU_NDR_ASYNC_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeAsyncMsg(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C94U)));
    target(p0);
}

// RVA 0x1DE0; ?NdrpInitializeAsyncMsg@@YAJPEAXPEAU_NDR_ASYNC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpInitializeAsyncMsg(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DE0U)));
    return target(p0, p1);
}

// RVA 0x1FC4; ?Ndr64pCompleteAsyncCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FC4U)));
    return target(p0, p1, p2);
}

// RVA 0x2A48; ?NdrLastAsyncReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrLastAsyncReceive(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A48U)));
    target(p0);
}

// RVA 0x2A94; ?NdrpCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A94U)));
    return target(p0, p1, p2);
}

// RVA 0x37DC; ?NdrpAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37DCU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x3B7C; ?NdrpProcHeaderMarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B7CU)));
    target(p0);
}

// RVA 0x4060; ?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4060U)));
    return target(self, p0);
}

// RVA 0x40D8; ?KeepConnectionOnAccessDenied@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_KeepConnectionOnAccessDenied(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40D8U)));
    return target(self);
}

// RVA 0x4140; ?NdrpPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpPointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4140U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x4610; ?I_RpcOpenClientThread@@YAJPEAXKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcOpenClientThread(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4610U)));
    return target(p0, p1, p2);
}

// RVA 0x4760; ?ProcessFaultPacket@@YAJPEAUrpcconn_fault@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ProcessFaultPacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4760U)));
    return target(p0, p1);
}

// RVA 0x4860; ?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4860U)));
    target(self, p0);
}

// RVA 0x48F8; ?NdrpFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48F8U)));
    target(p0, p1, p2);
}

// RVA 0x4B04; ?NdrpUnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJ@Z; PDB internal.
inline void global_NdrpUnionFree(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B04U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4BC0; ?NdrSupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BC0U)));
    target(p0, p1, p2);
}

// RVA 0x4DA0; ?Ndr64EmbeddedUserMarshallBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshallBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DA0U)));
    target(p0, p1, p2);
}

// RVA 0x4F20; ?Ndr64ConformantStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F20U)));
    target(p0, p1, p2);
}

// RVA 0x5060; ?NdrFullPointerFree@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerFree(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5060U)));
    return target(p0, p1);
}

// RVA 0x50F0; ?Ndr64ConformantVaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50F0U)));
    target(p0, p1, p2);
}

// RVA 0x5200; ?Ndr64SimpleStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5200U)));
    target(p0, p1, p2);
}

// RVA 0x52B0; ?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52B0U)));
    target(self, p0);
}

// RVA 0x5490; ?Ndr64TopLevelPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5490U)));
    target(p0, p1, p2);
}

// RVA 0x55C0; ?Ndr64ConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55C0U)));
    target(p0, p1, p2);
}

// RVA 0x5910; ?Ndr64EmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5910U)));
    target(p0, p1, p2);
}

// RVA 0x5A90; ?Ndr64ConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A90U)));
    target(p0, p1, p2);
}

// RVA 0x5BC0; ?Ndr64SimpleStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BC0U)));
    target(p0, p1, p2);
}

// RVA 0x5D00; ?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D00U)));
    target(self, p0);
}

// RVA 0x5F90; ?Ndr64EmbeddedPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F90U)));
    target(p0, p1, p2);
}

// RVA 0x60E0; ?Ndr64ConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60E0U)));
    target(p0, p1, p2);
}

// RVA 0x6284; ?Ndr64EnquePointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EnquePointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6284U)));
    target(p0, p1, p2);
}

// RVA 0x63B4; ?Ndr64pEnquePointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63B4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x64F8; ?Ndr64pEnquePointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64F8U)));
    target(p0, p1, p2);
}

// RVA 0x6850; ?Ndr64ConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6850U)));
    target(p0, p1, p2);
}

// RVA 0x6A80; ?Ndr64TopLevelUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A80U)));
    target(p0, p1, p2);
}

// RVA 0x6A90; ?Ndr64UserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A90U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6B00; ?Ndr64UserMarshallPointeeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B00U)));
    target(p0, p1, p2);
}

// RVA 0x6B7C; ?Ndr64UserMarshallBufferSizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallBufferSizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B7CU)));
    target(p0, p1, p2);
}

// RVA 0x6C30; ?Ndr64SystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C30U)));
    target(p0, p1, p2);
}

// RVA 0x6C70; ?Dispatch@NDR_POINTER_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_POINTER_QUEUE_Dispatch(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C70U)));
    target(self);
}

// RVA 0x6D90; ?CallBound@LRPC_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D90U)));
    return target(self, p0);
}

// RVA 0x6E10; ?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E10U)));
    return target(self, p0);
}

// RVA 0x6E70; ?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E70U)));
    return target(self, p0);
}

// RVA 0x6F58; ?DoAsyncSend@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAsyncSend(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F58U)));
    return target(self, p0);
}

// RVA 0x72A0; ?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72A0U)));
    return target(self, p0);
}

// RVA 0x7334; ?AsyncSendFailure@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailure(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7334U)));
    target(self, p0);
}

// RVA 0x7420; ?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7420U)));
    target(self);
}

// RVA 0x7560; ?FreeObject@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7560U)));
    target(self);
}

// RVA 0x7774; ?ReplyWithLargeData@LRPC_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithLargeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7774U)));
    return target(self);
}

// RVA 0x794C; ?PrepareViewDataForFreeing@LRPC_SCALL@@AEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareViewDataForFreeing(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x794CU)));
    return target(self, p0);
}

// RVA 0x79A0; ?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79A0U)));
    return target(self, p0, p1);
}

// RVA 0x7E00; ?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E00U)));
    return target(self, p0, p1);
}

// RVA 0x8214; ?FreeAlpcSectionAndView@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeAlpcSectionAndView(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8214U)));
    target(self, p0);
}

// RVA 0x836C; ?CheckForSpaceInCache@LRPC_VIEW_CACHE_BASE@@IEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_VIEW_CACHE_BASE_CheckForSpaceInCache(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x836CU)));
    return target(self, p0);
}

// RVA 0x840C; ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_InsertView(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x840CU)));
    target(self, p0, p1);
}

// RVA 0x84D4; ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_IncreaseNumberOfItemsInCache(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84D4U)));
    target(self);
}

// RVA 0x858C; ?PrepareSectionForUse@LRPC_SECTION_CACHE@@AEAAHPEAVLRPC_CACHED_SECTION@@PEAVSectionReadyForUseInfo@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SECTION_CACHE_PrepareSectionForUse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x858CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x85F4; ?AlpcFreeSection@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85F4U)));
    target(self, p0);
}

// RVA 0x8790; ?AlpcFreeView@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8790U)));
    target(self, p0);
}

// RVA 0x87E0; ?AlpcFreeSection@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87E0U)));
    target(self, p0);
}

// RVA 0x882C; ?CloseSecurityContext@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_C_SECURITY_CONTEXT@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CloseSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x882CU)));
    target(self, p0);
}

// RVA 0x88A8; ?NdrSend@@YAJPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrSend(void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88A8U)));
    return target(p0, p1, p2);
}

// RVA 0x8AC4; ?AsyncCliCallStartVerify@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStartVerify(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AC4U)));
    return target(p0);
}

// RVA 0x8AF8; ?NdrpSetTracingActivityIDIfEnabled@@YAHAEAU_GUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpSetTracingActivityIDIfEnabled(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AF8U)));
    return target(p0, p1);
}

// RVA 0x9050; ?NdrSystemHandleMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9050U)));
    return target(p0, p1, p2);
}

// RVA 0x9080; ?Ndr64SystemHandleMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9080U)));
    target(p0, p1, p2);
}

// RVA 0x9098; ?NdrpSystemHandleMarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EKPEAE@Z; PDB internal.
inline void global_NdrpSystemHandleMarshallCommon(void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9098U)));
    target(p0, p1, p2, p3);
}

// RVA 0x9178; ?HandleFailureNoAssociation@LRPC_ADDRESS@@QEAAXJPEAU_PORT_MESSAGE@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleFailureNoAssociation(void* self, std::int32_t p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9178U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x92B8; ?PostDispatchCleanup@LRPC_SCALL@@AEAAXJH@Z; PDB internal.
inline void LRPC_SCALL_PostDispatchCleanup(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92B8U)));
    target(self, p0, p1);
}

// RVA 0x9328; ?SetFaultPacket@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetFaultPacket(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9328U)));
    target(p0, p1, p2, p3);
}

// RVA 0x93C8; ?IsEEInfoEtwEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsEEInfoEtwEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93C8U)));
    return target();
}

// RVA 0x9400; ?RpcpErrorAddRecord@@YAXKJGKFK@Z; PDB internal.
inline void global_RpcpErrorAddRecord(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9400U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9480; ?NdrpRaisePipeException@@YAXPEAU_NDR_PIPE_DESC@@J@Z; PDB internal.
inline void global_NdrpRaisePipeException(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9480U)));
    target(p0, p1);
}

// RVA 0x951C; ?NukeStaleEEInfoIfNecessary@@YAXJ@Z; PDB internal.
inline void global_NukeStaleEEInfoIfNecessary(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x951CU)));
    target(p0);
}

// RVA 0x96A0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96A0U)));
    return target(self, p0);
}

// RVA 0x96B0; ?RpcpStrictAlpcToRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpStrictAlpcToRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B0U)));
    return target(p0);
}

// RVA 0x9AB4; ?I_NdrMesMessageInit@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_I_NdrMesMessageInit(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AB4U)));
    target(p0);
}

// RVA 0x9F30; ?NdrpValidateMesHandleReturnStatus@@YAJPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateMesHandleReturnStatus(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F30U)));
    return target(p0);
}

// RVA 0x9F7C; ?NdrpHandleAllocate@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpHandleAllocate(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F7CU)));
    return target(p0);
}

// RVA 0x9FD4; ?Ndr64GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FD4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xA408; ?Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__FULL_PTR_TO_REFID_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA408U)));
    return target(self);
}

// RVA 0xA498; ?Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__REFID_TO_FULLPTR_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA498U)));
    return target(self);
}

// RVA 0xA530; ?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA530U)));
    return target(self, p0, p1);
}

// RVA 0xA7D0; ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_c934374ccab1d2ba(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7D0U)));
    return target(self);
}

// RVA 0xA7F8; ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9f39c8e540f1d4ca(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7F8U)));
    target(self, p0);
}

// RVA 0xA864; ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_5e43a2661d3569aa(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA864U)));
    target(self);
}

// RVA 0xA968; ?InitializeProcCount@SecurityCacheEntry@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SecurityCacheEntry_InitializeProcCount(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA968U)));
    return target(self, p0);
}

// RVA 0xAB80; ?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB80U)));
    return target(self);
}

// RVA 0xACDC; ?RemoveFromCausalFlowNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_RemoveFromCausalFlowNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACDCU)));
    target(self);
}

// RVA 0xAD44; ?RemoveFromFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_RemoveFromFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD44U)));
    target(self, p0);
}

// RVA 0xAFF0; ?FreeObject@LRPC_SCALL@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFF0U)));
    target(self);
}

// RVA 0xB570; ?RevertToSelf@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB570U)));
    return target(self);
}

// RVA 0xB6B0; ?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6B0U)));
    return target(self, p0);
}

// RVA 0xB7F8; ?ImpersonateClientEx@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientEx(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7F8U)));
    return target(self, p0);
}

// RVA 0xB880; ?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* OICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB880U)));
    return target(self);
}

// RVA 0xB930; ?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB930U)));
    return target(self, p0);
}

// RVA 0xBB30; ?FreeWrapper@@YAXPEAX@Z; PDB internal.
inline void global_FreeWrapper(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB30U)));
    target(p0);
}

// RVA 0xBD90; ?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD90U)));
    return target(self, p0, p1);
}

// RVA 0xBDC0; ?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDC0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBE10; ?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE10U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBF70; ?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF70U)));
    return target(self, p0, p1, p2);
}

// RVA 0xBFE0; ?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFE0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC0D0; ?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0D0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC26C; ?CompleteBind@LRPC_CASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@PEAUtagLRPC_BIND_DATA@@PEAPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_CompleteBind(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC26CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC398; ?CleanupBindingsUsedForBind@LRPC_CASSOCIATION@@AEAAXHPEAPEAVLRPC_BINDING@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CleanupBindingsUsedForBind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC398U)));
    target(self, p0, p1);
}

// RVA 0xC440; ?AbortCall@LRPC_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC440U)));
    target(self, p0);
}

// RVA 0xC4EC; ?DoAbortStateTransitions@LRPC_BASE_CCALL@@IEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAbortStateTransitions(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4ECU)));
    return target(self, p0);
}

// RVA 0xC59C; ?GetShutdownError@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_GetShutdownError(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC59CU)));
    return target(self);
}

// RVA 0xC5F0; ?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5F0U)));
    return target(self);
}

// RVA 0xC620; ?LrpcBHDriveStateForwardRoutine@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBHDriveStateForwardRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC620U)));
    target(p0);
}

// RVA 0xC698; ?DriveStateForwardAsyncCallback@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForwardAsyncCallback(void* self, std::int32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC698U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC814; ?RpcpCloneAndAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpCloneAndAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC814U)));
    target(p0);
}

// RVA 0xC850; ?RpcpAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC850U)));
    target(p0);
}

// RVA 0xC88C; ?RpcpSetEEInfoUnsafe@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpSetEEInfoUnsafe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC88CU)));
    target(p0);
}

// RVA 0xC8C0; ?RpcpAddEEInfoToChain@@YAXPEAPEAUtagExtendedErrorInfo@@PEAU1@@Z; PDB internal.
inline void global_RpcpAddEEInfoToChain(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8C0U)));
    target(p0, p1);
}

// RVA 0xC8F4; ?UnpickleEEInfoFromFault@LRPC_CASSOCIATION@@QEAAPEAUtagExtendedErrorInfo@@PEAU_LRPC_FAULT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_UnpickleEEInfoFromFault(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8F4U)));
    return target(self, p0);
}

// RVA 0xC990; ?SanitizeErrorCodeFromServer@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SanitizeErrorCodeFromServer(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC990U)));
    return target(p0);
}

// RVA 0xC9B8; ?RpcpIsFatalError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsFatalError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9B8U)));
    return target(p0);
}

// RVA 0xC9F0; ?I_RpcBindingInqCurrentModifiedId@@YAJPEAXPEAU_LUID@@@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcBindingInqCurrentModifiedId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9F0U)));
    return target(p0, p1);
}

// RVA 0xCAC0; ?NdrFullPointerQueryPointer@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAXEPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryPointer(void* p0, void* p1, std::uint8_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAC0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCD10; ?CheckLrpcBinding@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBinding(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD10U)));
    return target(p0, p1);
}

// RVA 0xCD20; ?FindInterfaceTransfer@RPC_SERVER@@QEAAJPEAU_RPC_SYNTAX_IDENTIFIER@@0I0PEAPEAVRPC_INTERFACE@@PEAH22@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_FindInterfaceTransfer(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD20U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xCEF0; ?SelectTransferSyntax@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@I0PEAH11@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_SelectTransferSyntax(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::uint32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEF0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xD050; ?MatchSyntaxIdentifiers@@YAIPEAU_RPC_SYNTAX_IDENTIFIER@@0@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MatchSyntaxIdentifiers(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD050U)));
    return target(p0, p1);
}

// RVA 0xD0B0; ?NdrUDTSimpleTypeUnmarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0B0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD4B0; ?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4B0U)));
    return target(self);
}

// RVA 0xD530; ?Ndr64MesTypeDecode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeDecode(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD530U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD86C; ?Ndr64pCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD86CU)));
    target(p0);
}

// RVA 0xD964; ?NdrpReadPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpReadPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD964U)));
    target(p0, p1);
}

// RVA 0xDC0C; ?Ndr64pValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_Ndr64pValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC0CU)));
    target(p0);
}

// RVA 0xDC54; ?Ndr64pMesTypeInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PROC_CONTEXT@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64pMesTypeInit(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC54U)));
    target(p0, p1, p2);
}

// RVA 0xDD7C; ?GenericHandleUnbind@@YAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
inline void global_GenericHandleUnbind(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD7CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xDE80; ?NdrCleanupAllSystemHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrCleanupAllSystemHandles(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDE80U)));
    target(p0);
}

// RVA 0xDFF0; ?Ndr64VaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDFF0U)));
    target(p0, p1, p2);
}

// RVA 0xE1F0; ?CreateLrpcBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateLrpcBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE1F0U)));
    return target(p0, p1, p2);
}

// RVA 0xE2D0; ?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE2D0U)));
    target(self);
}

// RVA 0xE3D0; ?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PDB internal.
inline void LRPC_SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE3D0U)));
    target(self, p0);
}

// RVA 0xE3F8; ?Find@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Find(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE3F8U)));
    return target(self, p0);
}

// RVA 0xE430; ?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE430U)));
    target(self, p0);
}

// RVA 0xE460; ?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE460U)));
    return target(self);
}

// RVA 0xE550; ?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE550U)));
    target(self, p0);
}

// RVA 0xE6F0; ?NdrFullPointerInsertRefId@@YAXPEAU_FULL_PTR_XLAT_TABLES@@KPEAX@Z; PE export.
inline void global_NdrFullPointerInsertRefId(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE6F0U)));
    target(p0, p1, p2);
}

// RVA 0xE7A0; ?NdrFullPointerQueryRefId@@YAHPEAU_FULL_PTR_XLAT_TABLES@@KEPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryRefId(void* p0, std::uint32_t p1, std::uint8_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE7A0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xE8D0; ?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE8D0U)));
    target(self, p0);
}

// RVA 0xEF60; ?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEF60U)));
    return target(self, p0);
}

// RVA 0xEFBC; ?NDRSContextInitializeCollection@@YAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NDRSContextInitializeCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEFBCU)));
    return target(p0);
}

// RVA 0xF028; ?NdrSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF028U)));
    target(p0, p1, p2, p3);
}

// RVA 0xF1FC; ?Ndr64SaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64SaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF1FCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xF348; ?Init@?$NDRHash@U_CONTEXT_HANDLE_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__CONTEXT_HANDLE_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF348U)));
    return target(self);
}

// RVA 0xF440; ?NdrComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF440U)));
    target(p0, p1, p2);
}

// RVA 0xF760; ?Ndr64pRangeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pRangeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF760U)));
    target(p0, p1);
}

// RVA 0xF820; ?Ndr64EmbeddedUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF820U)));
    target(p0, p1, p2, p3);
}

// RVA 0xF840; ?Ndr64TopLevelUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF840U)));
    target(p0, p1, p2, p3);
}

// RVA 0xF85C; ?Ndr64UserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64UserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF85CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xFA18; ?Ndr64UserMarshallPointeeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeUnmarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFA18U)));
    target(p0, p1, p2);
}

// RVA 0xFAA0; ?Ndr64UserMarshallUnmarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallUnmarshallInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFAA0U)));
    target(p0, p1, p2);
}

// RVA 0xFC20; ?Ndr64EmbeddedUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFC20U)));
    target(p0, p1, p2);
}

// RVA 0xFC30; ?Ndr64TopLevelUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFC30U)));
    target(p0, p1, p2);
}

// RVA 0xFC40; ?Ndr64UserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFC40U)));
    target(p0, p1, p2, p3);
}

// RVA 0xFCBC; ?Ndr64UserMarshallPointeeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFCBCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xFD44; ?Ndr64UserMarshallMarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallMarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFD44U)));
    target(p0, p1, p2, p3);
}

// RVA 0xFF88; ?NdrpLoadNdrOleExtension@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpLoadNdrOleExtension() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFF88U)));
    return target();
}

// RVA 0x107C4; ?DropMsgAttributes@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@K@Z; PDB internal.
inline void LRPC_CASSOCIATION_DropMsgAttributes(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x107C4U)));
    target(self, p0, p1);
}

// RVA 0x1089C; ?SetDropMsgAttributes@@YAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@K@Z; PDB internal.
inline void global_SetDropMsgAttributes(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1089CU)));
    target(p0, p1);
}

// RVA 0x10930; ?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10930U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x10950; ?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10950U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x10970; ?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10970U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x10990; ?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10990U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x109BC; ?AddSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_AddSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x109BCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x10B3C; ?GetSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10B3CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x10EA0; ?NdrpRecordCustomUnmarshal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEBEE@Z; PDB internal.
inline void global_NdrpRecordCustomUnmarshal(void* p0, void* p1, void* p2, const void* p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10EA0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x10F9C; ?FreeOldSid@LPC_NORMALIZED_SID@@AEAAXXZ; PDB internal.
inline void LPC_NORMALIZED_SID_FreeOldSid(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10F9CU)));
    target(self);
}

// RVA 0x10FC4; ?Add@SID_CACHE@@QEAAJPEBGPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Add(void* self, const void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10FC4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x11138; ?RpcpLookupAccountName@@YAJPEBGPEAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountName(const void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11138U)));
    return target(p0, p1, p2);
}

// RVA 0x111DC; ?Query@SID_CACHE@@QEAAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Query(void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x111DCU)));
    return target(self, p0, p1);
}

// RVA 0x112EC; ?DuplicateSID@@YAPEAXQEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateSID(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x112ECU)));
    return target(p0);
}

// RVA 0x1134C; ?RpcpLookupAccountNameDirect@@YAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountNameDirect(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1134CU)));
    return target(p0, p1);
}

// RVA 0x11510; ?Ndr64VaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11510U)));
    target(p0, p1, p2);
}

// RVA 0x11630; ?Ndr64SimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64SimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11630U)));
    target(p0, p1, p2, p3);
}

// RVA 0x116B4; ?Ndr64pEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_Ndr64pEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x116B4U)));
    target(p0, p1, p2);
}

// RVA 0x117B0; ?Ndr64ConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x117B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x11980; ?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11980U)));
    target(self);
}

// RVA 0x119D4; ?AlpcSendWaitReceivePort@LRPC_CASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x119D4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x11AA0; ?Ndr64VaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64VaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11AA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x11BF0; ?CaptureModifiedIdEx@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedIdEx(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11BF0U)));
    return target(p0);
}

// RVA 0x11CC4; ?CaptureThreadToken@@YAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureThreadToken(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11CC4U)));
    return target(p0, p1);
}

// RVA 0x11D50; ?Ndr64VaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11D50U)));
    target(p0, p1);
}

// RVA 0x12038; ?MessageReceived@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12038U)));
    target(self);
}

// RVA 0x12A40; ?NdrSystemHandleUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12A40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x12AA0; ?Ndr64SystemHandleUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SystemHandleUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12AA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x12AF4; ?NdrpSystemHandleUnmarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEEK@Z; PDB internal.
inline void global_NdrpSystemHandleUnmarshallCommon(void* p0, void* p1, std::uint8_t p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12AF4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x12D10; ?Ndr64UserMarshalFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshalFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12D10U)));
    target(p0, p1, p2);
}

// RVA 0x12DA4; ?FromAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_FromAlpcHandleAttribute(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12DA4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x12EF8; ?Ndr64ContextHandleInitialize@@YAPEAU_NDR_SCONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ContextHandleInitialize(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12EF8U)));
    return target(p0, p1);
}

// RVA 0x12FB0; ?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12FB0U)));
    return target(self, p0, p1);
}

// RVA 0x130BC; ?EndAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_EndAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x130BCU)));
    target(self, p0);
}

// RVA 0x13140; ?NMP_SyncSendRecv@@YAJPEAXIPEAEPEAIPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSendRecv(void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13140U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x132E0; ?NMP_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x132E0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x133E0; ?CO_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x133E0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x134D0; ?CO_SubmitSyncRead@@YAJPEAVBASE_CONNECTION@@PEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitSyncRead(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x134D0U)));
    return target(p0, p1, p2);
}

// RVA 0x135C4; ?UTIL_GetOverlappedResultEx@@YAJPEAXPEAU_OVERLAPPED@@PEAKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_GetOverlappedResultEx(void* p0, void* p1, void* p2, std::int32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x135C4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x13644; ?UTIL_WaitForSyncIO@@YAKPEAU_OVERLAPPED@@HK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_UTIL_WaitForSyncIO(void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = std::uint32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13644U)));
    return target(p0, p1, p2);
}

// RVA 0x13790; ?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13790U)));
    return target(self, p0, p1);
}

// RVA 0x137D0; ?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x137D0U)));
    return target(self, p0, p1);
}

// RVA 0x13854; ?BasePrepareForRetry@LRPC_BASE_BINDING_HANDLE@@QEAAJJPEAVLRPC_BIND_CCALL@@PEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BasePrepareForRetry(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13854U)));
    return target(self, p0, p1, p2);
}

// RVA 0x13A34; ?SetAssociation@LRPC_BASE_CCALL@@QEAAXPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_SetAssociation(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13A34U)));
    target(self, p0);
}

// RVA 0x13A90; ?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13A90U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x13B90; ?ImpersonateClient@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13B90U)));
    return target(self, p0);
}

// RVA 0x13C54; ?ImpersonateClient@OSF_SCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13C54U)));
    return target(self);
}

// RVA 0x13CB0; ?SetThreadSecurityContext@@YAJPEAVSECURITY_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetThreadSecurityContext(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13CB0U)));
    return target(p0);
}

// RVA 0x13CE8; ?NewContext@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVMINICOMPUTE_QUEUE_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_NewContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13CE8U)));
    return target(self);
}

// RVA 0x13F74; ?AttemptRetry@LRPC_BIND_CCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AttemptRetry(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F74U)));
    return target(self, p0);
}

// RVA 0x1401C; ?RpcpErrorAddRecord@@YAXKJGKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_2(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1401CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x14060; ?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_BROKEN_FLOW_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14060U)));
    target(self);
}

// RVA 0x14060; ?FreeObject@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14060U)));
    target(self);
}

// RVA 0x14094; ?DispatchQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXHKPEAH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_DispatchQueuedCalls(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14094U)));
    target(self, p0, p1, p2);
}

// RVA 0x14224; ?NextWithKey@SIMPLE_DICT@@QEAAPEAXAEAIPEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_NextWithKey(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14224U)));
    return target(self, p0, p1);
}

// RVA 0x14270; ?FindOrCreateCausalFlow@LRPC_BINDING_HANDLE@@AEAAJPEAPEAVLRPC_CAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_FindOrCreateCausalFlow(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14270U)));
    return target(self, p0);
}

// RVA 0x143E4; ?CleanupOrphanedCasaulFlowEntries@LRPC_BINDING_HANDLE@@AEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_CleanupOrphanedCasaulFlowEntries(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x143E4U)));
    target(self);
}

// RVA 0x14550; ?SendCausalFlowListForCleanup@LRPC_CASSOCIATION@@QEAAXPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SendCausalFlowListForCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14550U)));
    target(self, p0);
}

// RVA 0x1461C; ?SendReservedMessage@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SendReservedMessage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1461CU)));
    target(self);
}

// RVA 0x14904; ?NdrpAllocPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpAllocPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14904U)));
    target(p0, p1);
}

// RVA 0x14A40; ?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14A40U)));
    return target(self);
}

// RVA 0x14D00; ?NdrSystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14D00U)));
    target(p0, p1, p2);
}

// RVA 0x14D50; ?Ndr64SystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14D50U)));
    target(p0, p1, p2);
}

// RVA 0x14D90; ?NdrFreeSystemHandleCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EPEAX@Z; PDB internal.
inline void global_NdrFreeSystemHandleCommon(void* p0, std::uint8_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14D90U)));
    target(p0, p1, p2);
}

// RVA 0x14E00; ?StringCharSearchWithEscape@@YAPEAGPEAGI@Z; PDB internal.
[[nodiscard]] inline void* global_StringCharSearchWithEscape(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E00U)));
    return target(p0, p1);
}

// RVA 0x14E50; ?NdrpSimpleTypeEnum16Marshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeEnum16Marshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E50U)));
    target(p0, p1);
}

// RVA 0x14E98; ?Ndr64CorrelationPass@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64CorrelationPass(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E98U)));
    target(p0);
}

// RVA 0x14F30; ?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14F30U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x14F5C; ?UTIL_ReadFile@@YAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_ReadFile(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14F5CU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x15000; ?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15000U)));
    target(self, p0, p1);
}

// RVA 0x15060; ?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15060U)));
    target(self, p0, p1);
}

// RVA 0x1510C; ?AbortAssociation@LRPC_CASSOCIATION@@QEAAXJ@Z; PDB internal.
inline void LRPC_CASSOCIATION_AbortAssociation(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1510CU)));
    target(self, p0);
}

// RVA 0x15190; ?CO_Recv@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Recv(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15190U)));
    return target(p0);
}

// RVA 0x151B0; ?CO_SubmitRead@@YAJPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitRead(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x151B0U)));
    return target(p0);
}

// RVA 0x15290; ?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15290U)));
    target(self);
}

// RVA 0x15330; ?Ndr64ComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15330U)));
    target(p0, p1, p2, p3);
}

// RVA 0x15470; ?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15470U)));
    return target(self, p0, p1, p2);
}

// RVA 0x15560; ?ReleasePartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15560U)));
    target(self);
}

// RVA 0x15580; ?RequestPartialReceiveQuota@BASE_CONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RequestPartialReceiveQuota(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15580U)));
    return target(self, p0);
}

// RVA 0x15710; ?HandleReservedMessageReply@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleReservedMessageReply(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15710U)));
    target(self, p0);
}

// RVA 0x157C0; ?AskForReservedMessage@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AskForReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x157C0U)));
    return target(self);
}

// RVA 0x15900; ?SetReservedMessageAvailable@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SetReservedMessageAvailable(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15900U)));
    target(self);
}

// RVA 0x1592C; ?AlpcCreateReservedMessage@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcCreateReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1592CU)));
    return target(self);
}

// RVA 0x159EC; ?ParseReservedMessage@@YAHPEAXPEAU_PORT_MESSAGE@@PEBU_LRPC_PARSE_RESERVED_MSG_CALLBACK_IF@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseReservedMessage(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x159ECU)));
    return target(p0, p1, p2);
}

// RVA 0x15AC0; ?PrepareSectionForUse@@YAHPEAVLRPC_CACHED_SECTION@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareSectionForUse(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15AC0U)));
    return target(p0, p1, p2);
}

// RVA 0x15B00; ?NMP_ConnectionQueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15B00U)));
    return target(p0, p1);
}

// RVA 0x15BA4; ?NMP_GetClientProcessBuffer@@YAJPEAXPEAU_FILE_PIPE_CLIENT_PROCESS_BUFFER_V2@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_GetClientProcessBuffer(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15BA4U)));
    return target(p0, p1);
}

// RVA 0x15C4C; ?ToAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAXPEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
inline void LRPC_SYSTEM_HANDLE_DATA_ToAlpcHandleAttribute(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15C4CU)));
    target(self, p0);
}

// RVA 0x15C90; ?UTIL_WriteFile@@YAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_WriteFile(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15C90U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x15DC0; ?Ndr64NonConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15DC0U)));
    target(p0, p1, p2);
}

// RVA 0x15E70; ?Ndr64NonConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15E70U)));
    target(p0, p1, p2);
}

// RVA 0x15ED0; ?Ndr64pCommonStringSize@@YAIPEAU_MIDL_STUB_MESSAGE@@PEAEPEBUNDR64_STRING_HEADER_FORMAT@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_Ndr64pCommonStringSize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15ED0U)));
    return target(p0, p1, p2);
}

// RVA 0x15FF8; ?FixWireRepForDComVerGTE54@@YAHPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixWireRepForDComVerGTE54(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15FF8U)));
    return target(p0);
}

// RVA 0x16050; ?AddToFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_AddToFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16050U)));
    target(self, p0);
}

// RVA 0x16110; ?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16110U)));
    target(self);
}

// RVA 0x16150; ?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSend(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16150U)));
    return target(self, p0, p1);
}

// RVA 0x16240; ?FreeObject@OSF_SCONNECTION@@UEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16240U)));
    target(self);
}

// RVA 0x162A8; ?RemoveConnection@OSF_ASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_ASSOCIATION_RemoveConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x162A8U)));
    target(self);
}

// RVA 0x16364; ?RemoveAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@HPEAV2@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_RemoveAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16364U)));
    return target(self, p0, p1);
}

// RVA 0x164B0; ?NdrpArrayDimensions@@YAJPEAU_MIDL_STUB_MESSAGE@@PEBEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayDimensions(void* p0, const void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x164B0U)));
    return target(p0, p1, p2);
}

// RVA 0x1658C; ?DereferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DereferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1658CU)));
    target(self, p0);
}

// RVA 0x16644; ?CleanupConnectionList@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_CleanupConnectionList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16644U)));
    target(self, p0);
}

// RVA 0x16708; ?GetClientSid@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetClientSid(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16708U)));
    return target(self, p0, p1);
}

// RVA 0x16830; ?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16830U)));
    return target(self, p0);
}

// RVA 0x16A00; ?Ndr64VaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16A00U)));
    target(p0, p1, p2);
}

// RVA 0x16A4C; ?Next@SIMPLE_DICT2@@QEAAPEAXAEAIH@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Next(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16A4CU)));
    return target(self, p0, p1);
}

// RVA 0x16AA0; ?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16AA0U)));
    target(self, p0);
}

// RVA 0x16AD0; ?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16AD0U)));
    target(self);
}

// RVA 0x16B64; ?Free@BCache2@@QEAAXPEAX@Z; PDB internal.
inline void BCache2_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16B64U)));
    target(self, p0);
}

// RVA 0x16C3C; ?SwitchToTree@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_76ca0977688f4ef9(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16C3CU)));
    target(self);
}

// RVA 0x16DD0; ?ReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_ReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16DD0U)));
    target(self);
}

// RVA 0x16E10; ?Ndr64SupplementMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16E10U)));
    target(p0, p1, p2);
}

// RVA 0x16E70; ?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16E70U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x16FE8; ?ActuallySetupAddress@LRPC_ADDRESS@@AEAAJPEAGPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ActuallySetupAddress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16FE8U)));
    return target(self, p0, p1);
}

// RVA 0x17160; ?GenerateRandomNumber@@YAJPEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GenerateRandomNumber(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17160U)));
    return target(p0, p1);
}

// RVA 0x17190; ?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17190U)));
    return target(self, p0);
}

// RVA 0x17280; ?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17280U)));
    target(self);
}

// RVA 0x17300; ?UnregisterLrpcCallForCancels@THREAD@@QEAAXPEAVCCALL@@0@Z; PDB internal.
inline void THREAD_UnregisterLrpcCallForCancels(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17300U)));
    target(self, p0, p1);
}

// RVA 0x17370; ?SafeAllocFreeProc@@YAXPEAX@Z; PE export.
inline void global_SafeAllocFreeProc(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17370U)));
    target(p0);
}

// RVA 0x17380; ?Ndr64SupplementUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SupplementUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17380U)));
    target(p0, p1, p2, p3);
}

// RVA 0x173E0; ?CreateOsfBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateOsfBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x173E0U)));
    return target(p0, p1, p2);
}

// RVA 0x17478; ?SwitchToTree@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_86cde7e7414cb9af(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17478U)));
    target(self);
}

// RVA 0x17680; ?Ndr64pCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64pCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17680U)));
    target(p0, p1, p2);
}

// RVA 0x176F0; ?_LockSpin@CSpinLock@@AEAAXXZ; PDB internal.
inline void CSpinLock__LockSpin(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x176F0U)));
    target(self);
}

// RVA 0x1791C; ?UuidGetValues@@YAJPEAU_UUID_CACHED_VALUES_STRUCT@@PECE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UuidGetValues(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1791CU)));
    return target(p0, p1);
}

// RVA 0x17A24; ?CreateAndSetActivityId@CALL@@QEAAXXZ; PDB internal.
inline void CALL_CreateAndSetActivityId(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17A24U)));
    target(self);
}

// RVA 0x17AC0; ?ListFind@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAPEAVServerContextHandle@@AEAVWIRE_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_e4d5218205e4a015(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17AC0U)));
    return target(self, p0);
}

// RVA 0x17B10; ?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z; PDB internal.
inline void OSF_SCONNECTION_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17B10U)));
    target(self, p0);
}

// RVA 0x17B30; ?NdrpRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17B30U)));
    target(p0, p1, p2);
}

// RVA 0x17C54; ?ObjectUuidCompose@DCE_BINDING@@QEAAPEAGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_ObjectUuidCompose(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17C54U)));
    return target(self, p0);
}

// RVA 0x17CA8; ?AllocateEmptyString@@YAPEAGXZ; PDB internal.
[[nodiscard]] inline void* global_AllocateEmptyString() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17CA8U)));
    return target();
}

// RVA 0x17CCC; ?FindOrCreateToken@OSF_CASSOCIATION@@QEAAJPEAXPEAU_LUID@@PEAPEAVRPC_TOKEN@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_FindOrCreateToken(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17CCCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x17DB0; ?NdrpRangeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpRangeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17DB0U)));
    return target(p0, p1);
}

// RVA 0x17E60; ?NdrpConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17E60U)));
    target(p0, p1, p2);
}

// RVA 0x17F00; ?FreeObject@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17F00U)));
    target(self);
}

// RVA 0x17F70; ?NMP_ConnectionImpersonateClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionImpersonateClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17F70U)));
    return target(p0);
}

// RVA 0x18018; ?InitializeAsyncLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeAsyncLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18018U)));
    return target();
}

// RVA 0x180D0; ?NdrSystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x180D0U)));
    target(p0, p1, p2);
}

// RVA 0x18110; ?Ndr64EmbeddedUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18110U)));
    target(p0, p1);
}

// RVA 0x18120; ?Ndr64UserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18120U)));
    target(p0, p1, p2);
}

// RVA 0x1817C; ?Ndr64UserMarshallPointeeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXE@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1817CU)));
    target(p0, p1, p2);
}

// RVA 0x181D8; ?SingleThreadedAddReference@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x181D8U)));
    target(self);
}

// RVA 0x18250; ?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18250U)));
    return target(self);
}

// RVA 0x18320; ?Ndr64NonConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18320U)));
    target(p0, p1);
}

// RVA 0x183F0; ?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x183F0U)));
    target(self);
}

// RVA 0x18404; ?MakePartiallyBound@DCE_BINDING@@QEAAXXZ; PDB internal.
inline void DCE_BINDING_MakePartiallyBound(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18404U)));
    target(self);
}

// RVA 0x18430; ?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18430U)));
    return target(self, p0);
}

// RVA 0x185B0; ?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x185B0U)));
    return target(self, p0);
}

// RVA 0x186B4; ?RpcpAsyncSetRuntimeInfo@@YAXPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
inline void global_RpcpAsyncSetRuntimeInfo(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x186B4U)));
    target(p0, p1);
}

// RVA 0x18710; ?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18710U)));
    target(self, p0);
}

// RVA 0x18724; ?AddEndpoint@DCE_BINDING@@QEAAXPEAG@Z; PDB internal.
inline void DCE_BINDING_AddEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18724U)));
    target(self, p0);
}

// RVA 0x18760; ?NdrpConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18760U)));
    target(p0, p1, p2);
}

// RVA 0x18840; ?CleanupCachedSections@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupCachedSections(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18840U)));
    target(self);
}

// RVA 0x18880; ?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18880U)));
    return target(self, p0);
}

// RVA 0x18B08; ?ResetLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_ResetLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18B08U)));
    target(self);
}

// RVA 0x18B50; ?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18B50U)));
    return target(self);
}

// RVA 0x18B78; ?GetDceBinding@OSF_BINDING_HANDLE@@AEAAPEAVDCE_BINDING@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18B78U)));
    return target(self);
}

// RVA 0x18CF0; ?EndCall@RPC_INTERFACE@@QEAAXIH@Z; PDB internal.
inline void RPC_INTERFACE_EndCall(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18CF0U)));
    target(self, p0, p1);
}

// RVA 0x18D3C; ?EndNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_EndNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18D3CU)));
    target(self);
}

// RVA 0x18D84; ?Decrement@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Decrement(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18D84U)));
    return target(self);
}

// RVA 0x18DB0; ?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18DB0U)));
    target(self, p0);
}

// RVA 0x18E34; ?ConvertPrivateEEInfoToPublicEEInfo@@YAJPEAUtagExtendedErrorInfo@@HPEAUtagRPC_EXTENDED_ERROR_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateEEInfoToPublicEEInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18E34U)));
    return target(p0, p1, p2);
}

// RVA 0x18F58; ?ConvertPrivateParamToPublicParam@@YAJPEAUtagParam@@HPEAUtagRPC_EE_INFO_PARAM@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateParamToPublicParam(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18F58U)));
    return target(p0, p1, p2);
}

// RVA 0x18FA8; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEUString@@HPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18FA8U)));
    return target(p0, p1, p2);
}

// RVA 0x19084; ?NDRSConvertUserContextToContextHandle@@YAPEAVServerContextHandle@@PEAVSCALL@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NDRSConvertUserContextToContextHandle(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19084U)));
    return target(p0, p1);
}

// RVA 0x190F0; ?CheckOsfBindingForDestruction@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckOsfBindingForDestruction(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x190F0U)));
    return target(p0, p1);
}

// RVA 0x19180; ?NDRSRundownContextHandle@@YAXPEAVServerContextHandle@@@Z; PDB internal.
inline void global_NDRSRundownContextHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19180U)));
    target(p0);
}

// RVA 0x192B0; ?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x192B0U)));
    return target(self);
}

// RVA 0x19310; ?LrpcEpResolveCompleteRoutine@@YAXPEAVEP_LOOKUP@@@Z; PDB internal.
inline void global_LrpcEpResolveCompleteRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19310U)));
    target(p0);
}

// RVA 0x19328; ?ResolveEndpointComplete@LRPC_BASE_BINDING_HANDLE@@QEAAXJ@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_ResolveEndpointComplete(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19328U)));
    target(self, p0);
}

// RVA 0x193A8; ?CompleteOnePart@LRPC_BASE_BINDING_HANDLE@@QEAAXJJPEAVLRPC_CLIENT_IO@@HHPEAG@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x193A8U)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x19490; ?Ndr64pDcomClientExceptionHandling@@YAXPEAU_MIDL_STUB_MESSAGE@@KJPEAT_CLIENT_CALL_RETURN@@@Z; PDB internal.
inline void global_Ndr64pDcomClientExceptionHandling(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19490U)));
    target(p0, p1, p2, p3);
}

// RVA 0x19530; ?NMP_ConnectionRevertToSelf@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionRevertToSelf(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19530U)));
    return target(p0);
}

// RVA 0x19560; ?ThreadPoolInvokeCallback@LRPC_CLIENT_IO@@SAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void LRPC_CLIENT_IO_ThreadPoolInvokeCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19560U)));
    target(p0, p1);
}

// RVA 0x19588; ?InvokeCallback@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_InvokeCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19588U)));
    target(self);
}

// RVA 0x195B0; ?CompareWithoutSecurityOptions@DCE_BINDING@@QEAAHPEAV1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_CompareWithoutSecurityOptions(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x195B0U)));
    return target(self, p0, p1);
}

// RVA 0x19680; ?UpdateTargetResource@@YAGPECJG@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_UpdateTargetResource(void* p0, std::uint16_t p1) {
    using Fn = std::uint16_t (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19680U)));
    return target(p0, p1);
}

// RVA 0x196F0; ?LrpcBaseProviderComplete@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBaseProviderComplete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x196F0U)));
    target(p0);
}

// RVA 0x19A08; ?NdrMesTypeFree@@YAXPEAXPEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_NdrMesTypeFree(void* p0, const void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19A08U)));
    target(p0, p1, p2, p3);
}

// RVA 0x19AB4; ?BeginAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_BeginAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19AB4U)));
    target(self, p0);
}

// RVA 0x19B24; ?Increment@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Increment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19B24U)));
    return target(self);
}

// RVA 0x19B60; ?LookupNotifyRoutine@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupNotifyRoutine(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19B60U)));
    target(self);
}

// RVA 0x19CA0; ?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void SVR_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19CA0U)));
    target(self);
}

// RVA 0x19D60; ?RpcpErrorAddRecord@@YAXKJGKFKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_3(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19D60U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x19E84; ?ServerListen@RPC_SERVER@@QEAAJIII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ServerListen(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19E84U)));
    return target(self, p0, p1, p2);
}

// RVA 0x19FC8; ?WaitForStopServerListening@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitForStopServerListening(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19FC8U)));
    return target(self);
}

// RVA 0x1A0E0; ?SyncWait@CLIENT_IO_PROVIDER@@QEAAJKPEAVLRPC_CLIENT_IO@@PEAVMUTEX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_SyncWait(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A0E0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1A150; ?Wait@EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A150U)));
    return target(self, p0);
}

// RVA 0x1A2B0; ?CloseCapturedToken@@YAXPEAX@Z; PDB internal.
inline void global_CloseCapturedToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A2B0U)));
    target(p0);
}

// RVA 0x1A2E0; ?LrpcCAssociationConnectIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcCAssociationConnectIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A2E0U)));
    target(p0, p1);
}

// RVA 0x1A34C; ?RememberCall@SecurityCacheEntry@@QEAAXKK@Z; PDB internal.
inline void SecurityCacheEntry_RememberCall(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A34CU)));
    target(self, p0, p1);
}

// RVA 0x1A434; ?SingleThreadedAddMultipleReferences@REFERENCED_OBJECT@@QEAAXJ@Z; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddMultipleReferences(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A434U)));
    target(self, p0);
}

// RVA 0x1A470; ?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A470U)));
    target(self);
}

// RVA 0x1A4A4; ?AlpcFreeView@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A4A4U)));
    target(self, p0);
}

// RVA 0x1A500; ?CheckLrpcBindingAndUseNDR20@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBindingAndUseNDR20(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A500U)));
    return target(p0, p1);
}

// RVA 0x1A5B0; ?RpcFreeBuffer@@YAXPEAX@Z; PE export.
inline void global_RpcFreeBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A5B0U)));
    target(p0);
}

// RVA 0x1A5D0; ?FindAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@KPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_FindAssociation(void* self, std::uint32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A5D0U)));
    return target(self, p0, p1);
}

// RVA 0x1A688; ?SignalAsync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalAsync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A688U)));
    target(self, p0);
}

// RVA 0x1A6D0; ?GlobalMutexClear@@YAXXZ; PDB internal.
inline void global_GlobalMutexClear() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A6D0U)));
    target();
}

// RVA 0x1A6F0; ?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_ADDRESS_TransSecondarySize(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A6F0U)));
    return target(self);
}

// RVA 0x1A77C; ?NormalizeServerSid@LRPC_BASE_BINDING_HANDLE@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_NormalizeServerSid(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A77CU)));
    return target(self, p0);
}

// RVA 0x1A894; ?RpcpShouldFreeHandle@@YAHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpShouldFreeHandle(std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A894U)));
    return target(p0, p1);
}

// RVA 0x1A8B4; ?IsRetryErrorCode@LRPC_BASE_RETRY_THUNK@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_RETRY_THUNK_IsRetryErrorCode(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A8B4U)));
    return target(self, p0);
}

// RVA 0x1AA30; ?FreeEmergencyOrNormalMessageWithCompletionList@@YAXPEAVLRPC_ADDRESS@@PEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessageWithCompletionList(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AA30U)));
    target(p0, p1);
}

// RVA 0x1AA50; ?FreeEmergencyOrNormalMessage@@YAXPEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AA50U)));
    target(p0);
}

// RVA 0x1AA7C; ?Remove@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAEAEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_f3478632e4fc2128(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AA7CU)));
    return target(self, p0);
}

// RVA 0x1AB2C; ?ObjectSetType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectSetType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AB2CU)));
    return target(p0, p1);
}

// RVA 0x1AC08; ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_b92637d6c3bf3f1b(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AC08U)));
    return target(self, p0);
}

// RVA 0x1AC38; ?ListFind@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_8e29ca01721fcfa3(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AC38U)));
    return target(self, p0);
}

// RVA 0x1AC68; ?Insert@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAXPEAVOBJECT_ENTRY@@@Z; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_d55cf0c8aa626525(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AC68U)));
    target(self, p0);
}

// RVA 0x1ACC0; ?I_RpcInitNdrImports@@YAXPEAPEBU_NDR_CALLBACK_ROUTINES_TABLE@@@Z; PE export.
inline void global_I_RpcInitNdrImports(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ACC0U)));
    target(p0);
}

// RVA 0x1ACE0; ?COMMON_TowerConstruct@@YAJPEAD00PEAGPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerConstruct(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ACE0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x1B0E8; ?LrpcMapRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcMapRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B0E8U)));
    return target(p0);
}

// RVA 0x1B340; ?ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B340U)));
    return target(p0, p1, p2);
}

// RVA 0x1B380; ?GlobalMutexRequest@@YAXXZ; PDB internal.
inline void global_GlobalMutexRequest() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B380U)));
    target();
}

// RVA 0x1B3B8; ?SupportedPContext@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContext(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B3B8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1B480; ?IncrementCount@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_IncrementCount(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B480U)));
    target(self);
}

// RVA 0x1B620; ?Ndr64ContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B620U)));
    target(p0, p1, p2);
}

// RVA 0x1B660; ?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B660U)));
    return target(self, p0);
}

// RVA 0x1B6D0; ?NdrUDTSimpleTypeMarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B6D0U)));
    return target(p0, p1, p2);
}

// RVA 0x1B714; ?IsStdCredsSecurityProvider@CLIENT_AUTH_INFO@@SAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsStdCredsSecurityProvider(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B714U)));
    return target(p0);
}

// RVA 0x1B760; ?NdrUDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrUDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B760U)));
    target(p0, p1, p2);
}

// RVA 0x1B7D0; ?I_RpcMgmtQueryDedicatedThreadPool@@YAEXZ; PE export.
[[nodiscard]] inline std::uint8_t global_I_RpcMgmtQueryDedicatedThreadPool() {
    using Fn = std::uint8_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B7D0U)));
    return target();
}

// RVA 0x1B940; ?NMP_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B940U)));
    return target(p0);
}

// RVA 0x1BA18; ?BeginActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_BeginActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BA18U)));
    target(self);
}

// RVA 0x1BAC0; ?RpcpInterfaceGroupIdleTimerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_RpcpInterfaceGroupIdleTimerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BAC0U)));
    target(p0, p1, p2);
}

// RVA 0x1BB0C; ?PostIdleChangeNotification@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PostIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BB0CU)));
    target(self);
}

// RVA 0x1BBF8; ?SignalSync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalSync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BBF8U)));
    target(self, p0);
}

// RVA 0x1BD60; ?Ndr64NonConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64NonConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BD60U)));
    target(p0, p1, p2, p3);
}

// RVA 0x1BD80; ?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BD80U)));
    return target(self, p0);
}

// RVA 0x1BE5C; ?AlpcSendCancelMessage@LRPC_CASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcSendCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BE5CU)));
    target(self, p0);
}

// RVA 0x1BF18; ?CancelCall@LRPC_BASE_CCALL@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_CancelCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BF18U)));
    target(self);
}

// RVA 0x1C2C0; ?IfgroupIdleChangeNotificationWorkerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z; PDB internal.
inline void global_IfgroupIdleChangeNotificationWorkerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C2C0U)));
    target(p0, p1, p2);
}

// RVA 0x1C2D0; ?PerformIdleChangeNotification@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PerformIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C2D0U)));
    target(self);
}

// RVA 0x1C4B8; ?HandleCancelMessage@LRPC_SASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C4B8U)));
    target(self, p0);
}

// RVA 0x1C820; ?LrpcServerHandleDeleteFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_DELETE_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleDeleteFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C820U)));
    target(p0, p1, p2);
}

// RVA 0x1C838; ?DeleteFlowsFromRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_DELETE_FLOW_INFO@@K@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteFlowsFromRequest(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C838U)));
    target(self, p0, p1);
}

// RVA 0x1C944; ?DeleteCausalFlowEntry@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@H@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteCausalFlowEntry(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C944U)));
    target(self, p0, p1);
}

// RVA 0x1CCE8; ?CancelCallIfThere@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_CancelCallIfThere(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CCE8U)));
    target(self, p0);
}

// RVA 0x1CDDC; ?GetSelectiveBindingSettings@@YAKPEAW4SB_VER@@PEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSettings(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CDDCU)));
    return target(p0, p1, p2);
}

// RVA 0x1CE7C; ?Ndr64SimpleTypeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEE@Z; PDB internal.
inline void global_Ndr64SimpleTypeUnmarshall(void* p0, void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CE7CU)));
    target(p0, p1, p2);
}

// RVA 0x1CFA8; ?CompletionListNeedsActivating@LRPC_ADDRESS@@QEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompletionListNeedsActivating(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CFA8U)));
    target(self);
}

// RVA 0x1D198; ?AddAddressToLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_AddAddressToLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D198U)));
    target(self);
}

// RVA 0x1D314; ?AlpcVerifyServerSid@LRPC_CASSOCIATION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcVerifyServerSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D314U)));
    return target(self, p0);
}

// RVA 0x1D690; ?Ndr64SystemHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D690U)));
    target(p0, p1);
}

// RVA 0x1D6F0; ?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void LRPC_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D6F0U)));
    target(self, p0, p1);
}

// RVA 0x1D720; ?RpcpPurgeAndSetEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpPurgeAndSetEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D720U)));
    target(p0);
}

// RVA 0x1D794; ?Insert@SIMPLE_DICT2@@QEAAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SIMPLE_DICT2_Insert(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D794U)));
    return target(self, p0, p1);
}

// RVA 0x1D8C0; ?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D8C0U)));
    return target(self);
}

// RVA 0x1D8EC; ?GetAnonymousToken@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_GetAnonymousToken() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D8ECU)));
    return target();
}

// RVA 0x1D960; ?RpcpSignalEventRundownRoutine@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSignalEventRundownRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D960U)));
    target(p0);
}

// RVA 0x1D990; ?Ndr64pPointerLayoutUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutUnmarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D990U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x1DB54; ?NdrpUnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionBufferSize(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DB54U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x1DC7C; ?Ndr64pPointerLayoutMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DC7CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x1DDD8; ?Delete@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Delete(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DDD8U)));
    return target(self, p0);
}

// RVA 0x1DE20; ?I_RpcAPCRoutine@@YAXPEAX00@Z; PDB internal.
inline void global_I_RpcAPCRoutine(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DE20U)));
    target(p0, p1, p2);
}

// RVA 0x1DE9C; ?Ndr64pPointerLayoutBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutBufferSize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DE9CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x1E000; ?NdrConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E000U)));
    target(p0, p1, p2);
}

// RVA 0x1E1E0; ?CompleteListen@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E1E0U)));
    return target(self);
}

// RVA 0x1E360; ?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E360U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x1E3E0; ?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E3E0U)));
    return target(self, p0, p1);
}

// RVA 0x1E4C8; ?ThreadHandle@THREAD@@QEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* THREAD_ThreadHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E4C8U)));
    return target(self);
}

// RVA 0x1E560; ?COMMON_ResubmitListenCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_COMMON_ResubmitListenCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E560U)));
    target(p0, p1, p2);
}

// RVA 0x1E5F0; ?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E5F0U)));
    return target(self);
}

// RVA 0x1E69C; ?Cleanup@RPCP_ALPC_HANDLE_ATTR@@QEAAXXZ; PDB internal.
inline void RPCP_ALPC_HANDLE_ATTR_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E69CU)));
    target(self);
}

// RVA 0x1E6C0; ?SetFlagInterlockedOnce@CompositeFlags@@QEAAHI@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedOnce(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E6C0U)));
    return target(self, p0);
}

// RVA 0x1E79C; ?HandleRumpMessage@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E79CU)));
    target(self, p0);
}

// RVA 0x1E850; ?NdrpFreeMemoryList@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeMemoryList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E850U)));
    target(p0);
}

// RVA 0x1E918; ?HandleReservedMessageRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReservedMessageRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E918U)));
    target(self, p0, p1);
}

// RVA 0x1E998; ?UnlockCompletionListZone@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_UnlockCompletionListZone(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E998U)));
    target(self);
}

// RVA 0x1E9C4; ?NdrpCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E9C4U)));
    target(p0, p1, p2);
}

// RVA 0x1EBA0; ?COMMON_TowerExplode@@YAJPEAE0KPEAPEAD11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerExplode(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EBA0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x1EDC0; ?GetProtseqAndEndpointFromFloor3@@YAJPEFAU_FLOOR_234@@PEAEKPEAPEAD22@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetProtseqAndEndpointFromFloor3(const void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(const void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EDC0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x1EFC8; ?LrpcTowerExplode@@YAJPEFAU_FLOOR_234@@PEAEKPEAPEAD22@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcTowerExplode(const void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(const void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EFC8U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x1F230; ?GetLoadedClientTransportInfoFromId@@YAPEAVTRANS_INFO@@G@Z; PDB internal.
[[nodiscard]] inline void* global_GetLoadedClientTransportInfoFromId(std::uint16_t p0) {
    using Fn = void* (*)(std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F230U)));
    return target(p0);
}

// RVA 0x1F2BC; ?RpcpCopyUuidVector@@YAJPEAPEAU_UUID_VECTOR@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyUuidVector(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F2BCU)));
    return target(p0, p1);
}

// RVA 0x1F360; ?COMMON_ServerCompleteListen@@YAXPEAX@Z; PDB internal.
inline void global_COMMON_ServerCompleteListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F360U)));
    target(p0);
}

// RVA 0x1F390; ?COMMON_ResubmitListen@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_COMMON_ResubmitListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F390U)));
    target(p0);
}

// RVA 0x1F3EC; ?COMMON_ListenForPNPNotifications@@YAXXZ; PDB internal.
inline void global_COMMON_ListenForPNPNotifications() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F3ECU)));
    target();
}

// RVA 0x1F58C; ?IsRpcProtocolSequenceSupported@@YAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsRpcProtocolSequenceSupported(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F58CU)));
    return target(p0);
}

// RVA 0x1F740; ?NMP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F740U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x1FA80; ?NMP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FA80U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x1FEC4; ?NMP_CreateFile@@YAJPEAGKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateFile(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FEC4U)));
    return target(p0, p1, p2);
}

// RVA 0x20074; ?NMP_IsLocalAlias@@YAHQEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_IsLocalAlias(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20074U)));
    return target(p0);
}

// RVA 0x200E4; ?NMP_CreateDisconnectPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateDisconnectPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x200E4U)));
    return target(p0);
}

// RVA 0x20240; ?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20240U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x202B8; ?GetClientName@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetClientName(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x202B8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x20544; ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_GetUserNameW(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20544U)));
    return target(self, p0, p1);
}

// RVA 0x205C8; ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_LookupUser(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x205C8U)));
    return target(p0, p1);
}

// RVA 0x20820; ?RpcConfigInquireProtocolSequences@@YAJPEAPEAU_RPC_PROTSEQ_VECTORW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcConfigInquireProtocolSequences(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20820U)));
    return target(p0);
}

// RVA 0x20950; ?NMP_SetSecurity@@YAJPEAUNMP_ADDRESS@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SetSecurity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20950U)));
    return target(p0, p1);
}

// RVA 0x20AAC; ?DuplicateString2@@YAPEAGPEBG0@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString2(const void* p0, const void* p1) {
    using Fn = void* (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20AACU)));
    return target(p0, p1);
}

// RVA 0x20CCC; ?CreateInterfaceGroup@RPC_SERVER@@QEAAJPEAURPC_INTERFACE_TEMPLATEW@@KPEAURPC_ENDPOINT_TEMPLATEW@@KKP6AXPEAX2K@Z2PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CreateInterfaceGroup(void* self, void* p0, std::uint32_t p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20CCCU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x21178; ?RpcpCopyInterfaceTemplate@@YAJPEAURPC_INTERFACE_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyInterfaceTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21178U)));
    return target(p0, p1);
}

// RVA 0x21234; ?RpcpCopyEndpointTemplate@@YAJPEAURPC_ENDPOINT_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyEndpointTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21234U)));
    return target(p0, p1);
}

// RVA 0x212D0; ?Cleanup@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x212D0U)));
    target(self);
}

// RVA 0x2145C; ?EnableGCOnCounter@@YAJKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableGCOnCounter(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2145CU)));
    return target(p0, p1);
}

// RVA 0x21488; ?GarbageCollectionNeeded@@YAHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GarbageCollectionNeeded(std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21488U)));
    return target(p0, p1);
}

// RVA 0x215B4; ?EnableAsyncIfNecessary@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_EnableAsyncIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x215B4U)));
    return target(self);
}

// RVA 0x21650; ?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21650U)));
    return target(self, p0, p1);
}

// RVA 0x216C0; ?TrySubmitWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_TrySubmitWork(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x216C0U)));
    return target(p0, p1);
}

// RVA 0x21710; ?EnableAsync@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_EnableAsync(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21710U)));
    return target(self);
}

// RVA 0x21810; ?CreateIoEx@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@00K_KPEAU_TP_IO@@@Z0HPEAPEAVRPC_THREAD_POOL_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateIoEx(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21810U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x218D0; ?CreateTimer@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z1PEAPEAVRPC_THREAD_POOL_TIMER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateTimer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x218D0U)));
    return target(p0, p1, p2);
}

// RVA 0x2194C; ?CreateAlpc@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@0PEAU_TP_ALPC@@0@Z0PEAPEAVRPC_THREAD_POOL_ALPC@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateAlpc(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2194CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x21A00; ?InitializeCallbackEnvironmentIfNecessary@RPC_THREAD_POOL@@CAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_InitializeCallbackEnvironmentIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21A00U)));
    return target();
}

// RVA 0x21B60; ?PerformGarbageCollection@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_PerformGarbageCollection(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21B60U)));
    target(p0, p1, p2);
}

// RVA 0x21D28; ?Flush@BCACHE@@QEAAXXZ; PDB internal.
inline void BCACHE_Flush(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21D28U)));
    target(self);
}

// RVA 0x21DC0; ?LrpcDeleteLingeringAssociations@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21DC0U)));
    target();
}

// RVA 0x21F00; ?Delete@SIMPLE_DICT@@QEAAPEAXI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Delete(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21F00U)));
    return target(self, p0);
}

// RVA 0x21F28; ?RemoveAssociationDictionaryReference@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveAssociationDictionaryReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21F28U)));
    target(self);
}

// RVA 0x21F90; ?OsfDeleteLingeringAssociations@OSF_CASSOCIATION@@SAXXZ; PDB internal.
inline void OSF_CASSOCIATION_OsfDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21F90U)));
    target();
}

// RVA 0x22130; ?TriggerCloseClientPort@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_TriggerCloseClientPort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22130U)));
    target(self);
}

// RVA 0x221DC; ?HandleConnectionClose@LRPC_CASSOCIATION@@AEAAXKH@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleConnectionClose(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x221DCU)));
    target(self, p0, p1);
}

// RVA 0x22264; ?MessageReceivedWithClosePending@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22264U)));
    target(self);
}

// RVA 0x22310; ?ShutdownRequested@OSF_CASSOCIATION@@QEAAXJPEAVOSF_CCONNECTION@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ShutdownRequested(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22310U)));
    target(self, p0, p1);
}

// RVA 0x22438; ?OsfDeleteIdleConnections@OSF_CCONNECTION@@SAXXZ; PDB internal.
inline void OSF_CCONNECTION_OsfDeleteIdleConnections() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22438U)));
    target();
}

// RVA 0x22510; ?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22510U)));
    target(self);
}

// RVA 0x22700; ?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22700U)));
    target(self);
}

// RVA 0x22710; ?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22710U)));
    target(self);
}

// RVA 0x22838; ?GetCallBatchesPerUnitOfTime@LRPC_ADDRESS@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_ADDRESS_GetCallBatchesPerUnitOfTime(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22838U)));
    return target(self);
}

// RVA 0x2287C; ?EndActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_EndActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2287CU)));
    target(self);
}

// RVA 0x228FC; ?RestartIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_RestartIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x228FCU)));
    target(self);
}

// RVA 0x22A60; ?CompleteListen@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22A60U)));
    return target(self);
}

// RVA 0x22B4C; ?CloseInterfaceGroup@RPC_SERVER@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CloseInterfaceGroup(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22B4CU)));
    return target(self, p0);
}

// RVA 0x22CE8; ?CancelIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_CancelIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22CE8U)));
    target(self);
}

// RVA 0x22DB0; ?DeactivateInterfaceGroupEndpoints@RPC_SERVER@@AEAAJPEAVRPCP_INTERFACE_GROUP@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroupEndpoints(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22DB0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x22F0C; ?ShutdownAddress@LRPC_ADDRESS@@AEAAXH@Z; PDB internal.
inline void LRPC_ADDRESS_ShutdownAddress(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22F0CU)));
    target(self, p0);
}

// RVA 0x230CC; ?DisconnectAlpcPort@LRPC_ADDRESS@@AEAAXPEAXPEAK@Z; PDB internal.
inline void LRPC_ADDRESS_DisconnectAlpcPort(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x230CCU)));
    target(self, p0, p1);
}

// RVA 0x23128; ?DeleteAddressIfNecessary@RPC_SERVER@@QEAAXPEAVRPC_ADDRESS@@@Z; PDB internal.
inline void RPC_SERVER_DeleteAddressIfNecessary(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23128U)));
    target(self, p0);
}

// RVA 0x23170; ?CleanupIdleSContexts@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23170U)));
    target(self);
}

// RVA 0x232C4; ?DeleteItemByBruteForce@SIMPLE_DICT@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_DeleteItemByBruteForce(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x232C4U)));
    return target(self, p0);
}

// RVA 0x232F8; ?DecrementPeriodicGarbageCollectItems@@YAXXZ; PDB internal.
inline void global_DecrementPeriodicGarbageCollectItems() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x232F8U)));
    target();
}

// RVA 0x23360; ?DeactivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXHHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroup(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23360U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x23570; ?TransAbortConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransAbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23570U)));
    target(self);
}

// RVA 0x23584; ?IsAccessDeniedError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAccessDeniedError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23584U)));
    return target(p0);
}

// RVA 0x237C4; ?GetCurrentUserSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetCurrentUserSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x237C4U)));
    return target(p0);
}

// RVA 0x2396C; ?InquireBindings@RPC_SERVER@@QEAAJPEAPEAU_RPC_BINDING_VECTOR@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireBindings(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2396CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x23B64; ?GetListNetworkAddress@RPC_ADDRESS@@QEAAPEAGI@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_GetListNetworkAddress(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23B64U)));
    return target(self, p0);
}

// RVA 0x23BE4; ?IdlePeriodInSeconds@RPCP_INTERFACE_GROUP@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t RPCP_INTERFACE_GROUP_IdlePeriodInSeconds(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23BE4U)));
    return target(self);
}

// RVA 0x23C2C; ?ActivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ActivateInterfaceGroup(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23C2CU)));
    return target(self, p0, p1);
}

// RVA 0x24188; ?Attach@CHeapAnsi@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapAnsi_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24188U)));
    return target(self, p0);
}

// RVA 0x241D4; ?Server2003NegotiateDisable@@YAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Server2003NegotiateDisable(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x241D4U)));
    return target(p0);
}

// RVA 0x24234; ?Unlock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Unlock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24234U)));
    target(self);
}

// RVA 0x242B0; ?ResetAssociation@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ResetAssociation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x242B0U)));
    target(self);
}

// RVA 0x24544; ?FreeOldLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_FreeOldLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24544U)));
    target(self);
}

// RVA 0x24690; ?NDRCContextUnmarshallInternal@@YAXPEAPEAXPEAX11K@Z; PDB internal.
inline void global_NDRCContextUnmarshallInternal(void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24690U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x24A74; ?FindOrCreateInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterface(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24A74U)));
    return target(self, p0, p1);
}

// RVA 0x24B00; ?InterfaceExported@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InterfaceExported(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24B00U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x24B58; ?InterfaceExported@RPC_INTERFACE@@QEAAJPEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InterfaceExported(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24B58U)));
    return target(self, p0, p1, p2);
}

// RVA 0x24CD0; ?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24CD0U)));
    return target(self, p0, p1);
}

// RVA 0x252A8; ?IsBindTimeFeatureNegotiationDisabled@@YAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsBindTimeFeatureNegotiationDisabled(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x252A8U)));
    return target(p0);
}

// RVA 0x25308; ?PopulateFeatureInfo@@YAXPEAUp_cont_list_t@@HPEAU_RPC_SYNTAX_IDENTIFIER@@@Z; PDB internal.
inline void global_PopulateFeatureInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25308U)));
    target(p0, p1, p2);
}

// RVA 0x2555C; ?ReplaceToken@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ReplaceToken(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2555CU)));
    return target(p0);
}

// RVA 0x256E0; ?NotifyConnectionBindCompleted@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionBindCompleted(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x256E0U)));
    target(self);
}

// RVA 0x25748; ?ProcessBindAckOrNak@OSF_CASSOCIATION@@AEAAJPEAUrpcconn_common@@IPEAVOSF_CCONNECTION@@PEAVOSF_CCALL@@PEAPEAVOSF_BINDING@@PEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ProcessBindAckOrNak(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25748U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x25BB4; ?BindCompleteNotify@OSF_CCALL@@QEAAJPEAUp_result_t@@HPEAPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindCompleteNotify(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25BB4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x25CA0; ?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25CA0U)));
    target(self, p0);
}

// RVA 0x25D18; ?FreeCCall@OSF_CCALL@@QEAAXJ@Z; PDB internal.
inline void OSF_CCALL_FreeCCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25D18U)));
    target(self, p0);
}

// RVA 0x25EB0; ?FreeCCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@JK@Z; PDB internal.
inline void OSF_CCONNECTION_FreeCCall(void* self, void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25EB0U)));
    target(self, p0, p1, p2);
}

// RVA 0x26084; ?FreeAsyncEpResolutionDataIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeAsyncEpResolutionDataIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26084U)));
    target(self);
}

// RVA 0x260B4; ?TakeOffQueue@QUEUE@@QEAAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline void* QUEUE_TakeOffQueue(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x260B4U)));
    return target(self, p0);
}

// RVA 0x260D0; ?ReleaseBindingListWithException@@YAXPEAVOSF_BINDING@@0@Z; PDB internal.
inline void global_ReleaseBindingListWithException(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x260D0U)));
    target(p0, p1);
}

// RVA 0x26110; ?FreeAllBindings@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_FreeAllBindings(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26110U)));
    target(self);
}

// RVA 0x2617C; ?DestroyBinding@OSF_CASSOCIATION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DestroyBinding(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2617CU)));
    target(self, p0);
}

// RVA 0x261E8; ?RemoveReference@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x261E8U)));
    return target(self);
}

// RVA 0x262EC; ?FinishSecurityContextSetup@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAIPEAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_FinishSecurityContextSetup(void* self, void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x262ECU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x26368; ?TransferDefaultSecurityContextToCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransferDefaultSecurityContextToCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26368U)));
    target(self, p0);
}

// RVA 0x263A8; ?IsAuthenticationOn@@YAHPEAUCLIENT_AUTH_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuthenticationOn(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x263A8U)));
    return target(p0);
}

// RVA 0x263C4; ?ActuallyDoBinding@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@HKPEAPEAVOSF_BINDING@@PEAHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ActuallyDoBinding(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x263C4U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x2670C; ?AddPContext@OSF_CCONNECTION@@QEAAHPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddPContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2670CU)));
    return target(self, p0);
}

// RVA 0x26794; ?TransGetBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26794U)));
    return target(self, p0, p1);
}

// RVA 0x26794; ?TransGetBuffer@OSF_SCALL@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26794U)));
    return target(self, p0, p1);
}

// RVA 0x26794; ?TransGetBuffer@OSF_SCONNECTION@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26794U)));
    return target(self, p0, p1);
}

// RVA 0x267C4; ?ConstructPContextList@@YAXPEAUp_cont_list_t@@PEAVOSF_BINDING@@H@Z; PDB internal.
inline void global_ConstructPContextList(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x267C4U)));
    target(p0, p1, p2);
}

// RVA 0x268AC; ?SendBindPacket@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@HPEAVOSF_CCALL@@EKPEAW4AssocGroupIdLockMode@@HPEAPEAUrpcconn_common@@PEAIPEAU5@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendBindPacket(void* self, void* p0, std::int32_t p1, void* p2, std::uint8_t p3, std::uint32_t p4, void* p5, std::int32_t p6, void* p7, void* p8, void* p9, std::uint32_t p10) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, std::uint8_t, std::uint32_t, void*, std::int32_t, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x268ACU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x26C64; ?ValidateHeader@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ValidateHeader(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26C64U)));
    return target(self, p0, p1);
}

// RVA 0x26CC8; ?BindToServer@OSF_CCALL@@QEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindToServer(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26CC8U)));
    return target(self, p0);
}

// RVA 0x26E34; ?OpenConnectionAndBind@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@KHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_OpenConnectionAndBind(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26E34U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2724C; ?SwapToken@OSF_BINDING_HANDLE@@QEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SwapToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2724CU)));
    return target(self, p0);
}

// RVA 0x27284; ?SwapTokenOnThread@@YAHPEAVRPC_TOKEN@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenOnThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27284U)));
    return target(p0, p1);
}

// RVA 0x27304; ?TransOpen@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAG111PEAXHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransOpen(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27304U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x27444; ?GetEffectiveTimeoutForBind@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetEffectiveTimeoutForBind(void* self, void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27444U)));
    return target(self, p0, p1);
}

// RVA 0x274A0; ?ProcessRequestOrResponse@OSF_CCALL@@AEAAJPEAUrpcconn_request@@IHPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessRequestOrResponse(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x274A0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x275E0; ?EatAuthInfoFromPacket@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x275E0U)));
    return target(self, p0, p1);
}

// RVA 0x27680; ?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27680U)));
    return target(self, p0);
}

// RVA 0x27698; ?AddVerificationTrailer@OSF_CCALL@@AEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_AddVerificationTrailer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27698U)));
    target(self, p0);
}

// RVA 0x27734; ?GetAuthenticationService@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationService(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27734U)));
    return target(self);
}

// RVA 0x27784; ?GetAuthenticationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27784U)));
    return target(self);
}

// RVA 0x277D0; ?SendReceive@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_SendReceive(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x277D0U)));
    return target(p0, p1);
}

// RVA 0x278A4; ?FreeBufferDo@OSF_CCALL@@QEAAXPEAX@Z; PDB internal.
inline void OSF_CCALL_FreeBufferDo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x278A4U)));
    target(self, p0);
}

// RVA 0x278C8; ?SendReceiveHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceiveHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x278C8U)));
    return target(self, p0, p1);
}

// RVA 0x279A4; ?UnregisterForCancels@THREAD@@QEAAXXZ; PDB internal.
inline void THREAD_UnregisterForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x279A4U)));
    target(self);
}

// RVA 0x279C4; ?SetSendBufferSizeIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x279C4U)));
    target(self);
}

// RVA 0x279F0; ?FastSendReceive@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_FastSendReceive(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x279F0U)));
    return target(self, p0, p1);
}

// RVA 0x27DAC; ?ActuallyProcessPDU@OSF_CCALL@@AEAAJPEAUrpcconn_common@@IPEAU_RPC_MESSAGE@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ActuallyProcessPDU(void* self, void* p0, std::uint32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27DACU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x27EC0; ?SendNextFragment@OSF_CCALL@@AEAAJEHPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendNextFragment(void* self, std::uint8_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint8_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27EC0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x281AC; ?SendFragment@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@PEAVOSF_CCALL@@IIIIIPEAEHPEAXKPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendFragment(void* self, void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, std::uint32_t p10, void* p11, void* p12) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x281ACU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

// RVA 0x28300; ?TransSendReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIPEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSendReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28300U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x2853C; ?RestoreTokenIfNecessary@@YAXHPEAX@Z; PDB internal.
inline void global_RestoreTokenIfNecessary(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2853CU)));
    target(p0, p1);
}

// RVA 0x28574; ?SwapTokenIfNecessary@@YAHPEAVOSF_BINDING_HANDLE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenIfNecessary(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28574U)));
    return target(p0, p1);
}

// RVA 0x285B0; ?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x285B0U)));
    return target(self, p0, p1);
}

// RVA 0x28670; ?GetBufferWithoutCleanup@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferWithoutCleanup(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28670U)));
    return target(self, p0, p1);
}

// RVA 0x28730; ?ReserveSpaceForSecurityIfNecessary@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReserveSpaceForSecurityIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28730U)));
    return target(self);
}

// RVA 0x28778; ?UpdateMaxFragLength@OSF_CCALL@@AEAAXK@Z; PDB internal.
inline void OSF_CCALL_UpdateMaxFragLength(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28778U)));
    target(self, p0);
}

// RVA 0x28838; ?SizeVerificationTrailer@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SizeVerificationTrailer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28838U)));
    return target(self);
}

// RVA 0x28880; ?GetCallSecurityContext@OSF_CCALL@@QEAAPEAVCSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetCallSecurityContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28880U)));
    return target(self);
}

// RVA 0x288C0; ?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x288C0U)));
    return target(self, p0);
}

// RVA 0x28980; ?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28980U)));
    return target(self, p0, p1);
}

// RVA 0x28A28; ?IsNamedPipeTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNamedPipeTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28A28U)));
    return target(self);
}

// RVA 0x28A58; ?AllocateCCall@OSF_BINDING_HANDLE@@QEAAJPEAPEAVOSF_CCALL@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28A58U)));
    return target(self, p0, p1, p2);
}

// RVA 0x28D1C; ?IsNullEndpoint@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNullEndpoint(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28D1CU)));
    return target(self);
}

// RVA 0x28D3C; ?InitCCallWithAssociation@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InitCCallWithAssociation(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28D3CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x28E28; ?AllocateOrInitCCall@OSF_CASSOCIATION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_AllocateOrInitCCall(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28E28U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x29270; ?AddReference@OSF_BINDING@@QEAAXXZ; PDB internal.
inline void OSF_BINDING_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29270U)));
    target(self);
}

// RVA 0x29478; ?ActivateCallWithoutConnection@OSF_CCALL@@QEAAXPEAVOSF_BINDING_HANDLE@@H@Z; PDB internal.
inline void OSF_CCALL_ActivateCallWithoutConnection(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29478U)));
    target(self, p0, p1);
}

// RVA 0x29834; ?IsCertBasedAuthnService@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCertBasedAuthnService(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29834U)));
    return target(p0);
}

// RVA 0x29850; ?AcquireCredentialsForTokenIfNecessary@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireCredentialsForTokenIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29850U)));
    return target(self, p0);
}

// RVA 0x29938; ?AcquireTokenForTransport@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireTokenForTransport(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29938U)));
    return target(self, p0);
}

// RVA 0x299B0; ?FindOrCreateAssociation@OSF_BINDING_HANDLE@@QEAAPEAVOSF_CASSOCIATION@@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_FindOrCreateAssociation(void* self, void* p0, void* p1, void* p2) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x299B0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x29C08; ?GetBindingHandleTimeout@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetBindingHandleTimeout(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29C08U)));
    return target(self, p0);
}

// RVA 0x29C40; ?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29C40U)));
    return target(self, p0, p1);
}

// RVA 0x29C60; ?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29C60U)));
    return target(self, p0, p1);
}

// RVA 0x29C80; ?IsHttpTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsHttpTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29C80U)));
    return target(self);
}

// RVA 0x29CC0; ?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29CC0U)));
    return target(self, p0);
}

// RVA 0x29D6C; ?SetObjectUuid@BINDING_HANDLE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void BINDING_HANDLE_SetObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29D6CU)));
    target(self, p0);
}

// RVA 0x29DDC; ?IsNullUuid@RPC_UUID@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_IsNullUuid(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29DDCU)));
    return target(self);
}

// RVA 0x29E00; ?IsClientLocal@OSF_SCONNECTION@@QEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29E00U)));
    return target(self, p0);
}

// RVA 0x29EAC; ?AssociationRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AssociationRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29EACU)));
    return target(self, p0, p1);
}

// RVA 0x2A7AC; ?TransQueryClientProcess@OSF_SCONNECTION@@QEAAHPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientProcess(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A7ACU)));
    return target(self, p0);
}

// RVA 0x2A870; ?InquireBinding@RPC_ADDRESS@@QEAAPEAVBINDING_HANDLE@@PEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_InquireBinding(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A870U)));
    return target(self, p0);
}

// RVA 0x2ACF8; ?ProcessPContextList@OSF_SCONNECTION@@AEAAJPEAVOSF_ADDRESS@@PEAUp_cont_list_t@@PEAIHPEAUp_result_list_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ProcessPContextList(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2ACF8U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x2B128; ?GetClientFeaturesDescriptionFromTransferSyntax@@YAHPEBUp_syntax_id_t@@PEAUp_result_t@@PEAPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetClientFeaturesDescriptionFromTransferSyntax(const void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B128U)));
    return target(p0, p1, p2);
}

// RVA 0x2B590; ?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B590U)));
    target(self);
}

// RVA 0x2B610; ?UnBind@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_UnBind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B610U)));
    target(self);
}

// RVA 0x2B9C8; ?AddAssociation@OSF_ADDRESS@@QEAAHPEAVOSF_ASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_AddAssociation(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B9C8U)));
    return target(self, p0);
}

// RVA 0x2BA6C; ?CreateConnection@OSF_CASSOCIATION@@AEAAJPEAVOSF_BINDING_HANDLE@@HHHPEAPEAVOSF_CCALL@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CreateConnection(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3, void* p4, void* p5, std::int32_t p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BA6CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x2BBD4; ?SetActivityIDFromThread@CALL@@QEAAXXZ; PDB internal.
inline void CALL_SetActivityIDFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BBD4U)));
    target(self);
}

// RVA 0x2BC54; ?Lock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BC54U)));
    target(self);
}

// RVA 0x2C214; ?DeleteSecurityContext@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_DeleteSecurityContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C214U)));
    target(self);
}

// RVA 0x2C2B0; ?RpcpGetAndClearEEInfoFromThread@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndClearEEInfoFromThread() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C2B0U)));
    return target();
}

// RVA 0x2C2D8; ?ConnectionAborted@OSF_CASSOCIATION@@QEAAHPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ConnectionAborted(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C2D8U)));
    return target(self, p0);
}

// RVA 0x2C388; ?TransClose@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransClose(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C388U)));
    target(self);
}

// RVA 0x2C3D0; ?NotifyConnectionClosed@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionClosed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C3D0U)));
    target(self);
}

// RVA 0x2C660; ?NMP_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C660U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x2C6D4; ?DeleteConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_DeleteConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C6D4U)));
    target(self);
}

// RVA 0x2C740; ?NMP_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C740U)));
    return target(p0, p1);
}

// RVA 0x2CE24; ?SetLastSecurityContext@OSF_SCONNECTION@@AEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCONNECTION_SetLastSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CE24U)));
    target(self, p0);
}

// RVA 0x2CF50; ?CommonConstructor@THREAD@@QEAAXXZ; PDB internal.
inline void THREAD_CommonConstructor(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CF50U)));
    target(self);
}

// RVA 0x2D260; ?NMP_SubmitConnect@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_NMP_SubmitConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D260U)));
    target(p0);
}

// RVA 0x2D300; ?NMP_ConnectNamedPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectNamedPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D300U)));
    return target(p0);
}

// RVA 0x2D39C; ?NMP_CreatePipeInstance@@YAJPEAUNMP_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreatePipeInstance(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D39CU)));
    return target(p0, p1);
}

// RVA 0x2D530; ?Abort@NMP_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D530U)));
    return target(self);
}

// RVA 0x2D790; ?DispatchIOHelper@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_DispatchIOHelper(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D790U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x2D7F0; ?NMP_FreePipeInstance@@YAXPEAUNMP_ADDRESS@@PEAVNMP_PIPE_INSTANCE@@H@Z; PDB internal.
inline void global_NMP_FreePipeInstance(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D7F0U)));
    target(p0, p1, p2);
}

// RVA 0x2D8A0; ?NMP_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D8A0U)));
    return target(p0, p1);
}

// RVA 0x2D8E0; ?CleanupPartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_CleanupPartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D8E0U)));
    target(self);
}

// RVA 0x2DBA0; ?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DBA0U)));
    return target(self, p0);
}

// RVA 0x2DC20; ?NdrCheckAsyncPipeStatus@@YAJPEAXPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrCheckAsyncPipeStatus(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DC20U)));
    return target(p0, p1);
}

// RVA 0x2DF60; ?NMP_AbortHelper@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_AbortHelper(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DF60U)));
    return target(p0, p1);
}

// RVA 0x2E0B0; ?Lock@CSpinLock@@QEAAXXZ; PDB internal.
inline void CSpinLock_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E0B0U)));
    target(self);
}

// RVA 0x2E170; ?IsIoStarting@BASE_CONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_IsIoStarting(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E170U)));
    return target(self);
}

// RVA 0x2E238; ?AbortConnection@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E238U)));
    target(self);
}

// RVA 0x2E280; ?Clear@MUTEX@@QEAAXXZ; PDB internal.
inline void MUTEX_Clear(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E280U)));
    target(self);
}

// RVA 0x2E294; ?Delete@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_Delete(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E294U)));
    target(self);
}

// RVA 0x2E3FC; ?FindInterfaceManager@RPC_INTERFACE@@QEAAPEAVRPC_INTERFACE_MANAGER@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_FindInterfaceManager(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E3FCU)));
    return target(self, p0);
}

// RVA 0x2E444; ?DoSyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E444U)));
    return target(self, p0);
}

// RVA 0x2E550; ?DispatchToStub@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStub(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E550U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x2E7B0; ?DispatchToStubWithObject@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@PEAVRPC_UUID@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWithObject(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E7B0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x2EB80; ?DispatchToStubWorker@RPC_INTERFACE@@AEAAJPEAU_RPC_MESSAGE@@IHPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWorker(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EB80U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2F0C8; ?DispatchRPCCall@OSF_SCALL@@QEAAHE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DispatchRPCCall(void* self, std::uint8_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F0C8U)));
    return target(self, p0);
}

// RVA 0x2F194; ?DispatchHelper@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DispatchHelper(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F194U)));
    target(self);
}

// RVA 0x2F380; ?RevertToSelf@OSF_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F380U)));
    return target(self);
}

// RVA 0x2F3F4; ?ClearThreadSecurityContext@@YAPEAVSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_ClearThreadSecurityContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F3F4U)));
    return target();
}

// RVA 0x2F430; ?SetSendBufferSizeIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F430U)));
    target(self);
}

// RVA 0x2F460; ?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F460U)));
    return target(self, p0);
}

// RVA 0x2F600; ?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F600U)));
    return target(self, p0, p1);
}

// RVA 0x2F670; ?SendNextFragment@OSF_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendNextFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F670U)));
    return target(self);
}

// RVA 0x2F948; ?SendFragment@OSF_SCONNECTION@@QEAAJPEAUrpcconn_common@@IIIPEAEHPEAXPEAVOSF_SCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendFragment(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, std::int32_t p5, void* p6, void* p7, std::int32_t p8) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F948U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x2FCC4; ?IsSecureSendFragment@OSF_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSecureSendFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FCC4U)));
    return target(self);
}

// RVA 0x2FCF8; ?GetAuthLevel@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAuthLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FCF8U)));
    return target(self);
}

// RVA 0x2FD18; ?GetAdditionalSpaceForSecurity@OSF_SCALL@@QEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAdditionalSpaceForSecurity(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FD18U)));
    return target(self);
}

// RVA 0x2FD3C; ?IsSecure@RPC_INTERFACE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecure(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FD3CU)));
    return target(self);
}

// RVA 0x2FD5C; ?IsSecurityCallbackReqd@RPC_INTERFACE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecurityCallbackReqd(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FD5CU)));
    return target(self, p0);
}

// RVA 0x2FDA8; ?ProcessReceiveComplete@OSF_SCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_SCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FDA8U)));
    target(self, p0, p1, p2);
}

// RVA 0x30624; ?BeginRpcCall@OSF_SCALL@@QEAAHPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_BeginRpcCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30624U)));
    return target(self, p0, p1);
}

// RVA 0x30738; ?ProcessReceivedPDU@OSF_SCALL@@QEAAHPEAUrpcconn_common@@IH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessReceivedPDU(void* self, void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30738U)));
    return target(self, p0, p1, p2);
}

// RVA 0x30F64; ?EatAuthInfoFromPacket@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30F64U)));
    return target(self, p0, p1, p2);
}

// RVA 0x313A4; ?DoSecurityCallbackAndAccessCheck@OSF_SCALL@@QEAAJPEAUrpcconn_request@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DoSecurityCallbackAndAccessCheck(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x313A4U)));
    return target(self, p0);
}

// RVA 0x31514; ?LookupBinding@OSF_SCONNECTION@@QEAAPEAVOSF_SBINDING@@G@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_LookupBinding(void* self, std::uint16_t p0) {
    using Fn = void* (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31514U)));
    return target(self, p0);
}

// RVA 0x31548; ?ValidatePacket@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31548U)));
    return target(p0, p1);
}

// RVA 0x31568; ?ValidatePacketBasic@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacketBasic(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31568U)));
    return target(p0, p1);
}

// RVA 0x315A8; ?MinPacketLength@@YAIPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MinPacketLength(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x315A8U)));
    return target(p0);
}

// RVA 0x31604; ?CleanupCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31604U)));
    target(self);
}

// RVA 0x31748; ?DeactivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DeactivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31748U)));
    target(self);
}

// RVA 0x3176C; ?SetSecurityContext@OSF_SCALL@@QEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCALL_SetSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3176CU)));
    target(self, p0);
}

// RVA 0x317B8; ?CleanupPac@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupPac(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x317B8U)));
    target(self);
}

// RVA 0x317DC; ?FindOrCreateBinding@MTSyntaxBinding@@SAJPEAU_RPC_CLIENT_INTERFACE@@PEAVSIMPLE_DICT@@P6APEAV1@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@ZP6AHPEAV1@PEAX@Z6PEAHQEAPEAV1@QEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTSyntaxBinding_FindOrCreateBinding(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, const void* p6, const void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x317DCU)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x31B84; ?UnregisterIf@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@IPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UnregisterIf(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31B84U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x31CC0; ?WaitForCalls@RPC_INTERFACE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void RPC_INTERFACE_WaitForCalls(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31CC0U)));
    target(self, p0);
}

// RVA 0x31D48; ?UnregisterManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UnregisterManagerEpv(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31D48U)));
    return target(self, p0, p1);
}

// RVA 0x32058; ?ExpandToSize@SIMPLE_DICT@@QEAAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_ExpandToSize(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32058U)));
    return target(self, p0);
}

// RVA 0x32100; ?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32100U)));
    return target(self);
}

// RVA 0x3215C; ?ActivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_ActivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3215CU)));
    target(self);
}

// RVA 0x32278; ?Remove@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAEAEA_K@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_048e1720361c878c(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32278U)));
    return target(self, p0);
}

// RVA 0x3236C; ?FailQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXJH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_FailQueuedCalls(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3236CU)));
    target(self, p0, p1);
}

// RVA 0x32420; ?RemoveReference@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32420U)));
    target(self);
}

// RVA 0x32458; ?BlockForcedRundownOnContextCollection@@YAXPEAX@Z; PDB internal.
inline void global_BlockForcedRundownOnContextCollection(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32458U)));
    target(p0);
}

// RVA 0x32510; ?RpcpCreateThreadIfThreadPoolIsRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateThreadIfThreadPoolIsRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32510U)));
    return target();
}

// RVA 0x32540; ?DestroyContextHandlesForGuard@@YAXPEAXH0@Z; PDB internal.
inline void global_DestroyContextHandlesForGuard(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32540U)));
    target(p0, p1, p2);
}

// RVA 0x327D0; ?NdrpCheckMIDLRobust@@YAKPEBU_MIDL_SERVER_INFO_@@KH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpCheckMIDLRobust(const void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(const void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x327D0U)));
    return target(p0, p1, p2);
}

// RVA 0x32884; ?MaybeQueueCall@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAHPEAPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32884U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3292C; ?MaybeQueueCall@LRPC_SCAUSAL_FLOW@@QEAAJPEAVLRPC_SCALL@@PEAH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3292CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x32BA8; ?ListFind@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAPEAVLRPC_SCAUSAL_FLOW@@AEA_K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_de407500ecdc7117(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32BA8U)));
    return target(self, p0);
}

// RVA 0x32C04; ?Insert@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_301f53b4f91f7039(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32C04U)));
    target(self, p0);
}

// RVA 0x32ED0; ?AlpcNonPipeSend@LRPC_BASE_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcNonPipeSend(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32ED0U)));
    return target(self);
}

// RVA 0x32F40; ?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32F40U)));
    return target(self, p0, p1);
}

// RVA 0x33230; ?RegisterInterface@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAXIIIP6AJ22@Z2PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterInterface(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33230U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x334A4; ?RegisterTypeManager@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_RegisterTypeManager(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x334A4U)));
    return target(self, p0, p1);
}

// RVA 0x335B8; ?FindOrCreateInterfaceInternal@RPC_SERVER@@AEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAJPEAHPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterfaceInternal(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6, void* p7, void* p8) {
    using Fn = void* (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x335B8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x33730; ?CheckForRobust@@YAJPEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckForRobust(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33730U)));
    return target(p0);
}

// RVA 0x3379C; ?FindInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindInterface(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3379CU)));
    return target(self, p0);
}

// RVA 0x3383C; ?LoadFirewallExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3383CU)));
    return target();
}

// RVA 0x338F0; ?HandleConnectionClose@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleConnectionClose(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x338F0U)));
    target(self, p0);
}

// RVA 0x33988; ?RemoveFromAddressDictionary@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_RemoveFromAddressDictionary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33988U)));
    target(self);
}

// RVA 0x33A34; ?FreeAllCausalFlows@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeAllCausalFlows(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33A34U)));
    target(self);
}

// RVA 0x33AC4; ?Next@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAPEAVLRPC_SCAUSAL_FLOW@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_5a4bad54a8d72d75(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33AC4U)));
    return target(self, p0);
}

// RVA 0x33CD8; ?MessageReceivedWithClosePending@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33CD8U)));
    target(self);
}

// RVA 0x33D70; ?NotifyAllActiveCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_NotifyAllActiveCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33D70U)));
    target(self);
}

// RVA 0x33E10; ?NotifyAssociationClosePending@LRPC_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NotifyAssociationClosePending(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33E10U)));
    return target(self);
}

// RVA 0x33E94; ?FreeCachedCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33E94U)));
    target(self);
}

// RVA 0x33F2C; ?NewConnectionRequest@LRPC_ADDRESS@@AEAAJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_NewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33F2CU)));
    return target(self, p0, p1);
}

// RVA 0x340D0; ?RpcpPurgeEEInfo@@YAXXZ; PDB internal.
inline void global_RpcpPurgeEEInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x340D0U)));
    target();
}

// RVA 0x340F4; ?HandleBindRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleBindRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x340F4U)));
    target(self, p0, p1, p2);
}

// RVA 0x341E4; ?RpcpPurgeEEInfoFromThreadIfNecessary@@YAXPEAVTHREAD@@@Z; PDB internal.
inline void global_RpcpPurgeEEInfoFromThreadIfNecessary(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x341E4U)));
    target(p0);
}

// RVA 0x34210; ?AddBinding@LRPC_SASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34210U)));
    return target(self, p0);
}

// RVA 0x344C8; ?CopyAssociationDictionary@LRPC_ADDRESS@@AEAAJPEAVLRPC_SASSOCIATION_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CopyAssociationDictionary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x344C8U)));
    return target(self, p0);
}

// RVA 0x34580; ?Insert@SIMPLE_DICT@@QEAAIPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_Insert(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34580U)));
    return target(self, p0);
}

// RVA 0x34624; ?AddReferenceIfNotZero@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReferenceIfNotZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34624U)));
    return target(self);
}

// RVA 0x34674; ?MessageReceived@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34674U)));
    target(self);
}

// RVA 0x348D8; ?RemoveActiveCall@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_RemoveActiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x348D8U)));
    target(self, p0);
}

// RVA 0x34C90; ?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34C90U)));
    return target(self, p0);
}

// RVA 0x34F78; ?AddReference@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34F78U)));
    return target(self);
}

// RVA 0x34FB0; ?CompleteOnePart@LRPC_CASSOCIATION@@QEAAXJJPEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
inline void LRPC_CASSOCIATION_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34FB0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x354B0; ?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x354B0U)));
    target(self);
}

// RVA 0x35510; ?TrimCachedViews@LRPC_CASSOCIATION@@AEAAXH@Z; PDB internal.
inline void LRPC_CASSOCIATION_TrimCachedViews(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35510U)));
    target(self, p0);
}

// RVA 0x35594; ?TrimCachedSections@LRPC_SASSOCIATION@@QEAAXH@Z; PDB internal.
inline void LRPC_SASSOCIATION_TrimCachedSections(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35594U)));
    target(self, p0);
}

// RVA 0x3560C; ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_FetchViewsForFreeing(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3560CU)));
    target(self, p0, p1);
}

// RVA 0x35888; ?LrpcTrimCachedViews@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcTrimCachedViews() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35888U)));
    target();
}

// RVA 0x358E4; ?EnforceInterfaceSecurityDescriptor@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_EnforceInterfaceSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x358E4U)));
    return target(self, p0);
}

// RVA 0x35D00; ?ReturnLookupValues@EP_LOOKUP_DATA@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ReturnLookupValues(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35D00U)));
    return target(self, p0);
}

// RVA 0x35D60; ?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35D60U)));
    return target(self, p0);
}

// RVA 0x35EB0; ?DuplicateString@@YAPEAGPEBG@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35EB0U)));
    return target(p0);
}

// RVA 0x35FE0; ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_ConvertFromString(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35FE0U)));
    return target(self, p0);
}

// RVA 0x36630; ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_UUID_ConvertToString(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36630U)));
    return target(self, p0);
}

// RVA 0x36880; ?SignalAllIos@CLIENT_IO_PROVIDER@@QEAAXJPEAVMUTEX@@H@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_SignalAllIos(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36880U)));
    target(self, p0, p1, p2);
}

// RVA 0x369E8; ?CommonInit@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_CommonInit(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x369E8U)));
    target(self);
}

// RVA 0x36ADC; ?ResolveEndpoint@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAVLRPC_CLIENT_IO@@PEAU_RPC_CLIENT_INTERFACE@@HK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveEndpoint(void* self, void* p0, void* p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36ADCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x36E24; ?Register@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Register(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36E24U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x36F78; ?ResolveEndpoint@EP_LOOKUP_DATA@@QEAAJPEAG00IKKPEAVRPC_HTTP_RDR_DATA@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ResolveEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36F78U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x37220; ?LookupNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_LookupNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37220U)));
    return target(self);
}

// RVA 0x374D0; ?ProcessNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ProcessNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x374D0U)));
    return target(self);
}

// RVA 0x37D58; ?TransformLrpcEndpointToAlpcPortName@@YAJPEAGPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransformLrpcEndpointToAlpcPortName(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37D58U)));
    return target(p0, p1);
}

// RVA 0x37E20; ?DuplicateString3@@YAPEAGPEBG00@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString3(const void* p0, const void* p1, const void* p2) {
    using Fn = void* (*)(const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37E20U)));
    return target(p0, p1, p2);
}

// RVA 0x37F38; ?SubmitResolveEndpointRequest@LRPC_BASE_BINDING_HANDLE@@QEAAJHPEAUCLIENT_AUTH_INFO@@PEAVRPC_UUID@@PEAU_RPC_CLIENT_INTERFACE@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SubmitResolveEndpointRequest(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37F38U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x382EC; ?LrpcTowerConstruct@@YAJPEADPEFAGPEFAKPEFAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcTowerConstruct(void* p0, const void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x382ECU)));
    return target(p0, p1, p2);
}

// RVA 0x38498; ?Next@SIMPLE_DICT@@QEAAPEAXAEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Next(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38498U)));
    return target(self, p0);
}

// RVA 0x3865C; ?RestoreOldThreadToken@@YAXPEAX@Z; PDB internal.
inline void global_RestoreOldThreadToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3865CU)));
    target(p0);
}

// RVA 0x388E0; ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_BINDING_HANDLE@@PEAVLRPC_CAUSAL_FLOW@@PEAPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x388E0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x38B00; ?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38B00U)));
    return target(self, p0, p1);
}

// RVA 0x39130; ?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39130U)));
    target(self, p0);
}

// RVA 0x39174; ?ResetBindState@LRPC_FAST_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_ResetBindState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39174U)));
    target(self, p0);
}

// RVA 0x39330; ?BaseUnbind@LRPC_BASE_BINDING_HANDLE@@QEAAXHPEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BaseUnbind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39330U)));
    target(self, p0, p1);
}

// RVA 0x397C0; ?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x397C0U)));
    target(self, p0);
}

// RVA 0x39AD0; ?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39AD0U)));
    target(self);
}

// RVA 0x39E10; ?DriveStateForward@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForward(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39E10U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3A608; ?Connect@LRPC_CASSOCIATION@@QEAAJPEAVLRPC_CLIENT_IO@@HKPEAVLPC_NORMALIZED_SID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_Connect(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A608U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x3A990; ?PickAssociation@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PickAssociation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A990U)));
    return target(self);
}

// RVA 0x3B640; ?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B640U)));
    return target(self, p0);
}

// RVA 0x3B9A0; ?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B9A0U)));
    return target(self, p0);
}

// RVA 0x3BB40; ?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BB40U)));
    return target(self, p0);
}

// RVA 0x3C910; ?LrpcServerIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcServerIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C910U)));
    target(p0, p1);
}

// RVA 0x3C930; ?ProcessIO@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_ProcessIO(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C930U)));
    target(self, p0);
}

// RVA 0x3D410; ?HandleRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@0H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRequest(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D410U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x3E850; ?DoSendReceive@LRPC_BASE_CCALL@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoSendReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E850U)));
    return target(self);
}

// RVA 0x3EA70; ?DispatchRequest@LRPC_SCALL@@QEAAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_DispatchRequest(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EA70U)));
    return target(self, p0);
}

// RVA 0x3EF60; ?InitializeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeRequestAndAttributes(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EF60U)));
    return target(self, p0);
}

// RVA 0x3F2B0; ?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F2B0U)));
    target(self, p0);
}

// RVA 0x3F6F0; ?UnpackResponse@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_UnpackResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F6F0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3F990; ?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F990U)));
    return target(self, p0);
}

// RVA 0x3F9B0; ?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F9B0U)));
    return target(self, p0);
}

// RVA 0x3F9D0; ?CleanupSystemHandles@LRPC_SYSTEM_HANDLE_DATA@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F9D0U)));
    return target(self, p0);
}

// RVA 0x3FB20; ?DoSecurityCallbackHelper@RPC_INTERFACE@@QEAAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSecurityCallbackHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FB20U)));
    return target(self, p0, p1);
}

// RVA 0x3FCD0; ?Free@BCACHE@@QEAAXPEAX@Z; PDB internal.
inline void BCACHE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FCD0U)));
    target(self, p0);
}

// RVA 0x3FDE0; ?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FDE0U)));
    return target(self, p0);
}

// RVA 0x40130; ?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40130U)));
    target(self, p0);
}

// RVA 0x40314; ?IoCompleted@LRPC_CASSOCIATION@@QEAAXPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_IoCompleted(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40314U)));
    target(self, p0);
}

// RVA 0x4059C; ?AlpcSend@LRPC_BASE_CCALL@@QEAAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcSend(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4059CU)));
    return target(self, p0, p1);
}

// RVA 0x40700; ?SendReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40700U)));
    target(self);
}

// RVA 0x40AC0; ?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40AC0U)));
    return target(self, p0);
}

// RVA 0x40BA8; ?RpcFreeLrpcAddressBuffer@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_RpcFreeLrpcAddressBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40BA8U)));
    target(self, p0);
}

// RVA 0x40C1C; ?IsPortWithSharedSection@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsPortWithSharedSection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40C1CU)));
    return target(p0);
}

// RVA 0x40EA0; ?RpcpAlpcpGetHeaderSize@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RpcpAlpcpGetHeaderSize(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40EA0U)));
    return target(p0);
}

// RVA 0x40F10; ?ReceiveMessage@@YAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAU_PORT_MESSAGE@@PEAHPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ReceiveMessage(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40F10U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x4103C; ?CompleteOnePart@CLIENT_IO_PROVIDER@@QEAAXXZ; PDB internal.
inline void CLIENT_IO_PROVIDER_CompleteOnePart(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4103CU)));
    target(self);
}

// RVA 0x41078; ?Complete@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Complete(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41078U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x41270; ?RpcpConvertToLongRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpConvertToLongRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41270U)));
    return target();
}

// RVA 0x412A8; ?AttemptConvertToLongRunning@THREAD@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_AttemptConvertToLongRunning(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x412A8U)));
    return target(self);
}

// RVA 0x413E0; ?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x413E0U)));
    return target(self, p0, p1);
}

// RVA 0x41470; ?BaseBindingCopy@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BaseBindingCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41470U)));
    return target(self, p0);
}

// RVA 0x418CC; ?BaseClone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_BaseClone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x418CCU)));
    return target(self, p0);
}

// RVA 0x41B80; ?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41B80U)));
    return target(self, p0);
}

// RVA 0x41C8C; ?RpcpCloneCurrentEEInfoChain@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpCloneCurrentEEInfoChain() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41C8CU)));
    return target();
}

// RVA 0x425E8; ?CloneEEInfoChain@@YAJPEAUtagExtendedErrorInfo@@KPEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoChain(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x425E8U)));
    return target(p0, p1, p2);
}

// RVA 0x4267C; ?CloneEEInfoRecord@@YAJPEAUtagExtendedErrorInfo@@PEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoRecord(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4267CU)));
    return target(p0, p1);
}

// RVA 0x42748; ?CloneEEInfoParam@@YAJPEAUtagParam@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoParam(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42748U)));
    return target(p0, p1);
}

// RVA 0x427E0; ?ThreadSelf@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_ThreadSelf() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x427E0U)));
    return target();
}

// RVA 0x42BB0; ?RpcpErrorAddRecord@@YAXKJGHPEAUtagParam@@@Z; PDB internal.
inline void global_RpcpErrorAddRecord_4(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42BB0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x42CF0; ?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42CF0U)));
    return target(self);
}

// RVA 0x43674; ?AllocateExtendedErrorInfoRecord@@YAPEAUtagExtendedErrorInfo@@K@Z; PDB internal.
[[nodiscard]] inline void* global_AllocateExtendedErrorInfoRecord(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43674U)));
    return target(p0);
}

// RVA 0x43760; ?LrpcIoComplete@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_ALPC@@1@Z; PDB internal.
inline void global_LrpcIoComplete(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43760U)));
    target(p0, p1, p2, p3);
}

// RVA 0x43910; ?RpcpGetThreadPointer@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadPointer() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43910U)));
    return target();
}

// RVA 0x43954; ?CreateBindingHandle@DCE_BINDING@@QEAAPEAVBINDING_HANDLE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_CreateBindingHandle(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43954U)));
    return target(self, p0);
}

// RVA 0x44090; ?ParseAndCopyEndpointField@@YAJPEAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseAndCopyEndpointField(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44090U)));
    return target(p0, p1);
}

// RVA 0x44210; ?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44210U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x448D0; ?SetAuthInformation@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x448D0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x45308; ?ValidateSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@HPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSecurityQOS(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45308U)));
    return target(p0, p1, p2);
}

// RVA 0x458A0; ?StringCopyWithEscape@@YAXPEAG0@Z; PDB internal.
inline void global_StringCopyWithEscape(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x458A0U)));
    target(p0, p1);
}

// RVA 0x45930; ?RpcpSetThreadpoolCallbackInstance@@YAXPEAU_TP_CALLBACK_INSTANCE@@@Z; PDB internal.
inline void global_RpcpSetThreadpoolCallbackInstance(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45930U)));
    target(p0);
}

// RVA 0x45A10; ?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45A10U)));
    return target(self, p0, p1);
}

// RVA 0x45DD4; ?Ndr64OutInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAPEAE@Z; PDB internal.
inline void global_Ndr64OutInit(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45DD4U)));
    target(p0, p1, p2);
}

// RVA 0x45EE0; ?Ndr64MarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64MarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45EE0U)));
    target(p0, p1, p2);
}

// RVA 0x460E0; ?NdrMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x460E0U)));
    return target(p0, p1, p2);
}

// RVA 0x466C0; ?FinishUsingContextHandle@@YAXPEAVSCALL@@PEAVServerContextHandle@@H@Z; PDB internal.
inline void global_FinishUsingContextHandle(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x466C0U)));
    target(p0, p1, p2);
}

// RVA 0x46A88; ?DeQue@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVNDR_MINICOMPUTE_QUEUE_ELEMENT@@H@Z; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_DeQue(void* self, std::int32_t p0) {
    using Fn = void* (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46A88U)));
    return target(self, p0);
}

// RVA 0x46AC8; ?Ndr64pGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46AC8U)));
    return target(p0, p1);
}

// RVA 0x46BE0; ?Ndr64ConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46BE0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x46FD4; ?EndContextIfNecessary@NDR_MINICOMPUTE_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_EndContextIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46FD4U)));
    target(self);
}

// RVA 0x47020; ?Ndr64ConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47020U)));
    target(p0, p1, p2, p3);
}

// RVA 0x47140; ?NdrSupplementUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47140U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x47320; ?NdrpConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantStringUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47320U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x479A0; ?Ndr64ConformantStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x479A0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x47D00; ?Ndr64EmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47D00U)));
    target(p0, p1, p2);
}

// RVA 0x47E30; ?Ndr64EmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47E30U)));
    target(p0, p1);
}

// RVA 0x47EF0; ?Ndr64PointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64PointerComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47EF0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x47FC0; ?Ndr64ComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47FC0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x486A0; ?Ndr64UDTSimpleTypeUnmarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x486A0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x48880; ?Ndr64UDTSimpleTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48880U)));
    target(p0, p1);
}

// RVA 0x48FD0; ?Ndr64ConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48FD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x490C0; ?Ndr64pCommonStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBUNDR64_STRING_HEADER_FORMAT@@_NI@Z; PDB internal.
inline void global_Ndr64pCommonStringUnmarshall(void* p0, void* p1, const void* p2, bool p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, bool, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x490C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x49370; ?Ndr64ComplexArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49370U)));
    target(p0, p1, p2);
}

// RVA 0x495B0; ?Ndr64ComplexArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x495B0U)));
    target(p0, p1);
}

// RVA 0x49A00; ?Ndr64UnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49A00U)));
    target(p0, p1, p2);
}

// RVA 0x49B84; ?Ndr64pFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49B84U)));
    target(p0, p1, p2);
}

// RVA 0x49D10; ?Ndr64pRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49D10U)));
    target(p0, p1, p2);
}

// RVA 0x49D80; ?Ndr64UnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnionUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49D80U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4A0D0; ?Ndr64FixedArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A0D0U)));
    target(p0, p1, p2);
}

// RVA 0x4A120; ?Ndr64UnionMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UnionMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A120U)));
    target(p0, p1);
}

// RVA 0x4A360; ?Ndr64FixedArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64FixedArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A360U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4A420; ?Ndr64FixedArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A420U)));
    target(p0, p1);
}

// RVA 0x4AB50; ?Ndr64ComplexStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AB50U)));
    target(p0, p1);
}

// RVA 0x4B0B0; ?Ndr64TopLevelPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B0B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4BA20; ?Ndr64UDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BA20U)));
    target(p0, p1, p2);
}

// RVA 0x4BA80; ?Ndr64ComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BA80U)));
    target(p0, p1, p2);
}

// RVA 0x4BFA0; ?Ndr64ComplexStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BFA0U)));
    target(p0, p1, p2);
}

// RVA 0x4C5B0; ?Ndr64EmbeddedPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C5B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4CD10; ?Ndr64ComplexStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CD10U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4DE70; ?Ndr64ComplexStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DE70U)));
    target(p0, p1, p2);
}

// RVA 0x4E8A0; ?Ndr64pMemoryIncrement@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXH@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pMemoryIncrement(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E8A0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x4EC30; ?Ndr64FixedArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4EC30U)));
    target(p0, p1, p2);
}

// RVA 0x4EC90; ?Ndr64UnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4EC90U)));
    target(p0, p1, p2);
}

// RVA 0x4F120; ?Ndr64ComplexStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F120U)));
    target(p0, p1, p2);
}

// RVA 0x4F950; ?NdrpSimpleTypeLongMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeLongMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F950U)));
    target(p0, p1);
}

// RVA 0x4FC60; ?NdrpSimpleTypeShortMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeShortMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4FC60U)));
    target(p0, p1);
}

// RVA 0x501F0; ?Ndr64SimpleStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SimpleStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x501F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x50470; ?Ndr64SimpleStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50470U)));
    target(p0, p1, p2);
}

// RVA 0x505E0; ?NdrpSimpleTypeHyperMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeHyperMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x505E0U)));
    target(p0, p1);
}

// RVA 0x50650; ?Ndr64FixedArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50650U)));
    target(p0, p1, p2);
}

// RVA 0x506F0; ?Ndr64UnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x506F0U)));
    target(p0, p1, p2);
}

// RVA 0x50C30; ?Ndr64UDTSimpleTypeMarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50C30U)));
    target(p0, p1, p2);
}

// RVA 0x50C90; ?NdrpSimpleTypeCharMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeCharMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50C90U)));
    target(p0, p1);
}

// RVA 0x50CC0; ?Ndr64TopLevelPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50CC0U)));
    target(p0, p1, p2);
}

// RVA 0x50E20; ?Ndr64ComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50E20U)));
    target(p0, p1, p2);
}

// RVA 0x513C0; ?Ndr64TopLevelPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x513C0U)));
    target(p0, p1, p2);
}

// RVA 0x515F0; ?Ndr64RangeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64RangeUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x515F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x517E0; ?Ndr64ConformantArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x517E0U)));
    target(p0, p1, p2);
}

// RVA 0x51950; ?Ndr64pRangeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51950U)));
    target(p0, p1, p2);
}

// RVA 0x51990; ?Ndr64ConformantStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51990U)));
    target(p0, p1, p2);
}

// RVA 0x51B70; ?Ndr64ConformantStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51B70U)));
    target(p0, p1, p2);
}

// RVA 0x51E70; ?Ndr64ConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51E70U)));
    target(p0, p1, p2);
}

// RVA 0x52230; ?Ndr64ConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52230U)));
    target(p0, p1, p2, p3);
}

// RVA 0x52670; ?Ndr64ConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52670U)));
    target(p0, p1, p2);
}

// RVA 0x52A60; ?Ndr64UnmarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnmarshallHandle(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52A60U)));
    target(p0, p1, p2, p3);
}

// RVA 0x52F50; ?NdrUnmarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUnmarshallHandle(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52F50U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x54AC0; ?NdrpConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54AC0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x55140; ?NdrpComplexArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55140U)));
    return target(p0, p1);
}

// RVA 0x55630; ?NdrpComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpComplexArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55630U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x57C30; ?NdrpRangeMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57C30U)));
    return target(p0, p1, p2);
}

// RVA 0x58800; ?NdrpValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_NdrpValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58800U)));
    target(p0);
}

// RVA 0x598D0; ?NdrpComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x598D0U)));
    target(p0, p1, p2);
}

// RVA 0x5B1E0; ?NdrpComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B1E0U)));
    target(p0, p1, p2);
}

// RVA 0x5C850; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__197cd76b05addfb4(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C850U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5E698; ?ULongAdd@@YAJKKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ULongAdd(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E698U)));
    return target(p0, p1, p2);
}

// RVA 0x5EEA0; ?NdrConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EEA0U)));
    target(p0, p1, p2);
}

// RVA 0x5F0A4; ?NdrpCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F0A4U)));
    target(p0, p1);
}

// RVA 0x5F1D0; ?ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F1D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x5F2A0; ?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F2A0U)));
    target(self, p0);
}

// RVA 0x5F4A0; ?NdrpConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F4A0U)));
    target(p0, p1, p2);
}

// RVA 0x5F7F0; ?NdrSupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F7F0U)));
    target(p0, p1, p2);
}

// RVA 0x5F850; ?NdrSupplementMarshal@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementMarshal(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F850U)));
    return target(p0, p1, p2);
}

// RVA 0x5FA64; ?NdrpUnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE2@Z; PDB internal.
inline void global_NdrpUnionUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, const void* p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FA64U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x601E0; ?NdrPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x601E0U)));
    target(p0, p1, p2);
}

// RVA 0x60290; ?AlpcConnect@LRPC_CASSOCIATION@@AEAAJHKHPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcConnect(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60290U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x60620; ?GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60620U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x60B58; ?NdrFreeTypeMemory@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrFreeTypeMemory(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60B58U)));
    target(p0, p1);
}

// RVA 0x60CB8; ?RpcpNormalizeSecurityDescriptor@@YAJPEAXKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNormalizeSecurityDescriptor(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60CB8U)));
    return target(p0, p1, p2);
}

// RVA 0x60F44; ?RpcpCopySecurityDescriptor@@YAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopySecurityDescriptor(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60F44U)));
    return target(p0, p1);
}

// RVA 0x611B4; ?InvalidHandle@GENERIC_OBJECT@@QEAAIH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t GENERIC_OBJECT_InvalidHandle(void* self, std::int32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x611B4U)));
    return target(self, p0);
}

// RVA 0x6124C; ?NdrpUnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionMarshall(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6124CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x614B0; ?NdrpConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x614B0U)));
    target(p0, p1, p2);
}

// RVA 0x61600; ?NdrpConformantStringMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61600U)));
    return target(p0, p1);
}

// RVA 0x617D0; ?NdrSupplementMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSupplementMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x617D0U)));
    return target(p0, p1);
}

// RVA 0x61840; ?NdrpUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEPEAK@Z; PDB internal.
inline void global_NdrpUserMarshalMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61840U)));
    target(p0, p1, p2, p3);
}

// RVA 0x61A80; ?Ndr64ConformantStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61A80U)));
    target(p0, p1);
}

// RVA 0x61BB0; ?Ndr64ConformantVaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61BB0U)));
    target(p0, p1);
}

// RVA 0x61D98; ?Ndr64pPointerMemorySizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61D98U)));
    target(p0, p1, p2);
}

// RVA 0x61F60; ?Ndr64ConformantArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61F60U)));
    target(p0, p1);
}

// RVA 0x62320; ?Ndr64ConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62320U)));
    target(p0, p1);
}

// RVA 0x625B0; ?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x625B0U)));
    return target(self, p0, p1);
}

// RVA 0x62790; ?AsyncCliCallStateInCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateInCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62790U)));
    return target(p0);
}

// RVA 0x627D4; ?NdrpCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x627D4U)));
    target(p0);
}

// RVA 0x62808; ?NdrReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@KH@Z; PDB internal.
inline void global_NdrReceive(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62808U)));
    target(p0, p1, p2, p3);
}

// RVA 0x628E8; ?AsyncCliCallStateTransitionCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateTransitionCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x628E8U)));
    return target(p0);
}

// RVA 0x62910; ?RpcpBindingHandleToSCall@@YAJPEAXPEAPEAVSCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpBindingHandleToSCall(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62910U)));
    return target(p0, p1);
}

// RVA 0x62AF4; ?UpdateRpcInterfaceInformation@RPC_INTERFACE@@QEAAJPEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UpdateRpcInterfaceInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62AF4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x62EB8; ?RpcpErrorAddRecord@@YAXKJGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_5(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62EB8U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x62F3C; ?ConvertPublicStringToPrivateString@@YAJPEAGPEAUtagEEUString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62F3CU)));
    return target(p0, p1);
}

// RVA 0x6304C; ?Ndr64pPointerLayoutMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMemorySize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6304CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x63160; ?NdrpConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63160U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6338C; ?NdrpCheckBound@@YAXKI@Z; PDB internal.
inline void global_NdrpCheckBound(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6338CU)));
    target(p0, p1);
}

// RVA 0x63490; ?NdrpComputeVariance@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComputeVariance(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63490U)));
    target(p0, p1, p2);
}

// RVA 0x63624; ?GetVarianceDescriptor@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_GetVarianceDescriptor(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63624U)));
    return target(p0, p1);
}

// RVA 0x636A0; ?NdrpConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x636A0U)));
    target(p0, p1, p2);
}

// RVA 0x638D0; ?Ndr64pPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x638D0U)));
    target(p0, p1, p2);
}

// RVA 0x6391C; ?NdrpGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6391CU)));
    return target(p0, p1);
}

// RVA 0x63F60; ?NdrpConformantArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63F60U)));
    return target(p0, p1);
}

// RVA 0x64164; ?NdrpUnionMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpUnionMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = std::uint32_t (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64164U)));
    return target(p0, p1, p2);
}

// RVA 0x64650; ?NdrConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64650U)));
    target(p0, p1, p2);
}

// RVA 0x64730; ?Ndr64SimpleStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64730U)));
    target(p0, p1);
}

// RVA 0x648A0; ?NdrComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x648A0U)));
    target(p0, p1, p2);
}

// RVA 0x649D8; ?InitializeRpcServer@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcServer() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x649D8U)));
    return target();
}

// RVA 0x651B0; ?InitializeRpcProtocolLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x651B0U)));
    return target();
}

// RVA 0x65284; ?IntLogBase2@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_IntLogBase2(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65284U)));
    return target(p0);
}

// RVA 0x6529C; ?InitializeObjectDictionary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeObjectDictionary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6529CU)));
    return target();
}

// RVA 0x652F8; ?InitializeRpcProtocolOfsClient@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolOfsClient() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x652F8U)));
    return target();
}

// RVA 0x65388; ?GetMaxRpcSize@@YAXXZ; PDB internal.
inline void global_GetMaxRpcSize() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65388U)));
    target();
}

// RVA 0x65440; ?NdrpPerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65440U)));
    return target();
}

// RVA 0x6544C; ?PerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6544CU)));
    return target();
}

// RVA 0x65830; ?GetRpcIdleTimerWindow@@YAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetRpcIdleTimerWindow() {
    using Fn = std::uint32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65830U)));
    return target();
}

// RVA 0x6589C; ?ReadPolicySettings@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPolicySettings() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6589CU)));
    return target();
}

// RVA 0x65A20; ?InitializeDefaultSecurityDescriptor@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeDefaultSecurityDescriptor() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65A20U)));
    return target();
}

// RVA 0x65B68; ?RpcpApplyIFEOConfigurations@@YAXXZ; PDB internal.
inline void global_RpcpApplyIFEOConfigurations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65B68U)));
    target();
}

// RVA 0x65BBC; ?InitializeRpcAllocator@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcAllocator() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65BBCU)));
    return target();
}

// RVA 0x65DBC; ?GetBasicSystemInfo@@YAHPEAUtagBasicSystemInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetBasicSystemInfo(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65DBCU)));
    return target(p0);
}

// RVA 0x660D0; ?LrpcCreateRpcAddress@@YAPEAVRPC_ADDRESS@@XZ; PDB internal.
[[nodiscard]] inline void* global_LrpcCreateRpcAddress() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x660D0U)));
    return target();
}

// RVA 0x66128; ?UseRpcProtocolSequence@RPC_SERVER@@QEAAJPEAG0I0PEAXKKPEAPEAGHPEAVMTMLinkSymmetric@@PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UseRpcProtocolSequence(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66128U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x666C0; ?AddAddress@RPC_SERVER@@QEAAHPEAVRPC_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AddAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x666C0U)));
    return target(self, p0);
}

// RVA 0x66710; ?SetEndpointAndStuff@RPC_ADDRESS@@QEAAJPEAG00IIPEAXKKPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SetEndpointAndStuff(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6, std::uint32_t p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66710U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x667A4; ?RpcpErrorAddRecord@@YAXKJGPEAG0KK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_6(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x667A4U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x66C3C; ?Convert@CNlDelUnicodeAnsi@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CNlDelUnicodeAnsi_Convert(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66C3CU)));
    return target(self);
}

// RVA 0x66C84; ?W2AAttachHelper@@YAJPEBGPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_W2AAttachHelper(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66C84U)));
    return target(p0, p1);
}

// RVA 0x66D40; ?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66D40U)));
    return target(self, p0);
}

// RVA 0x66E08; ?BindingAndIfToTower@@YAJPEAX0PEAPEAU_twr_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BindingAndIfToTower(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66E08U)));
    return target(p0, p1, p2);
}

// RVA 0x67150; ?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67150U)));
    return target(self, p0);
}

// RVA 0x671A0; ?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x671A0U)));
    return target(self, p0);
}

// RVA 0x67700; ?StringBindingCompose@DCE_BINDING@@QEAAPEAGPEAVRPC_UUID@@H@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_StringBindingCompose(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67700U)));
    return target(self, p0, p1);
}

// RVA 0x679D0; ?StringCopyEscapeCharacters@@YAPEAGPEAG0@Z; PDB internal.
[[nodiscard]] inline void* global_StringCopyEscapeCharacters(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x679D0U)));
    return target(p0, p1);
}

// RVA 0x67A40; ?StringLengthWithEscape@@YAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StringLengthWithEscape(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67A40U)));
    return target(p0);
}

// RVA 0x67B9C; ?FatalLookupErrorEncountered@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_FatalLookupErrorEncountered(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67B9CU)));
    return target(self);
}

// RVA 0x67C3C; ?SameEndpointAndProtocolSequence@RPC_ADDRESS@@QEAAHPEAG00@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameEndpointAndProtocolSequence(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67C3CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x67CC0; ?RpcpIsWellKnownSid@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsWellKnownSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67CC0U)));
    return target(p0);
}

// RVA 0x67D20; ?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_TransSecondary(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67D20U)));
    return target(self, p0, p1);
}

// RVA 0x67D80; ?UnicodeToAnsiString@@YAPEAEPEBGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* global_UnicodeToAnsiString(const void* p0, void* p1) {
    using Fn = void* (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67D80U)));
    return target(p0, p1);
}

// RVA 0x67E1C; ?EquivalentDynamicEndpoint@RPC_ADDRESS@@QEAAJPEAG0PEAU_SECURITY_DESCRIPTOR@@KPEAVRPCP_INTERFACE_GROUP@@IPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_EquivalentDynamicEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67E1CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x67F40; ?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67F40U)));
    return target(self, p0);
}

// RVA 0x68238; ?RegisterAuthInformation@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInformation(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68238U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x682AC; ?RegisterAuthInfoHelper@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInfoHelper(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x682ACU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x68470; ?FindSecurityPackage@@YAJKKPEAI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindSecurityPackage(std::uint32_t p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68470U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6886C; ?InsureSecuritySupportLoaded@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InsureSecuritySupportLoaded() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6886CU)));
    return target();
}

// RVA 0x68900; ?InitSecurityFunctionTable@@YAXPEAU_SECURITY_FUNCTION_TABLE_W@@0PEAVDLL@@@Z; PDB internal.
inline void global_InitSecurityFunctionTable(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68900U)));
    target(p0, p1, p2);
}

// RVA 0x68BDC; ?RpcGetSecurityProviderInfo@@YAJKPEAPEAGPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcGetSecurityProviderInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68BDCU)));
    return target(p0, p1, p2);
}

// RVA 0x68DAC; ?RpcpGetDefaultSecurityProviderInfo@@YAXXZ; PDB internal.
inline void global_RpcpGetDefaultSecurityProviderInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68DACU)));
    target();
}

// RVA 0x68DE0; ?GetDefaultLevel@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultLevel() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68DE0U)));
    return target();
}

// RVA 0x69058; ?AutoRegisterAuthSvc@RPC_SERVER@@QEAAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AutoRegisterAuthSvc(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69058U)));
    return target(self, p0, p1);
}

// RVA 0x6910C; ?FindServerCredentials@@YAJP6AXPEAXPEAGKPEAPEAXPEAJ@Z0KK1PEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindServerCredentials(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6910CU)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x69368; ?ReferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_ReferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69368U)));
    target(self);
}

// RVA 0x69464; ?DereferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_DereferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69464U)));
    target(self);
}

// RVA 0x694DC; ?InquireDefaultPrincName@SECURITY_CREDENTIALS@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_InquireDefaultPrincName(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x694DCU)));
    return target(self, p0);
}

// RVA 0x699BC; ?LoadableTransportInfo@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadableTransportInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x699BCU)));
    return target(p0, p1);
}

// RVA 0x69A58; ?MapProtocol@LOADABLE_TRANSPORT@@QEAAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LOADABLE_TRANSPORT_MapProtocol(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69A58U)));
    return target(self, p0, p1);
}

// RVA 0x69B40; ?NMP_ConnectionQueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69B40U)));
    return target(p0, p1);
}

// RVA 0x69D98; ?MapProtseq@@YAHPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69D98U)));
    return target(p0);
}

// RVA 0x69E00; ?InitTransportProtocols@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitTransportProtocols() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69E00U)));
    return target();
}

// RVA 0x69EAC; ?OsfCreateRpcAddress@@YAPEAVRPC_ADDRESS@@PEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline void* global_OsfCreateRpcAddress(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69EACU)));
    return target(p0);
}

// RVA 0x6A094; ?Attach@CHeapUnicode@@QEAAJPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapUnicode_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A094U)));
    return target(self, p0);
}

// RVA 0x6A0E0; ?RemoveCredentialsFromCache@@YAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RemoveCredentialsFromCache(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A0E0U)));
    return target(p0);
}

// RVA 0x6A1E8; ?FreeCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_FreeCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A1E8U)));
    target(self);
}

// RVA 0x6A250; ?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A250U)));
    return target(self, p0);
}

// RVA 0x6A734; ?RpcpErrorAddRecord@@YAXKJGPEAG0@Z; PDB internal.
inline void global_RpcpErrorAddRecord_7(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A734U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6A800; ?GlobalMutexVerifyOwned@@YAXXZ; PDB internal.
inline void global_GlobalMutexVerifyOwned() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A800U)));
    target();
}

// RVA 0x6A810; ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f6a27e623d3d3b40(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A810U)));
    return target(p0, p1);
}

// RVA 0x6A810; ?Allocate@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_4e3a749fbfcb3e9b(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A810U)));
    return target(p0, p1);
}

// RVA 0x6A810; ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_0ed4a4229381f5c7(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A810U)));
    return target(p0, p1);
}

// RVA 0x6A810; ?Allocate@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_f070c8eeea27e795(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A810U)));
    return target(p0, p1);
}

// RVA 0x6A830; ?CancelAsyncCall@CALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A840; ?DoNothing@GENERIC_OBJECT@@UEAAXXZ; PDB internal.
inline void GENERIC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A840U)));
    target(self);
}

// RVA 0x6A850; ?EncourageCallCleanup@RPC_ADDRESS@@UEAAXPEAVRPC_INTERFACE@@@Z; PDB internal.
inline void RPC_ADDRESS_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A850U)));
    target(self, p0);
}

// RVA 0x6A860; ?FindOrCreateAuditCacheEntry@SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVAuditCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A860U)));
    return target(self, p0, p1);
}

// RVA 0x6A870; ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_499222f9cfd4d9a1(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A870U)));
    target(p0, p1);
}

// RVA 0x6A870; ?Free@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_6d32c59b5c8552f2(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A870U)));
    target(p0, p1);
}

// RVA 0x6A870; ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ce4de7d63e742dee(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A870U)));
    target(p0, p1);
}

// RVA 0x6A870; ?Free@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PDB internal.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_62b0d623fce98144(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A870U)));
    target(p0, p1);
}

// RVA 0x6A880; ?FreeBuffer@BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A880U)));
    target(self, p0);
}

// RVA 0x6A880; ?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A880U)));
    target(self, p0);
}

// RVA 0x6A880; ?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A880U)));
    target(self, p0);
}

// RVA 0x6A890; ?GetAssociationID@LRPC_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A890U)));
    return target(self);
}

// RVA 0x6A8B0; ?GetCallStatus@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8B0U)));
    return target(self);
}

// RVA 0x6A8C0; ?GetCurrentInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8C0U)));
    return target(self);
}

// RVA 0x6A8C0; ?GetCurrentInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8C0U)));
    return target(self);
}

// RVA 0x6A8E0; ?GetInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8E0U)));
    return target(self);
}

// RVA 0x6A8E0; ?GetInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8E0U)));
    return target(self);
}

// RVA 0x6A900; ?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A900U)));
    return target(self);
}

// RVA 0x6A920; ?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A920U)));
    return target(self);
}

// RVA 0x6A940; ?InqClientTransportIdentity@SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A940U)));
    return target(self, p0);
}

// RVA 0x6A950; ?InqSecurityContext@CALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A950U)));
    return target(self, p0);
}

// RVA 0x6A960; ?InqSecurityContextKeyInfo@CALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A960U)));
    return target(self, p0);
}

// RVA 0x6A970; ?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void LRPC_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A970U)));
    target(self, p0);
}

// RVA 0x6A980; ?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A980U)));
    target(self, p0);
}

// RVA 0x6A980; ?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A980U)));
    target(self, p0);
}

// RVA 0x6A9A0; ?InquireProcNum@LRPC_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9A0U)));
    return target(self);
}

// RVA 0x6A9C0; ?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void LRPC_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9C0U)));
    target(self, p0);
}

// RVA 0x6A9E0; ?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9E0U)));
    return target(self, p0);
}

// RVA 0x6AA00; ?PnpNotify@RPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void RPC_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA00U)));
    target(self);
}

// RVA 0x6AA10; ?ProcessSendComplete@REFERENCED_OBJECT@@UEAAXJPEAE@Z; PDB internal.
inline void REFERENCED_OBJECT_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA10U)));
    target(self, p0, p1);
}

// RVA 0x6AA20; ?ReleaseAuditCacheEntry@SCALL@@UEAAXPEAVAuditCacheEntry@@@Z; PDB internal.
inline void SCALL_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA20U)));
    target(self, p0);
}

// RVA 0x6AA30; ?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA30U)));
    target(self);
}

// RVA 0x6AA50; ?TestCancel@LRPC_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA50U)));
    return target(self);
}

// RVA 0x6AA70; ?TurnOnOffKeepAlives@SCALL@@UEAAJHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA70U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6AA80; ?WaitForCalls@RPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void RPC_ADDRESS_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA80U)));
    target(self);
}

// RVA 0x6AA90; ?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BASE_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA90U)));
    return target(self);
}

// RVA 0x6AAD0; ?AbortAsyncCall@CALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAD0U)));
    return target(self, p0);
}

// RVA 0x6AAD0; ?AbortAsyncCall@MESSAGE_OBJECT@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAD0U)));
    return target(self, p0);
}

// RVA 0x6AAE0; ?AsyncReceive@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAE0U)));
    return target(self, p0, p1);
}

// RVA 0x6AAF0; ?AsyncSend@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAF0U)));
    return target(self, p0);
}

// RVA 0x6AB00; ?Cancel@OSF_CCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB00U)));
    return target(self, p0);
}

// RVA 0x6AB20; ?CleanupSystemHandles@CALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB20U)));
    return target(self, p0);
}

// RVA 0x6AB30; ?FreePipeBuffer@MESSAGE_OBJECT@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void MESSAGE_OBJECT_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB30U)));
    target(self, p0);
}

// RVA 0x6AB40; ?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void CALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB40U)));
    target(self, p0);
}

// RVA 0x6AB60; ?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB60U)));
    return target(self);
}

// RVA 0x6AB80; ?GetBuffer@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB80U)));
    return target(self, p0, p1);
}

// RVA 0x6AB80; ?GetBuffer@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB80U)));
    return target(self, p0, p1);
}

// RVA 0x6AB80; ?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB80U)));
    return target(self, p0, p1);
}

// RVA 0x6AB90; ?GetCallStatus@CALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB90U)));
    return target(self);
}

// RVA 0x6ABA0; ?GetCallStatus@MESSAGE_OBJECT@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABA0U)));
    return target(self);
}

// RVA 0x6ABB0; ?GetSystemHandle@CALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABB0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6ABC0; ?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABC0U)));
    return target(self);
}

// RVA 0x6ABD0; ?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABD0U)));
    return target(self, p0);
}

// RVA 0x6ABF0; ?IsSyncCall@MESSAGE_OBJECT@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABF0U)));
    return target(self);
}

// RVA 0x6AC00; ?IsSystemHandleSet@CALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t CALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC00U)));
    return target(self);
}

// RVA 0x6AC10; ?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC10U)));
    return target(self, p0);
}

// RVA 0x6AC30; ?ReallocPipeBuffer@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC30U)));
    return target(self, p0, p1);
}

// RVA 0x6AC40; ?SetAsyncHandle@MESSAGE_OBJECT@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC40U)));
    return target(self, p0);
}

// RVA 0x6AC70; ?NullAddressChangeFn@@YAXPEAX@Z; PDB internal.
inline void global_NullAddressChangeFn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC70U)));
    target(p0);
}

// RVA 0x6AC80; ?Cancel@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC80U)));
    return target(self, p0);
}

// RVA 0x6ACA0; ?GetAssociationID@OSF_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ACA0U)));
    return target(self);
}

// RVA 0x6ACC0; ?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ACC0U)));
    return target(self);
}

// RVA 0x6ACE0; ?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ACE0U)));
    return target(self, p0);
}

// RVA 0x6AD00; ?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCONNECTION_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD00U)));
    target(self, p0);
}

// RVA 0x6AD10; ?InquireProcNum@OSF_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t OSF_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD10U)));
    return target(self);
}

// RVA 0x6AD30; ?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void OSF_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD30U)));
    target(self, p0);
}

// RVA 0x6AD50; ?ReleaseCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PDB internal.
inline void SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD50U)));
    target(self, p0);
}

// RVA 0x6AD60; ?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD60U)));
    return target(self, p0, p1);
}

// RVA 0x6AD80; ?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD80U)));
    target(self);
}

// RVA 0x6ADA0; ?TestCancel@OSF_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADA0U)));
    return target(self);
}

// RVA 0x6ADC0; ?CheckCompletionListUsage@RPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void RPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADC0U)));
    target(self);
}

// RVA 0x6ADD0; ?CleanupCachedSections@RPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void RPC_ADDRESS_CleanupCachedSections(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADD0U)));
    target(self);
}

// RVA 0x6ADE0; ?CleanupIdleSContexts@RPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void RPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADE0U)));
    target(self);
}

// RVA 0x6ADF0; ?CleanupSparsePipes@RPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void RPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADF0U)));
    target(self);
}

// RVA 0x6AE00; ?ImpersonateClientContainer@SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE00U)));
    return target(self);
}

// RVA 0x6AE10; ?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE10U)));
    return target(self);
}

// RVA 0x6AE20; ?RevertContainerImpersonation@SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE20U)));
    return target(self);
}

// RVA 0x6AE40; ?Bind@BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE40U)));
    return target(self, p0, p1);
}

// RVA 0x6AE50; ?BindingCopy@MESSAGE_OBJECT@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE50U)));
    return target(self, p0, p1);
}

// RVA 0x6AE60; ?BindingHandleIsDestroyed@CCALL@@UEAAXXZ; PDB internal.
inline void CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE60U)));
    target(self);
}

// RVA 0x6AE70; ?Cancel@CALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE70U)));
    return target(self, p0);
}

// RVA 0x6AE80; ?ConstructSPN@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE80U)));
    return target(self, p0);
}

// RVA 0x6AE90; ?FreeAPCInfo@CALL@@UEAAXPEAURPC_APC_INFO@@@Z; PDB internal.
inline void CALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE90U)));
    target(self, p0);
}

// RVA 0x6AEA0; ?InqPrivateOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEA0U)));
    return target(self, p0, p1);
}

// RVA 0x6AEB0; ?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEB0U)));
    return target(self, p0);
}

// RVA 0x6AEC0; ?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEC0U)));
    return target(self, p0);
}

// RVA 0x6AED0; ?MarshalBindingHandleAndInterfaceForNDF@BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AED0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6AEE0; ?ProcessEvent@CALL@@UEAAXXZ; PDB internal.
inline void CALL_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEE0U)));
    target(self);
}

// RVA 0x6AEF0; ?ProcessResponse@CALL@@UEAAXH@Z; PDB internal.
inline void CALL_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEF0U)));
    target(self, p0);
}

// RVA 0x6AF00; ?Receive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF00U)));
    return target(self, p0, p1);
}

// RVA 0x6AF10; ?Send@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF10U)));
    return target(self, p0);
}

// RVA 0x6AF20; ?SendReceive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF20U)));
    return target(self, p0);
}

// RVA 0x6AF20; ?SendReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF20U)));
    return target(self, p0);
}

// RVA 0x6AF40; ?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF40U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6AF60; ?TestCancel@CALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t CALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF60U)));
    return target(self);
}

// RVA 0x6AF70; ?Unbind@BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF70U)));
    target(self);
}

// RVA 0x6AF80; ?SbFilterProcedure_AeNamespace@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_AeNamespace(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF80U)));
    return target(p0);
}

// RVA 0x6AFA0; ?IsCallbackDataPresent@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFA0U)));
    return target(self);
}

// RVA 0x6AFB0; ?UnregisterCallForCancels@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFB0U)));
    target(self);
}

// RVA 0x6AFC0; ?HandlePipeAckBuffer@LRPC_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFC0U)));
    return target(self, p0);
}

// RVA 0x6AFD0; ?IsClientReceiver@LRPC_CLIENT_PIPE_RECEIVER@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CLIENT_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFD0U)));
    return target(self);
}

// RVA 0x6AFE0; ?IsClientReceiver@LRPC_PIPE_RECEIVER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFE0U)));
    return target(self);
}

// RVA 0x6AFF0; ?IsClientSender@LRPC_PIPE_SENDER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFF0U)));
    return target(self);
}

// RVA 0x6B000; ?IsClientSender@LRPC_SERVER_PIPE_SENDER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B000U)));
    return target(self);
}

// RVA 0x6B010; ?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B010U)));
    target(self, p0);
}

// RVA 0x6B030; ?HandleCallbackSequence@LRPC_BASE_CCALL@@MEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B030U)));
    return target(self, p0);
}

// RVA 0x6B040; ?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B040U)));
    return target(self);
}

// RVA 0x6B050; ?PostDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B050U)));
    target(self, p0);
}

// RVA 0x6B060; ?PreDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B060U)));
    target(self, p0);
}

// RVA 0x6B070; ?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B070U)));
    target(self, p0);
}

// RVA 0x6B0D0; ?AsyncReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B0D0U)));
    return target(self, p0, p1);
}

// RVA 0x6B0E0; ?AsyncSend@LRPC_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B0E0U)));
    return target(self, p0);
}

// RVA 0x6B0F0; ?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B0F0U)));
    target(self);
}

// RVA 0x6B110; ?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B110U)));
    return target(self, p0);
}

// RVA 0x6B120; ?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B120U)));
    return target(self);
}

// RVA 0x6B130; ?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B130U)));
    return target(self);
}

// RVA 0x6B140; ?GetPresentationContext@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B140U)));
    return target(self);
}

// RVA 0x6B160; ?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B160U)));
    return target(self);
}

// RVA 0x6B180; ?HandleAsyncSendFailure@LRPC_BASE_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B180U)));
    return target(self, p0, p1);
}

// RVA 0x6B190; ?HandleReinitSecurityAttributes@LRPC_BASE_CCALL@@MEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B190U)));
    return target(self, p0);
}

// RVA 0x6B1A0; ?HandleSendReceiveFailure@LRPC_BASE_CCALL@@MEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B1A0U)));
    return target(self, p0);
}

// RVA 0x6B1B0; ?NegotiateTransferSyntax@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B1B0U)));
    return target(self, p0);
}

// RVA 0x6B1C0; ?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B1C0U)));
    return target(self, p0);
}

// RVA 0x6B200; ?PrepareCallForCaching@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B200U)));
    return target(self);
}

// RVA 0x6B210; ?FwRtGetServerMutex@@YAPEAVMUTEX@@XZ; PDB internal.
[[nodiscard]] inline void* global_FwRtGetServerMutex() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B210U)));
    return target();
}

// RVA 0x6B320; ?GetBindingOptions@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B320U)));
    return target(self);
}

// RVA 0x6B320; ?GetBindingOptions@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B320U)));
    return target(self);
}

// RVA 0x6B330; ?GetEndpointUnsafe@SVR_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B330U)));
    return target(self);
}

// RVA 0x6B340; ?GetNetworkAddress@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B340U)));
    return target(self);
}

// RVA 0x6B340; ?GetNetworkAddress@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B340U)));
    return target(self);
}

// RVA 0x6B350; ?GetProtSeq@SVR_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B350U)));
    return target(self);
}

// RVA 0x6B360; ?IsServerLocal@BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B360U)));
    return target(self, p0);
}

// RVA 0x6B370; ?PrepareBindingHandle@SVR_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B370U)));
    return target(self, p0, p1);
}

// RVA 0x6B3A0; ?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B3A0U)));
    target(self);
}

// RVA 0x6B3E0; ?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B3E0U)));
    target(self, p0, p1);
}

// RVA 0x6B400; ?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B400U)));
    target(self, p0, p1);
}

// RVA 0x6B420; ?CopyBindingHandleWithoutFailurePath@LRPC_BASE_BINDING_HANDLE@@UEAAXPEAV1@@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B420U)));
    target(self, p0);
}

// RVA 0x6B430; ?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B430U)));
    target(self, p0);
}

// RVA 0x6B450; ?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B450U)));
    return target(self);
}

// RVA 0x6B460; ?GetDefaultEffectiveOnly@LRPC_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B460U)));
    return target(self);
}

// RVA 0x6B470; ?GetDefaultEffectiveOnly@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B470U)));
    return target(self);
}

// RVA 0x6B4A0; ?GetEndpoint@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B4A0U)));
    return target(self);
}

// RVA 0x6B4C0; ?GetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B4C0U)));
    return target(self);
}

// RVA 0x6B4E0; ?GetEndpointUnsafe@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B4E0U)));
    return target(self);
}

// RVA 0x6B500; ?GetEndpointUnsafe@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B500U)));
    return target(self);
}

// RVA 0x6B520; ?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_BASE_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B520U)));
    return target(self);
}

// RVA 0x6B530; ?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B530U)));
    return target(self, p0);
}

// RVA 0x6B550; ?IsFastBindingHandle@LRPC_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B550U)));
    return target(self);
}

// RVA 0x6B560; ?IsFastBindingHandle@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B560U)));
    return target(self);
}

// RVA 0x6B570; ?IsServerLocal@LRPC_BASE_BINDING_HANDLE@@MEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B570U)));
    return target(self, p0);
}

// RVA 0x6B590; ?PrepareBindingHandle@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B590U)));
    return target(self, p0, p1);
}

// RVA 0x6B5A0; ?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5A0U)));
    target(self, p0);
}

// RVA 0x6B5C0; ?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5C0U)));
    return target(self, p0);
}

// RVA 0x6B5D0; ?LockUnlockMachineAccountProvider@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockMachineAccountProvider(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5D0U)));
    target(p0, p1);
}

// RVA 0x6B5E0; ?NdrNoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrNoopComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5E0U)));
    target(p0, p1, p2);
}

// RVA 0x6B5E0; ?NdrVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5E0U)));
    target(p0, p1, p2);
}

// RVA 0x6B5E0; ?NdrpNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5E0U)));
    target(p0, p1, p2);
}

// RVA 0x6B5E0; ?NdrpRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5E0U)));
    target(p0, p1, p2);
}

// RVA 0x6B5F0; ?NdrpSimpleTypeIgnoreMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeIgnoreMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5F0U)));
    target(p0, p1);
}

// RVA 0x6B610; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B610U)));
    target(self, p0);
}

// RVA 0x6B620; ?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B620U)));
    return target(self);
}

// RVA 0x6B640; ?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER32_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B640U)));
    return target(self);
}

// RVA 0x6B670; ?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B670U)));
    return target(self);
}

// RVA 0x6B670; ?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B670U)));
    return target(self);
}

// RVA 0x6B680; ?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B680U)));
    return target(self);
}

// RVA 0x6B690; ?MarshallChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B690U)));
    target(self, p0, p1);
}

// RVA 0x6B6A0; ?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B6A0U)));
    return target(self, p0, p1);
}

// RVA 0x6B6B0; ?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void NONOICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B6B0U)));
    target(self, p0);
}

// RVA 0x6B6D0; ?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void OICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B6D0U)));
    target(self, p0);
}

// RVA 0x6B700; ?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B700U)));
    target(self, p0);
}

// RVA 0x6B730; ?ConvertRuntimeTimeoutToWSTimeout@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_ConvertRuntimeTimeoutToWSTimeout(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B730U)));
    return target(p0);
}

// RVA 0x6B750; ?GetRpcVerifierSettings@@YAPEAU_tRpcVerifierSettings@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetRpcVerifierSettings() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B750U)));
    return target();
}

// RVA 0x6B770; ?TransportProtocol__AssertProtocolListIntegrity@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__AssertProtocolListIntegrity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B770U)));
    target(p0);
}

// RVA 0x6B780; ?CompleteConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PDB internal.
inline void BASE_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B780U)));
    target(self);
}

// RVA 0x6B790; ?DoNothing@BASE_ASYNC_OBJECT@@UEAAXXZ; PDB internal.
inline void BASE_ASYNC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B790U)));
    target(self);
}

// RVA 0x6B7A0; ?HVSOCKET_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B7A0U)));
    return target(p0, p1);
}

// RVA 0x6B7F0; ?PrepareConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PDB internal.
inline void BASE_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B7F0U)));
    target(self);
}

// RVA 0x6B800; ?NMP_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B800U)));
    return target(p0);
}

// RVA 0x6B800; ?WS_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_WS_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B800U)));
    return target(p0);
}

// RVA 0x6B810; ?NMP_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B810U)));
    return target(p0);
}

// RVA 0x6B820; ?RestoreKeepAlivesIfNecessary@BASE_CONNECTION@@UEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B820U)));
    return target(self, p0, p1);
}

// RVA 0x6B830; ?TurnOnKeepAlivesTemp@BASE_CONNECTION@@UEAAJPEAXHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B830U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6B880; ?Ndr64pNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B880U)));
    target(p0, p1, p2);
}

// RVA 0x6B880; ?Ndr64pRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B880U)));
    target(p0, p1, p2);
}

// RVA 0x6B890; ?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B890U)));
    target(self, p0, p1);
}

// RVA 0x6B8A0; ?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B8A0U)));
    return target(self);
}

// RVA 0x6B8C0; ?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER64_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B8C0U)));
    return target(self);
}

// RVA 0x6B8E0; ?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B8E0U)));
    return target(self);
}

// RVA 0x6B8F0; ?Ndr64NoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64NoopComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B8F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6B8F0; ?Ndr64VaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64VaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B8F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6B900; ?DoWork@BCache2@@QEAAXXZ; PDB internal.
inline void BCache2_DoWork(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B900U)));
    target(self);
}

// RVA 0x6B94C; ?UpdateStatsIfNecessary@BCache2Stats@@QEAAXXZ; PDB internal.
inline void BCache2Stats_UpdateStatsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B94CU)));
    target(self);
}

// RVA 0x6BB60; ?PurgeBucket@BCache2Cache@@QEAAXI@Z; PDB internal.
inline void BCache2Cache_PurgeBucket(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BB60U)));
    target(self, p0);
}

// RVA 0x6BBA8; ?PrepareCaching@BCache2@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BCache2_PrepareCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BBA8U)));
    return target(self);
}

// RVA 0x6BC80; ?AdvanceRecord@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_AdvanceRecord(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BC80U)));
    target(self, p0, p1);
}

// RVA 0x6BCE0; ?ShiftRecordBy@LRPC_SCROLLING_RECORD@@IEAAHKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCROLLING_RECORD_ShiftRecordBy(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BCE0U)));
    return target(self, p0, p1);
}

// RVA 0x6BDB0; ?HandleCommonFailure@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCommonFailure(void* self, std::int32_t p0, void* p1, void* p2, std::int32_t p3, std::int32_t p4, std::int32_t p5) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BDB0U)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6BEE0; ?I_RpcInitFwImports@@YAXPEAU_RPC_HELPER_FW_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitFwImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BEE0U)));
    target(p0);
}

// RVA 0x6BF70; ?I_RpcInitImports@@YAXPEAU_RPC_HELPER_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BF70U)));
    target(p0);
}

// RVA 0x6BFB0; ?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BFB0U)));
    target(self, p0);
}

// RVA 0x6BFD0; ?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BFD0U)));
    target(self, p0);
}

// RVA 0x6C2A4; ?A2WAttachHelper@@YAJPEADPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_A2WAttachHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C2A4U)));
    return target(p0, p1);
}

// RVA 0x6C33C; ?InquirePrincipalName@RPC_SERVER@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquirePrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C33CU)));
    return target(self, p0, p1);
}

// RVA 0x6C3E0; ?Ndr64ConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C3E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6C4C0; ?AllocateCell@CellHeap@@QEAAPEAUtagDebugFreeCell@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* CellHeap_AllocateCell(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C4C0U)));
    return target(self, p0);
}

// RVA 0x6C590; ?SignOrSeal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SignOrSeal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C590U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6C6B0; ?FreeCell@CellHeap@@QEAAXPEAXPEAH@Z; PDB internal.
inline void CellHeap_FreeCell(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C6B0U)));
    target(self, p0, p1);
}

// RVA 0x6C7D4; ?SetDebugClientCallInformation@CCALL@@IEAAJPEAPEAUtagDebugClientCallInfo@@PEAHPEAPEAUtagDebugCallTargetInfo@@1PEAU_RPC_MESSAGE@@PEAUtagDebugThreadInfo@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CCALL_SetDebugClientCallInformation(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C7D4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6C8DC; ?InitializeServerSideCellHeapIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerSideCellHeapIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C8DCU)));
    return target();
}

// RVA 0x6C900; ?InitializeServerSideCellHeap@CellHeap@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_InitializeServerSideCellHeap(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C900U)));
    return target(self);
}

// RVA 0x6C988; ?AllocateCellSection@CellHeap@@AEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_AllocateCellSection(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C988U)));
    return target(self, p0);
}

// RVA 0x6C9D4; ?AllocateCellSection@CellSection@@SAPEAV1@PEAJHPEAU_SECURITY_DESCRIPTOR@@PEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline void* CellSection_AllocateCellSection(void* p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C9D4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6CC44; ?SectionCreatedNotify@CellHeap@@QEAAJPEAVCellSection@@PEAKPEAUtagDebugFreeCell@@2@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_SectionCreatedNotify(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CC44U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6CD30; ?InitializeNewPage@CellSection@@AEAAXPEAX@Z; PDB internal.
inline void CellSection_InitializeNewPage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CD30U)));
    target(self, p0);
}

// RVA 0x6CD90; ?GenerateSectionName@@YAXPEAGHKPEAK@Z; PDB internal.
inline void global_GenerateSectionName(void* p0, std::int32_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CD90U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6CE84; ?NMP_FlushPipe@@YAJPEAVNMP_PIPE_INSTANCE@@PEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_FlushPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CE84U)));
    return target(p0, p1);
}

// RVA 0x6CF50; ?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_SCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CF50U)));
    target(self, p0, p1);
}

// RVA 0x6D098; ?VerifyOrUnseal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@HHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyOrUnseal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D098U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6D210; ?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncSend(void* self, void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D210U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6D300; ?CO_Send@@YAJPEAXIPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Send(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D300U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6D3C8; ?RemoveReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D3C8U)));
    target(self);
}

// RVA 0x6D49C; ?AddReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D49CU)));
    target(self);
}

// RVA 0x6D584; ?FwFilter@OSF_SCALL@@QEAAJPEAU_GUID@@GPEAGPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FwFilter(void* self, void* p0, std::uint16_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D584U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6D7A8; ?AlterContextRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AlterContextRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D7A8U)));
    return target(self, p0, p1);
}

// RVA 0x6DDD4; ?AcceptFirstTime@OSF_SCONNECTION@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DDD4U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6DEA0; ?AcceptFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DEA0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6E100; ?AcceptThirdLeg@OSF_SCONNECTION@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E100U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6E1A0; ?AcceptThirdLeg@SECURITY_CONTEXT@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E1A0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6E460; ?SetMaximumLengths@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SetMaximumLengths(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E460U)));
    return target(self);
}

// RVA 0x6E554; ?TransQueryClientIpAddress@OSF_SCONNECTION@@QEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_SCONNECTION_TransQueryClientIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E554U)));
    target(self, p0);
}

// RVA 0x6E590; ?AcquireCredentials@RPC_SERVER@@QEAAJKKPEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AcquireCredentials(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E590U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6E6A8; ?FindSecurityContext@OSF_SCONNECTION@@QEAAPEAVSSECURITY_CONTEXT@@KKK@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindSecurityContext(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void* (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E6A8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6E6F4; ?RpcpErrorAddRecord@@YAXKJGKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_8(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E6F4U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6E76C; ?FwExtCliConnectToBFEIfNecessary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtCliConnectToBFEIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E76CU)));
    return target();
}

// RVA 0x6E7A8; ?LoadFirewallExtensionInternal@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionInternal() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E7A8U)));
    return target();
}

// RVA 0x6EA0C; ?IsServerNullSession@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsServerNullSession(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EA0CU)));
    return target(self);
}

// RVA 0x6EA50; ?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EA50U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6EA50; ?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EA50U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6EAB8; ?ImpersonateClient@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EAB8U)));
    return target(self);
}

// RVA 0x6EB18; ?SaveHeader@@YAHPEAPEAXPEAKPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SaveHeader(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EB18U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6EBAC; ?CheckForCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckForCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EBACU)));
    return target(self, p0, p1);
}

// RVA 0x6EBF0; ?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EBF0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6ECCC; ?GetServerPrincipalName@OSF_SCALL@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetServerPrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ECCCU)));
    return target(self, p0, p1);
}

// RVA 0x6ED08; ?GetDceInfo@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetDceInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ED08U)));
    return target(self, p0, p1);
}

// RVA 0x6EDA0; ?GetActualAuthService@OSF_SCALL@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetActualAuthService(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EDA0U)));
    return target(self, p0);
}

// RVA 0x6EDC0; ?IsSecureClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsSecureClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EDC0U)));
    return target(p0);
}

// RVA 0x6EE34; ?RevertToSelf@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_RevertToSelf(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EE34U)));
    target(self);
}

// RVA 0x6EE84; ?InitializeCellHeap@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeCellHeap() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EE84U)));
    return target();
}

// RVA 0x6EFB8; ?CreateSecurityDescriptor@CellHeap@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_CreateSecurityDescriptor(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EFB8U)));
    return target(self);
}

// RVA 0x6F094; ?CheckForFailedThirdLeg@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CheckForFailedThirdLeg(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F094U)));
    return target(self);
}

// RVA 0x6F0E4; ?GetAssociationContextCollection@ASSOCIATION_HANDLE@@QEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ASSOCIATION_HANDLE_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F0E4U)));
    return target(self, p0);
}

// RVA 0x6F128; ?SwitchOrSleep@@YAXK@Z; PDB internal.
inline void global_SwitchOrSleep(std::uint32_t p0) {
    using Fn = void (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F128U)));
    target(p0);
}

// RVA 0x6F160; ?SleepTime@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SleepTime(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F160U)));
    return target(p0);
}

// RVA 0x6F190; ?WS_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F190U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6F2A0; ?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F2A0U)));
    return target(self, p0);
}

// RVA 0x6F350; ?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F350U)));
    return target(self, p0);
}

// RVA 0x6F370; ?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F370U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6F384; ?SANReceive@SAN_CONNECTION@@QEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F384U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6F400; ?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F400U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6F40C; ?SANSend@SAN_CONNECTION@@QEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANSend(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F40CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6F46C; ?GetCurrentModifiedId@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetCurrentModifiedId(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F46CU)));
    return target(self, p0, p1);
}

// RVA 0x6F524; ?DoCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F524U)));
    target(self, p0, p1);
}

// RVA 0x6F560; ?WS_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F560U)));
    return target(p0, p1);
}

// RVA 0x6F600; ?WS_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F600U)));
    return target(p0);
}

// RVA 0x6F610; ?Abort@WS_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F610U)));
    return target(self);
}

// RVA 0x6F69C; ?CleanupCallAndSendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_CleanupCallAndSendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F69CU)));
    target(self, p0, p1);
}

// RVA 0x6F724; ?SendFault@OSF_SCONNECTION@@QEAAXJHKG@Z; PDB internal.
inline void OSF_SCONNECTION_SendFault(void* self, std::int32_t p0, std::int32_t p1, std::uint32_t p2, std::uint16_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F724U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x6F858; ?SendBindNak@OSF_SCONNECTION@@QEAAHGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendBindNak(void* self, std::uint16_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F858U)));
    return target(self, p0, p1);
}

// RVA 0x6F960; ?ValidateUpgradeCriteria@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_ValidateUpgradeCriteria(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F960U)));
    target(self);
}

// RVA 0x6F990; ?IsLoopback@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsLoopback(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F990U)));
    return target(self);
}

// RVA 0x6FA34; ?ProcessVerificationTrailer@OSF_SCALL@@QEAAHPEAUrpc_sec_verification_trailer_command@@PEAEPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FA34U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6FB50; ?TCP_QueryClientIpAddress@@YAJPEAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientIpAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FB50U)));
    return target(p0, p1);
}

// RVA 0x6FB90; ?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FB90U)));
    target(self, p0);
}

// RVA 0x6FBC0; ?TCP_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FBC0U)));
    return target(p0, p1);
}

// RVA 0x6FC20; ?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FC20U)));
    target(self, p0);
}

// RVA 0x6FC44; ?UpdateAdditionalSpaceForSecurity@SECURITY_CONTEXT@@QEAAXH@Z; PDB internal.
inline void SECURITY_CONTEXT_UpdateAdditionalSpaceForSecurity(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FC44U)));
    target(self, p0);
}

// RVA 0x6FCA0; ?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FCA0U)));
    return target(self, p0);
}

// RVA 0x6FD10; ?BeginNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_BeginNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FD10U)));
    target(self);
}

// RVA 0x6FD58; ?DoesAsyncCallHavePipe@@YAHPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesAsyncCallHavePipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FD58U)));
    return target(p0);
}

// RVA 0x6FD80; ?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FD80U)));
    return target(self, p0);
}

// RVA 0x6FDA0; ?InqSecurityContextKeyInfo@SECURITY_CONTEXT@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FDA0U)));
    return target(self, p0);
}

// RVA 0x6FE70; ?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FE70U)));
    return target(self, p0);
}

// RVA 0x6FFE4; ?GetSelectedTransferSyntaxAndDispatchTable@RPC_INTERFACE@@QEAAXHPEAPEAU_RPC_SYNTAX_IDENTIFIER@@PEAPEAURPC_DISPATCH_TABLE@@@Z; PDB internal.
inline void RPC_INTERFACE_GetSelectedTransferSyntaxAndDispatchTable(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FFE4U)));
    target(self, p0, p1, p2);
}

// RVA 0x70030; ?TCP_QueryLocalAddress@@YAJPEAX0PEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryLocalAddress(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70030U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7008C; ?DoPostDispatchProcessing@SCALL@@QEAAXXZ; PDB internal.
inline void SCALL_DoPostDispatchProcessing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7008CU)));
    target(self);
}

// RVA 0x700D0; ?CO_NmpDirectConnectThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_NmpDirectConnectThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x700D0U)));
    target(p0, p1);
}

// RVA 0x70100; ?WS_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70100U)));
    return target(p0, p1);
}

// RVA 0x70570; ?WS_SetSocketSendBuffersize@@YAJPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SetSocketSendBuffersize(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70570U)));
    return target(p0, p1);
}

// RVA 0x70680; ?NMP_BuildDefaultDaclForPipe@@YAJPEAXPEAPEAU_ACL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_BuildDefaultDaclForPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70680U)));
    return target(p0, p1);
}

// RVA 0x70A14; ?ResubmitQueriesIfNecessary@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_ResubmitQueriesIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70A14U)));
    return target();
}

// RVA 0x70BC8; ?WS_TransportLoad@@YAPEBURPC_CONNECTION_TRANSPORT@@H@Z; PDB internal.
[[nodiscard]] inline const void* global_WS_TransportLoad(std::int32_t p0) {
    using Fn = const void* (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70BC8U)));
    return target(p0);
}

// RVA 0x70C50; ?RPC_WSAStartup@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_WSAStartup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70C50U)));
    return target();
}

// RVA 0x70CB0; ?OsfMapRpcProtocolSequence@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_OsfMapRpcProtocolSequence(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70CB0U)));
    return target(p0, p1);
}

// RVA 0x70DD0; ?TCP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70DD0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x70E08; ?IP_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@KPEAGPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IP_BuildAddressVector(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70E08U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x70FB0; ?TCP_ServerListenEx@@YAJPEAXPEAGPEAPEAGI0KKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListenEx(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::int32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70FB0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x7149C; ?WS_ServerListenCommon@@YAJPEAUWS_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ServerListenCommon(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7149CU)));
    return target(p0, p1);
}

// RVA 0x71790; ?WS_SubmitAccept@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_WS_SubmitAccept(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71790U)));
    target(p0);
}

// RVA 0x71924; ?FunctionalProtocolDetected@TransportProtocol@@SAXH@Z; PDB internal.
inline void TransportProtocol_FunctionalProtocolDetected(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71924U)));
    target(p0);
}

// RVA 0x719B8; ?IsAddressChangeMonitoringOn@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeMonitoringOn(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x719B8U)));
    return target(self, p0);
}

// RVA 0x719F0; ?AddObjectToProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x719F0U)));
    target(p0);
}

// RVA 0x71C40; ?NextAddress@IP_ADDRESS_RESOLVER@@QEAAJPEAUsockaddr_storage@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t IP_ADDRESS_RESOLVER_NextAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71C40U)));
    return target(self, p0);
}

// RVA 0x71DB4; ?MirrorProtocolState@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_MirrorProtocolState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71DB4U)));
    target(self, p0);
}

// RVA 0x71E04; ?CancelAddressChangeRequestIfNecessary@TransportProtocol@@AEAAXHH@Z; PDB internal.
inline void TransportProtocol_CancelAddressChangeRequestIfNecessary(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71E04U)));
    target(self, p0, p1);
}

// RVA 0x71E4C; ?IsAddressChangeFnDefined@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeFnDefined(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71E4CU)));
    return target(self);
}

// RVA 0x71E78; ?IsHTTPv1Protocol@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsHTTPv1Protocol(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71E78U)));
    return target(p0);
}

// RVA 0x72010; ?VerifyProtocolIsFunctional@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_VerifyProtocolIsFunctional(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72010U)));
    return target(self, p0);
}

// RVA 0x72050; ?SubmitAddressChangeQuery@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_SubmitAddressChangeQuery(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72050U)));
    return target(self);
}

// RVA 0x72104; ?MonitorFunctionalProtocolForAddressChange@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_MonitorFunctionalProtocolForAddressChange(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72104U)));
    return target(self, p0);
}

// RVA 0x7216C; ?OpenAddressChangeRequestSocket@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_OpenAddressChangeRequestSocket(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7216CU)));
    return target(self, p0);
}

// RVA 0x72224; ?HandlePnPStateChange@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_HandlePnPStateChange() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72224U)));
    return target();
}

// RVA 0x72310; ?HandleProtocolChange@TransportProtocol@@QEAAXPEAU_WSAPROTOCOL_INFOW@@HH@Z; PDB internal.
inline void TransportProtocol_HandleProtocolChange(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72310U)));
    target(self, p0, p1, p2);
}

// RVA 0x725A8; ?SameSecurityDescriptor@RPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x725A8U)));
    return target(self, p0);
}

// RVA 0x72688; ?PruneForEpRegistration@RPCP_INTERFACE_GROUP@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPCP_INTERFACE_GROUP_PruneForEpRegistration(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72688U)));
    return target(self);
}

// RVA 0x72A48; ?AnsiToUnicodeString@@YAJPEAEPEAU_UNICODE_STRING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AnsiToUnicodeString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72A48U)));
    return target(p0, p1);
}

// RVA 0x72AE8; ?RpcpCreateResourceManager@@YAJPEAPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateResourceManager(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72AE8U)));
    return target(p0);
}

// RVA 0x72C60; ?HVSOCKET_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72C60U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x72D54; ?HVSOCKET_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_BuildAddressVector(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72D54U)));
    return target(p0);
}

// RVA 0x72DC0; ?HVSOCKET_GetLocalNetworkAddress@@YAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_GetLocalNetworkAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72DC0U)));
    return target(p0);
}

// RVA 0x72E54; ?HVSOCKET_ResolveServerEndpoint@@YAJPEAGPEATWS_SOCKADDR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveServerEndpoint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72E54U)));
    return target(p0, p1);
}

// RVA 0x72EBC; ?LookupFailedCleanup@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupFailedCleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72EBCU)));
    target(self);
}

// RVA 0x72F6C; ?ProcessNewAddressEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessNewAddressEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72F6CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x72FF0; ?EndpointToPortNumber@@YAJPEAGAEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EndpointToPortNumber(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72FF0U)));
    return target(p0, p1);
}

// RVA 0x73270; ?NMP_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_NMP_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73270U)));
    target(p0);
}

// RVA 0x73360; ?PnpNotify@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73360U)));
    target(self);
}

// RVA 0x740A0; ?DeletePac@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_DeletePac(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x740A0U)));
    target(self);
}

// RVA 0x74218; ?NdrpLogAllocateLeakEvent@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpLogAllocateLeakEvent(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74218U)));
    target(p0);
}

// RVA 0x74390; ?NdrTypeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrTypeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74390U)));
    return target(p0, p1);
}

// RVA 0x74450; ?NdrTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74450U)));
    target(p0, p1, p2);
}

// RVA 0x7446C; ?NdrpCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrpCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7446CU)));
    target(p0, p1, p2);
}

// RVA 0x744F8; ?Feature_Servicing_71389RegressionFix__private_IsEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_Feature_Servicing_71389RegressionFix__private_IsEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x744F8U)));
    return target();
}

// RVA 0x74560; ?wil_RtlStagingConfig_QueryFeatureState@@YAHPEAUwil_FeatureState@@IHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_RtlStagingConfig_QueryFeatureState(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74560U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x74DC0; ?Ndr64pCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74DC0U)));
    target(p0, p1);
}

// RVA 0x74E80; ?Ndr64TopLevelTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74E80U)));
    target(p0, p1);
}

// RVA 0x74E9C; ?Ndr64EmbeddedTypeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedTypeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74E9CU)));
    target(p0, p1, p2);
}

// RVA 0x74EB8; ?Ndr64PointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74EB8U)));
    target(p0, p1, p2);
}

// RVA 0x74F14; ?Ndr64EmbeddedTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74F14U)));
    target(p0, p1, p2);
}

// RVA 0x788A0; ?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x788A0U)));
    target(self, p0);
}

// RVA 0x7892A; ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_ce6d86b7f9ff7052(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7892AU)));
    return target(self, p0);
}

// RVA 0x78994; ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9333db21cba5a947(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78994U)));
    return target(self, p0);
}

// RVA 0x78A14; ?RemoveReference@HashedSecurityCacheEntry@@QEAAXXZ; PDB internal.
inline void HashedSecurityCacheEntry_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78A14U)));
    target(self);
}

// RVA 0x78A4E; ?RpcpErrorAddRecord@@YAXKJG@Z; PDB internal.
inline void global_RpcpErrorAddRecord_9(std::uint32_t p0, std::int32_t p1, std::uint16_t p2) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78A4EU)));
    target(p0, p1, p2);
}

// RVA 0x78CA8; ?GetImpersonationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetImpersonationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78CA8U)));
    return target(self);
}

// RVA 0x78CE0; ?RpcpErrorAddRecord@@YAXKJGPEAD@Z; PDB internal.
inline void global_RpcpErrorAddRecord_10(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78CE0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x78D80; ?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78D80U)));
    target(self, p0);
}

// RVA 0x78E10; ?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_FAST_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78E10U)));
    target(self, p0);
}

// RVA 0x78E98; ?RpcpLogCorrelation@@YAXAEBU_GUID@@0@Z; PDB internal.
inline void global_RpcpLogCorrelation(const void* p0, const void* p1) {
    using Fn = void (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78E98U)));
    target(p0, p1);
}

// RVA 0x78EBE; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__b018809f79af3e48(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78EBEU)));
    target(p0, p1, p2, p3);
}

// RVA 0x79040; ?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79040U)));
    target(self, p0);
}

// RVA 0x79172; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__f0ecb8b24690d07c(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79172U)));
    target(p0, p1, p2, p3);
}

// RVA 0x792F0; ?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x792F0U)));
    target(self, p0);
}

// RVA 0x7944A; ?NdrpGetLHBackwardCompatOption@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpGetLHBackwardCompatOption(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7944AU)));
    return target(p0);
}

// RVA 0xA0250; ?InitializeRpcVerifier@@YAXXZ; PDB internal.
inline void global_InitializeRpcVerifier() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0250U)));
    target();
}

// RVA 0xA0B0C; ?LoadRpcShim@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadRpcShim() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B0CU)));
    return target();
}

// RVA 0xA0F00; ?AckAndFreePipeBuffers@LRPC_SCALL@@AEAAXPEAU_LIST_ENTRY@@HJ@Z; PDB internal.
inline void LRPC_SCALL_AckAndFreePipeBuffers(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0F00U)));
    target(self, p0, p1, p2);
}

// RVA 0xA107C; ?AddActiveCall@LRPC_SASSOCIATION@@QEAAHPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddActiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA107CU)));
    return target(self, p0);
}

// RVA 0xA113C; ?AgeOldestCachedSContext@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_AgeOldestCachedSContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA113CU)));
    target(self);
}

// RVA 0xA11B0; ?AllocateCall@LRPC_SASSOCIATION@@AEAAJPEAPEAVLRPC_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA11B0U)));
    return target(self, p0, p1);
}

// RVA 0xA1318; ?AlpcDeferredSend@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AlpcDeferredSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1318U)));
    return target(self, p0);
}

// RVA 0xA1670; ?AsyncPipeSend@LRPC_SCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncPipeSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1670U)));
    return target(self, p0);
}

// RVA 0xA1940; ?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1940U)));
    return target(self, p0, p1);
}

// RVA 0xA1BD4; ?CFCallDispatchFailure@LRPC_SASSOCIATION@@QEAAHPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_CFCallDispatchFailure(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1BD4U)));
    return target(self, p0);
}

// RVA 0xA1C34; ?CallIsCanceled@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_CallIsCanceled(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1C34U)));
    target(self, p0, p1);
}

// RVA 0xA1CD0; ?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1CD0U)));
    target(self);
}

// RVA 0xA1D38; ?CleanupSparsePipes@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1D38U)));
    target(self);
}

// RVA 0xA1E08; ?CompareLuid@HashedSecurityCacheEntry@@CAHAEBU_LUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t HashedSecurityCacheEntry_CompareLuid(const void* p0, const void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1E08U)));
    return target(p0, p1);
}

// RVA 0xA1F44; ?FaultAlpcPipeAck@LRPC_ADDRESS@@QEAAXPEAU_LRPC_PIPE_ACK@@J@Z; PDB internal.
inline void LRPC_ADDRESS_FaultAlpcPipeAck(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1F44U)));
    target(self, p0, p1);
}

// RVA 0xA2040; ?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2040U)));
    target(self, p0);
}

// RVA 0xA2084; ?FreePipeChunk@LRPC_SCALL@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1K@Z; PDB internal.
inline void LRPC_SCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2084U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA2110; ?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2110U)));
    return target(self, p0, p1);
}

// RVA 0xA2170; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2170U)));
    return target(self, p0);
}

// RVA 0xA2180; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2180U)));
    return target(self, p0);
}

// RVA 0xA21C0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA21C0U)));
    return target(self, p0);
}

// RVA 0xA21D0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA21D0U)));
    return target(self, p0);
}

// RVA 0xA220C; ?HandleBrokenPipeMessage@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleBrokenPipeMessage(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA220CU)));
    target(self, p0, p1);
}

// RVA 0xA22DC; ?HandlePipeAck@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandlePipeAck(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA22DCU)));
    target(self, p0, p1, p2);
}

// RVA 0xA2378; ?HandlePipeAckOrPull@LRPC_SASSOCIATION@@QEAAJPEAPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2378U)));
    return target(self, p0);
}

// RVA 0xA2498; ?HandlePipeAckOrPull@LRPC_SCALL@@QEAAJPEAPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2498U)));
    return target(self, p0);
}

// RVA 0xA2A10; ?HandleRumpMessage@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2A10U)));
    target(self, p0);
}

// RVA 0xA2A94; ?ImpersonateClient@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClient(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2A94U)));
    return target(self, p0);
}

// RVA 0xA2B60; ?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2B60U)));
    return target(self, p0);
}

// RVA 0xA2C10; ?ImpersonateClientContainer@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientContainer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2C10U)));
    return target(self, p0);
}

// RVA 0xA2CC0; ?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2CC0U)));
    return target(self);
}

// RVA 0xA2CDC; ?InitOutPipeData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InitOutPipeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2CDCU)));
    return target(self);
}

// RVA 0xA2EF0; ?IsSyncCall@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2EF0U)));
    return target(self);
}

// RVA 0xA2EF0; ?IsSyncCall@OSF_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2EF0U)));
    return target(self);
}

// RVA 0xA2F10; ?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2F10U)));
    return target(self);
}

// RVA 0xA2F24; ?KillPipe@LRPC_SCALL@@QEAAXJHH@Z; PDB internal.
inline void LRPC_SCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2F24U)));
    target(self, p0, p1, p2);
}

// RVA 0xA3308; ?KillPipe@LRPC_S_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_S_IN_OUT_PIPE_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3308U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA33A0; ?KillPipe@LRPC_S_OUT_PIPE@@QEAAXJHPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_S_OUT_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA33A0U)));
    target(self, p0, p1, p2);
}

// RVA 0xA3468; ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f3101102c9e23700(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3468U)));
    return target(self, p0);
}

// RVA 0xA3574; ?LookupBinding@LRPC_SASSOCIATION@@QEAAPEAVLRPC_SBINDING@@K@Z; PDB internal.
[[nodiscard]] inline void* LRPC_SASSOCIATION_LookupBinding(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3574U)));
    return target(self, p0);
}

// RVA 0xA35F0; ?LrpcSAssociationIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcSAssociationIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA35F0U)));
    target(p0, p1);
}

// RVA 0xA3610; ?LrpcServerHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3610U)));
    target(p0, p1, p2);
}

// RVA 0xA3620; ?LrpcServerHandleBrokenPipeMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenPipeMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3620U)));
    target(p0, p1, p2);
}

// RVA 0xA3630; ?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3630U)));
    return target(self, p0);
}

// RVA 0xA3630; ?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3630U)));
    return target(self, p0);
}

// RVA 0xA3700; ?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3700U)));
    target(self, p0);
}

// RVA 0xA3794; ?ProcessCausalFlowGapBatch@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapBatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3794U)));
    target(self, p0);
}

// RVA 0xA38B0; ?ProcessCausalFlowGapSingle@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOW_ELEMENT@@HPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapSingle(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA38B0U)));
    target(self, p0, p1, p2);
}

// RVA 0xA3990; ?ProcessCausalFlowGapThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessCausalFlowGapThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3990U)));
    target(p0, p1);
}

// RVA 0xA39E8; ?QueueOrDispatchCall@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_QueueOrDispatchCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA39E8U)));
    target(self);
}

// RVA 0xA3BE0; ?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3BE0U)));
    return target(self, p0, p1);
}

// RVA 0xA3E30; ?Receive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3E30U)));
    return target(self, p0, p1);
}

// RVA 0xA3ED4; ?RecordCausalFlowOOMDispatchFailure@LRPC_SCAUSAL_FLOW@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordCausalFlowOOMDispatchFailure(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3ED4U)));
    return target(self, p0);
}

// RVA 0xA3F2C; ?RecordGapInFlow@LRPC_SCAUSAL_FLOW@@QEAAJKPEAVLRPC_SASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordGapInFlow(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3F2CU)));
    return target(self, p0, p1);
}

// RVA 0xA40F4; ?RecordSuccessfulPipeSend@LRPC_SCALL@@AEAAXH@Z; PDB internal.
inline void LRPC_SCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA40F4U)));
    target(self, p0);
}

// RVA 0xA4198; ?RejectNewConnectionRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_RejectNewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4198U)));
    target(self, p0, p1);
}

// RVA 0xA4260; ?ReplyWithPipeFault@LRPC_SCALL@@AEAAJPEAU_LRPC_FAULT_MESSAGE@@HJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithPipeFault(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4260U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA4340; ?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4340U)));
    return target(self);
}

// RVA 0xA4370; ?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4370U)));
    target(self);
}

// RVA 0xA4388; ?SaveClientToken@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SaveClientToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4388U)));
    return target(self, p0);
}

// RVA 0xA44B0; ?Send@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA44B0U)));
    return target(self, p0);
}

// RVA 0xA4554; ?SendDeferredReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendDeferredReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4554U)));
    target(self);
}

// RVA 0xA4620; ?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4620U)));
    target(self);
}

// RVA 0xA4638; ?SparsePipeDetected@LRPC_SASSOCIATION@@AEAAJPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_SparsePipeDetected(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4638U)));
    return target(self, p0);
}

// RVA 0xA4AC0; ?I_RpcFixTransferSyntax@@YAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void global_I_RpcFixTransferSyntax(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4AC0U)));
    target(p0);
}

// RVA 0xA4CE0; ?I_RpcFwThisIsTheManager@@YAXXZ; PE export.
inline void global_I_RpcFwThisIsTheManager() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4CE0U)));
    target();
}

// RVA 0xA4EE0; ?I_RpcServerTurnOnOffKeepalives@@YAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcServerTurnOnOffKeepalives(void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4EE0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA6120; ?I_RpcVerifierCorruptionExpected@@YAHXZ; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcVerifierCorruptionExpected() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6120U)));
    return target();
}

// RVA 0xA6130; ?IsCurrentUserAdmin@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCurrentUserAdmin() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6130U)));
    return target();
}

// RVA 0xA6214; ?IsInterfaceExempt@@YAHPEAU_GUID@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsInterfaceExempt(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6214U)));
    return target(p0, p1);
}

// RVA 0xA6264; ?NDRVerifierGetExtendedRpcMessageBufferLength@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NDRVerifierGetExtendedRpcMessageBufferLength(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6264U)));
    return target(p0);
}

// RVA 0xA62A0; ?PrintCurrentStackTrace@@YAXII@Z; PDB internal.
inline void global_PrintCurrentStackTrace(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA62A0U)));
    target(p0, p1);
}

// RVA 0xA6460; ?RpcCertMatchPrincipalName@@YAJPEBU_CERT_CONTEXT@@PEAG@Z; PE export.
[[nodiscard]] inline std::int32_t global_RpcCertMatchPrincipalName(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6460U)));
    return target(p0, p1);
}

// RVA 0xA68D0; ?ValidateHttpCredentialsCommon@@YAJPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateHttpCredentialsCommon(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA68D0U)));
    return target(p0);
}

// RVA 0xA69B4; ?ValidateSChannelFullAuthIdentity@@YAJKPEAU_SEC_WINNT_AUTH_IDENTITY_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSChannelFullAuthIdentity(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA69B4U)));
    return target(p0, p1);
}

// RVA 0xA7194; ?AcquireCausalOrder@OSF_CCONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AcquireCausalOrder(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7194U)));
    return target(self, p0);
}

// RVA 0xA7254; ?AddActiveCall@OSF_CCONNECTION@@QEAAJKPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddActiveCall(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7254U)));
    return target(self, p0, p1);
}

// RVA 0xA72FC; ?AddCall@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA72FCU)));
    return target(self, p0);
}

// RVA 0xA73E0; ?AddRecursiveEntry@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AddRecursiveEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA73E0U)));
    return target(self, p0, p1);
}

// RVA 0xA7520; ?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7520U)));
    target(self);
}

// RVA 0xA75B4; ?AddToSequenceForThisThread@OsfCCallSequence@@SAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OsfCCallSequence_AddToSequenceForThisThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA75B4U)));
    return target(p0);
}

// RVA 0xA7678; ?AdvanceToNextCall@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_AdvanceToNextCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7678U)));
    target(self);
}

// RVA 0xA77F4; ?AllocateCCall@OSF_CCONNECTION@@QEAAJPEAPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AllocateCCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA77F4U)));
    return target(self, p0);
}

// RVA 0xA7934; ?AllocateCCallAsync@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCallAsync(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7934U)));
    return target(self, p0);
}

// RVA 0xA7AB0; ?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7AB0U)));
    return target(self, p0, p1);
}

// RVA 0xA7C10; ?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7C10U)));
    return target(self, p0);
}

// RVA 0xA7C30; ?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7C30U)));
    return target(self, p0);
}

// RVA 0xA7C98; ?AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@HPEAVOSF_BINDING_HANDLE@@JPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_AutoRetryCall(void* p0, std::int32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7C98U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xA7DD0; ?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7DD0U)));
    return target(self, p0, p1);
}

// RVA 0xA7FB0; ?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7FB0U)));
    return target(self);
}

// RVA 0xA80C8; ?CalculateSendLength@OSF_CCALL@@AEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_CalculateSendLength(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA80C8U)));
    return target(self);
}

// RVA 0xA8128; ?CallCancelled@OSF_CCONNECTION@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_CallCancelled(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8128U)));
    return target(self, p0);
}

// RVA 0xA8180; ?CallFailed@OSF_CCALL@@AEAAXJHH@Z; PDB internal.
inline void OSF_CCALL_CallFailed(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8180U)));
    target(self, p0, p1, p2);
}

// RVA 0xA82C0; ?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA82C0U)));
    return target(self, p0);
}

// RVA 0xA85B8; ?CheckAsyncEpResolutionProgress@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckAsyncEpResolutionProgress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA85B8U)));
    return target(self, p0, p1);
}

// RVA 0xA8794; ?CheckPipeSendForIncompleteBuffer@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckPipeSendForIncompleteBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8794U)));
    return target(self, p0);
}

// RVA 0xA87FC; ?ConnectionAborted@OSF_CCONNECTION@@QEAAXJH@Z; PDB internal.
inline void OSF_CCONNECTION_ConnectionAborted(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA87FCU)));
    target(self, p0, p1);
}

// RVA 0xA8A00; ?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8A00U)));
    return target(self, p0);
}

// RVA 0xA8A80; ?DealWithAlterContextResp@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAH2@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_DealWithAlterContextResp(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8A80U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xA8D30; ?DealWithCallback@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_DealWithCallback(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8D30U)));
    return target(self, p0, p1);
}

// RVA 0xA8EC4; ?DeletePContext@OSF_CCONNECTION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CCONNECTION_DeletePContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8EC4U)));
    target(self, p0);
}

// RVA 0xA8F64; ?DoesBindingForInterfaceExist@OSF_CASSOCIATION@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_DoesBindingForInterfaceExist(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8F64U)));
    return target(self, p0);
}

// RVA 0xA9004; ?EatAuthInfoFromDroppedPacket@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_EatAuthInfoFromDroppedPacket(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9004U)));
    return target(self, p0, p1);
}

// RVA 0xA9210; ?EpResolve@OSF_CCALL@@QEAAXXZ; PDB internal.
inline void OSF_CCALL_EpResolve(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9210U)));
    target(self);
}

// RVA 0xA9474; ?FindIdleConnection@OSF_CASSOCIATION@@QEAAPEAVOSF_CCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CASSOCIATION_FindIdleConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9474U)));
    return target(self);
}

// RVA 0xA96C8; ?ForceIdleLeastEfficientConnection@OSF_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ForceIdleLeastEfficientConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA96C8U)));
    target(self);
}

// RVA 0xA97A0; ?FreeObject@OSF_CCALL@@UEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA97A0U)));
    target(self);
}

// RVA 0xA97C0; ?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA97C0U)));
    target(self, p0);
}

// RVA 0xA9800; ?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9800U)));
    return target(self);
}

// RVA 0xA9830; ?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9830U)));
    return target(self, p0, p1);
}

// RVA 0xA9D40; ?GetBufferDo@OSF_CCALL@@QEAAJIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferDo(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9D40U)));
    return target(self, p0, p1);
}

// RVA 0xA9D98; ?GetCoalescedBuffer@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetCoalescedBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9D98U)));
    return target(self, p0);
}

// RVA 0xA9F90; ?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9F90U)));
    return target(self);
}

// RVA 0xA9FC0; ?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9FC0U)));
    return target(self);
}

// RVA 0xA9FCC; ?GetProtocolSequence@OSF_BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9FCCU)));
    return target(self);
}

// RVA 0xAA000; ?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA000U)));
    return target(self, p0);
}

// RVA 0xAA030; ?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA030U)));
    return target(self, p0);
}

// RVA 0xAA04C; ?IsAsyncPipeCallBeforePull@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePull(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA04CU)));
    return target(self);
}

// RVA 0xAA078; ?IsAsyncPipeCallBeforePush@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePush(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA078U)));
    return target(self);
}

// RVA 0xAA098; ?IsEndpointResolved@OSF_BINDING_HANDLE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsEndpointResolved(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA098U)));
    return target(self);
}

// RVA 0xAA0F4; ?IsRefCountZero@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_IsRefCountZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA0F4U)));
    return target(self);
}

// RVA 0xAA150; ?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA150U)));
    return target(self, p0);
}

// RVA 0xAA290; ?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA290U)));
    return target(self, p0);
}

// RVA 0xAA2B0; ?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA2B0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAA92C; ?NegotiateTransferSyntaxAndGetBuffer@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_NegotiateTransferSyntaxAndGetBuffer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA92CU)));
    return target(p0, p1, p2);
}

// RVA 0xAAA30; ?OsfBindToServer@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfBindToServer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA30U)));
    target(p0, p1);
}

// RVA 0xAAA60; ?OsfEpResolve@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfEpResolve(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA60U)));
    target(p0, p1);
}

// RVA 0xAAB78; ?ProcessReceiveComplete@OSF_CCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAB78U)));
    target(self, p0, p1, p2);
}

// RVA 0xAAE28; ?ProcessReceivedPDU@OSF_CCALL@@AEAAHPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessReceivedPDU(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAE28U)));
    return target(self, p0, p1);
}

// RVA 0xAAEF8; ?ProcessResponse@OSF_CCALL@@AEAAJPEAUrpcconn_response@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAEF8U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB230; ?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB230U)));
    target(self, p0, p1);
}

// RVA 0xAB310; ?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB310U)));
    target(self, p0, p1);
}

// RVA 0xAB4F0; ?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB4F0U)));
    return target(self, p0, p1);
}

// RVA 0xAB600; ?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB600U)));
    return target(self, p0, p1);
}

// RVA 0xAB7A4; ?ReceiveReply@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReceiveReply(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB7A4U)));
    return target(self, p0, p1);
}

// RVA 0xABA68; ?ReferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ReferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABA68U)));
    target(self, p0);
}

// RVA 0xABAF8; ?ReleaseCausalOrder@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_ReleaseCausalOrder(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABAF8U)));
    target(self);
}

// RVA 0xABB88; ?RemoveRecursiveCall@OSF_BINDING_HANDLE@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_BINDING_HANDLE_RemoveRecursiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABB88U)));
    target(self, p0);
}

// RVA 0xABC50; ?ResetCallId@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ResetCallId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABC50U)));
    return target(self, p0);
}

// RVA 0xABCD0; ?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABCD0U)));
    return target(self, p0);
}

// RVA 0xABDAC; ?ResolveBindingWorker@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBindingWorker(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABDACU)));
    return target(self, p0, p1, p2);
}

// RVA 0xABF0C; ?ResolveEndpointWithEpMapper@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveEndpointWithEpMapper(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABF0CU)));
    return target(self, p0);
}

// RVA 0xABF90; ?RpcpGetEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABF90U)));
    return target();
}

// RVA 0xABFB0; ?SaveAsyncEpResolutionData@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SaveAsyncEpResolutionData(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABFB0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAC200; ?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC200U)));
    return target(self, p0);
}

// RVA 0xAC220; ?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC220U)));
    return target(self, p0);
}

// RVA 0xAC274; ?Send@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_ASYNC_STATE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_Send(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC274U)));
    return target(p0, p1, p2);
}

// RVA 0xAC444; ?SendAlterContextPDU@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendAlterContextPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC444U)));
    return target(self);
}

// RVA 0xAC590; ?SendCancelPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendCancelPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC590U)));
    return target(self);
}

// RVA 0xAC640; ?SendData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC640U)));
    return target(self, p0);
}

// RVA 0xAC8C4; ?SendFault@OSF_CCALL@@AEAAXJH@Z; PDB internal.
inline void OSF_CCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC8C4U)));
    target(self, p0, p1);
}

// RVA 0xAC9A4; ?SendHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC9A4U)));
    return target(self, p0, p1);
}

// RVA 0xACFC0; ?SendMoreData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendMoreData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACFC0U)));
    return target(self, p0);
}

// RVA 0xAD23C; ?SendOrphanPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendOrphanPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD23CU)));
    return target(self);
}

// RVA 0xAD2E0; ?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD2E0U)));
    return target(self, p0);
}

// RVA 0xAD338; ?SetAsyncHandle@CALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD338U)));
    return target(self, p0);
}

// RVA 0xAD3D0; ?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD3D0U)));
    return target(self, p0);
}

// RVA 0xAD460; ?SetAuthInformation@@YAJPEAXPEAGPEAUCLIENT_AUTH_INFO@@KPEAVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetAuthInformation(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD460U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xAD7E4; ?SetRdrData@OSF_BINDING_HANDLE@@QEAAJPEBVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SetRdrData(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD7E4U)));
    return target(self, p0);
}

// RVA 0xAD860; ?SetSystemHandle@CALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD860U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xADA14; ?SupportedPContextLocked@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContextLocked(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADA14U)));
    return target(self, p0, p1, p2);
}

// RVA 0xADAA0; ?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ToStringBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADAA0U)));
    return target(self, p0, p1);
}

// RVA 0xADAD8; ?TransAsyncReceive@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADAD8U)));
    return target(self);
}

// RVA 0xADB94; ?TransAsyncSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXI1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncSend(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADB94U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xADCD0; ?TransPostEvent@OSF_CCONNECTION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransPostEvent(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADCD0U)));
    return target(self, p0);
}

// RVA 0xADD38; ?TransQueryServerIpAddress@OSF_CCONNECTION@@AEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransQueryServerIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADD38U)));
    target(self, p0);
}

// RVA 0xADE04; ?TransReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReceive(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE04U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xADEC8; ?TransSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSend(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADEC8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xAE024; ?TransferActivityId@CALL@@QEAAHAEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_TransferActivityId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE024U)));
    return target(self, p0);
}

// RVA 0xAE0A8; ?TransferEEInfoToThread@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_TransferEEInfoToThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE0A8U)));
    target(self);
}

// RVA 0xAE134; ?TurnOnOffKeepAlives@OSF_CCONNECTION@@QEAAJHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE134U)));
    return target(self, p0, p1);
}

// RVA 0xAE194; ?UIntAdd@@YAJIIPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UIntAdd(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE194U)));
    return target(p0, p1, p2);
}

// RVA 0xAE1B4; ?UpdateBufferSize@OSF_CCALL@@AEAAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_UpdateBufferSize(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE1B4U)));
    return target(self, p0, p1);
}

// RVA 0xAE27C; ?VerifyValidCall@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_VerifyValidCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE27CU)));
    target(self);
}

// RVA 0xAE2A8; ?WaitForSend@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_WaitForSend(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2A8U)));
    target(self);
}

// RVA 0xAE490; ?TransConnectionAllocatePacket@@YAPEAEPEAXI@Z; PE export.
[[nodiscard]] inline void* global_TransConnectionAllocatePacket(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE490U)));
    return target(p0, p1);
}

// RVA 0xAE810; ?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE810U)));
    return target(self, p0);
}

// RVA 0xAE8C0; ?AbortCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_AbortCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE8C0U)));
    target(self);
}

// RVA 0xAE9D8; ?AbortQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE9D8U)));
    target(self);
}

// RVA 0xAEAA0; ?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEAA0U)));
    return target(self, p0, p1);
}

// RVA 0xAEC14; ?AuditInboundRpcCall@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEC14U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xAEF08; ?CleanupFailedCall@OSF_SCALL@@QEAAHJPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CleanupFailedCall(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF08U)));
    return target(self, p0, p1);
}

// RVA 0xAF020; ?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF020U)));
    target(self);
}

// RVA 0xAF090; ?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF090U)));
    target(self);
}

// RVA 0xAF0E0; ?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void OSF_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF0E0U)));
    target(self, p0, p1);
}

// RVA 0xAF254; ?DispatchQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_DispatchQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF254U)));
    target(self);
}

// RVA 0xAF2FC; ?FindCall@OSF_SCONNECTION@@QEAAPEAVOSF_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindCall(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF2FCU)));
    return target(self, p0);
}

// RVA 0xAF370; ?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVAuditCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF370U)));
    return target(self, p0, p1);
}

// RVA 0xAF410; ?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF410U)));
    target(self, p0);
}

// RVA 0xAF5C0; ?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF5C0U)));
    return target(self, p0, p1);
}

// RVA 0xAF61C; ?GetBufferDo@OSF_SCALL@@QEAAJPEAPEAXIHIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBufferDo(void* self, void* p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF61CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAF69C; ?GetCoalescedBuffer@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetCoalescedBuffer(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF69CU)));
    return target(self, p0, p1);
}

// RVA 0xAF8F0; ?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF8F0U)));
    return target(self, p0);
}

// RVA 0xAF940; ?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF940U)));
    return target(self, p0);
}

// RVA 0xAF954; ?IsExemptCall@OSF_SCALL@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsExemptCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF954U)));
    return target(self, p0);
}

// RVA 0xAF994; ?MaybeQueueThisCall@OSF_SCONNECTION@@QEAAHPEAVOSF_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_MaybeQueueThisCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF994U)));
    return target(self, p0);
}

// RVA 0xAFA70; ?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z; PDB internal.
inline void OSF_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFA70U)));
    target(self, p0);
}

// RVA 0xAFBC0; ?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFBC0U)));
    return target(self);
}

// RVA 0xAFC90; ?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFC90U)));
    return target(self, p0, p1);
}

// RVA 0xAFD50; ?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFD50U)));
    return target(self, p0, p1);
}

// RVA 0xAFE50; ?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFE50U)));
    target(self);
}

// RVA 0xAFEB8; ?SendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFEB8U)));
    target(self, p0, p1);
}

// RVA 0xAFF20; ?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFF20U)));
    return target(self, p0);
}

// RVA 0xB0150; ?SendRequestOrResponse@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@E@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendRequestOrResponse(void* self, void* p0, std::uint8_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0150U)));
    return target(self, p0, p1);
}

// RVA 0xB0360; ?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0360U)));
    target(self);
}

// RVA 0xB03D0; ?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z; PDB internal.
inline void OSF_SCALL_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB03D0U)));
    target(self, p0);
}

// RVA 0xB03F0; ?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB03F0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB0470; ?WakeUpPipeThreadIfNecessary@OSF_SCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_WakeUpPipeThreadIfNecessary(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0470U)));
    return target(self, p0);
}

// RVA 0xB0758; ?RpcpNamedPipeHandleDisableImpersonation@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNamedPipeHandleDisableImpersonation(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0758U)));
    return target(p0);
}

// RVA 0xB09C4; ?CancelCall@THREAD@@QEAAJHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_CancelCall(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB09C4U)));
    return target(self, p0, p1);
}

// RVA 0xB0A9C; ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_LrpcCancelThread(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0A9CU)));
    return target(p0, p1);
}

// RVA 0xB0C24; ?RegisterForCancels@@YAJPEAVCCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RegisterForCancels(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0C24U)));
    return target(p0);
}

// RVA 0xB0CA0; ?ThreadFreed@OsfCCallSequence@@QEAAXXZ; PDB internal.
inline void OsfCCallSequence_ThreadFreed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0CA0U)));
    target(self);
}

// RVA 0xB0EE0; ?DoesThisProcessCmdLineStartWithThisString@@YAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesThisProcessCmdLineStartWithThisString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0EE0U)));
    return target(p0, p1);
}

// RVA 0xB0F30; ?EpAddError@@YAXKPEAG0PEAU_GUID@@J@Z; PDB internal.
inline void global_EpAddError(std::uint32_t p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0F30U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xB0FB0; ?GetDefaultSecurityDll@@YAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultSecurityDll(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0FB0U)));
    return target(p0, p1);
}

// RVA 0xB10AC; ?IsThisProcessAnException@@YAJPEAUHKEY__@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsThisProcessAnException(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB10ACU)));
    return target(p0, p1);
}

// RVA 0xB12E4; ?ReadPackageLegInfo@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPackageLegInfo() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB12E4U)));
    return target();
}

// RVA 0xB1614; ?ShouldSkipLogging@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ShouldSkipLogging(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1614U)));
    return target(p0);
}

// RVA 0xB1794; ?CompleteAsyncSecurityCallback@SCALL@@QEAAXJ@Z; PDB internal.
inline void SCALL_CompleteAsyncSecurityCallback(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1794U)));
    target(self, p0);
}

// RVA 0xB1948; ?CreateOrUpdateAddresses@RPC_SERVER@@QEAAXXZ; PDB internal.
inline void RPC_SERVER_CreateOrUpdateAddresses(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1948U)));
    target(self);
}

// RVA 0xB1BF0; ?DelayedDispatch@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_DelayedDispatch(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1BF0U)));
    target(p0, p1);
}

// RVA 0xB1C68; ?DoAsyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoAsyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C68U)));
    return target(self, p0);
}

// RVA 0xB1F60; ?EpAdd@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAdd(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1F60U)));
    target(self, p0);
}

// RVA 0xB2078; ?EpAddOn@RPC_INTERFACE@@QEAAXPEAU_FwEps@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAddOn(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2078U)));
    target(self, p0);
}

// RVA 0xB20FC; ?EpDelete@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpDelete(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB20FCU)));
    target(self, p0);
}

// RVA 0xB2170; ?GetEpAddAddrForEp@RPC_INTERFACE@@QEAAPEAVRPC_ADDRESS@@PEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_GetEpAddAddrForEp(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2170U)));
    return target(self, p0);
}

// RVA 0xB2234; ?InquireInterfaceId@RPC_INTERFACE@@QEAAPEAU_RPC_IF_ID@@XZ; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_InquireInterfaceId(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2234U)));
    return target(self);
}

// RVA 0xB2280; ?InquireInterfaceIds@RPC_SERVER@@QEAAJPEAPEAURPC_IF_ID_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireInterfaceIds(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2380; ?InquireManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InquireManagerEpv(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2380U)));
    return target(self, p0, p1);
}

// RVA 0xB2444; ?InquireManagerEpv@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireManagerEpv(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2444U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB24CC; ?IsEndpointRegistered@RPC_SERVER@@QEAAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_IsEndpointRegistered(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB24CCU)));
    return target(self, p0, p1);
}

// RVA 0xB2600; ?Link@MTMLinkSymmetric@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLinkSymmetric_Link(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2600U)));
    return target(self, p0);
}

// RVA 0xB2654; ?LinkToInterfaceIfNecessary@RPC_ADDRESS@@QEAAHPEAVMTMLinkSymmetric@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_LinkToInterfaceIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2654U)));
    return target(self, p0);
}

// RVA 0xB2690; ?NeedsUnregistration@RPC_INTERFACE@@QEAAHPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_NeedsUnregistration(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2690U)));
    return target(self, p0);
}

// RVA 0xB272C; ?OutLink@MTMLink@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLink_OutLink(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB272CU)));
    return target(self, p0);
}

// RVA 0xB2758; ?ReadAuditPolicySetting@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadAuditPolicySetting() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2758U)));
    return target();
}

// RVA 0xB2834; ?RemoveInterface@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RemoveInterface(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2834U)));
    return target(self, p0);
}

// RVA 0xB285C; ?RestartAddress@RPC_ADDRESS@@QEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_RestartAddress(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB285CU)));
    return target(self, p0, p1);
}

// RVA 0xB2960; ?UnLink@MTMLinkSymmetric@@QEAAXPEAV1@@Z; PDB internal.
inline void MTMLinkSymmetric_UnLink(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2960U)));
    target(self, p0);
}

// RVA 0xB2994; ?WaitForValue@WAITABLE_INTERLOCKED_INTEGER@@QEAAXJ@Z; PDB internal.
inline void WAITABLE_INTERLOCKED_INTEGER_WaitForValue(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2994U)));
    target(self, p0);
}

// RVA 0xB29E4; ?WaitServerListen@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitServerListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB29E4U)));
    return target(self);
}

// RVA 0xB2D20; ?AddComputerNameToChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_AddComputerNameToChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2D20U)));
    target(p0);
}

// RVA 0xB2D70; ?AddPrivateRecord@@YAJPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AddPrivateRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2D70U)));
    return target(p0);
}

// RVA 0xB2DA0; ?ConvertPrivateBlobToPublicBlob@@YAJPEAUtagBinaryEEInfo@@HPEAUtagBinaryParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateBlobToPublicBlob(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2DA0U)));
    return target(p0, p1, p2);
}

// RVA 0xB2E20; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEAString@@HPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString_2(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E20U)));
    return target(p0, p1, p2);
}

// RVA 0xB2E98; ?ConvertPublicBlobToPrivateBlob@@YAJPEAUtagBinaryParam@@PEAUtagBinaryEEInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicBlobToPrivateBlob(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E98U)));
    return target(p0, p1);
}

// RVA 0xB2EE8; ?ConvertPublicEEInfoToPrivateEEInfo@@YAJPEAUtagRPC_EXTENDED_ERROR_INFO@@PEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicEEInfoToPrivateEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2EE8U)));
    return target(p0, p1);
}

// RVA 0xB2FE0; ?ConvertPublicParamToPrivateParam@@YAJPEAUtagRPC_EE_INFO_PARAM@@PEAUtagParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicParamToPrivateParam(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2FE0U)));
    return target(p0, p1);
}

// RVA 0xB3078; ?ConvertPublicStringToPrivateString@@YAJPEBDPEAUtagEEAString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString_2(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3078U)));
    return target(p0, p1);
}

// RVA 0xB3108; ?DuplicateBlob@@YAJPEAXFPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicateBlob(void* p0, std::int16_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3108U)));
    return target(p0, p1, p2);
}

// RVA 0xB316C; ?DuplicatePrivateString@@YAJPEAUtagEEAString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB316CU)));
    return target(p0, p1);
}

// RVA 0xB31C0; ?DuplicatePrivateString@@YAJPEAUtagEEUString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString_2(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB31C0U)));
    return target(p0, p1);
}

// RVA 0xB3228; ?GetLengthOfPickledEEInfo@@YAJPEAUtagExtendedErrorInfo@@PEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLengthOfPickledEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3228U)));
    return target(p0, p1);
}

// RVA 0xB339C; ?InitializePrivateEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_InitializePrivateEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB339CU)));
    target(p0);
}

// RVA 0xB33EC; ?KnockOffLastButOneEEInfoRecord@@YAHPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_KnockOffLastButOneEEInfoRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB33ECU)));
    return target(p0);
}

// RVA 0xB3628; ?RpcpErrorAddRecord@@YAXKJGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_11(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3628U)));
    target(p0, p1, p2, p3);
}

// RVA 0xB365C; ?RpcpErrorAddRecord@@YAXKJGKKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_12(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB365CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB3774; ?RpcpErrorAddRecord@@YAXKJGKKPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_13(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3774U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB3834; ?RpcpErrorAddRecord@@YAXKJGPEAD0G@Z; PDB internal.
inline void global_RpcpErrorAddRecord_14(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint16_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3834U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xB3924; ?RpcpErrorAddRecord@@YAXKJGPEAG000@Z; PDB internal.
inline void global_RpcpErrorAddRecord_15(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3924U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB3A1C; ?RpcpErrorAddRecord@@YAXKJGPEAG@Z; PDB internal.
inline void global_RpcpErrorAddRecord_16(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3A1CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xB3C44; ?StripComputerNameIfRedundant@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_StripComputerNameIfRedundant(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3C44U)));
    target(p0);
}

// RVA 0xB45E8; ?SqmPortAllocation@@YAXXZ; PDB internal.
inline void global_SqmPortAllocation() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB45E8U)));
    target();
}

// RVA 0xB461C; ?FreeSecurityQOSThunk@@YAXPEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
inline void global_FreeSecurityQOSThunk(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB461CU)));
    target(p0);
}

// RVA 0xB469C; ?ThunkSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@PEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ThunkSecurityQOS(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB469CU)));
    return target(p0, p1);
}

// RVA 0xB5FE4; ?CaptureModifiedId@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedId(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5FE4U)));
    return target(p0);
}

// RVA 0xB6030; ?Clone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Clone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6030U)));
    return target(self, p0);
}

// RVA 0xB6150; ?CommonConstructor@RPC_HTTP_RDR_DATA@@AEAAJPEBU_GUID@@PEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@0H@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_CommonConstructor(void* self, const void* p0, const void* p1, const void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6150U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB61F0; ?CompareAuthIdentity@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CompareAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB61F0U)));
    return target(p0, p1);
}

// RVA 0xB6328; ?CompareSPNAndSID@CLIENT_AUTH_INFO@@QEBAJPEBU1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CompareSPNAndSID(const void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6328U)));
    return target(self, p0, p1);
}

// RVA 0xB6450; ?ConvertAuthIdentity@@YAPEAU_SEC_WINNT_AUTH_IDENTITY_W@@PEAU_SEC_WINNT_AUTH_IDENTITY_A@@@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6450U)));
    return target(p0);
}

// RVA 0xB6604; ?CredentialsMatch@CLIENT_AUTH_INFO@@QEBAHPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CredentialsMatch(const void* self, void* p0) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6604U)));
    return target(self, p0);
}

// RVA 0xB6630; ?DecryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DecryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6630U)));
    return target(p0);
}

// RVA 0xB6658; ?DispatchCallback@@YAJPEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DispatchCallback(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6658U)));
    return target(p0, p1, p2);
}

// RVA 0xB67C0; ?DuplicateAuthIdentity@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB67C0U)));
    return target(p0);
}

// RVA 0xB6800; ?EncodeAuthIdentityAsStrings@@YAJPEAXPEAPEBG11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncodeAuthIdentityAsStrings(void* p0, const void* p1, const void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6800U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xB68D0; ?EncryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB68D0U)));
    return target(p0);
}

// RVA 0xB6900; ?FreeAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_FreeAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6900U)));
    target(p0);
}

// RVA 0xB6924; ?GetDecryptedAuthIdentity@BINDING_HANDLE@@KAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_GetDecryptedAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6924U)));
    return target(p0, p1);
}

// RVA 0xB6988; ?GetMachineAccountSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetMachineAccountSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6988U)));
    return target(p0);
}

// RVA 0xB6AA0; ?GetNextNormalizedSid@@YAHPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetNextNormalizedSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6AA0U)));
    return target(p0, p1);
}

// RVA 0xB6AEC; ?GetTokenStats@@YAJPEAU_TOKEN_STATISTICS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetTokenStats(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6AECU)));
    return target(p0);
}

// RVA 0xB6B8C; ?IsEqual@RPC_HTTP_RDR_DATA@@QEAAHPEBV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_IsEqual(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6B8CU)));
    return target(self, p0);
}

// RVA 0xB6C48; ?IsGetMachineAccountErrorFatal@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsGetMachineAccountErrorFatal(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6C48U)));
    return target(p0);
}

// RVA 0xB6C78; ?IsSupportedHttpTransAuthInfo@CLIENT_AUTH_INFO@@QEBAHPEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsSupportedHttpTransAuthInfo(const void* self, const void* p0) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6C78U)));
    return target(self, p0);
}

// RVA 0xB6CE4; ?NormalizeAccountSid@@YAJPEAXPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NormalizeAccountSid(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6CE4U)));
    return target(p0, p1, p2);
}

// RVA 0xB6D78; ?PrepareMachineAccountSid@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareMachineAccountSid() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6D78U)));
    return target();
}

// RVA 0xB6E50; ?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6E50U)));
    return target(self);
}

// RVA 0xB7000; ?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7000U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0xB7748; ?SetCookieAuth@RPC_HTTP_RDR_DATA@@QEAAJPEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetCookieAuth(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7748U)));
    return target(self, p0);
}

// RVA 0xB7804; ?SetResourceTypeUuid@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetResourceTypeUuid(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7804U)));
    return target(self, p0);
}

// RVA 0xB786C; ?SetSessionId@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetSessionId(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB786CU)));
    return target(self, p0);
}

// RVA 0xB78D4; ?TestForEmptyAuthIdentity@@YAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TestForEmptyAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB78D4U)));
    return target(p0, p1);
}

// RVA 0xB79AC; ?ValidateAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB79ACU)));
    return target(p0);
}

// RVA 0xB79E0; ?WipeAndFreeEncodedString@@YAXPEBG@Z; PDB internal.
inline void global_WipeAndFreeEncodedString(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB79E0U)));
    target(p0);
}

// RVA 0xB7A20; ?WipeOutAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_WipeOutAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7A20U)));
    target(p0);
}

// RVA 0xB7A44; ?SqmCallMade@@YAXHHHKK@Z; PDB internal.
inline void global_SqmCallMade(std::int32_t p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7A44U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xB7B90; ?SqmCallRecv@@YAXHKHK@Z; PDB internal.
inline void global_SqmCallRecv(std::int32_t p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B90U)));
    target(p0, p1, p2, p3);
}

// RVA 0xB7CA0; ?SqmCallRecvNdr@@YAXHH@Z; PDB internal.
inline void global_SqmCallRecvNdr(std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7CA0U)));
    target(p0, p1);
}

// RVA 0xB7D14; ?UpdateDataPoint@@YAXPECKK@Z; PDB internal.
inline void global_UpdateDataPoint(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7D14U)));
    target(p0, p1);
}

// RVA 0xB7D54; ?UploadAllSqmData@@YAXXZ; PDB internal.
inline void global_UploadAllSqmData() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7D54U)));
    target();
}

// RVA 0xB80B4; ?AlpcSetPortFlags@@YAXPEAXK@Z; PDB internal.
inline void global_AlpcSetPortFlags(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB80B4U)));
    target(p0, p1);
}

// RVA 0xB8160; ?ProcessDeferredNotifyThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessDeferredNotifyThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8160U)));
    target(p0, p1);
}

// RVA 0xB81F8; ?EnableLrpcSecurityCacheCleanup@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableLrpcSecurityCacheCleanup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB81F8U)));
    return target();
}

// RVA 0xB830C; ?ExtendSection@CellSection@@AEAAJPEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellSection_ExtendSection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB830CU)));
    return target(self, p0);
}

// RVA 0xB8558; ?AckCallsWithPendingBrokenFlowAck@LRPC_CASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@PEAH@Z; PDB internal.
inline void LRPC_CASSOCIATION_AckCallsWithPendingBrokenFlowAck(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8558U)));
    target(self, p0, p1);
}

// RVA 0xB88D0; ?ContinueAlpcConnectAfterSidNormalize@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_ContinueAlpcConnectAfterSidNormalize(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB88D0U)));
    target(self);
}

// RVA 0xB8A8C; ?EnableCallbacksIfNecessary@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_EnableCallbacksIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8A8CU)));
    target(self);
}

// RVA 0xB8B08; ?FullReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAX@Z0@Z; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitAsync(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8B08U)));
    target(self, p0, p1);
}

// RVA 0xB8B58; ?FullReinitSync@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitSync(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8B58U)));
    target(self);
}

// RVA 0xB8B90; ?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8B90U)));
    return target(self);
}

// RVA 0xB8BB0; ?LockUnlockAssociation@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociation(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8BB0U)));
    target(p0, p1);
}

// RVA 0xB8C30; ?LockUnlockAssociationConnectParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociationConnectParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8C30U)));
    target(p0, p1);
}

// RVA 0xB8CD0; ?LrpcClientHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcClientHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8CD0U)));
    target(p0, p1, p2);
}

// RVA 0xB8CF0; ?LrpcRetryAlpcConnect@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryAlpcConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8CF0U)));
    target(p0);
}

// RVA 0xB8D60; ?LrpcRetryConnectFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryConnectFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8D60U)));
    return target(p0, p1, p2);
}

// RVA 0xB8E14; ?SafeReferenceFromDictionary@LRPC_CASSOCIATION@@CAPEAV1@PEAVHANDLE_TABLE_VERIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_SafeReferenceFromDictionary(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8E14U)));
    return target(p0);
}

// RVA 0xB8E4C; ?SignalBrokenFlow@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8E4CU)));
    target(self, p0);
}

// RVA 0xB8F1C; ?SignalBrokenPipe@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BROKEN_PIPE_DATA@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenPipe(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8F1CU)));
    target(self, p0);
}

// RVA 0xB9140; ?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9140U)));
    return target(self, p0);
}

// RVA 0xB9170; ?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9170U)));
    return target(self, p0);
}

// RVA 0xB91A0; ?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB91A0U)));
    return target(self, p0);
}

// RVA 0xB91E4; ?KillPipe@LRPC_C_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_OUT_PIPE_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB91E4U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xB9314; ?KillPipe@LRPC_C_IN_PIPE@@QEAAXJHPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9314U)));
    target(self, p0, p1, p2);
}

// RVA 0xB93C4; ?KillPipe@LRPC_PIPE_ERROR_INFO@@QEAAXJPEAUtagExtendedErrorInfo@@H@Z; PDB internal.
inline void LRPC_PIPE_ERROR_INFO_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB93C4U)));
    target(self, p0, p1, p2);
}

// RVA 0xB9450; ?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9450U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xB94D0; ?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB94D0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB9650; ?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9650U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB9698; ?PipeAckReceived@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@PEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@PEA_KPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_PipeAckReceived(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9698U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB9980; ?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9980U)));
    target(self, p0);
}

// RVA 0xB99F8; ?PullData@LRPC_PIPE_RECEIVER@@QEAAJKPEAKPEAPEAX0PEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_PullData(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB99F8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB9C00; ?RequestBufferReceived@LRPC_PIPE_RECEIVER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAXKPEAU_PORT_MESSAGE@@PEAH3@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_RequestBufferReceived(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9C00U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB9E28; ?RequestBufferSend@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KKH1PEA_KPEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_RequestBufferSend(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9E28U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xBA040; ?ResetSenderState@LRPC_PIPE_SENDER@@QEAAXXZ; PDB internal.
inline void LRPC_PIPE_SENDER_ResetSenderState(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA040U)));
    target(self);
}

// RVA 0xBA0C0; ?UpdateSequentialSegment@LRPC_PIPE_RECEIVER@@AEAAXPEAVLRPC_RECV_PIPE_BUFFER_DESCRIPTOR@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_UpdateSequentialSegment(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA0C0U)));
    target(self, p0);
}

// RVA 0xBA1BC; ?LogEEInfoRecordToEtw@@YAJPEAUtagRPC_ERROR_ENUM_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LogEEInfoRecordToEtw(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA1BCU)));
    return target(p0);
}

// RVA 0xBA4BC; ?LogEEInfoToEtw@@YAXXZ; PDB internal.
inline void global_LogEEInfoToEtw() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA4BCU)));
    target();
}

// RVA 0xBA524; ?LogFwRejectEvent@@YAXPEAU_GUID@@0@Z; PDB internal.
inline void global_LogFwRejectEvent(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA524U)));
    target(p0, p1);
}

// RVA 0xBA9E8; ?AddRecursiveCall@LRPC_BINDING_HANDLE@@QEAAHPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AddRecursiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA9E8U)));
    return target(self, p0);
}

// RVA 0xBAA4C; ?AlpcFreeCallbackSection@LRPC_SASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_SASSOCIATION_AlpcFreeCallbackSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAA4CU)));
    target(self, p0);
}

// RVA 0xBAACC; ?AlpcFreeCallbackView@LRPC_SASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_SASSOCIATION_AlpcFreeCallbackView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAACCU)));
    target(self, p0);
}

// RVA 0xBAC70; ?AlpcSendWaitReceivePort@LRPC_SASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAC70U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBAD3C; ?CallbackSendReceive@LRPC_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallbackSendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAD3CU)));
    return target(self, p0);
}

// RVA 0xBAF70; ?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAF70U)));
    return target(self, p0);
}

// RVA 0xBB0B0; ?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB0B0U)));
    return target(self, p0);
}

// RVA 0xBB0F0; ?FreePeerResponseIfNecessary@LRPC_CALLBACK@@QEAAXXZ; PDB internal.
inline void LRPC_CALLBACK_FreePeerResponseIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB0F0U)));
    target(self);
}

// RVA 0xBB134; ?HandleAckOrNackCallback@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleAckOrNackCallback(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB134U)));
    target(self, p0, p1);
}

// RVA 0xBB194; ?HandleAckOrNackCallback@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB194U)));
    target(self, p0);
}

// RVA 0xBB240; ?HandleAckOrNackCallback@LRPC_SCALL@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB240U)));
    target(self, p0);
}

// RVA 0xBB2D0; ?HandleCallbackReply@LRPC_CALLBACK@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB2D0U)));
    target(self, p0, p1, p2);
}

// RVA 0xBB398; ?HandleCallbackReply@LRPC_SCALL@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SCALL_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB398U)));
    target(self, p0, p1, p2);
}

// RVA 0xBB3F4; ?HandleCallbackReplyResponse@LRPC_CCALL@@QEAAHJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackReplyResponse(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB3F4U)));
    return target(self, p0, p1, p2);
}

// RVA 0xBB478; ?HandleCallbackRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCallbackRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB478U)));
    target(self, p0, p1, p2);
}

// RVA 0xBB500; ?HandleCallbackRequest@LRPC_CALLBACK@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB500U)));
    target(self, p0, p1, p2);
}

// RVA 0xBB574; ?HandleCallbackRequest@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB574U)));
    target(self, p0, p1);
}

// RVA 0xBB694; ?HandleCallbackRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB694U)));
    target(self, p0, p1, p2);
}

// RVA 0xBB770; ?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB770U)));
    return target(self, p0);
}

// RVA 0xBBAF0; ?HandleReply@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBAF0U)));
    target(self, p0, p1, p2);
}

// RVA 0xBBB7C; ?HandleReply@LRPC_CASSOCIATION@@QEAAHJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBB7CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xBBC00; ?ImpersonateFromCallbackData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateFromCallbackData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBC00U)));
    return target(self);
}

// RVA 0xBBC50; ?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBC50U)));
    return target(self);
}

// RVA 0xBBC6C; ?NotifyAssociationClosePendingForCallback@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_NotifyAssociationClosePendingForCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBC6CU)));
    target(self);
}

// RVA 0xBBD10; ?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBD10U)));
    target(self, p0);
}

// RVA 0xBBD84; ?PrepareForCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBD84U)));
    return target(self);
}

// RVA 0xBBE28; ?PrepareForCallbackIfNecessary@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBE28U)));
    return target(self);
}

// RVA 0xBBEC8; ?PrepareForCallbackIfNecessary@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBEC8U)));
    return target(self);
}

// RVA 0xBBF74; ?PrepareForCallbackIfNecessary@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBF74U)));
    return target(self);
}

// RVA 0xBC034; ?RemoveRecursiveCall@LRPC_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RemoveRecursiveCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC034U)));
    target(self, p0);
}

// RVA 0xBC0A0; ?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC0A0U)));
    return target(self, p0);
}

// RVA 0xBC190; ?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC190U)));
    return target(self, p0);
}

// RVA 0xBC1B0; ?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC1B0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xBC270; ?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC270U)));
    return target(self, p0, p1, p2);
}

// RVA 0xBC330; ?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC330U)));
    return target(self, p0);
}

// RVA 0xBC890; ?SendReceiveLoop@LRPC_CALLBACK@@QEAAJHPEAU_RPC_SYNTAX_IDENTIFIER@@PEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@KHPEAVRPC_UUID@@PEAVLRPC_SBINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CALLBACK_SendReceiveLoop(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC890U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xBCF0C; ?ValidateCallbackReply@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@PEAPEAVCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackReply(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCF0CU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xBD0C0; ?ValidateCallbackRequest@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@HPEAPEAU_LRPC_RESPONSE_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackRequest(void* p0, void* p1, void* p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD0C0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xBD1DC; ?AddNetworkOption@DCE_BINDING@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_AddNetworkOption(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD1DCU)));
    return target(self, p0);
}

// RVA 0xBD24C; ?DuplicateDceBinding@DCE_BINDING@@QEAAPEAV1@XZ; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_DuplicateDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD24CU)));
    return target(self);
}

// RVA 0xBD318; ?MaybeMakePartiallyBound@DCE_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_MaybeMakePartiallyBound(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD318U)));
    return target(self, p0, p1);
}

// RVA 0xBD374; ?ProcessComplexTReceive@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTReceive(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD374U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBD41C; ?ProcessComplexTSend@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTSend(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD41CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBD4B4; ?ProcessConnectionClientReceiveEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessConnectionClientReceiveEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD4B4U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBD510; ?RpcpLookupAccountSid@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD510U)));
    return target(p0, p1);
}

// RVA 0xBDB10; ?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDB10U)));
    target(self, p0);
}

// RVA 0xBDB70; ?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDB70U)));
    target(self, p0);
}

// RVA 0xBDBB0; ?AckAndFreePipeBuffers@LRPC_BASE_CCALL@@IEAAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AckAndFreePipeBuffers(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDBB0U)));
    return target(self, p0);
}

// RVA 0xBDFC0; ?AsyncPipeReceive@LRPC_BASE_CCALL@@IEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncPipeReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDFC0U)));
    return target(self, p0, p1);
}

// RVA 0xBE3C0; ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE3C0U)));
    return target(self, p0);
}

// RVA 0xBE420; ?AsyncSend@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE420U)));
    return target(self, p0);
}

// RVA 0xBE460; ?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE460U)));
    return target(self, p0);
}

// RVA 0xBE4B4; ?ForceCallFailure@LRPC_FAST_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_FAST_CCALL_ForceCallFailure(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE4B4U)));
    target(self);
}

// RVA 0xBE5F0; ?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE5F0U)));
    target(self, p0);
}

// RVA 0xBE610; ?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE610U)));
    target(self, p0);
}

// RVA 0xBE754; ?FreePipeChunk@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE754U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xBE7C8; ?FreeSendContextFromReceive@LRPC_BASE_CCALL@@IEAAXPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeSendContextFromReceive(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE7C8U)));
    target(self, p0);
}

// RVA 0xBE810; ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE810U)));
    return target(self, p0, p1);
}

// RVA 0xBE810; ?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE810U)));
    return target(self, p0, p1);
}

// RVA 0xBE870; ?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE870U)));
    return target(self, p0, p1);
}

// RVA 0xBE8F4; ?HandlePipeAck@LRPC_BASE_CCALL@@QEAAXPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeAck(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE8F4U)));
    target(self, p0, p1, p2);
}

// RVA 0xBEB6C; ?HandlePipeChunk@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeChunk(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEB6CU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBEE88; ?HandlePipeFault@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeFault(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEE88U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBEFAC; ?HandlePipePull@LRPC_BASE_CCALL@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipePull(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEFACU)));
    target(self, p0, p1, p2);
}

// RVA 0xBF2E4; ?InitializeInPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeInPipeRequestAndAttributes(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4, std::int32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF2E4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBF510; ?InitializeOutPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_InitializeOutPipeRequestAndAttributes(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF510U)));
    target(self, p0, p1);
}

// RVA 0xBF5B8; ?IsInterfaceNegotiated@LRPC_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_IsInterfaceNegotiated(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF5B8U)));
    return target(self, p0);
}

// RVA 0xBF68C; ?KillPipe@LRPC_BASE_CCALL@@QEAAXJH@Z; PDB internal.
inline void LRPC_BASE_CCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF68CU)));
    target(self, p0, p1);
}

// RVA 0xBFB10; ?LrpcSyncCancelCallback@@YAXPEAXE@Z; PDB internal.
inline void global_LrpcSyncCancelCallback(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB10U)));
    target(p0, p1);
}

// RVA 0xBFB1C; ?ProcessDeferredNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_ProcessDeferredNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB1CU)));
    target(self);
}

// RVA 0xBFC20; ?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFC20U)));
    return target(self, p0, p1);
}

// RVA 0xBFE40; ?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFE40U)));
    return target(self, p0, p1);
}

// RVA 0xBFF24; ?RecordSuccessfulPipeSend@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFF24U)));
    target(self, p0);
}

// RVA 0xC0030; ?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0030U)));
    return target(self, p0);
}

// RVA 0xC0120; ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0120U)));
    return target(self, p0);
}

// RVA 0xC0120; ?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0120U)));
    return target(self, p0);
}

// RVA 0xC0120; ?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0120U)));
    return target(self, p0);
}

// RVA 0xC0180; ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0180U)));
    return target(self, p0);
}

// RVA 0xC01E0; ?SendReceive@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC01E0U)));
    return target(self, p0);
}

// RVA 0xC0220; ?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0220U)));
    return target(self, p0);
}

// RVA 0xC0350; ?SyncCancelCallback@LRPC_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_CCALL_SyncCancelCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0350U)));
    target(self);
}

// RVA 0xC06E0; ?FwRtBindToFwMan@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtBindToFwMan(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC06E0U)));
    return target(p0);
}

// RVA 0xC0730; ?FwRtDisableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtDisableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0730U)));
    target(p0);
}

// RVA 0xC08F0; ?FwRtEnableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtEnableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC08F0U)));
    target(p0);
}

// RVA 0xC0910; ?FwRtEpAdd@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAdd(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0910U)));
    target(p0);
}

// RVA 0xC0930; ?FwRtEpAddOn@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAddOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0930U)));
    target(p0);
}

// RVA 0xC0950; ?FwRtEpDelete@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpDelete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0950U)));
    target(p0);
}

// RVA 0xC0970; ?FwRtRegisterAllInterfaces@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtRegisterAllInterfaces() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0970U)));
    return target();
}

// RVA 0xC09C0; ?FwRtSyncEpAddAddresses@@YAXXZ; PDB internal.
inline void global_FwRtSyncEpAddAddresses() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC09C0U)));
    target();
}

// RVA 0xC09E0; ?FwRtSyncInterfaceFiltering@@YAXXZ; PDB internal.
inline void global_FwRtSyncInterfaceFiltering() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC09E0U)));
    target();
}

// RVA 0xC0A00; ?FwRtUmFilteringForInterfaceOn@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtUmFilteringForInterfaceOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0A00U)));
    target(p0);
}

// RVA 0xC0A20; ?FwRtUpdateIfDictCopy@@YAXXZ; PDB internal.
inline void global_FwRtUpdateIfDictCopy() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0A20U)));
    target();
}

// RVA 0xC0AEC; ?UnLockIfDictIfNecessary@@YAXXZ; PDB internal.
inline void global_UnLockIfDictIfNecessary() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0AECU)));
    target();
}

// RVA 0xC0B20; ?UpdateIfDictCopy@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UpdateIfDictCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0B20U)));
    return target(self, p0);
}

// RVA 0xC0BBC; ?ObjectInqType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectInqType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0BBCU)));
    return target(p0, p1);
}

// RVA 0xC0C88; ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ba922ccafa68bdb5(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0C88U)));
    target(self);
}

// RVA 0xC0DC4; ?AcquireCredentialsForClient@SECURITY_CREDENTIALS@@QEAAJPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_AcquireCredentialsForClient(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0DC4U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC0FC4; ?CompleteSecurityToken@SECURITY_CONTEXT@@QEAAJPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CompleteSecurityToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0FC4U)));
    return target(self, p0);
}

// RVA 0xC1194; ?GetAccessToken@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetAccessToken(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1194U)));
    return target(self, p0, p1);
}

// RVA 0xC1388; ?GetWireIdForSnego@SECURITY_CONTEXT@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetWireIdForSnego(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1388U)));
    return target(self, p0);
}

// RVA 0xC1504; ?InitializeFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAGKPEAU_SecBufferDesc@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeFirstTime(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1504U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC1970; ?InitializeThirdLeg@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@KPEAU_SecBufferDesc@@1@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeThirdLeg(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1970U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xC1DBC; ?InqMarshalledTargetInfo@SECURITY_CONTEXT@@QEAAJPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqMarshalledTargetInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1DBCU)));
    return target(self, p0, p1);
}

// RVA 0xC1E9C; ?VerifyCertificate@SECURITY_CONTEXT@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyCertificate(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1E9CU)));
    return target(self);
}

// RVA 0xC1FA8; ?Remove@SID_CACHE@@QEAAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Remove(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1FA8U)));
    return target(self, p0);
}

// RVA 0xC20C8; ?LoadHttpExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC20C8U)));
    return target();
}

// RVA 0xC2124; ?LoadHttpTransportInterface@@YAJPEAPEBURPC_CONNECTION_TRANSPORT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpTransportInterface(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2124U)));
    return target(p0);
}

// RVA 0xC2160; ?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2160U)));
    return target(self, p0, p1);
}

// RVA 0xC2210; ?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2210U)));
    return target(self);
}

// RVA 0xC2260; ?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void SVR_BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2260U)));
    target(self, p0);
}

// RVA 0xC22B0; ?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC22B0U)));
    return target(self, p0, p1);
}

// RVA 0xC2310; ?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2310U)));
    return target(self, p0);
}

// RVA 0xC2360; ?InsureRealBindingHandle@SVR_BINDING_HANDLE@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InsureRealBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2360U)));
    return target(self);
}

// RVA 0xC23D0; ?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC23D0U)));
    return target(self, p0);
}

// RVA 0xC2420; ?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2420U)));
    return target(self, p0);
}

// RVA 0xC2480; ?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2480U)));
    return target(self, p0);
}

// RVA 0xC24CC; ?ToStaticStringBinding@SVR_BINDING_HANDLE@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStaticStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC24CCU)));
    return target(self, p0);
}

// RVA 0xC25F0; ?EnableAuditPrivilege@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableAuditPrivilege(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC25F0U)));
    return target(p0);
}

// RVA 0xC2700; ?IsAuditPrivilegeEnabled@@YAHHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditPrivilegeEnabled(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2700U)));
    return target(p0, p1);
}

// RVA 0xC285C; ?PrepareForAuditEvent@@YAHHPEAW4_AuditEventPrepareActions@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareForAuditEvent(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC285CU)));
    return target(p0, p1);
}

// RVA 0xC29BC; ?RpcpGenerateInboundRpcCallAudit@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXH@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC29BCU)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xC2C00; ?RpcpGenerateIntegrityViolationAudit@@YAXPEAG0JH@Z; PDB internal.
inline void global_RpcpGenerateIntegrityViolationAudit(void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2C00U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC2F00; ?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2F00U)));
    return target(self);
}

// RVA 0xC2F40; ?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2F40U)));
    return target(self);
}

// RVA 0xC3154; ?EnableCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_EnableCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3154U)));
    return target(self);
}

// RVA 0xC31C0; ?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC31C0U)));
    return target(self, p0, p1);
}

// RVA 0xC31F0; ?LrpcRetryEpResolve@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryEpResolve(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC31F0U)));
    target(p0);
}

// RVA 0xC3260; ?LrpcRetryEpResolveFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryEpResolveFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3260U)));
    return target(p0, p1, p2);
}

// RVA 0xC3300; ?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3300U)));
    target(self, p0);
}

// RVA 0xC3320; ?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3320U)));
    target(self, p0);
}

// RVA 0xC3340; ?SafeFreeNormalizedIo@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_SafeFreeNormalizedIo(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3340U)));
    target(self);
}

// RVA 0xC3598; ?CancelAndWaitToDisappear@CLIENT_IO_PROVIDER@@IEAAXPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_CancelAndWaitToDisappear(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3598U)));
    target(self, p0, p1);
}

// RVA 0xC362C; ?IsClientIoInList@CLIENT_IO_PROVIDER@@IEAAHPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_IsClientIoInList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC362CU)));
    return target(self, p0);
}

// RVA 0xC365C; ?UnregisterWithHandleLastIo@CLIENT_IO_PROVIDER@@QEAAHPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_UnregisterWithHandleLastIo(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC365CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC3850; ?GetMachineAccountSidWorker@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_GetMachineAccountSidWorker(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3850U)));
    target(p0);
}

// RVA 0xC38E8; ?IterateAndVerify@LPC_NORMALIZED_SID@@QEAAJPEAV1@PEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_IterateAndVerify(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC38E8U)));
    return target(self, p0, p1);
}

// RVA 0xC39B0; ?LockUnlockMachineAccountParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockMachineAccountParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC39B0U)));
    target(p0, p1);
}

// RVA 0xC3A60; ?LrpcCompleteVerify@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcCompleteVerify(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3A60U)));
    target(p0);
}

// RVA 0xC3B44; ?LrpcPrepareMachineAccountSid@@YAJHPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcPrepareMachineAccountSid(std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3B44U)));
    return target(p0, p1, p2);
}

// RVA 0xC3E40; ?LrpcpMachineAccountProviderInit@@YAKPEAT_RTL_RUN_ONCE@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_LrpcpMachineAccountProviderInit(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3E40U)));
    return target(p0, p1, p2);
}

// RVA 0xC3EF0; ?MachineAccountRetryFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MachineAccountRetryFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3EF0U)));
    return target(p0, p1, p2);
}

// RVA 0xC3F74; ?PrepareIterationInternal@LPC_NORMALIZED_SID@@AEAAJPEAV1@PEAVLRPC_CASSOCIATION@@HPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_PrepareIterationInternal(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3F74U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC4050; ?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4050U)));
    target(self, p0);
}

// RVA 0xC40B0; ?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_FAST_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC40B0U)));
    target(self, p0);
}

// RVA 0xC428C; ?FindAndAddRefContextHandle@@YAPEAVServerContextHandle@@PEAVContextCollection@@PEAVWIRE_CONTEXT@@PEAXPEAH@Z; PDB internal.
[[nodiscard]] inline void* global_FindAndAddRefContextHandle(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC428CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xC43D8; ?GetContextCollection@@YAPEAVContextCollection@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GetContextCollection(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC43D8U)));
    return target(p0);
}

// RVA 0xC4418; ?NDRSContextEmergencyCleanup@@YAXPEAXPEAU_NDR_SCONTEXT@@P6AX0@Z0H@Z; PDB internal.
inline void global_NDRSContextEmergencyCleanup(void* p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4418U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xC482C; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_195a20b003b6b8fb(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC482CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC4AF0; ?NdrContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4AF0U)));
    target(p0, p1, p2);
}

// RVA 0xC4BE0; ?NdrpEmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4BE0U)));
    target(p0, p1, p2);
}

// RVA 0xC4D90; ?NdrpEmbeddedRepeatPointerFree@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4D90U)));
    return target(p0, p1, p2);
}

// RVA 0xC4FB0; ?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Print(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4FB0U)));
    target(self);
}

// RVA 0xC51EC; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_2147b9b75482b5d1(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC51ECU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC53A0; ?NdrpPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_NdrpPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC53A0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC5580; ?NdrpSimpleTypeInvalidMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeInvalidMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5580U)));
    target(p0, p1);
}

// RVA 0xC5B94; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_180cb70d44ae65c5(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5B94U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC5D40; ?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5D40U)));
    target(self, p0);
}

// RVA 0xC5D60; ?NdrpConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5D60U)));
    target(p0, p1, p2);
}

// RVA 0xC5EA0; ?NdrpEmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5EA0U)));
    target(p0, p1, p2);
}

// RVA 0xC60FC; ?NdrpEmbeddedRepeatPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC60FCU)));
    target(p0, p1, p2);
}

// RVA 0xC6360; ?NdrpUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6360U)));
    target(p0, p1, p2);
}

// RVA 0xC6418; ?ULongMult@@YAJKKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ULongMult(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6418U)));
    return target(p0, p1, p2);
}

// RVA 0xC69C0; ?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC69C0U)));
    target(self, p0);
}

// RVA 0xC6FA0; ?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6FA0U)));
    target(self, p0);
}

// RVA 0xC6FBC; ?NdrpEnquePointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpEnquePointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6FBCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xC7290; ?NdrpUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalUnmarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7290U)));
    target(p0, p1, p2);
}

// RVA 0xC7348; ?NdrpXmitOrRepAsPtrUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpXmitOrRepAsPtrUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7348U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xC8F0C; ?NdrpCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8F0CU)));
    target(p0);
}

// RVA 0xC8FB4; ?NdrpDataBufferInit@@YAXPEAU_MIDL_ES_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpDataBufferInit(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8FB4U)));
    target(p0, p1);
}

// RVA 0xC8FF0; ?NdrpProcHeaderMarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8FF0U)));
    target(p0);
}

// RVA 0xC90DC; ?NdrpProcHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC90DCU)));
    target(p0);
}

// RVA 0xC9244; ?NdrpProcHeaderUnmarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9244U)));
    target(p0);
}

// RVA 0xCA0CC; ?MakeSureWeHaveNonPipeArgs@@YAXPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_MakeSureWeHaveNonPipeArgs(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA0CCU)));
    target(p0, p1);
}

// RVA 0xCA158; ?NdrpCheckPossibleIncorrectWireFormat@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEPEAW4UDTAlignmentWorkaroundAction@@@Z; PDB internal.
inline void global_NdrpCheckPossibleIncorrectWireFormat(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA158U)));
    target(p0, p1, p2);
}

// RVA 0xCA1C8; ?NdrpGetDisableClientHardeningAndLog@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpGetDisableClientHardeningAndLog() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA1C8U)));
    return target();
}

// RVA 0xCA220; ?NdrpLogIIDMisMatchEvent@@YAXPEFAU_GUID@@PEAU1@@Z; PDB internal.
inline void global_NdrpLogIIDMisMatchEvent(const void* p0, void* p1) {
    using Fn = void (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA220U)));
    target(p0, p1);
}

// RVA 0xCA33C; ?NdrpLogMCCPEvent@@YAXXZ; PDB internal.
inline void global_NdrpLogMCCPEvent() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA33CU)));
    target();
}

// RVA 0xCA918; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_6f0ae0ce6e728599(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA918U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCAAC0; ?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAAC0U)));
    target(self, p0);
}

// RVA 0xCAD30; ?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAD30U)));
    target(self, p0);
}

// RVA 0xCAD80; ?NdrSystemHandleMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAD80U)));
    return target(p0, p1);
}

// RVA 0xCADD0; ?NdrUDTSimpleTypeMemsize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrUDTSimpleTypeMemsize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCADD0U)));
    return target(p0, p1);
}

// RVA 0xCAE60; ?NdrpConformantVaryingArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAE60U)));
    return target(p0, p1);
}

// RVA 0xCAFD0; ?NdrpEmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAFD0U)));
    target(p0, p1);
}

// RVA 0xCB300; ?NdrpEmbeddedRepeatPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB300U)));
    target(p0, p1);
}

// RVA 0xCB630; ?NdrpPointerMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB630U)));
    return target(p0, p1, p2);
}

// RVA 0xCBFC0; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_04f2c75c2090d51a(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBFC0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC158; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__15686ca7946e9323(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC158U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC2D0; ?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_CONVERT_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC2D0U)));
    target(self, p0);
}

// RVA 0xCC310; ?NdrByteCountPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrByteCountPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC310U)));
    target(p0, p1, p2);
}

// RVA 0xCC350; ?NdrComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC350U)));
    target(p0, p1, p2);
}

// RVA 0xCC3F0; ?NdrComplexStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC3F0U)));
    target(p0, p1, p2);
}

// RVA 0xCC660; ?NdrConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC660U)));
    target(p0, p1, p2);
}

// RVA 0xCC6D0; ?NdrConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC6D0U)));
    target(p0, p1, p2);
}

// RVA 0xCC740; ?NdrConformantStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC740U)));
    target(p0, p1, p2);
}

// RVA 0xCC8F0; ?NdrConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC8F0U)));
    target(p0, p1, p2);
}

// RVA 0xCC960; ?NdrContextHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrContextHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC960U)));
    target(p0, p1, p2);
}

// RVA 0xCC9A0; ?NdrEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC9A0U)));
    target(p0, p1, p2);
}

// RVA 0xCC9C0; ?NdrFixedArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrFixedArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC9C0U)));
    target(p0, p1, p2);
}

// RVA 0xCCA80; ?NdrInterfacePointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrInterfacePointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCA80U)));
    target(p0, p1, p2);
}

// RVA 0xCCB50; ?NdrNonConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCB50U)));
    target(p0, p1, p2);
}

// RVA 0xCCD30; ?NdrNonEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCD30U)));
    target(p0, p1, p2);
}

// RVA 0xCCD60; ?NdrPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCD60U)));
    target(p0, p1, p2);
}

// RVA 0xCCE00; ?NdrSimpleStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSimpleStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCE00U)));
    target(p0, p1, p2);
}

// RVA 0xCCE88; ?NdrSimpleTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@E@Z; PDB internal.
inline void global_NdrSimpleTypeConvert(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCE88U)));
    target(p0, p1);
}

// RVA 0xCD1D0; ?NdrSupplementConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSupplementConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD1D0U)));
    target(p0, p1, p2);
}

// RVA 0xCD220; ?NdrUDTSimpeTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUDTSimpeTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD220U)));
    target(p0, p1, p2);
}

// RVA 0xCD270; ?NdrUserMarshalConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUserMarshalConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD270U)));
    target(p0, p1, p2);
}

// RVA 0xCD380; ?NdrVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD380U)));
    target(p0, p1, p2);
}

// RVA 0xCD480; ?NdrXmitOrRepAsConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrXmitOrRepAsConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD480U)));
    target(p0, p1, p2);
}

// RVA 0xCD4D8; ?NdrpArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEJE@Z; PDB internal.
inline void global_NdrpArrayConvert(void* p0, const void* p1, std::int32_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD4D8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCD770; ?NdrpComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD770U)));
    target(p0, p1, p2);
}

// RVA 0xCD9B0; ?NdrpConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD9B0U)));
    target(p0, p1, p2);
}

// RVA 0xCDA70; ?NdrpConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDA70U)));
    target(p0, p1, p2);
}

// RVA 0xCDB54; ?NdrpEmbeddedPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerConvert(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDB54U)));
    target(p0, p1);
}

// RVA 0xCDC3C; ?NdrpEmbeddedRepeatPointerConvert@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerConvert(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDC3CU)));
    return target(p0, p1);
}

// RVA 0xCDD40; ?NdrpPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvert(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDD40U)));
    target(p0, p1, p2);
}

// RVA 0xCDD70; ?NdrpPointerConvertInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvertInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDD70U)));
    target(p0, p1, p2);
}

// RVA 0xCDE30; ?NdrpRangeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpRangeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE30U)));
    target(p0, p1, p2);
}

// RVA 0xCDE5C; ?NdrpStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE1E@Z; PDB internal.
inline void global_NdrpStructConvert(void* p0, const void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE5CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xCE0A0; ?NdrpSystemHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpSystemHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE0A0U)));
    target(p0, p1, p2);
}

// RVA 0xCE0D8; ?NdrpUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEEE@Z; PDB internal.
inline void global_NdrpUnionConvert(void* p0, const void* p1, std::uint8_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE0D8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCE580; ?NdrpDisableClientHarden@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpDisableClientHarden() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE580U)));
    return target();
}

// RVA 0xCE674; ?NdrpUserMemoryValidate@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpUserMemoryValidate(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE674U)));
    target(p0, p1, p2);
}

// RVA 0xCE924; ?NdrShallowCopyInterpreterInfo@@YAJKPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrShallowCopyInterpreterInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE924U)));
    return target(p0, p1, p2);
}

// RVA 0xCED48; ?GetAllocContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetAllocContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCED48U)));
    return target();
}

// RVA 0xCEDD8; ?GetCreateAllocationContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetCreateAllocationContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEDD8U)));
    return target();
}

// RVA 0xCF190; ?SetAllocContext@@YAXPEAU_ALLOCATION_CONTEXT@@@Z; PDB internal.
inline void global_SetAllocContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF190U)));
    target(p0);
}

// RVA 0xCF8D0; ?NdrpArrayElements@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayElements(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF8D0U)));
    return target(p0, p1, p2);
}

// RVA 0xCF99C; ?NdrpSkipPointerLayout@@YAPEBEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpSkipPointerLayout(const void* p0) {
    using Fn = const void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF99CU)));
    return target(p0);
}

// RVA 0xCF9F0; ?NdrpStringStructLen@@YAJPEAEJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpStringStructLen(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF9F0U)));
    return target(p0, p1);
}

// RVA 0xCFA80; ?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFA80U)));
    target(self, p0);
}

// RVA 0xCFAC0; ?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFAC0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCFB70; ?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFB70U)));
    target(self, p0, p1);
}

// RVA 0xCFC20; ?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER32_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFC20U)));
    return target(self);
}

// RVA 0xCFC80; ?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFC80U)));
    return target(self);
}

// RVA 0xCFCB0; ?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCB0U)));
    return target(self);
}

// RVA 0xCFCB0; ?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCB0U)));
    return target(self);
}

// RVA 0xCFCD0; ?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCD0U)));
    target(self, p0);
}

// RVA 0xCFD90; ?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFD90U)));
    target(self, p0, p1);
}

// RVA 0xCFDE0; ?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFDE0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCFE70; ?NdrAsyncPipeAlloc@@YAJPEADKPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFE70U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCFEC0; ?NdrAsyncPipePull@@YAJPEADPEAXKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFEC0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCFF70; ?NdrAsyncPipePush@@YAJPEADPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF70U)));
    return target(p0, p1, p2);
}

// RVA 0xCFFDC; ?NdrGetPartialBuffer@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrGetPartialBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFFDCU)));
    target(p0);
}

// RVA 0xD00A0; ?NdrGetPipeBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@KPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NdrGetPipeBuffer(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD00A0U)));
    return target(p0, p1, p2);
}

// RVA 0xD00C0; ?NdrIsAppDoneWithPipes@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrIsAppDoneWithPipes(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD00C0U)));
    target(p0);
}

// RVA 0xD0118; ?NdrMarkNextActivePipe@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrMarkNextActivePipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0118U)));
    target(p0);
}

// RVA 0xD02EC; ?NdrPartialReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_NdrPartialReceive(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD02ECU)));
    target(p0, p1, p2);
}

// RVA 0xD036C; ?NdrPartialSend@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrPartialSend(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD036CU)));
    target(p0, p1);
}

// RVA 0xD0410; ?NdrPipeAlloc@@YAXPEADKPEAPEAXPEAK@Z; PDB internal.
inline void global_NdrPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0410U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD0570; ?NdrPipePull@@YAXPEADPEAXKPEAK@Z; PDB internal.
inline void global_NdrPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0570U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD06B0; ?NdrPipePush@@YAXPEADPEAXK@Z; PDB internal.
inline void global_NdrPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD06B0U)));
    target(p0, p1, p2);
}

// RVA 0xD092C; ?NdrPipeSendReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrPipeSendReceive(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD092CU)));
    target(p0, p1);
}

// RVA 0xD0A80; ?NdrPipesInitialize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAVNDR_PIPE_HELPER@@PEAU_NDR_ALLOCA_CONTEXT@@@Z; PDB internal.
inline void global_NdrPipesInitialize(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0A80U)));
    target(p0, p1, p2);
}

// RVA 0xD0F78; ?NdrReadPipeElements@@YAHPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrReadPipeElements(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0F78U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD11C0; ?NdrpAsyncHandlePipeError@@YAXPEAXJ@Z; PDB internal.
inline void global_NdrpAsyncHandlePipeError(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD11C0U)));
    target(p0, p1);
}

// RVA 0xD12C8; ?NdrpPipeElementBufferSize@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpPipeElementBufferSize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD12C8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD1370; ?NdrpPipeElementConvertAndUnmarshal@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpPipeElementConvertAndUnmarshal(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1370U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD1484; ?NdrpPipesInitialize32@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize32(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1484U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD1558; ?NdrpPullPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPullPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1558U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xD1740; ?NdrpPushPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPushPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1740U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD1AEC; ?NdrpReadPipeElementsFromBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpReadPipeElementsFromBuffer(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1AECU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD1F68; ?NdrpVerifyPipe@@YAXPEAX@Z; PDB internal.
inline void global_NdrpVerifyPipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1F68U)));
    target(p0);
}

// RVA 0xD1FF8; ?ResetToDispatchBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_ResetToDispatchBuffer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1FF8U)));
    target(p0, p1);
}

// RVA 0xD2020; ?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2020U)));
    return target(self, p0, p1);
}

// RVA 0xD20C0; ?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD20C0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD2148; ?NdrpEmbeddedPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2148U)));
    return target(p0, p1, p2);
}

// RVA 0xD23F4; ?NdrpEmbeddedRepeatPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD23F4U)));
    return target(p0, p1, p2);
}

// RVA 0xD26E8; ?NdrOiMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrOiMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD26E8U)));
    return target(p0, p1, p2);
}

// RVA 0xD2740; ?NdrOiSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrOiSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2740U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2790; ?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2790U)));
    return target(self);
}

// RVA 0xD27C0; ?InternalAllocate@NONOICF_POINTER_QUEUE_STATE@@AEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_InternalAllocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD27C0U)));
    return target(self);
}

// RVA 0xD2830; ?NdrConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2830U)));
    target(p0, p1, p2);
}

// RVA 0xD28C0; ?NdrConformantVaryingStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD28C0U)));
    target(p0, p1, p2);
}

// RVA 0xD2980; ?NdrSimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2980U)));
    target(p0, p1, p2);
}

// RVA 0xD29F0; ?NdrSupplementComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD29F0U)));
    target(p0, p1, p2);
}

// RVA 0xD2A3C; ?NdrpEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2A3CU)));
    target(p0, p1, p2);
}

// RVA 0xD2AD4; ?NdrpEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2AD4U)));
    target(p0);
}

// RVA 0xD2B04; ?NdrpEmbeddedPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2B04U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2C40; ?NdrpEmbeddedRepeatPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2C40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2DA4; ?cvt_vax_f_to_ieee_single@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_f_to_ieee_single(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2DA4U)));
    target(p0, p1, p2);
}

// RVA 0xD3000; ?cvt_ibm_d_to_ieee_double@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_d_to_ieee_double(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3000U)));
    target(p0);
}

// RVA 0xD30E0; ?cvt_ibm_f_to_ieee_single@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_f_to_ieee_single(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD30E0U)));
    target(p0);
}

// RVA 0xD316C; ?cvt_vax_g_to_ieee_double@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_g_to_ieee_double(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD316CU)));
    target(p0, p1, p2);
}

// RVA 0xD3480; ?BASE_CONNECTION__Initialize@@YAXPEAVBASE_CONNECTION@@@Z; PDB internal.
inline void global_BASE_CONNECTION__Initialize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3480U)));
    target(p0);
}

// RVA 0xD34D0; ?BASE_CONNECTION__ProcessRead@@YAJPEAVBASE_CONNECTION@@KPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BASE_CONNECTION__ProcessRead(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD34D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD34E0; ?I_RpcInitHttpImports@@YAXPEAU_RUNTIME_IMPORT_TABLE@@@Z; PE export.
inline void global_I_RpcInitHttpImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD34E0U)));
    target(p0);
}

// RVA 0xD3A40; ?InitRpcTLS@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitRpcTLS() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3A40U)));
    return target();
}

// RVA 0xD3AA0; ?InitializeIfNecessaryExp@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeIfNecessaryExp() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3AA0U)));
    return target();
}

// RVA 0xD3AD0; ?NMP_CONNECTION__Abort@@YAJPEAVNMP_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3AD0U)));
    return target(p0);
}

// RVA 0xD3AE0; ?RpcpClearThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpClearThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3AE0U)));
    target();
}

// RVA 0xD3B00; ?RpcpErrorAddRecord_LPWSTR_ULONG@@YAXKKGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_LPWSTR_ULONG(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B00U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD3B10; ?RpcpSetThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpSetThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B10U)));
    target();
}

// RVA 0xD3B30; ?RpcpTestThreadHoldsParentLock@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpTestThreadHoldsParentLock() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B30U)));
    return target();
}

// RVA 0xD3B60; ?SAN_CONNECTION__SANReceive@@YAJPEAVSAN_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANReceive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B60U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD3B70; ?SAN_CONNECTION__SANSend@@YAJPEAVSAN_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANSend(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B70U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD3B80; ?TransConnectionReallocPacket@@YAJPEAXPEAPEAEII@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransConnectionReallocPacket(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B80U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD3B90; ?TransportProtocol__AddObjectToProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3B90U)));
    target(p0);
}

// RVA 0xD3BA0; ?TransportProtocol__RemoveObjectFromProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3BA0U)));
    target(p0);
}

// RVA 0xD3C20; ?WS_CONNECTION__Abort@@YAJPEAVWS_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3C20U)));
    return target(p0);
}

// RVA 0xD3C30; ?WS_CONNECTION__Receive@@YAJPEAVWS_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Receive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3C30U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD3C60; ?WS_CONNECTION__Send@@YAJPEAVWS_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Send(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3C60U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD3C90; ?HVSOCKET_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_HVSOCKET_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3C90U)));
    return target(p0);
}

// RVA 0xD3CD0; ?HVSOCKET_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3CD0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0xD3E20; ?HVSOCKET_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3E20U)));
    return target(p0, p1);
}

// RVA 0xD3E34; ?HVSOCKET_ResolveVmId@@YAJPEAGPEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveVmId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3E34U)));
    return target(p0, p1);
}

// RVA 0xD400C; ?Lock@KASettings@@QEAAXXZ; PDB internal.
inline void KASettings_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD400CU)));
    target(self);
}

// RVA 0xD4060; ?Receive@WS_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4060U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD4090; ?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4090U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD40B0; ?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD40B0U)));
    return target(self, p0, p1);
}

// RVA 0xD41B0; ?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD41B0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD41C0; ?TCPOrHTTP_Open@@YAJPEAVWS_CONNECTION@@PEAGGIIIPEAVTCPResolverHint@@HKHP6AJ11K@Z@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCPOrHTTP_Open(void* p0, void* p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, std::int32_t p7, std::uint32_t p8, std::int32_t p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD41C0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0xD4780; ?TCP_CompareResolverHint@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_CompareResolverHint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4780U)));
    return target(p0, p1);
}

// RVA 0xD47D0; ?TCP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD47D0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0xD4890; ?TCP_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4890U)));
    return target(p0, p1);
}

// RVA 0xD48B0; ?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD48B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xD48E0; ?WS_CheckForShutdowns@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CheckForShutdowns(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD48E0U)));
    return target(p0);
}

// RVA 0xD4DC0; ?WS_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4DC0U)));
    target(p0);
}

// RVA 0xD4E60; ?WS_ConvertClientAddress@@YAJPEBUsockaddr@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ConvertClientAddress(const void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4E60U)));
    return target(p0, p1, p2);
}

// RVA 0xD4FD4; ?WS_DeactivateAddress@@YAXPEAUWS_ADDRESS@@@Z; PDB internal.
inline void global_WS_DeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4FD4U)));
    target(p0);
}

// RVA 0xD5130; ?WS_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5130U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD5140; ?WS_Initialize_Internal@@YAJPEAVWS_CLIENT_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize_Internal(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5140U)));
    return target(p0);
}

// RVA 0xD51C0; ?WS_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_WS_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD51C0U)));
    return target(p0);
}

// RVA 0xD51E0; ?WS_Open@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Open(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD51E0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xD5218; ?WS_OpenEx@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_OpenEx(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5218U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xD5B10; ?WS_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5B10U)));
    return target(p0);
}

// RVA 0xD5C68; ?WS_ReactivateAddress@@YAJPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ReactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5C68U)));
    return target(p0);
}

// RVA 0xD5D30; ?WS_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5D30U)));
    target(p0);
}

// RVA 0xD5DB0; ?WS_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5DB0U)));
    target(p0);
}

// RVA 0xD5F40; ?WS_ServerCompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerCompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5F40U)));
    target(p0);
}

// RVA 0xD60A0; ?WS_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD60A0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD6490; ?WS_TurnOnOffKeepAlivesWorker@@YAJPEAXHHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_TurnOnOffKeepAlivesWorker(void* p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6490U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xD6500; ?CO_RecvInlineCompletion@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_RecvInlineCompletion(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6500U)));
    target(p0, p1);
}

// RVA 0xD6530; ?ReleasePartialReceiveReserveIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveReserveIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6530U)));
    target(self);
}

// RVA 0xD6560; ?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6560U)));
    target(self);
}

// RVA 0xD65C0; ?NMP_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD65C0U)));
    target(p0);
}

// RVA 0xD6600; ?NMP_CompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6600U)));
    target(p0);
}

// RVA 0xD67E0; ?NMP_ConnectionQueryClientTransportSecId@@YAJPEAXPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientTransportSecId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD67E0U)));
    return target(p0, p1);
}

// RVA 0xD6810; ?NMP_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6810U)));
    return target(p0);
}

// RVA 0xD6920; ?NMP_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6920U)));
    target(p0);
}

// RVA 0xD6940; ?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6940U)));
    target(self);
}

// RVA 0xD6990; ?ConvertAndSaveHelper@@YAHPEAUVER_INDICES_SETTINGS@@PEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertAndSaveHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6990U)));
    return target(p0, p1);
}

// RVA 0xD6ABC; ?GetIpAddrTableHelper@@YAKPEAPEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetIpAddrTableHelper(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6ABCU)));
    return target(p0);
}

// RVA 0xD6BC8; ?DoesAddressSocketHaveAddress@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_DoesAddressSocketHaveAddress(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6BC8U)));
    return target(self, p0);
}

// RVA 0xD6CAC; ?InitNewAddresses@TransportProtocol@@QEAAXH@Z; PDB internal.
inline void TransportProtocol_InitNewAddresses(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6CACU)));
    target(self, p0);
}

// RVA 0xD6DE8; ?RestartProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_RestartProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6DE8U)));
    target(self, p0);
}

// RVA 0xD6E84; ?SetStateToLoadedAndMonitorProtocolIfNecessary@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_SetStateToLoadedAndMonitorProtocolIfNecessary(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6E84U)));
    target(self, p0);
}

// RVA 0xD6EC0; ?UnloadProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_UnloadProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6EC0U)));
    target(self, p0);
}

// RVA 0xD6FA8; ?FixupFloorForMac@@YAJPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixupFloorForMac(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6FA8U)));
    return target(p0, p1);
}

// RVA 0xD72C0; ?Ndr64MesTypeEncode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBEPEBX@Z; PDB internal.
inline void global_Ndr64MesTypeEncode(void* p0, const void* p1, const void* p2, const void* p3, const void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD72C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD74C0; ?Ndr64MesTypeFree@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeFree(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD74C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD7640; ?Ndr64pCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7640U)));
    target(p0);
}

// RVA 0xD7DE0; ?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7DE0U)));
    target(self, p0);
}

// RVA 0xD7E20; ?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7E20U)));
    target(self, p0);
}

// RVA 0xD7E50; ?Ndr64ContextHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7E50U)));
    target(p0, p1);
}

// RVA 0xD7ED0; ?Ndr64EmbeddedXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7ED0U)));
    target(p0, p1);
}

// RVA 0xD7EE0; ?Ndr64SupplementMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SupplementMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7EE0U)));
    target(p0, p1);
}

// RVA 0xD7F30; ?Ndr64TopLevelPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7F30U)));
    target(p0, p1);
}

// RVA 0xD7FA0; ?Ndr64TopLevelUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7FA0U)));
    target(p0, p1);
}

// RVA 0xD7FB0; ?Ndr64TopLevelXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7FB0U)));
    target(p0, p1);
}

// RVA 0xD7FC0; ?Ndr64XmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7FC0U)));
    target(p0, p1, p2);
}

// RVA 0xD8024; ?Ndr64pEnquePointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8024U)));
    target(p0, p1, p2);
}

// RVA 0xD81B0; ?Ndr64SupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD81B0U)));
    target(p0, p1, p2);
}

// RVA 0xD8200; ?Ndr64XmitOrRepAsFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8200U)));
    target(p0, p1, p2);
}

// RVA 0xD8250; ?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8250U)));
    target(self, p0);
}

// RVA 0xD8290; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8290U)));
    target(self, p0);
}

// RVA 0xD82B0; ?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD82B0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD8350; ?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER64_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8350U)));
    return target(self);
}

// RVA 0xD83B0; ?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD83B0U)));
    return target(self);
}

// RVA 0xD83E0; ?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD83E0U)));
    target(self, p0);
}

// RVA 0xD8460; ?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8460U)));
    target(self, p0, p1);
}

// RVA 0xD84B0; ?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD84B0U)));
    target(self, p0, p1);
}

// RVA 0xD8500; ?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8500U)));
    target(self, p0, p1, p2);
}

// RVA 0xD857C; ?NdrpPipesInitialize64@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize64(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD857CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD8650; ?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8650U)));
    return target(self, p0, p1);
}

// RVA 0xD86B0; ?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD86B0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD8730; ?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8730U)));
    return target(self, p0, p1);
}

// RVA 0xD87AC; ?Ndr64pIsStructStringTerminator@@YAHPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pIsStructStringTerminator(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87ACU)));
    return target(p0, p1);
}

// RVA 0xD87D0; ?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87D0U)));
    target(self, p0);
}

// RVA 0xD87F0; ?Ndr64ContextHandleSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87F0U)));
    target(p0, p1, p2);
}

// RVA 0xD8840; ?Ndr64EmbeddedXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8840U)));
    target(p0, p1, p2);
}

// RVA 0xD8850; ?Ndr64SupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8850U)));
    target(p0, p1, p2);
}

// RVA 0xD88A0; ?Ndr64TopLevelXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD88A0U)));
    target(p0, p1, p2);
}

// RVA 0xD88B0; ?Ndr64XmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD88B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD89D0; ?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD89D0U)));
    target(self, p0);
}

// RVA 0xD89F0; ?Ndr64EmbeddedXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD89F0U)));
    target(p0, p1, p2);
}

// RVA 0xD8A00; ?Ndr64TopLevelXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8A00U)));
    target(p0, p1, p2);
}

// RVA 0xD8A10; ?Ndr64XmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8A10U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD8AE0; ?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8AE0U)));
    target(self, p0);
}

// RVA 0xD8B00; ?Ndr64EmbeddedXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8B00U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD8B20; ?Ndr64TopLevelXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8B20U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD8B3C; ?Ndr64XmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8B3CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD8D40; ?Ndr64ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8D40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD8DE0; ?Ndr64ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8DE0U)));
    return target(p0, p1, p2);
}

// RVA 0xD8EA0; ?Ndr64ComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8EA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD90D0; ?Ndr64ConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD90D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD9174; ?Ndr64pEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9174U)));
    target(p0);
}

// RVA 0xD92FC; ?GetSelectiveBindingIndices@@YAKKPEAXPEAKPEAPEAUVER_INDICES_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingIndices(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD92FCU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD9398; ?GetSelectiveBindingSubnets@@YAKKPEAXPEAKPEAPEAUVER_SUBNETS_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSubnets(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9398U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD9408; ?NextIndex@@YAKPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NextIndex(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9408U)));
    return target(p0);
}

// RVA 0xD943C; ?SetSelectiveBindingBuffer@@YAKKPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingBuffer(std::uint32_t p0, void* p1) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD943CU)));
    return target(p0, p1);
}

// RVA 0xD94E8; ?SetSelectiveBindingSubnets@@YAKKPEAKH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingSubnets(std::uint32_t p0, void* p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD94E8U)));
    return target(p0, p1, p2);
}

// RVA 0xD9578; ?SqmSelectiveBindingUsage@@YAXXZ; PDB internal.
inline void global_SqmSelectiveBindingUsage() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9578U)));
    target();
}

// RVA 0xD9660; ?DbgPrintUUID@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_DbgPrintUUID(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9660U)));
    target(p0);
}

// RVA 0xD9724; ?DuplicateStringA@@YAPEADPEBD@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateStringA(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9724U)));
    return target(p0);
}

// RVA 0xD978C; ?RPC_STATUSFromHRESULT@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_STATUSFromHRESULT(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD978CU)));
    return target(p0);
}

// RVA 0xD97F8; ?PutOnFrontOfQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnFrontOfQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD97F8U)));
    return target(self, p0, p1);
}

// RVA 0xD98A8; ?PutOnQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD98A8U)));
    return target(self, p0, p1);
}

// RVA 0xD9998; ?Wait@SEMAPHORE_EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t SEMAPHORE_EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9998U)));
    return target(self, p0);
}

// RVA 0xD99C8; ?ValidatePContextList@@YAJPEAUp_cont_list_t@@KP6AJPEAXPEBU_RPC_SYNTAX_IDENTIFIER@@@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePContextList(void* p0, std::uint32_t p1, const void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD99C8U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD9C5C; ?CompRpcpErrorAddRecord@@YAXKKGK@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9C5CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD9DB4; ?CompRpcpErrorAddRecord@@YAXKKGPEAG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_2(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9DB4U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDA19C; ?Ndr64pAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA19CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDA7BC; ?Ndr64SetupClientContextVtbl@@YAXPEAU_NDR_PROC_CONTEXT@@@Z; PDB internal.
inline void global_Ndr64SetupClientContextVtbl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA7BCU)));
    target(p0);
}

// RVA 0xDA920; ?Ndr64ClientInitialize@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEAU_MIDL_STUBLESS_PROXY_INFO@@I@Z; PDB internal.
inline void global_Ndr64ClientInitialize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA920U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDAE00; ?Ndr64ClearOutParameters@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAE@Z; PDB internal.
inline void global_Ndr64ClearOutParameters(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAE00U)));
    target(p0, p1, p2);
}

// RVA 0xDAEC8; ?Ndr64pCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_Ndr64pCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAEC8U)));
    target(p0, p1, p2);
}

// RVA 0xDAF20; ?Ndr64AsyncServerWorker@@YAXPEAU_RPC_MESSAGE@@K@Z; PDB internal.
inline void global_Ndr64AsyncServerWorker(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAF20U)));
    target(p0, p1);
}

// RVA 0xDB4B4; ?Ndr64ServerInitializeCommon@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64ServerInitializeCommon(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB4B4U)));
    target(p0, p1, p2);
}

// RVA 0xDB730; ?Ndr64pCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB730U)));
    return target(p0, p1, p2);
}

// RVA 0xDBC0C; ?Ndr64GetBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GetBuffer(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBC0CU)));
    return target(p0, p1);
}

// RVA 0xDF4D0; ?Ndr64pCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF4D0U)));
    return target(p0, p1, p2);
}

// RVA 0xE09A0; ?Ndr64ServerInitialize@@YAPEAEPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ServerInitialize(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE09A0U)));
    return target(p0, p1, p2);
}

} // namespace windissect_calls
