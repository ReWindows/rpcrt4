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
if (live_timestamp != 20431083U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "1e216ced513116c95b6632dcd928041184ae2ce3d41765eb800b5f208f4c543b"; }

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

// RVA 0x38D0; ?NormalizeAccountSid@@YAJPEAXPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NormalizeAccountSid(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38D0U)));
    return target(p0, p1, p2);
}

// RVA 0x396C; ?NormalizeServerSid@LRPC_BASE_BINDING_HANDLE@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_NormalizeServerSid(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x396CU)));
    return target(self, p0);
}

// RVA 0x3C08; ?RpcpIsWellKnownSid@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsWellKnownSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C08U)));
    return target(p0);
}

// RVA 0x3C80; ?LrpcPrepareMachineAccountSid@@YAJHPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcPrepareMachineAccountSid(std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C80U)));
    return target(p0, p1, p2);
}

// RVA 0x3F24; ?FullReinitSync@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitSync(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F24U)));
    target(self);
}

// RVA 0x3F50; ?WaitForStopServerListening@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitForStopServerListening(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F50U)));
    return target(self);
}

// RVA 0x4040; ?SyncWait@CLIENT_IO_PROVIDER@@QEAAJKPEAVLRPC_CLIENT_IO@@PEAVMUTEX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_SyncWait(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4040U)));
    return target(self, p0, p1, p2);
}

// RVA 0x4140; ?Wait@EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4140U)));
    return target(self, p0);
}

// RVA 0x4170; ?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4170U)));
    target(self, p0, p1);
}

// RVA 0x4314; ?Send@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_ASYNC_STATE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_Send(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4314U)));
    return target(p0, p1, p2);
}

// RVA 0x44A8; ?CheckAsyncEpResolutionProgress@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckAsyncEpResolutionProgress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44A8U)));
    return target(self, p0, p1);
}

// RVA 0x4680; ?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4680U)));
    target(self, p0, p1);
}

// RVA 0x4768; ?VerifyValidCall@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_VerifyValidCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4768U)));
    target(self);
}

// RVA 0x4794; ?SendData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4794U)));
    return target(self, p0);
}

// RVA 0x4A20; ?SendMoreData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendMoreData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A20U)));
    return target(self, p0);
}

// RVA 0x4C8C; ?UpdateBufferSize@OSF_CCALL@@AEAAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_UpdateBufferSize(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C8CU)));
    return target(self, p0, p1);
}

// RVA 0x4D64; ?SendHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D64U)));
    return target(self, p0, p1);
}

// RVA 0x532C; ?RegisterCallForCancels@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_RegisterCallForCancels(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x532CU)));
    return target(self);
}

// RVA 0x538C; ?AddCall@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x538CU)));
    return target(self, p0);
}

// RVA 0x5470; ?ProcessResponse@OSF_CCALL@@AEAAJPEAUrpcconn_response@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5470U)));
    return target(self, p0, p1, p2);
}

// RVA 0x5824; ?PutOnQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5824U)));
    return target(self, p0, p1);
}

// RVA 0x5918; ?CallFailed@OSF_CCALL@@AEAAXJHH@Z; PDB internal.
inline void OSF_CCALL_CallFailed(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5918U)));
    target(self, p0, p1, p2);
}

// RVA 0x5BE0; ?AdvanceToNextCall@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_AdvanceToNextCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BE0U)));
    target(self);
}

// RVA 0x5D44; ?UnregisterCallForCancels@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D44U)));
    target(self);
}

// RVA 0x5D68; ?TransAsyncSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXI1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncSend(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D68U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5EF0; ?ImpersonateClient@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EF0U)));
    return target(self, p0);
}

// RVA 0x5FA4; ?ImpersonateClient@OSF_SCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FA4U)));
    return target(self);
}

// RVA 0x5FF8; ?SetThreadSecurityContext@@YAJPEAVSECURITY_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetThreadSecurityContext(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FF8U)));
    return target(p0);
}

// RVA 0x6028; ?ImpersonateClient@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6028U)));
    return target(self);
}

// RVA 0x60E8; ?TurnOnOffKeepAlives@OSF_CCONNECTION@@QEAAJHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60E8U)));
    return target(self, p0, p1);
}

// RVA 0x6140; ?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6140U)));
    return target(self);
}

// RVA 0x61C0; ?AbortConnection@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61C0U)));
    target(self);
}

// RVA 0x6288; ?Delete@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_Delete(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6288U)));
    target(self);
}

// RVA 0x62F8; ?Unlock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Unlock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62F8U)));
    target(self);
}

// RVA 0x6358; ?SwapToken@OSF_BINDING_HANDLE@@QEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SwapToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6358U)));
    return target(self, p0);
}

// RVA 0x6390; ?SetLastSecurityContext@OSF_SCONNECTION@@AEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCONNECTION_SetLastSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6390U)));
    target(self, p0);
}

// RVA 0x63D8; ?SetSecurityContext@OSF_SCALL@@QEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCALL_SetSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63D8U)));
    target(self, p0);
}

// RVA 0x6424; ?AddReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6424U)));
    target(self);
}

// RVA 0x6470; ?RpcpPurgeAndSetEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpPurgeAndSetEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6470U)));
    target(p0);
}

// RVA 0x64B4; ?DeleteSecurityContext@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_DeleteSecurityContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64B4U)));
    target(self);
}

// RVA 0x6634; ?NotifyConnectionClosed@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionClosed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6634U)));
    target(self);
}

// RVA 0x66F0; ?ResetAssociation@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ResetAssociation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66F0U)));
    target(self);
}

// RVA 0x6778; ?ProcessBindAckOrNak@OSF_CASSOCIATION@@AEAAJPEAUrpcconn_common@@IPEAVOSF_CCONNECTION@@PEAVOSF_CCALL@@PEAPEAVOSF_BINDING@@PEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ProcessBindAckOrNak(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6778U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6C20; ?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C20U)));
    target(self, p0);
}

// RVA 0x6E64; ?FreeCCall@OSF_CCALL@@QEAAXJ@Z; PDB internal.
inline void OSF_CCALL_FreeCCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E64U)));
    target(self, p0);
}

// RVA 0x710C; ?FreeAsyncEpResolutionDataIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeAsyncEpResolutionDataIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x710CU)));
    target(self);
}

// RVA 0x7214; ?FreeCCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@JK@Z; PDB internal.
inline void OSF_CCONNECTION_FreeCCall(void* self, void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7214U)));
    target(self, p0, p1, p2);
}

// RVA 0x74B4; ?FindAndTakeOffQueue@QUEUE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_FindAndTakeOffQueue(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74B4U)));
    return target(self, p0);
}

// RVA 0x7638; ?ReleaseBindingListWithException@@YAXPEAVOSF_BINDING@@0@Z; PDB internal.
inline void global_ReleaseBindingListWithException(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7638U)));
    target(p0, p1);
}

// RVA 0x7678; ?BindCompleteNotify@OSF_CCALL@@QEAAJPEAUp_result_t@@HPEAPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindCompleteNotify(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7678U)));
    return target(self, p0, p1, p2);
}

// RVA 0x77B4; ?FreeAllBindings@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_FreeAllBindings(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77B4U)));
    target(self);
}

// RVA 0x7824; ?RemoveReference@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7824U)));
    return target(self);
}

// RVA 0x78A0; ?DestroyBinding@OSF_CASSOCIATION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DestroyBinding(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78A0U)));
    target(self, p0);
}

// RVA 0x7910; ?RemoveReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7910U)));
    target(self);
}

// RVA 0x79A8; ?SwapTokenOnThread@@YAHPEAVRPC_TOKEN@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenOnThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79A8U)));
    return target(p0, p1);
}

// RVA 0x7A38; ?ReplaceToken@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ReplaceToken(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A38U)));
    return target(p0);
}

// RVA 0x7AB8; ?TransAbortConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransAbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AB8U)));
    target(self);
}

// RVA 0x7D38; ?TransCheckForShutdown@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransCheckForShutdown(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D38U)));
    return target(self);
}

// RVA 0x80F4; ?TransClose@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransClose(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80F4U)));
    target(self);
}

// RVA 0x8130; ?TransInitComplete@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransInitComplete(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8130U)));
    target(self);
}

// RVA 0x8194; ?UnregisterForCancels@THREAD@@QEAAXXZ; PDB internal.
inline void THREAD_UnregisterForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8194U)));
    target(self);
}

// RVA 0x81B4; ?BindToServer@OSF_CCALL@@QEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindToServer(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81B4U)));
    return target(self, p0);
}

// RVA 0x851C; ?GetEffectiveTimeoutForBind@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetEffectiveTimeoutForBind(void* self, void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x851CU)));
    return target(self, p0, p1);
}

// RVA 0x8568; ?GetBindingHandleTimeout@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetBindingHandleTimeout(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8568U)));
    return target(self, p0);
}

// RVA 0x858C; ?OpenConnectionAndBind@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@KHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_OpenConnectionAndBind(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x858CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x8EB8; ?TransOpen@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAG111PEAXHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransOpen(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EB8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x9028; ?TransSendReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIPEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSendReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9028U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x92CC; ?RestoreTokenIfNecessary@@YAXHPEAX@Z; PDB internal.
inline void global_RestoreTokenIfNecessary(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92CCU)));
    target(p0, p1);
}

// RVA 0x9304; ?SendReceive@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_SendReceive(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9304U)));
    return target(p0, p1);
}

// RVA 0x9410; ?FreeBufferDo@OSF_CCALL@@QEAAXPEAX@Z; PDB internal.
inline void OSF_CCALL_FreeBufferDo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9410U)));
    target(self, p0);
}

// RVA 0x9444; ?AddVerificationTrailer@OSF_CCALL@@AEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_AddVerificationTrailer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9444U)));
    target(self, p0);
}

// RVA 0x9694; ?SendReceiveHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceiveHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9694U)));
    return target(self, p0, p1);
}

// RVA 0x976C; ?FastSendReceive@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_FastSendReceive(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x976CU)));
    return target(self, p0, p1);
}

// RVA 0x9DBC; ?SetSendBufferSizeIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DBCU)));
    target(self);
}

// RVA 0x9E04; ?GetAuthenticationService@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationService(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E04U)));
    return target(self);
}

// RVA 0x9E48; ?GetAuthenticationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E48U)));
    return target(self);
}

// RVA 0x9E8C; ?SendNextFragment@OSF_CCALL@@AEAAJEHPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendNextFragment(void* self, std::uint8_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint8_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E8CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xA354; ?SizeVerificationTrailer@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SizeVerificationTrailer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA354U)));
    return target(self);
}

// RVA 0xA420; ?IsVerificationTrailerNecessary@OSF_CCONNECTION@@QEAAHPEAVCSECURITY_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_IsVerificationTrailerNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA420U)));
    return target(self, p0);
}

// RVA 0xA454; ?ActuallyDoBinding@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@HKPEAPEAVOSF_BINDING@@PEAHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ActuallyDoBinding(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA454U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA9C8; ?ActuallyProcessPDU@OSF_CCALL@@AEAAJPEAUrpcconn_common@@IPEAU_RPC_MESSAGE@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ActuallyProcessPDU(void* self, void* p0, std::uint32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9C8U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAEC4; ?SendBindPacket@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@HPEAVOSF_CCALL@@EKPEAW4AssocGroupIdLockMode@@HPEAPEAUrpcconn_common@@PEAIPEAU5@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendBindPacket(void* self, void* p0, std::int32_t p1, void* p2, std::uint8_t p3, std::uint32_t p4, void* p5, std::int32_t p6, void* p7, void* p8, void* p9, std::uint32_t p10) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, std::uint8_t, std::uint32_t, void*, std::int32_t, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEC4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0xBC18; ?SendFragment@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@PEAVOSF_CCALL@@IIIIIPEAEHPEAXKPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendFragment(void* self, void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, std::uint32_t p10, void* p11, void* p12) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC18U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

// RVA 0xC194; ?GetCallSecurityContext@OSF_CCALL@@QEAAPEAVCSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetCallSecurityContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC194U)));
    return target(self);
}

// RVA 0xC1C8; ?ProcessRequestOrResponse@OSF_CCALL@@AEAAJPEAUrpcconn_request@@IHPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessRequestOrResponse(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1C8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xC38C; ?EatAuthInfoFromPacket@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC38CU)));
    return target(self, p0, p1);
}

// RVA 0xC580; ?ConstructPContextList@@YAXPEAUp_cont_list_t@@PEAVOSF_BINDING@@H@Z; PDB internal.
inline void global_ConstructPContextList(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC580U)));
    target(p0, p1, p2);
}

// RVA 0xC5DC; ?FindUniquePContextId@@YAGPEAUp_cont_list_t@@H@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_FindUniquePContextId(void* p0, std::int32_t p1) {
    using Fn = std::uint16_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5DCU)));
    return target(p0, p1);
}

// RVA 0xC640; ?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC640U)));
    return target(self, p0, p1);
}

// RVA 0xC774; ?UpdateObjectUUIDInfo@OSF_CCALL@@AEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_CCALL_UpdateObjectUUIDInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC774U)));
    target(self, p0);
}

// RVA 0xC7F4; ?GetBufferWithoutCleanup@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferWithoutCleanup(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7F4U)));
    return target(self, p0, p1);
}

// RVA 0xC8E0; ?TransGetBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8E0U)));
    return target(self, p0, p1);
}

// RVA 0xC8E0; ?TransGetBuffer@OSF_SCALL@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8E0U)));
    return target(self, p0, p1);
}

// RVA 0xC910; ?ReserveSpaceForSecurityIfNecessary@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReserveSpaceForSecurityIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC910U)));
    return target(self);
}

// RVA 0xC9D8; ?UpdateMaxFragLength@OSF_CCALL@@AEAAXK@Z; PDB internal.
inline void OSF_CCALL_UpdateMaxFragLength(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9D8U)));
    target(self, p0);
}

// RVA 0xCB24; ?IsBindTimeFeatureNegotiationDisabled@@YAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsBindTimeFeatureNegotiationDisabled(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB24U)));
    return target(p0);
}

// RVA 0xCBA4; ?GetAdditionalSpaceForSecurityBestEffort@SECURITY_CONTEXT@@QEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t SECURITY_CONTEXT_GetAdditionalSpaceForSecurityBestEffort(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBA4U)));
    return target(self);
}

// RVA 0xCBCC; ?ValidateHeader@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ValidateHeader(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBCCU)));
    return target(self, p0, p1);
}

// RVA 0xCC8C; ?ProcessReceiveComplete@OSF_SCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_SCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC8CU)));
    target(self, p0, p1, p2);
}

// RVA 0xD480; ?BeginRpcCall@OSF_SCALL@@QEAAHPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_BeginRpcCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD480U)));
    return target(self, p0, p1);
}

// RVA 0xD614; ?ActivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_ActivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD614U)));
    target(self);
}

// RVA 0xD778; ?ValidatePacket@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD778U)));
    return target(p0, p1);
}

// RVA 0xD7F4; ?LookupBinding@OSF_SCONNECTION@@QEAAPEAVOSF_SBINDING@@G@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_LookupBinding(void* self, std::uint16_t p0) {
    using Fn = void* (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7F4U)));
    return target(self, p0);
}

// RVA 0xD868; ?ProcessReceivedPDU@OSF_SCALL@@QEAAHPEAUrpcconn_common@@IH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessReceivedPDU(void* self, void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD868U)));
    return target(self, p0, p1, p2);
}

// RVA 0xE0B4; ?AssociationRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AssociationRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE0B4U)));
    return target(self, p0, p1);
}

// RVA 0xEC0C; ?ProcessPContextList@OSF_SCONNECTION@@AEAAJPEAVOSF_ADDRESS@@PEAUp_cont_list_t@@PEAIHPEAUp_result_list_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ProcessPContextList(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEC0CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xF16C; ?FindInterfaceTransfer@RPC_SERVER@@QEAAJPEAU_RPC_SYNTAX_IDENTIFIER@@0I0PEAPEAVRPC_INTERFACE@@PEAH22@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_FindInterfaceTransfer(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF16CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xF424; ?CanPContextBeAdded@OSF_SCONNECTION@@AEAAHGPEAVRPC_INTERFACE@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_CanPContextBeAdded(void* self, std::uint16_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF424U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xF990; ?NMP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF990U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x102F0; ?NMP_IsLocalAlias@@YAHQEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_IsLocalAlias(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x102F0U)));
    return target(p0);
}

// RVA 0x1039C; ?NMP_CreateFile@@YAJPEAGKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateFile(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1039CU)));
    return target(p0, p1, p2);
}

// RVA 0x105C0; ?EnableAsync@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_EnableAsync(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x105C0U)));
    return target(self);
}

// RVA 0x106D4; ?CreateIoEx@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@00K_KPEAU_TP_IO@@@Z0HPEAPEAVRPC_THREAD_POOL_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateIoEx(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x106D4U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x107A8; ?CreateAlpc@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@0PEAU_TP_ALPC@@0@Z0PEAPEAVRPC_THREAD_POOL_ALPC@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateAlpc(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x107A8U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x10878; ?CreateTimer@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z1PEAPEAVRPC_THREAD_POOL_TIMER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateTimer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10878U)));
    return target(p0, p1, p2);
}

// RVA 0x10910; ?TrySubmitWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_TrySubmitWork(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10910U)));
    return target(p0, p1);
}

// RVA 0x10960; ?InitializeCallbackEnvironmentIfNecessary@RPC_THREAD_POOL@@CAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_InitializeCallbackEnvironmentIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10960U)));
    return target();
}

// RVA 0x10AE0; ?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10AE0U)));
    return target(self, p0, p1);
}

// RVA 0x10B48; ?ObjectUuidCompose@DCE_BINDING@@QEAAPEAGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_ObjectUuidCompose(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10B48U)));
    return target(self, p0);
}

// RVA 0x10C8C; ?IsNullUuid@RPC_UUID@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_IsNullUuid(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10C8CU)));
    return target(self);
}

// RVA 0x10CAC; ?AllocateEmptyString@@YAPEAGXZ; PDB internal.
[[nodiscard]] inline void* global_AllocateEmptyString() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10CACU)));
    return target();
}

// RVA 0x1153C; ?CreateWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z1PEAPEAVRPC_THREAD_POOL_WORK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateWork(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1153CU)));
    return target(p0, p1, p2);
}

// RVA 0x11848; ?RpcpCopyInterfaceTemplate@@YAJPEAURPC_INTERFACE_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyInterfaceTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11848U)));
    return target(p0, p1);
}

// RVA 0x119B4; ?CreateInterfaceGroup@RPC_SERVER@@QEAAJPEAURPC_INTERFACE_TEMPLATEW@@KPEAURPC_ENDPOINT_TEMPLATEW@@KKP6AXPEAX2K@Z2PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CreateInterfaceGroup(void* self, void* p0, std::uint32_t p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x119B4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x11BBC; ?ObjectSetType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectSetType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11BBCU)));
    return target(p0, p1);
}

// RVA 0x11CCC; ?Insert@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAXPEAVOBJECT_ENTRY@@@Z; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_d55cf0c8aa626525(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11CCCU)));
    target(self, p0);
}

// RVA 0x11D50; ?RpcpCopyEndpointTemplate@@YAJPEAURPC_ENDPOINT_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyEndpointTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11D50U)));
    return target(p0, p1);
}

// RVA 0x11E0C; ?RpcpErrorAddRecord@@YAXKJGPEAG@Z; PDB internal.
inline void global_RpcpErrorAddRecord(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11E0CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x11E84; ?WS_OpenEx@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_OpenEx(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11E84U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x12780; ?WS_Initialize_Internal@@YAJPEAVWS_CLIENT_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize_Internal(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12780U)));
    return target(p0);
}

// RVA 0x127FC; ?IsHTTPv1Protocol@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsHTTPv1Protocol(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x127FCU)));
    return target(p0);
}

// RVA 0x12BA0; ?Abort@WS_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12BA0U)));
    return target(self);
}

// RVA 0x12CF0; ?AddObjectToProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12CF0U)));
    target(p0);
}

// RVA 0x12D64; ?ShiftRecordBy@LRPC_SCROLLING_RECORD@@IEAAHKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCROLLING_RECORD_ShiftRecordBy(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12D64U)));
    return target(self, p0, p1);
}

// RVA 0x12E10; ?WS_CheckForShutdowns@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CheckForShutdowns(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12E10U)));
    return target(p0);
}

// RVA 0x13010; ?WS_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13010U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x132C0; ?WS_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x132C0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x13540; ?NMP_SyncSendRecv@@YAJPEAXIPEAEPEAIPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSendRecv(void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13540U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x13820; ?CO_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13820U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13990; ?NMP_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13990U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x13B00; ?UTIL_WriteFile@@YAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_WriteFile(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13B00U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x13BB8; ?UTIL_GetOverlappedResultEx@@YAJPEAXPEAU_OVERLAPPED@@PEAKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_GetOverlappedResultEx(void* p0, void* p1, void* p2, std::int32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13BB8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x13CA8; ?CO_SubmitSyncRead@@YAJPEAVBASE_CONNECTION@@PEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitSyncRead(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13CA8U)));
    return target(p0, p1, p2);
}

// RVA 0x13E08; ?UTIL_WaitForSyncIO@@YAKPEAU_OVERLAPPED@@HK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_UTIL_WaitForSyncIO(void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = std::uint32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13E08U)));
    return target(p0, p1, p2);
}

// RVA 0x13E80; ?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13E80U)));
    return target(self, p0);
}

// RVA 0x141F8; ?IsClientLocal@OSF_SCONNECTION@@QEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x141F8U)));
    return target(self, p0);
}

// RVA 0x142D0; ?IsServerNullSession@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsServerNullSession(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x142D0U)));
    return target(self);
}

// RVA 0x1430C; ?GetWireIdForSnego@SECURITY_CONTEXT@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetWireIdForSnego(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1430CU)));
    return target(self, p0);
}

// RVA 0x14428; ?ProcessConnectionClientReceiveEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessConnectionClientReceiveEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14428U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x1455C; ?Delete@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Delete(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1455CU)));
    return target(self, p0);
}

// RVA 0x14598; ?Insert@SIMPLE_DICT2@@QEAAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SIMPLE_DICT2_Insert(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14598U)));
    return target(self, p0, p1);
}

// RVA 0x146C0; ?ProcessReceivedPDU@OSF_CCALL@@AEAAHPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessReceivedPDU(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x146C0U)));
    return target(self, p0, p1);
}

// RVA 0x147B8; ?TransferActivityId@CALL@@QEAAHAEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_TransferActivityId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x147B8U)));
    return target(self, p0);
}

// RVA 0x1483C; ?ProcessReceiveComplete@OSF_CCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1483CU)));
    target(self, p0, p1, p2);
}

// RVA 0x14AAC; ?TransAsyncReceive@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14AACU)));
    return target(self);
}

// RVA 0x14B60; ?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14B60U)));
    return target(self, p0, p1);
}

// RVA 0x14C70; ?HandleCancelMessage@LRPC_SASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14C70U)));
    target(self, p0);
}

// RVA 0x14D90; ?CallIsCanceled@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_CallIsCanceled(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14D90U)));
    target(self, p0, p1);
}

// RVA 0x14EBC; ?COMMON_ResubmitListen@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_COMMON_ResubmitListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14EBCU)));
    target(p0);
}

// RVA 0x14F5C; ?NMP_ConnectNamedPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectNamedPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14F5CU)));
    return target(p0);
}

// RVA 0x15010; ?NMP_FlushPipe@@YAJPEAVNMP_PIPE_INSTANCE@@PEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_FlushPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15010U)));
    return target(p0, p1);
}

// RVA 0x15190; ?NMP_SubmitConnect@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_NMP_SubmitConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15190U)));
    target(p0);
}

// RVA 0x15250; ?AbortCall@LRPC_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15250U)));
    target(self, p0);
}

// RVA 0x1531C; ?DoAbortStateTransitions@LRPC_BASE_CCALL@@IEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAbortStateTransitions(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1531CU)));
    return target(self, p0);
}

// RVA 0x15400; ?RpcpAddEEInfoToChain@@YAXPEAPEAUtagExtendedErrorInfo@@PEAU1@@Z; PDB internal.
inline void global_RpcpAddEEInfoToChain(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15400U)));
    target(p0, p1);
}

// RVA 0x15430; ?NMP_CreatePipeInstance@@YAJPEAUNMP_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreatePipeInstance(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15430U)));
    return target(p0, p1);
}

// RVA 0x15654; ?NMP_FreePipeInstance@@YAXPEAUNMP_ADDRESS@@PEAVNMP_PIPE_INSTANCE@@H@Z; PDB internal.
inline void global_NMP_FreePipeInstance(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15654U)));
    target(p0, p1, p2);
}

// RVA 0x15700; ?NMP_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15700U)));
    return target(p0, p1);
}

// RVA 0x15A00; ?NMP_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15A00U)));
    return target(p0, p1);
}

// RVA 0x15A3C; ?NMP_AbortHelper@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_AbortHelper(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15A3CU)));
    return target(p0, p1);
}

// RVA 0x15D30; ?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15D30U)));
    return target(self, p0);
}

// RVA 0x15FA0; ?DoesAsyncCallHavePipe@@YAHPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesAsyncCallHavePipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15FA0U)));
    return target(p0);
}

// RVA 0x16210; ?Find@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Find(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16210U)));
    return target(self, p0);
}

// RVA 0x16764; ?Lock@CSpinLock@@QEAAXXZ; PDB internal.
inline void CSpinLock_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16764U)));
    target(self);
}

// RVA 0x167D0; ?CleanupPartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_CleanupPartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x167D0U)));
    target(self);
}

// RVA 0x168D8; ?NewConnection@OSF_ADDRESS@@QEAAPEAVOSF_SCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_NewConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x168D8U)));
    return target(self);
}

// RVA 0x16C30; ?CO_SubmitRead@@YAJPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitRead(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16C30U)));
    return target(p0);
}

// RVA 0x171A0; ?PerformGarbageCollection@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_PerformGarbageCollection(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x171A0U)));
    target(p0, p1, p2);
}

// RVA 0x174D0; ?RpcpSetThreadpoolCallbackInstance@@YAXPEAU_TP_CALLBACK_INSTANCE@@@Z; PDB internal.
inline void global_RpcpSetThreadpoolCallbackInstance(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x174D0U)));
    target(p0);
}

// RVA 0x17650; ?Flush@BCACHE@@QEAAXXZ; PDB internal.
inline void BCACHE_Flush(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17650U)));
    target(self);
}

// RVA 0x176F0; ?DispatchIOHelper@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_DispatchIOHelper(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x176F0U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x177AC; ?LrpcDeleteLingeringAssociations@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x177ACU)));
    target();
}

// RVA 0x178DC; ?RemoveAssociationDictionaryReference@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveAssociationDictionaryReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x178DCU)));
    target(self);
}

// RVA 0x1793C; ?OsfDeleteLingeringAssociations@OSF_CASSOCIATION@@SAXXZ; PDB internal.
inline void OSF_CASSOCIATION_OsfDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1793CU)));
    target();
}

// RVA 0x17D18; ?WaitForCalls@RPC_INTERFACE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void RPC_INTERFACE_WaitForCalls(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17D18U)));
    target(self, p0);
}

// RVA 0x17E30; ?UnregisterManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UnregisterManagerEpv(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17E30U)));
    return target(self, p0, p1);
}

// RVA 0x17FFC; ?UnregisterIf@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@IPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UnregisterIf(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17FFCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x1821C; ?RegisterTypeManager@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_RegisterTypeManager(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1821CU)));
    return target(self, p0, p1);
}

// RVA 0x18428; ?RegisterInterface@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAXIIIP6AJ22@Z2PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterInterface(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18428U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x18690; ?AstLogRpcRegisterInterface@@YAXPEAU_RPC_SERVER_INTERFACE@@IP6AJPEAX1@Z1@Z; PDB internal.
inline void global_AstLogRpcRegisterInterface(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18690U)));
    target(p0, p1, p2, p3);
}

// RVA 0x189B0; ?LogEtwDebugRpcInterfaceRegistrationEvent@@YAXPEAU_GUID@@0IIPEAX@Z; PDB internal.
inline void global_LogEtwDebugRpcInterfaceRegistrationEvent(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x189B0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x18A8C; ?FindOrCreateInterfaceInternal@RPC_SERVER@@AEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAJPEAHPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterfaceInternal(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6, void* p7, void* p8) {
    using Fn = void* (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18A8CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x18E88; ?FindInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindInterface(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18E88U)));
    return target(self, p0);
}

// RVA 0x190C8; ?NewConnectionRequest@LRPC_ADDRESS@@AEAAJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_NewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x190C8U)));
    return target(self, p0, p1);
}

// RVA 0x194C8; ?CopyAssociationDictionary@LRPC_ADDRESS@@AEAAJPEAVLRPC_SASSOCIATION_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CopyAssociationDictionary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x194C8U)));
    return target(self, p0);
}

// RVA 0x195D0; ?Insert@SIMPLE_DICT@@QEAAIPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_Insert(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x195D0U)));
    return target(self, p0);
}

// RVA 0x1965C; ?AddReferenceIfNotZero@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReferenceIfNotZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1965CU)));
    return target(self);
}

// RVA 0x196A4; ?LoadFirewallExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x196A4U)));
    return target();
}

// RVA 0x19774; ?CheckForRobust@@YAJPEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckForRobust(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19774U)));
    return target(p0);
}

// RVA 0x197E4; ?UpdateRpcInterfaceInformation@RPC_INTERFACE@@QEAAJPEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UpdateRpcInterfaceInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x197E4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x19A98; ?RpcpNormalizeSecurityDescriptor@@YAJPEAXKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNormalizeSecurityDescriptor(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19A98U)));
    return target(p0, p1, p2);
}

// RVA 0x19DCC; ?RpcpCopySecurityDescriptor@@YAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopySecurityDescriptor(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19DCCU)));
    return target(p0, p1);
}

// RVA 0x19EE0; ?AlpcConnect@LRPC_CASSOCIATION@@AEAAJHKHPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcConnect(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19EE0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x1A680; ?TransformLrpcEndpointToAlpcPortName@@YAJPEAGPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransformLrpcEndpointToAlpcPortName(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A680U)));
    return target(p0, p1);
}

// RVA 0x1A740; ?DuplicateString3@@YAPEAGPEBG00@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString3(const void* p0, const void* p1, const void* p2) {
    using Fn = void* (*)(const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A740U)));
    return target(p0, p1, p2);
}

// RVA 0x1A844; ?ExpandToSize@SIMPLE_DICT@@QEAAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_ExpandToSize(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A844U)));
    return target(self, p0);
}

// RVA 0x1A8E0; ?FindOrCreateBinding@MTSyntaxBinding@@SAJPEAU_RPC_CLIENT_INTERFACE@@PEAVSIMPLE_DICT@@P6APEAV1@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@ZP6AHPEAV1@PEAX@Z6PEAHQEAPEAV1@QEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTSyntaxBinding_FindOrCreateBinding(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, const void* p6, const void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A8E0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x1ABDC; ?CreateAndSetActivityId@CALL@@QEAAXXZ; PDB internal.
inline void CALL_CreateAndSetActivityId(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ABDCU)));
    target(self);
}

// RVA 0x1AC3C; ?NdrpSetTracingActivityIDIfEnabled@@YAHAEAU_GUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpSetTracingActivityIDIfEnabled(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AC3CU)));
    return target(p0, p1);
}

// RVA 0x1ACD0; ?NdrMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ACD0U)));
    return target(p0, p1, p2);
}

// RVA 0x1B040; ?Ndr64MarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64MarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B040U)));
    target(p0, p1, p2);
}

// RVA 0x1BB0C; ?DoPostDispatchProcessing@SCALL@@QEAAXXZ; PDB internal.
inline void SCALL_DoPostDispatchProcessing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BB0CU)));
    target(self);
}

// RVA 0x1BCD8; ?FinishUsingContextHandle@@YAXPEAVSCALL@@PEAVServerContextHandle@@H@Z; PDB internal.
inline void global_FinishUsingContextHandle(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BCD8U)));
    target(p0, p1, p2);
}

// RVA 0x1BF84; ?RemoveReference@ServerContextHandle@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t ServerContextHandle_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BF84U)));
    return target(self);
}

// RVA 0x1C090; ?GetContextCollection@@YAPEAVContextCollection@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GetContextCollection(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C090U)));
    return target(p0);
}

// RVA 0x1C128; ?AddToActiveContextHandles@SCALL@@QEAAJPEAVServerContextHandle@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_AddToActiveContextHandles(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C128U)));
    return target(self, p0);
}

// RVA 0x1C290; ?Ndr64ContextHandleInitialize@@YAPEAU_NDR_SCONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ContextHandleInitialize(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C290U)));
    return target(p0, p1);
}

// RVA 0x1C348; ?UpdateTargetResource@@YAGPECJG@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_UpdateTargetResource(void* p0, std::uint16_t p1) {
    using Fn = std::uint16_t (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C348U)));
    return target(p0, p1);
}

// RVA 0x1C3B8; ?CompleteBind@LRPC_CASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@PEAUtagLRPC_BIND_DATA@@PEAPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_CompleteBind(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C3B8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1C650; ?LrpcBHDriveStateForwardRoutine@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBHDriveStateForwardRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C650U)));
    target(p0);
}

// RVA 0x1C708; ?DeleteCausalFlowEntry@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@H@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteCausalFlowEntry(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C708U)));
    target(self, p0, p1);
}

// RVA 0x1C798; ?CompleteOnePart@LRPC_CASSOCIATION@@QEAAXJJPEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
inline void LRPC_CASSOCIATION_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C798U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x1CB78; ?SignalAllIos@CLIENT_IO_PROVIDER@@QEAAXJPEAVMUTEX@@H@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_SignalAllIos(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CB78U)));
    target(self, p0, p1, p2);
}

// RVA 0x1CCEC; ?HandleConnectionClose@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleConnectionClose(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CCECU)));
    target(self, p0);
}

// RVA 0x1CD48; ?NotifyAllActiveCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_NotifyAllActiveCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CD48U)));
    target(self);
}

// RVA 0x1CDE8; ?NotifyAssociationClosePending@LRPC_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NotifyAssociationClosePending(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CDE8U)));
    return target(self);
}

// RVA 0x1D2F4; ?FreeOldSid@LPC_NORMALIZED_SID@@AEAAXXZ; PDB internal.
inline void LPC_NORMALIZED_SID_FreeOldSid(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D2F4U)));
    target(self);
}

// RVA 0x1D338; ?FreeAllCausalFlows@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeAllCausalFlows(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D338U)));
    target(self);
}

// RVA 0x1D438; ?DestroyContextHandlesForGuard@@YAXPEAXH0@Z; PDB internal.
inline void global_DestroyContextHandlesForGuard(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D438U)));
    target(p0, p1, p2);
}

// RVA 0x1D570; ?RpcpCreateThreadIfThreadPoolIsRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateThreadIfThreadPoolIsRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D570U)));
    return target();
}

// RVA 0x1D5A0; ?RemoveFromAddressDictionary@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_RemoveFromAddressDictionary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D5A0U)));
    target(self);
}

// RVA 0x1D64C; ?Delete@SIMPLE_DICT@@QEAAPEAXI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Delete(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D64CU)));
    return target(self, p0);
}

// RVA 0x1D674; ?BlockForcedRundown@ASSOCIATION_HANDLE@@QEAAXXZ; PDB internal.
inline void ASSOCIATION_HANDLE_BlockForcedRundown(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D674U)));
    target(self);
}

// RVA 0x1D694; ?Remove@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAEAEA_K@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_048e1720361c878c(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D694U)));
    return target(self, p0);
}

// RVA 0x1D718; ?SetFlagInterlockedConditional@CompositeFlags@@QEAAHII@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedConditional(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D718U)));
    return target(self, p0, p1);
}

// RVA 0x1D740; ?FreeCachedCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D740U)));
    target(self);
}

// RVA 0x1D7C0; ?RpcpCloneAndAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpCloneAndAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D7C0U)));
    target(p0);
}

// RVA 0x1D7F4; ?SignalAsync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalAsync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D7F4U)));
    target(self, p0);
}

// RVA 0x1D830; ?DecrementPeriodicGarbageCollectItems@@YAXXZ; PDB internal.
inline void global_DecrementPeriodicGarbageCollectItems() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D830U)));
    target();
}

// RVA 0x1D870; ?RpcpAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D870U)));
    target(p0);
}

// RVA 0x1D8B4; ?DriveStateForwardAsyncCallback@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForwardAsyncCallback(void* self, std::int32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D8B4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x1D9F0; ?TrimCachedViews@LRPC_CASSOCIATION@@AEAAXH@Z; PDB internal.
inline void LRPC_CASSOCIATION_TrimCachedViews(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D9F0U)));
    target(self, p0);
}

// RVA 0x1DA74; ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_FetchViewsForFreeing(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DA74U)));
    target(self, p0, p1);
}

// RVA 0x1DD3C; ?SanitizeErrorCodeFromServer@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SanitizeErrorCodeFromServer(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DD3CU)));
    return target(p0);
}

// RVA 0x1DD60; ?UnpickleEEInfoFromFault@LRPC_CASSOCIATION@@QEAAPEAUtagExtendedErrorInfo@@PEAU_LRPC_FAULT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_UnpickleEEInfoFromFault(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DD60U)));
    return target(self, p0);
}

// RVA 0x1DDC0; ?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DDC0U)));
    target(self);
}

// RVA 0x1DE98; ?BlockForcedRundownOnContextCollection@@YAXPEAX@Z; PDB internal.
inline void global_BlockForcedRundownOnContextCollection(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DE98U)));
    target(p0);
}

// RVA 0x1DF70; ?RpcpIsFatalError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsFatalError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DF70U)));
    return target(p0);
}

// RVA 0x1DFA0; ?LrpcTrimCachedViews@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcTrimCachedViews() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DFA0U)));
    target();
}

// RVA 0x1E32C; ?AlpcFreeSection@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E32CU)));
    target(self, p0);
}

// RVA 0x1E380; ?AlpcFreeView@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E380U)));
    target(self, p0);
}

// RVA 0x1E3D4; ?Remove@ContextCollection@@QEAAXPEAVServerContextHandle@@@Z; PDB internal.
inline void ContextCollection_Remove(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E3D4U)));
    target(self, p0);
}

// RVA 0x1E4A8; ?NDRSRundownContextHandle@@YAXPEAVServerContextHandle@@@Z; PDB internal.
inline void global_NDRSRundownContextHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E4A8U)));
    target(p0);
}

// RVA 0x1E4D4; ?ConnectionAborted@OSF_CASSOCIATION@@QEAAHPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ConnectionAborted(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E4D4U)));
    return target(self, p0);
}

// RVA 0x1E590; ?DeleteFlowsFromRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_DELETE_FLOW_INFO@@K@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteFlowsFromRequest(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E590U)));
    target(self, p0, p1);
}

// RVA 0x1E684; ?UnBind@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_UnBind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E684U)));
    target(self);
}

// RVA 0x1E9C0; ?RemoveReference@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E9C0U)));
    target(self);
}

// RVA 0x1ECB8; ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9333db21cba5a947(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ECB8U)));
    return target(self, p0);
}

// RVA 0x1ED30; ?RemoveReference@HashedSecurityCacheEntry@@QEAAXXZ; PDB internal.
inline void HashedSecurityCacheEntry_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ED30U)));
    target(self);
}

// RVA 0x1ED70; ?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PDB internal.
inline void LRPC_SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ED70U)));
    target(self, p0);
}

// RVA 0x1EDD4; ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f3101102c9e23700(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EDD4U)));
    return target(self, p0);
}

// RVA 0x1EE04; ?CleanupIdleSContexts@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EE04U)));
    target(self);
}

// RVA 0x1EEFC; ?InitializeProcCount@SecurityCacheEntry@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SecurityCacheEntry_InitializeProcCount(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EEFCU)));
    return target(self, p0);
}

// RVA 0x1EFB0; ?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EFB0U)));
    return target(self, p0, p1);
}

// RVA 0x1F2C4; ?GetCurrentModifiedId@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetCurrentModifiedId(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F2C4U)));
    return target(self, p0, p1);
}

// RVA 0x1F3D8; ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9f39c8e540f1d4ca(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F3D8U)));
    target(self, p0);
}

// RVA 0x1F44C; ?PostDispatchCleanup@LRPC_SCALL@@AEAAXJH@Z; PDB internal.
inline void LRPC_SCALL_PostDispatchCleanup(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F44CU)));
    target(self, p0, p1);
}

// RVA 0x1F85C; ?Insert@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_301f53b4f91f7039(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F85CU)));
    target(self, p0);
}

// RVA 0x1F8DC; ?SingleThreadedAddMultipleReferences@REFERENCED_OBJECT@@QEAAXJ@Z; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddMultipleReferences(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F8DCU)));
    target(self, p0);
}

// RVA 0x1F91C; ?MessageReceivedWithClosePending@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F91CU)));
    target(self);
}

// RVA 0x1F9B4; ?RemoveActiveCall@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_RemoveActiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F9B4U)));
    target(self, p0);
}

// RVA 0x1FB40; ?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FB40U)));
    target(self);
}

// RVA 0x1FC70; ?MaybeQueueCall@LRPC_SCAUSAL_FLOW@@QEAAJPEAVLRPC_SCALL@@PEAH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FC70U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1FEB4; ?MaybeQueueCall@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAHPEAPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FEB4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x200DC; ?KillPipe@LRPC_SCALL@@QEAAXJHH@Z; PDB internal.
inline void LRPC_SCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x200DCU)));
    target(self, p0, p1, p2);
}

// RVA 0x20460; ?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20460U)));
    return target(self, p0, p1, p2);
}

// RVA 0x20650; ?QueueOrDispatchCall@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_QueueOrDispatchCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20650U)));
    target(self);
}

// RVA 0x21060; ?IsEEInfoEtwEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsEEInfoEtwEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21060U)));
    return target();
}

// RVA 0x210A0; ?AlpcSendWaitReceivePort@LRPC_CASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x210A0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x21250; ?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21250U)));
    return target(self, p0);
}

// RVA 0x21530; ?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21530U)));
    target(self, p0);
}

// RVA 0x218A0; ?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x218A0U)));
    return target(self, p0);
}

// RVA 0x21B50; ?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21B50U)));
    target(self, p0);
}

// RVA 0x21CD0; ?DoSendReceive@LRPC_BASE_CCALL@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoSendReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21CD0U)));
    return target(self);
}

// RVA 0x220B0; ?InitializeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeRequestAndAttributes(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x220B0U)));
    return target(self, p0);
}

// RVA 0x223E0; ?UnpackResponse@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_UnpackResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x223E0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x227A0; ?CleanupSystemHandles@LRPC_SYSTEM_HANDLE_DATA@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x227A0U)));
    return target(self, p0);
}

// RVA 0x22940; ?MessageReceived@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22940U)));
    target(self);
}

// RVA 0x22A80; ?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22A80U)));
    target(self);
}

// RVA 0x22C94; ?ToAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAXPEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
inline void LRPC_SYSTEM_HANDLE_DATA_ToAlpcHandleAttribute(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22C94U)));
    target(self, p0);
}

// RVA 0x22CD8; ?DropMsgAttributes@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@K@Z; PDB internal.
inline void LRPC_CASSOCIATION_DropMsgAttributes(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22CD8U)));
    target(self, p0, p1);
}

// RVA 0x22E40; ?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22E40U)));
    return target(self, p0, p1, p2);
}

// RVA 0x23200; ?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23200U)));
    return target(self, p0, p1, p2);
}

// RVA 0x23470; ?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23470U)));
    return target(self, p0);
}

// RVA 0x235D0; ?DoAsyncSend@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAsyncSend(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x235D0U)));
    return target(self, p0);
}

// RVA 0x23B80; ?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23B80U)));
    return target(self, p0, p1);
}

// RVA 0x23E44; ?AskForReservedMessage@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AskForReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23E44U)));
    return target(self);
}

// RVA 0x24000; ?AlpcNonPipeSend@LRPC_BASE_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcNonPipeSend(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24000U)));
    return target(self);
}

// RVA 0x24068; ?AlpcSend@LRPC_BASE_CCALL@@QEAAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcSend(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24068U)));
    return target(self, p0, p1);
}

// RVA 0x24378; ?RpcpLogCorrelation@@YAXAEBU_GUID@@0@Z; PDB internal.
inline void global_RpcpLogCorrelation(const void* p0, const void* p1) {
    using Fn = void (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24378U)));
    target(p0, p1);
}

// RVA 0x243A0; ?MessageReceivedWithClosePending@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x243A0U)));
    target(self);
}

// RVA 0x24464; ?SendCausalFlowListForCleanup@LRPC_CASSOCIATION@@QEAAXPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SendCausalFlowListForCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24464U)));
    target(self, p0);
}

// RVA 0x24524; ?Complete@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Complete(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24524U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x24748; ?InvokeCallback@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_InvokeCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24748U)));
    target(self);
}

// RVA 0x2476C; ?AddEEInfoFromThread@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_AddEEInfoFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2476CU)));
    target(self);
}

// RVA 0x247B4; ?CompleteOnePart@CLIENT_IO_PROVIDER@@QEAAXXZ; PDB internal.
inline void CLIENT_IO_PROVIDER_CompleteOnePart(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x247B4U)));
    target(self);
}

// RVA 0x2482C; ?RpcpCloneCurrentEEInfoChain@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpCloneCurrentEEInfoChain() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2482CU)));
    return target();
}

// RVA 0x2487C; ?FindOrCreateCausalFlow@LRPC_BINDING_HANDLE@@AEAAJPEAPEAVLRPC_CAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_FindOrCreateCausalFlow(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2487CU)));
    return target(self, p0);
}

// RVA 0x249E8; ?InitializeAsyncLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeAsyncLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x249E8U)));
    return target();
}

// RVA 0x24AA0; ?AllocateCall@LRPC_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_CAUSAL_FLOW@@PEAPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24AA0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x25070; ?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25070U)));
    return target(self, p0);
}

// RVA 0x26450; ?DriveStateForward@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForward(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26450U)));
    return target(self, p0, p1, p2);
}

// RVA 0x27278; ?RegisterCallForCancels@LRPC_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_RegisterCallForCancels(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27278U)));
    return target(self);
}

// RVA 0x27334; ?FullReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27334U)));
    target(self);
}

// RVA 0x27370; ?EnableAsyncIfNecessary@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_EnableAsyncIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27370U)));
    return target(self);
}

// RVA 0x2742C; ?CloneEEInfoChain@@YAJPEAUtagExtendedErrorInfo@@KPEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoChain(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2742CU)));
    return target(p0, p1, p2);
}

// RVA 0x276F8; ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_b92637d6c3bf3f1b(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x276F8U)));
    return target(self, p0);
}

// RVA 0x27770; ?PickAssociation@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PickAssociation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27770U)));
    return target(self);
}

// RVA 0x27F70; ?DispatchToStubWithObject@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@PEAVRPC_UUID@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWithObject(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27F70U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x28668; ?AllocateExtendedErrorInfoRecord@@YAPEAUtagExtendedErrorInfo@@K@Z; PDB internal.
[[nodiscard]] inline void* global_AllocateExtendedErrorInfoRecord(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28668U)));
    return target(p0);
}

// RVA 0x286E8; ?InitializePrivateEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_InitializePrivateEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x286E8U)));
    target(p0);
}

// RVA 0x28738; ?AddPrivateRecord@@YAJPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AddPrivateRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28738U)));
    return target(p0);
}

// RVA 0x28780; ?FreeObject@LRPC_SCALL@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28780U)));
    target(self);
}

// RVA 0x28C20; ?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28C20U)));
    return target(self, p0);
}

// RVA 0x28CB8; ?BeginNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_BeginNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28CB8U)));
    target(self);
}

// RVA 0x28DF0; ?AddReference@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28DF0U)));
    return target(self);
}

// RVA 0x28F08; ?Increment@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Increment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28F08U)));
    return target(self);
}

// RVA 0x29160; ?RpcpErrorAddRecord@@YAXKJGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_2(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29160U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x29284; ?ConvertPublicStringToPrivateString@@YAJPEAGPEAUtagEEUString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29284U)));
    return target(p0, p1);
}

// RVA 0x29330; ?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29330U)));
    return target(self, p0);
}

// RVA 0x29668; ?Connect@LRPC_CASSOCIATION@@QEAAJPEAVLRPC_CLIENT_IO@@HKPEAVLPC_NORMALIZED_SID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_Connect(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29668U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x29BE0; ?GetShutdownError@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_GetShutdownError(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29BE0U)));
    return target(self);
}

// RVA 0x29C2C; ?ImpersonateClient@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClient(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29C2CU)));
    return target(self, p0);
}

// RVA 0x29EA8; ?EndCall@RPC_INTERFACE@@QEAAXIH@Z; PDB internal.
inline void RPC_INTERFACE_EndCall(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29EA8U)));
    target(self, p0, p1);
}

// RVA 0x29EF0; ?EndNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_EndNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29EF0U)));
    target(self);
}

// RVA 0x2A028; ?SetAssociation@LRPC_BASE_CCALL@@QEAAXPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_SetAssociation(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A028U)));
    target(self, p0);
}

// RVA 0x2A0A4; ?RpcpSetEEInfoUnsafe@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpSetEEInfoUnsafe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A0A4U)));
    target(p0);
}

// RVA 0x2A0E0; ?RpcpGetAndClearEEInfoFromThread@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndClearEEInfoFromThread() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A0E0U)));
    return target();
}

// RVA 0x2A110; ?RpcpGetThreadPointer@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadPointer() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A110U)));
    return target();
}

// RVA 0x2A154; ?BaseBindingCopy@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BaseBindingCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A154U)));
    return target(self, p0);
}

// RVA 0x2A780; ?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A780U)));
    return target(self, p0, p1);
}

// RVA 0x2ACB0; ?NdrSend@@YAJPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrSend(void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2ACB0U)));
    return target(p0, p1, p2);
}

// RVA 0x2B198; ?GarbageCollectionNeeded@@YAHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GarbageCollectionNeeded(std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B198U)));
    return target(p0, p1);
}

// RVA 0x2B2E0; ?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B2E0U)));
    return target(self, p0, p1);
}

// RVA 0x2B380; ?TriggerCloseClientPort@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_TriggerCloseClientPort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B380U)));
    target(self);
}

// RVA 0x2B438; ?DeleteElement@HANDLE_TABLE@@QEAAXK@Z; PDB internal.
inline void HANDLE_TABLE_DeleteElement(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B438U)));
    target(self, p0);
}

// RVA 0x2B45C; ?DuplicateSID@@YAPEAXQEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateSID(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B45CU)));
    return target(p0);
}

// RVA 0x2B850; ?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B850U)));
    target(self, p0);
}

// RVA 0x2BBB0; ?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BBB0U)));
    target(self);
}

// RVA 0x2BF9C; ?BaseUnbind@LRPC_BASE_BINDING_HANDLE@@QEAAXHPEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BaseUnbind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BF9CU)));
    target(self, p0, p1);
}

// RVA 0x2C260; ?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C260U)));
    target(self);
}

// RVA 0x2C290; ?FreeCachedCalls@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C290U)));
    target(self);
}

// RVA 0x2C3B0; ?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C3B0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x2C850; ?SetAuthInformation@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C850U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x2D374; ?CreateBindingHandle@DCE_BINDING@@QEAAPEAVBINDING_HANDLE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_CreateBindingHandle(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D374U)));
    return target(self, p0);
}

// RVA 0x2D4F0; ?LrpcCreateBindingHandle@@YAJPEAPEAVBINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcCreateBindingHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D4F0U)));
    return target(p0);
}

// RVA 0x2DAF0; ?DuplicateString@@YAPEAGPEBG@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DAF0U)));
    return target(p0);
}

// RVA 0x2E270; ?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E270U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2E80C; ?CleanupBindingsUsedForBind@LRPC_CASSOCIATION@@AEAAXHPEAPEAVLRPC_BINDING@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CleanupBindingsUsedForBind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E80CU)));
    target(self, p0, p1);
}

// RVA 0x2E8B8; ?CreateLrpcBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateLrpcBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E8B8U)));
    return target(p0, p1, p2);
}

// RVA 0x30280; ?FreeWrapper@@YAXPEAX@Z; PDB internal.
inline void global_FreeWrapper(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30280U)));
    target(p0);
}

// RVA 0x31560; ?DispatchToStub@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStub(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31560U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x32400; ?DispatchToStubWorker@RPC_INTERFACE@@AEAAJPEAU_RPC_MESSAGE@@IHPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWorker(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32400U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x32AA4; ?ClearThreadSecurityContext@@YAPEAVSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_ClearThreadSecurityContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32AA4U)));
    return target();
}

// RVA 0x32AD4; ?RpcpGetThreadContext@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32AD4U)));
    return target();
}

// RVA 0x32B00; ?DispatchRequest@LRPC_SCALL@@QEAAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_DispatchRequest(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32B00U)));
    return target(self, p0);
}

// RVA 0x33F80; ?ThreadSelf@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_ThreadSelf() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33F80U)));
    return target();
}

// RVA 0x34A10; ?RpcpPurgeEEInfoFromThreadIfNecessary@@YAXPEAVTHREAD@@@Z; PDB internal.
inline void global_RpcpPurgeEEInfoFromThreadIfNecessary(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34A10U)));
    target(p0);
}

// RVA 0x34B60; ?LrpcIoComplete@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_ALPC@@1@Z; PDB internal.
inline void global_LrpcIoComplete(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34B60U)));
    target(p0, p1, p2, p3);
}

// RVA 0x35200; ?Free@BCACHE@@QEAAXPEAX@Z; PDB internal.
inline void BCACHE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35200U)));
    target(self, p0);
}

// RVA 0x35530; ?RevertToSelf@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35530U)));
    return target(self);
}

// RVA 0x3559C; ?RpcFreeLrpcAddressBuffer@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_RpcFreeLrpcAddressBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3559CU)));
    target(self, p0);
}

// RVA 0x35990; ?ProcessIO@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_ProcessIO(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35990U)));
    target(self, p0);
}

// RVA 0x36750; ?HandleRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@0H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRequest(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36750U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x370A0; ?RpcFreeBuffer@@YAXPEAX@Z; PE export.
inline void global_RpcFreeBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x370A0U)));
    target(p0);
}

// RVA 0x370C0; ?RpcpConvertToLongRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpConvertToLongRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x370C0U)));
    return target();
}

// RVA 0x372A0; ?SingleThreadedAddReference@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x372A0U)));
    target(self);
}

// RVA 0x373A0; ?DoSyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x373A0U)));
    return target(self, p0);
}

// RVA 0x375B0; ?DoSecurityCallbackHelper@RPC_INTERFACE@@QEAAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSecurityCallbackHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x375B0U)));
    return target(self, p0, p1);
}

// RVA 0x377B4; ?AllocateCall@LRPC_SASSOCIATION@@AEAAJPEAPEAVLRPC_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x377B4U)));
    return target(self, p0, p1);
}

// RVA 0x37D38; ?UnlockCompletionListZone@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_UnlockCompletionListZone(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37D38U)));
    target(self);
}

// RVA 0x37E50; ?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37E50U)));
    return target(self, p0);
}

// RVA 0x38184; ?RpcpErrorAddRecord@@YAXKJGHPEAUtagParam@@@Z; PDB internal.
inline void global_RpcpErrorAddRecord_3(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38184U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x382C8; ?DoCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x382C8U)));
    target(self, p0, p1);
}

// RVA 0x38328; ?RememberCall@SecurityCacheEntry@@QEAAXKK@Z; PDB internal.
inline void SecurityCacheEntry_RememberCall(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38328U)));
    target(self, p0, p1);
}

// RVA 0x386DC; ?SetFaultPacket@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetFaultPacket(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x386DCU)));
    target(p0, p1, p2, p3);
}

// RVA 0x387A0; ?MessageReceived@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x387A0U)));
    target(self);
}

// RVA 0x388D0; ?IsBufferInCompletionList@LRPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_IsBufferInCompletionList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x388D0U)));
    return target(self, p0);
}

// RVA 0x388FC; ?ProcessCausalFlowGapBatch@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapBatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x388FCU)));
    target(self, p0);
}

// RVA 0x38A0C; ?FreeEmergencyOrNormalMessage@@YAXPEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38A0CU)));
    target(p0);
}

// RVA 0x38A34; ?SendReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38A34U)));
    target(self);
}

// RVA 0x38C10; ?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38C10U)));
    return target(self, p0);
}

// RVA 0x38CA0; ?RpcpAlpcpGetHeaderSize@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RpcpAlpcpGetHeaderSize(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38CA0U)));
    return target(p0);
}

// RVA 0x38D0C; ?ReplyWithLargeData@LRPC_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithLargeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38D0CU)));
    return target(self);
}

// RVA 0x38E50; ?IoCompleted@LRPC_CASSOCIATION@@QEAAXPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_IoCompleted(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38E50U)));
    target(self, p0);
}

// RVA 0x39668; ?IsPortWithSharedSection@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsPortWithSharedSection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39668U)));
    return target(p0);
}

// RVA 0x396C4; ?RpcpPurgeEEInfo@@YAXXZ; PDB internal.
inline void global_RpcpPurgeEEInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x396C4U)));
    target();
}

// RVA 0x39740; ?HandleReply@LRPC_CASSOCIATION@@QEAAHJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39740U)));
    return target(self, p0, p1, p2);
}

// RVA 0x397C4; ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_FAST_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@PEAPEAVLRPC_FAST_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x397C4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x39C84; ?PrepareIterationInternal@LPC_NORMALIZED_SID@@AEAAJPEAV1@PEAVLRPC_CASSOCIATION@@HPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_PrepareIterationInternal(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39C84U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x39D50; ?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39D50U)));
    return target(self, p0, p1);
}

// RVA 0x39F94; ?AsyncCliCallStateInCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateInCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39F94U)));
    return target(p0);
}

// RVA 0x39FE8; ?HandleBindRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleBindRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39FE8U)));
    target(self, p0, p1, p2);
}

// RVA 0x3A0DC; ?AddBinding@LRPC_SASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A0DCU)));
    return target(self, p0);
}

// RVA 0x3A6F4; ?SetDropMsgAttributes@@YAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@K@Z; PDB internal.
inline void global_SetDropMsgAttributes(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A6F4U)));
    target(p0, p1);
}

// RVA 0x3A790; ?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A790U)));
    return target(self, p0);
}

// RVA 0x3A85C; ?ReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_ReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A85CU)));
    target(self);
}

// RVA 0x3A8A8; ?ResolveEndpoint@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAVLRPC_CLIENT_IO@@PEAU_RPC_CLIENT_INTERFACE@@HK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveEndpoint(void* self, void* p0, void* p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A8A8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x3AC44; ?SubmitResolveEndpointRequest@LRPC_BASE_BINDING_HANDLE@@QEAAJHPEAUCLIENT_AUTH_INFO@@PEAVRPC_UUID@@PEAU_RPC_CLIENT_INTERFACE@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SubmitResolveEndpointRequest(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AC44U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x3AF18; ?Register@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Register(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AF18U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x3B188; ?ResetLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_ResetLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B188U)));
    target(self);
}

// RVA 0x3B388; ?ResolveEndpoint@EP_LOOKUP_DATA@@QEAAJPEAG00IKKPEAVRPC_HTTP_RDR_DATA@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ResolveEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B388U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x3B6C0; ?LookupNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_LookupNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B6C0U)));
    return target(self);
}

// RVA 0x3BFB8; ?ProcessNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ProcessNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BFB8U)));
    return target(self);
}

// RVA 0x3C53C; ?CompleteOnePart@LRPC_BASE_BINDING_HANDLE@@QEAAXJJPEAVLRPC_CLIENT_IO@@HHPEAG@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C53CU)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x3C680; ?CommonInit@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_CommonInit(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C680U)));
    target(self);
}

// RVA 0x3C924; ?ValidateSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@HPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSecurityQOS(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C924U)));
    return target(p0, p1, p2);
}

// RVA 0x3D008; ?SetObjectUuid@BINDING_HANDLE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void BINDING_HANDLE_SetObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D008U)));
    target(self, p0);
}

// RVA 0x3D048; ?ReturnLookupValues@EP_LOOKUP_DATA@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ReturnLookupValues(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D048U)));
    return target(self, p0);
}

// RVA 0x3D4F0; ?RpcpErrorAddRecord@@YAXKJGPEAG0KK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_4(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D4F0U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x3D600; ?ResolveEndpointComplete@LRPC_BASE_BINDING_HANDLE@@QEAAXJ@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_ResolveEndpointComplete(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D600U)));
    target(self, p0);
}

// RVA 0x3D788; ?SetAuthInformation@@YAJPEAXPEAGPEAUCLIENT_AUTH_INFO@@KPEAVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetAuthInformation(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D788U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x3DBC8; ?LookupNotifyRoutine@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupNotifyRoutine(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DBC8U)));
    target(self);
}

// RVA 0x3E01C; ?Attach@CHeapUnicode@@QEAAJPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapUnicode_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E01CU)));
    return target(self, p0);
}

// RVA 0x3E070; ?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E070U)));
    return target(self, p0);
}

// RVA 0x3E0D0; ?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E0D0U)));
    return target(self, p0);
}

// RVA 0x3E250; ?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E250U)));
    return target(self, p0);
}

// RVA 0x3E2F0; ?InquireBinding@RPC_ADDRESS@@QEAAPEAVBINDING_HANDLE@@PEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_InquireBinding(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E2F0U)));
    return target(self, p0);
}

// RVA 0x3E4C0; ?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E4C0U)));
    return target(self, p0);
}

// RVA 0x3E520; ?StringCopyEscapeCharacters@@YAPEAGPEAG0@Z; PDB internal.
[[nodiscard]] inline void* global_StringCopyEscapeCharacters(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E520U)));
    return target(p0, p1);
}

// RVA 0x3E590; ?StringLengthWithEscape@@YAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StringLengthWithEscape(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E590U)));
    return target(p0);
}

// RVA 0x3E5E8; ?EnforceInterfaceSecurityDescriptor@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_EnforceInterfaceSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E5E8U)));
    return target(self, p0);
}

// RVA 0x3E9EC; ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_ConvertFromString(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E9ECU)));
    return target(self, p0);
}

// RVA 0x3EFF0; ?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EFF0U)));
    return target(self, p0);
}

// RVA 0x3F024; ?DuplicateDceBinding@DCE_BINDING@@QEAAPEAV1@XZ; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_DuplicateDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F024U)));
    return target(self);
}

// RVA 0x3F1A0; ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_UUID_ConvertToString(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F1A0U)));
    return target(self, p0);
}

// RVA 0x3F650; ?StringBindingCompose@DCE_BINDING@@QEAAPEAGPEAVRPC_UUID@@H@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_StringBindingCompose(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F650U)));
    return target(self, p0, p1);
}

// RVA 0x40BE0; ?NdrpValidateMesHandleReturnStatus@@YAJPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateMesHandleReturnStatus(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40BE0U)));
    return target(p0);
}

// RVA 0x40C30; ?NdrpHandleAllocate@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpHandleAllocate(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40C30U)));
    return target(p0);
}

// RVA 0x40DD4; ?PerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40DD4U)));
    return target();
}

// RVA 0x41758; ?RpcpGetDefaultSecurityProviderInfo@@YAXXZ; PDB internal.
inline void global_RpcpGetDefaultSecurityProviderInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41758U)));
    target();
}

// RVA 0x41B10; ?W2AAttachHelper@@YAJPEBGPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_W2AAttachHelper(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41B10U)));
    return target(p0, p1);
}

// RVA 0x41BD0; ?I_NdrMesMessageInit@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_I_NdrMesMessageInit(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41BD0U)));
    target(p0);
}

// RVA 0x42290; ?CreateDummyResourceManagerIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_CreateDummyResourceManagerIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42290U)));
    return target();
}

// RVA 0x422E8; ?RpcpCreateResourceManager@@YAJPEAPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateResourceManager(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x422E8U)));
    return target(p0);
}

// RVA 0x42618; ?Convert@CNlDelUnicodeAnsi@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CNlDelUnicodeAnsi_Convert(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42618U)));
    return target(self);
}

// RVA 0x42AEC; ?A2WAttachHelper@@YAJPEADPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_A2WAttachHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42AECU)));
    return target(p0, p1);
}

// RVA 0x42B90; ?GetDefaultLevel@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultLevel() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42B90U)));
    return target();
}

// RVA 0x42CE8; ?NDRSConvertUserContextToContextHandle@@YAPEAVServerContextHandle@@PEAVSCALL@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NDRSConvertUserContextToContextHandle(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42CE8U)));
    return target(p0, p1);
}

// RVA 0x42F30; ?InvalidHandle@GENERIC_OBJECT@@QEAAIH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t GENERIC_OBJECT_InvalidHandle(void* self, std::int32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42F30U)));
    return target(self, p0);
}

// RVA 0x42F58; ?InquirePrincipalName@RPC_SERVER@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquirePrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42F58U)));
    return target(self, p0, p1);
}

// RVA 0x43004; ?IsStdCredsSecurityProvider@CLIENT_AUTH_INFO@@SAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsStdCredsSecurityProvider(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43004U)));
    return target(p0);
}

// RVA 0x433A0; ?I_RpcOpenClientThread@@YAJPEAXKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcOpenClientThread(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x433A0U)));
    return target(p0, p1, p2);
}

// RVA 0x43580; ?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43580U)));
    return target(self, p0);
}

// RVA 0x436B0; ?BindingAndIfToTower@@YAJPEAX0PEAPEAU_twr_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BindingAndIfToTower(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x436B0U)));
    return target(p0, p1, p2);
}

// RVA 0x43BA4; ?CancelCall@LRPC_BASE_CCALL@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_CancelCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43BA4U)));
    target(self);
}

// RVA 0x43CE0; ?AlpcSendCancelMessage@LRPC_CASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcSendCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43CE0U)));
    target(self, p0);
}

// RVA 0x444A8; ?InterfaceExported@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InterfaceExported(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x444A8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x44504; ?FindOrCreateInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterface(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44504U)));
    return target(self, p0, p1);
}

// RVA 0x44770; ?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_TransSecondary(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44770U)));
    return target(self, p0, p1);
}

// RVA 0x447D4; ?UnicodeToAnsiString@@YAPEAEPEBGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* global_UnicodeToAnsiString(const void* p0, void* p1) {
    using Fn = void* (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x447D4U)));
    return target(p0, p1);
}

// RVA 0x44890; ?InterfaceExported@RPC_INTERFACE@@QEAAJPEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InterfaceExported(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44890U)));
    return target(self, p0, p1, p2);
}

// RVA 0x44A0C; ?DeactivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXHHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroup(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44A0CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x44F9C; ?ActivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ActivateInterfaceGroup(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44F9CU)));
    return target(self, p0, p1);
}

// RVA 0x45534; ?UseRpcProtocolSequence@RPC_SERVER@@QEAAJPEAG0I0PEAXKKPEAPEAGHPEAVMTMLinkSymmetric@@PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UseRpcProtocolSequence(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45534U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x45ED4; ?AstLogRpcUseProtocolSequence@@YAXPEAGPEAX00@Z; PDB internal.
inline void global_AstLogRpcUseProtocolSequence(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45ED4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x46030; ?LrpcCreateRpcAddress@@YAPEAVRPC_ADDRESS@@XZ; PDB internal.
[[nodiscard]] inline void* global_LrpcCreateRpcAddress() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46030U)));
    return target();
}

// RVA 0x460C4; ?SetEndpointAndStuff@RPC_ADDRESS@@QEAAJPEAG00IIPEAXKKPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SetEndpointAndStuff(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6, std::uint32_t p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x460C4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x46158; ?AddAddress@RPC_SERVER@@QEAAHPEAVRPC_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AddAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46158U)));
    return target(self, p0);
}

// RVA 0x46414; ?SameEndpointAndProtocolSequence@RPC_ADDRESS@@QEAAHPEAG00@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameEndpointAndProtocolSequence(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46414U)));
    return target(self, p0, p1, p2);
}

// RVA 0x46838; ?IdlePeriodInSeconds@RPCP_INTERFACE_GROUP@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t RPCP_INTERFACE_GROUP_IdlePeriodInSeconds(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46838U)));
    return target(self);
}

// RVA 0x468B4; ?CloseInterfaceGroup@RPC_SERVER@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CloseInterfaceGroup(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x468B4U)));
    return target(self, p0);
}

// RVA 0x46A70; ?CancelIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_CancelIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46A70U)));
    target(self);
}

// RVA 0x46B14; ?InquireBindings@RPC_SERVER@@QEAAJPEAPEAU_RPC_BINDING_VECTOR@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireBindings(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46B14U)));
    return target(self, p0, p1, p2);
}

// RVA 0x46CEC; ?InquireBindingSkipRpcAddress@@YAHPEAVRPC_ADDRESS@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InquireBindingSkipRpcAddress(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46CECU)));
    return target(p0, p1, p2);
}

// RVA 0x46F2C; ?GetCurrentUserSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetCurrentUserSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46F2CU)));
    return target(p0);
}

// RVA 0x470D4; ?InitializeServerSideCellHeapIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerSideCellHeapIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x470D4U)));
    return target();
}

// RVA 0x470FC; ?EquivalentDynamicEndpoint@RPC_ADDRESS@@QEAAJPEAG0PEAU_SECURITY_DESCRIPTOR@@KPEAVRPCP_INTERFACE_GROUP@@IPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_EquivalentDynamicEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x470FCU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x47AA0; ?LoadableTransportInfo@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadableTransportInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47AA0U)));
    return target(p0, p1);
}

// RVA 0x47B44; ?MapProtocol@LOADABLE_TRANSPORT@@QEAAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LOADABLE_TRANSPORT_MapProtocol(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47B44U)));
    return target(self, p0, p1);
}

// RVA 0x47E10; ?NMP_ConnectionQueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47E10U)));
    return target(p0, p1);
}

// RVA 0x47F4C; ?MapProtseq@@YAHPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47F4CU)));
    return target(p0);
}

// RVA 0x48018; ?WS_TransportLoad@@YAPEBURPC_CONNECTION_TRANSPORT@@H@Z; PDB internal.
[[nodiscard]] inline const void* global_WS_TransportLoad(std::int32_t p0) {
    using Fn = const void* (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48018U)));
    return target(p0);
}

// RVA 0x480B0; ?RPC_WSAStartup@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_WSAStartup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x480B0U)));
    return target();
}

// RVA 0x4811C; ?SetDebugClientCallInformation@CCALL@@IEAAJPEAPEAUtagDebugClientCallInfo@@PEAHPEAPEAUtagDebugCallTargetInfo@@1PEAU_RPC_MESSAGE@@PEAUtagDebugThreadInfo@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CCALL_SetDebugClientCallInformation(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4811CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x4825C; ?AllocateCell@CellHeap@@QEAAPEAUtagDebugFreeCell@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* CellHeap_AllocateCell(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4825CU)));
    return target(self, p0);
}

// RVA 0x483F0; ?TCP_ServerListenEx@@YAJPEAXPEAGPEAPEAGI0KKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListenEx(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::int32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x483F0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x48BB0; ?WS_ServerListenCommon@@YAJPEAUWS_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ServerListenCommon(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48BB0U)));
    return target(p0, p1);
}

// RVA 0x48FC0; ?NdrpConformantVaryingArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48FC0U)));
    return target(p0, p1);
}

// RVA 0x49130; ?NdrpConformantStringMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49130U)));
    return target(p0, p1);
}

// RVA 0x49530; ?NdrpConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantStringUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49530U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x49F10; ?NdrpComplexArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49F10U)));
    return target(p0, p1);
}

// RVA 0x4A734; ?FixWireRepForDComVerGTE54@@YAHPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixWireRepForDComVerGTE54(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A734U)));
    return target(p0);
}

// RVA 0x4A8B0; ?NdrpConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A8B0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x4AD5C; ?NdrpCheckBound@@YAXKI@Z; PDB internal.
inline void global_NdrpCheckBound(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AD5CU)));
    target(p0, p1);
}

// RVA 0x4AE40; ?NdrpArrayDimensions@@YAJPEAU_MIDL_STUB_MESSAGE@@PEBEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayDimensions(void* p0, const void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AE40U)));
    return target(p0, p1, p2);
}

// RVA 0x4B204; ?NdrpUnionMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpUnionMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = std::uint32_t (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B204U)));
    return target(p0, p1, p2);
}

// RVA 0x4B540; ?NdrSupplementMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSupplementMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B540U)));
    return target(p0, p1);
}

// RVA 0x4B5E0; ?NdrpPointerMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B5E0U)));
    return target(p0, p1, p2);
}

// RVA 0x4B860; ?NdrTypeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrTypeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B860U)));
    return target(p0, p1);
}

// RVA 0x4BC00; ?NdrpRangeMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BC00U)));
    return target(p0, p1, p2);
}

// RVA 0x4BC2C; ?NdrpGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BC2CU)));
    return target(p0, p1);
}

// RVA 0x4BD40; ?NdrpAllocPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpAllocPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BD40U)));
    target(p0, p1);
}

// RVA 0x4BEC0; ?Ndr64RangeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64RangeUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BEC0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4D040; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_2147b9b75482b5d1(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D040U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4D164; ?NdrpUnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionMarshall(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D164U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x4D350; ?NdrSupplementMarshal@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementMarshal(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D350U)));
    return target(p0, p1, p2);
}

// RVA 0x4D5E0; ?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D5E0U)));
    target(self, p0);
}

// RVA 0x4DF50; ?NdrpEmbeddedPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DF50U)));
    return target(p0, p1, p2);
}

// RVA 0x4E3E0; ?NdrpPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_NdrpPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E3E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4E760; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__197cd76b05addfb4(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E760U)));
    target(p0, p1, p2, p3);
}

// RVA 0x50D90; ?Ndr64SimpleStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50D90U)));
    target(p0, p1, p2);
}

// RVA 0x514DC; ?NdrpValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_NdrpValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x514DCU)));
    target(p0);
}

// RVA 0x5151C; ?NdrpCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5151CU)));
    target(p0);
}

// RVA 0x51C40; ?NdrpComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51C40U)));
    target(p0, p1, p2);
}

// RVA 0x52480; ?NdrpConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52480U)));
    target(p0, p1, p2);
}

// RVA 0x52B90; ?ULongAdd@@YAJKKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ULongAdd(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52B90U)));
    return target(p0, p1, p2);
}

// RVA 0x52BB0; ?Ndr64pPointerLayoutBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutBufferSize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52BB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x53210; ?Ndr64UDTSimpleTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53210U)));
    target(p0, p1);
}

// RVA 0x53720; ?Ndr64ConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53720U)));
    target(p0, p1, p2);
}

// RVA 0x539E0; ?Ndr64ConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x539E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x53B10; ?NdrpConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53B10U)));
    target(p0, p1, p2);
}

// RVA 0x53C80; ?Ndr64ConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53C80U)));
    target(p0, p1, p2);
}

// RVA 0x53DF0; ?Ndr64UnionMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UnionMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53DF0U)));
    target(p0, p1);
}

// RVA 0x54330; ?Ndr64UnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54330U)));
    target(p0, p1, p2);
}

// RVA 0x54630; ?Ndr64UDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54630U)));
    target(p0, p1, p2);
}

// RVA 0x54690; ?NdrpConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54690U)));
    target(p0, p1, p2);
}

// RVA 0x55560; ?Ndr64pCommonStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBUNDR64_STRING_HEADER_FORMAT@@_NI@Z; PDB internal.
inline void global_Ndr64pCommonStringUnmarshall(void* p0, void* p1, const void* p2, bool p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, bool, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55560U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x55B30; ?NdrpComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpComplexArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55B30U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x56870; ?Ndr64pPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56870U)));
    target(p0, p1, p2, p3);
}

// RVA 0x56A70; ?Ndr64ConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56A70U)));
    target(p0, p1, p2);
}

// RVA 0x56D70; ?Ndr64SimpleStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56D70U)));
    target(p0, p1, p2);
}

// RVA 0x57838; ?Ndr64pPointerLayoutMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57838U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x57B20; ?NdrpConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57B20U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x58180; ?Ndr64ConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58180U)));
    target(p0, p1, p2);
}

// RVA 0x58A78; ?NdrpCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58A78U)));
    target(p0, p1);
}

// RVA 0x58C98; ?GetVarianceDescriptor@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_GetVarianceDescriptor(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58C98U)));
    return target(p0, p1);
}

// RVA 0x58DBC; ?NdrpUnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE2@Z; PDB internal.
inline void global_NdrpUnionUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, const void* p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58DBCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x59290; ?EndContextIfNecessary@NDR_MINICOMPUTE_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_EndContextIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59290U)));
    target(self);
}

// RVA 0x59380; ?NdrpEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59380U)));
    target(p0);
}

// RVA 0x593B0; ?NdrpPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpPointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x593B0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x59D30; ?Ndr64ConformantStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59D30U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5A044; ?Ndr64pPointerLayoutUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutUnmarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A044U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5A200; ?NdrUDTSimpleTypeUnmarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A200U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x5A220; ?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A220U)));
    target(self, p0);
}

// RVA 0x5A59C; ?NdrpCheckPossibleIncorrectWireFormat@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEPEAW4UDTAlignmentWorkaroundAction@@@Z; PDB internal.
inline void global_NdrpCheckPossibleIncorrectWireFormat(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A59CU)));
    target(p0, p1, p2);
}

// RVA 0x5A654; ?GenericHandleUnbind@@YAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
inline void global_GenericHandleUnbind(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A654U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5C294; ?NdrpLoadNdrOleExtension@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpLoadNdrOleExtension() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C294U)));
    return target();
}

// RVA 0x5C690; ?NdrMarkNextActivePipe@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrMarkNextActivePipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C690U)));
    target(p0);
}

// RVA 0x5CAFC; ?NdrpEmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CAFCU)));
    target(p0, p1, p2);
}

// RVA 0x5CBCC; ?NdrSimpleTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@E@Z; PDB internal.
inline void global_NdrSimpleTypeConvert(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CBCCU)));
    target(p0, p1);
}

// RVA 0x5D020; ?NdrGetPartialBuffer@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrGetPartialBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D020U)));
    target(p0);
}

// RVA 0x60470; ?NdrSupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60470U)));
    target(p0, p1, p2);
}

// RVA 0x60C00; ?NdrpClientMiniComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpClientMiniComputeConformanceSetup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60C00U)));
    target(p0);
}

// RVA 0x60E90; ?NdrConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60E90U)));
    target(p0, p1, p2);
}

// RVA 0x60FB0; ?NdrPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60FB0U)));
    target(p0, p1, p2);
}

// RVA 0x61088; ?Ndr64OutInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAPEAE@Z; PDB internal.
inline void global_Ndr64OutInit(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61088U)));
    target(p0, p1, p2);
}

// RVA 0x61550; ?NdrUnmarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUnmarshallHandle(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61550U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x61994; ?NdrSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61994U)));
    target(p0, p1, p2, p3);
}

// RVA 0x61B90; ?Init@?$NDRHash@U_CONTEXT_HANDLE_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__CONTEXT_HANDLE_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61B90U)));
    return target(self);
}

// RVA 0x61C9C; ?NDRCContextUnmarshallInternal@@YAXPEAPEAXPEAX11K@Z; PDB internal.
inline void global_NDRCContextUnmarshallInternal(void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61C9CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x61F78; ?Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__FULL_PTR_TO_REFID_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61F78U)));
    return target(self);
}

// RVA 0x62074; ?Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__REFID_TO_FULLPTR_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62074U)));
    return target(self);
}

// RVA 0x62430; ?Ndr64ConformantArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62430U)));
    target(p0, p1, p2);
}

// RVA 0x62620; ?NdrFullPointerFree@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerFree(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62620U)));
    return target(p0, p1);
}

// RVA 0x626F0; ?Ndr64UnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x626F0U)));
    target(p0, p1, p2);
}

// RVA 0x62850; ?Ndr64SupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62850U)));
    target(p0, p1, p2);
}

// RVA 0x628D0; ?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x628D0U)));
    target(self, p0);
}

// RVA 0x62980; ?Ndr64EmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62980U)));
    target(p0, p1, p2);
}

// RVA 0x62B50; ?Ndr64ComplexStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62B50U)));
    target(p0, p1, p2);
}

// RVA 0x63790; ?Ndr64TopLevelPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63790U)));
    target(p0, p1, p2);
}

// RVA 0x63960; ?Ndr64SimpleStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63960U)));
    target(p0, p1, p2);
}

// RVA 0x63AA0; ?Ndr64ComplexArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63AA0U)));
    target(p0, p1, p2);
}

// RVA 0x64040; ?Ndr64ComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64040U)));
    target(p0, p1, p2);
}

// RVA 0x64620; ?Ndr64pMemoryIncrement@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXH@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pMemoryIncrement(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64620U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x64BC0; ?Ndr64PointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64BC0U)));
    target(p0, p1, p2);
}

// RVA 0x64ED0; ?Ndr64PointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64ED0U)));
    target(p0, p1, p2);
}

// RVA 0x652A4; ?Ndr64EnquePointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EnquePointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x652A4U)));
    target(p0, p1, p2);
}

// RVA 0x654E0; ?Ndr64ComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x654E0U)));
    target(p0, p1, p2);
}

// RVA 0x65AC0; ?Ndr64ComplexStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65AC0U)));
    target(p0, p1, p2);
}

// RVA 0x661A0; ?Ndr64UnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x661A0U)));
    target(p0, p1, p2);
}

// RVA 0x66420; ?Ndr64UDTSimpleTypeMarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66420U)));
    target(p0, p1, p2);
}

// RVA 0x66470; ?NdrpSimpleTypeLongMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeLongMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66470U)));
    target(p0, p1);
}

// RVA 0x664A0; ?NdrpSimpleTypeShortMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeShortMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x664A0U)));
    target(p0, p1);
}

// RVA 0x664D4; ?Ndr64pFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x664D4U)));
    target(p0, p1, p2);
}

// RVA 0x66648; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__f0ecb8b24690d07c(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66648U)));
    target(p0, p1, p2, p3);
}

// RVA 0x66874; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__b018809f79af3e48(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66874U)));
    target(p0, p1, p2, p3);
}

// RVA 0x66AA0; ?Ndr64pEnquePointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66AA0U)));
    target(p0, p1, p2);
}

// RVA 0x66CD0; ?Ndr64pEnquePointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66CD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x66F10; ?Dispatch@NDR_POINTER_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_POINTER_QUEUE_Dispatch(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66F10U)));
    target(self);
}

// RVA 0x671DC; ?NdrpPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x671DCU)));
    target(p0, p1, p2);
}

// RVA 0x675D0; ?Ndr64pRangeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x675D0U)));
    target(p0, p1, p2);
}

// RVA 0x67874; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_180cb70d44ae65c5(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67874U)));
    target(p0, p1, p2, p3);
}

// RVA 0x67990; ?NdrpUnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionBufferSize(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67990U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x67C40; ?NdrpSimpleTypeHyperMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeHyperMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67C40U)));
    target(p0, p1);
}

// RVA 0x67CA0; ?NdrpFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67CA0U)));
    target(p0, p1, p2);
}

// RVA 0x67ED4; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_6f0ae0ce6e728599(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67ED4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x67FE8; ?NdrpEnquePointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpEnquePointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67FE8U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x68380; ?Ndr64ComplexStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68380U)));
    target(p0, p1, p2);
}

// RVA 0x68A70; ?Ndr64SupplementMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SupplementMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68A70U)));
    target(p0, p1);
}

// RVA 0x68AEC; ?Ndr64pGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68AECU)));
    return target(p0, p1);
}

// RVA 0x68CD0; ?Ndr64ConformantVaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68CD0U)));
    target(p0, p1);
}

// RVA 0x68E60; ?Ndr64ComplexStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68E60U)));
    target(p0, p1);
}

// RVA 0x69580; ?Ndr64ComplexArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69580U)));
    target(p0, p1);
}

// RVA 0x69E80; ?Ndr64MesTypeEncode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBEPEBX@Z; PDB internal.
inline void global_Ndr64MesTypeEncode(void* p0, const void* p1, const void* p2, const void* p3, const void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69E80U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6A200; ?Ndr64pCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A200U)));
    target(p0);
}

// RVA 0x6A3F0; ?Ndr64pCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A3F0U)));
    target(p0);
}

// RVA 0x6A5C0; ?Ndr64pMesTypeInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PROC_CONTEXT@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64pMesTypeInit(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A5C0U)));
    target(p0, p1, p2);
}

// RVA 0x6A660; ?Ndr64MesTypeDecode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeDecode(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A660U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6A890; ?NdrpReadPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpReadPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A890U)));
    target(p0, p1);
}

// RVA 0x6A9D0; ?Ndr64pValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_Ndr64pValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9D0U)));
    target(p0);
}

// RVA 0x6AA20; ?Ndr64SupplementUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SupplementUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA20U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6AAA0; ?Ndr64TopLevelPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6B050; ?Ndr64ComplexStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B050U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6BB40; ?Ndr64SupplementMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BB40U)));
    target(p0, p1, p2);
}

// RVA 0x6BBC0; ?Ndr64TopLevelPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BBC0U)));
    target(p0, p1, p2);
}

// RVA 0x6BDC0; ?Ndr64SupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BDC0U)));
    target(p0, p1, p2);
}

// RVA 0x6BE40; ?Ndr64TopLevelPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BE40U)));
    target(p0, p1, p2);
}

// RVA 0x6C0D4; ?Ndr64XmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C0D4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6C740; ?Ndr64EmbeddedPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C740U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6CE10; ?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CE10U)));
    return target(self, p0, p1);
}

// RVA 0x6D2C0; ?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D2C0U)));
    return target(self, p0, p1);
}

// RVA 0x6D620; ?FreeObject@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D620U)));
    target(self);
}

// RVA 0x6D860; ?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D860U)));
    target(self);
}

// RVA 0x6D9E8; ?FreeAlpcSectionAndView@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeAlpcSectionAndView(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D9E8U)));
    target(self, p0);
}

// RVA 0x6DC20; ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_InsertView(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DC20U)));
    target(self, p0, p1);
}

// RVA 0x6DCD8; ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_IncreaseNumberOfItemsInCache(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DCD8U)));
    target(self);
}

// RVA 0x6DDAC; ?CloseSecurityContext@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_C_SECURITY_CONTEXT@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CloseSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DDACU)));
    target(self, p0);
}

// RVA 0x6DE50; ?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DE50U)));
    return target(self, p0);
}

// RVA 0x6E220; ?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E220U)));
    return target(self, p0);
}

// RVA 0x6E848; ?PrepareForCallbackIfNecessary@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E848U)));
    return target(self);
}

// RVA 0x6E908; ?AlpcSendWaitReceivePort@LRPC_SASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E908U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6E99C; ?SendReceiveLoop@LRPC_CALLBACK@@QEAAJHPEAU_RPC_SYNTAX_IDENTIFIER@@PEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@KHPEAVRPC_UUID@@PEAVLRPC_SBINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CALLBACK_SendReceiveLoop(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E99CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x6EFF0; ?Wait@SEMAPHORE_EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t SEMAPHORE_EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EFF0U)));
    return target(self, p0);
}

// RVA 0x6F020; ?DispatchCallback@@YAJPEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DispatchCallback(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F020U)));
    return target(p0, p1, p2);
}

// RVA 0x6F270; ?PrepareForCallbackIfNecessary@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F270U)));
    return target(self);
}

// RVA 0x6F314; ?PrepareForCallbackIfNecessary@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F314U)));
    return target(self);
}

// RVA 0x6F3B4; ?PrepareForCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F3B4U)));
    return target(self);
}

// RVA 0x6F56C; ?SaveClientToken@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SaveClientToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F56CU)));
    return target(self, p0);
}

// RVA 0x6F758; ?EnableCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_EnableCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F758U)));
    return target(self);
}

// RVA 0x6F7BC; ?EnableCallbacksIfNecessary@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_EnableCallbacksIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F7BCU)));
    target(self);
}

// RVA 0x6FDA0; ?CaptureThreadToken@@YAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureThreadToken(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FDA0U)));
    return target(p0, p1);
}

// RVA 0x6FE58; ?AddToFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_AddToFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FE58U)));
    target(self, p0);
}

// RVA 0x6FF7C; ?RestoreOldThreadToken@@YAXPEAX@Z; PDB internal.
inline void global_RestoreOldThreadToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FF7CU)));
    target(p0);
}

// RVA 0x70008; ?AddRecursiveCall@LRPC_BINDING_HANDLE@@QEAAHPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AddRecursiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70008U)));
    return target(self, p0);
}

// RVA 0x70070; ?Ndr64NonConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70070U)));
    target(p0, p1, p2);
}

// RVA 0x70130; ?Ndr64NonConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70130U)));
    target(p0, p1, p2);
}

// RVA 0x70190; ?Ndr64pCommonStringSize@@YAIPEAU_MIDL_STUB_MESSAGE@@PEAEPEBUNDR64_STRING_HEADER_FORMAT@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_Ndr64pCommonStringSize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70190U)));
    return target(p0, p1, p2);
}

// RVA 0x70288; ?SendBindNak@OSF_SCONNECTION@@QEAAHGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendBindNak(void* self, std::uint16_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70288U)));
    return target(self, p0, p1);
}

// RVA 0x703B4; ?ConnectionAborted@OSF_CCONNECTION@@QEAAXJH@Z; PDB internal.
inline void OSF_CCONNECTION_ConnectionAborted(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x703B4U)));
    target(self, p0, p1);
}

// RVA 0x705F0; ?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x705F0U)));
    return target(self, p0);
}

// RVA 0x706D0; ?ResolveBindingWorker@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBindingWorker(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x706D0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x7082C; ?FinishSecurityContextSetup@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAIPEAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_FinishSecurityContextSetup(void* self, void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7082CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x70B78; ?CheckForFailedThirdLeg@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CheckForFailedThirdLeg(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70B78U)));
    return target(self);
}

// RVA 0x70C08; ?SendFault@OSF_SCONNECTION@@QEAAXJHKG@Z; PDB internal.
inline void OSF_SCONNECTION_SendFault(void* self, std::int32_t p0, std::int32_t p1, std::uint32_t p2, std::uint16_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70C08U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x70E68; ?UpdateAdditionalSpaceForSecurity@SECURITY_CONTEXT@@QEAAXH@Z; PDB internal.
inline void SECURITY_CONTEXT_UpdateAdditionalSpaceForSecurity(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70E68U)));
    target(self, p0);
}

// RVA 0x70EC4; ?AcceptFirstTime@OSF_SCONNECTION@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70EC4U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x70FC8; ?CaptureModifiedId@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedId(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70FC8U)));
    return target(p0);
}

// RVA 0x71030; ?GetTokenStats@@YAJPEAU_TOKEN_STATISTICS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetTokenStats(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71030U)));
    return target(p0);
}

// RVA 0x710E0; ?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x710E0U)));
    return target(self);
}

// RVA 0x71270; ?AddActiveCall@OSF_CCONNECTION@@QEAAJKPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddActiveCall(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71270U)));
    return target(self, p0, p1);
}

// RVA 0x71318; ?AlterContextRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AlterContextRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71318U)));
    return target(self, p0, p1);
}

// RVA 0x71BDC; ?FreeCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_FreeCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71BDCU)));
    target(self);
}

// RVA 0x71D30; ?ActivateCallWithoutConnection@OSF_CCALL@@QEAAXPEAVOSF_BINDING_HANDLE@@H@Z; PDB internal.
inline void OSF_CCALL_ActivateCallWithoutConnection(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71D30U)));
    target(self, p0, p1);
}

// RVA 0x72360; ?FreeOldLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_FreeOldLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72360U)));
    target(self);
}

// RVA 0x72440; ?DereferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_DereferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72440U)));
    target(self);
}

// RVA 0x724BC; ?FindOrCreateToken@OSF_CASSOCIATION@@QEAAJPEAXPEAU_LUID@@PEAPEAVRPC_TOKEN@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_FindOrCreateToken(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x724BCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x725F0; ?AcquireTokenForTransport@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireTokenForTransport(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x725F0U)));
    return target(self, p0);
}

// RVA 0x72694; ?AcquireCredentialsForTokenIfNecessary@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireCredentialsForTokenIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72694U)));
    return target(self, p0);
}

// RVA 0x727F0; ?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x727F0U)));
    return target(self, p0);
}

// RVA 0x72AAC; ?AllocateCCall@OSF_BINDING_HANDLE@@QEAAJPEAPEAVOSF_CCALL@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72AACU)));
    return target(self, p0, p1, p2);
}

// RVA 0x734C8; ?InitCCallWithAssociation@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InitCCallWithAssociation(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x734C8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x736AC; ?AllocateOrInitCCall@OSF_CASSOCIATION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_AllocateOrInitCCall(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x736ACU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x741F8; ?AddReference@OSF_BINDING@@QEAAXXZ; PDB internal.
inline void OSF_BINDING_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x741F8U)));
    target(self);
}

// RVA 0x745C4; ?IsCertBasedAuthnService@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCertBasedAuthnService(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x745C4U)));
    return target(p0);
}

// RVA 0x745E0; ?CreateConnection@OSF_CASSOCIATION@@AEAAJPEAVOSF_BINDING_HANDLE@@HHHPEAPEAVOSF_CCALL@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CreateConnection(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3, void* p4, void* p5, std::int32_t p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x745E0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x74BE0; ?IsHttpTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsHttpTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74BE0U)));
    return target(self);
}

// RVA 0x74C10; ?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74C10U)));
    return target(self, p0, p1);
}

// RVA 0x74CDC; ?IsNamedPipeTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNamedPipeTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74CDCU)));
    return target(self);
}

// RVA 0x74D0C; ?IsNullEndpoint@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNullEndpoint(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74D0CU)));
    return target(self);
}

// RVA 0x75284; ?SupportedPContext@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContext(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75284U)));
    return target(self, p0, p1, p2);
}

// RVA 0x75424; ?Lock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75424U)));
    target(self);
}

// RVA 0x75560; ?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75560U)));
    return target(self, p0, p1);
}

// RVA 0x75AD4; ?SetActivityIDFromThread@CALL@@QEAAXXZ; PDB internal.
inline void CALL_SetActivityIDFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75AD4U)));
    target(self);
}

// RVA 0x75B0C; ?InitializeServerDLL@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerDLL() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75B0CU)));
    return target();
}

// RVA 0x75B54; ?InitializeRpcProtocolOfsClient@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolOfsClient() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75B54U)));
    return target();
}

// RVA 0x75C04; ?GetMaxRpcSize@@YAXXZ; PDB internal.
inline void global_GetMaxRpcSize() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75C04U)));
    target();
}

// RVA 0x75CB0; ?InitializeObjectDictionary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeObjectDictionary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75CB0U)));
    return target();
}

// RVA 0x75D18; ?RpcpLookupAccountName@@YAJPEBGPEAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountName(const void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75D18U)));
    return target(p0, p1, p2);
}

// RVA 0x75DBC; ?Query@SID_CACHE@@QEAAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Query(void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75DBCU)));
    return target(self, p0, p1);
}

// RVA 0x75ED4; ?RpcpLookupAccountNameDirect@@YAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountNameDirect(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75ED4U)));
    return target(p0, p1);
}

// RVA 0x76040; ?InitializeRpcServer@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcServer() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76040U)));
    return target();
}

// RVA 0x76228; ?Add@SID_CACHE@@QEAAJPEBGPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Add(void* self, const void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76228U)));
    return target(self, p0, p1, p2);
}

// RVA 0x76B90; ?InitializeRpcProtocolLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76B90U)));
    return target();
}

// RVA 0x76C74; ?IntLogBase2@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_IntLogBase2(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76C74U)));
    return target(p0);
}

// RVA 0x77028; ?ReferenceCredentials@CLIENT_AUTH_INFO@@QEBAXXZ; PDB internal.
inline void CLIENT_AUTH_INFO_ReferenceCredentials(const void* self) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77028U)));
    target(self);
}

// RVA 0x77040; ?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77040U)));
    return target(self, p0);
}

// RVA 0x77134; ?RpcpAsyncSetRuntimeInfo@@YAXPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
inline void global_RpcpAsyncSetRuntimeInfo(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77134U)));
    target(p0, p1);
}

// RVA 0x77190; ?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77190U)));
    target(self, p0, p1);
}

// RVA 0x771F0; ?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x771F0U)));
    target(self, p0, p1);
}

// RVA 0x77290; ?AbortAssociation@LRPC_CASSOCIATION@@QEAAXJ@Z; PDB internal.
inline void LRPC_CASSOCIATION_AbortAssociation(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77290U)));
    target(self, p0);
}

// RVA 0x7731C; ?ResetBindState@LRPC_FAST_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_ResetBindState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7731CU)));
    target(self, p0);
}

// RVA 0x77504; ?ProcessCausalFlowGapSingle@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOW_ELEMENT@@HPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapSingle(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77504U)));
    target(self, p0, p1, p2);
}

// RVA 0x775D8; ?RecordGapInFlow@LRPC_SCAUSAL_FLOW@@QEAAJKPEAVLRPC_SASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordGapInFlow(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x775D8U)));
    return target(self, p0, p1);
}

// RVA 0x7780C; ?FailQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXJH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_FailQueuedCalls(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7780CU)));
    target(self, p0, p1);
}

// RVA 0x779D4; ?SaveAsyncEpResolutionData@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SaveAsyncEpResolutionData(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x779D4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x77C20; ?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77C20U)));
    target(self, p0);
}

// RVA 0x77C80; ?ProcessCausalFlowGapThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessCausalFlowGapThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77C80U)));
    target(p0, p1);
}

// RVA 0x77DD0; ?DispatchQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXHKPEAH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_DispatchQueuedCalls(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77DD0U)));
    target(self, p0, p1, p2);
}

// RVA 0x78050; ?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78050U)));
    return target(self, p0);
}

// RVA 0x780FC; ?AsyncSendFailureAndAbort@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailureAndAbort(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x780FCU)));
    target(self, p0);
}

// RVA 0x7812C; ?AsyncSendFailure@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailure(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7812CU)));
    target(self, p0);
}

// RVA 0x78254; ?PrepareViewDataForFreeing@LRPC_SCALL@@AEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareViewDataForFreeing(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78254U)));
    return target(self, p0);
}

// RVA 0x78298; ?RpcpErrorAddRecord@@YAXKJGKFK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_5(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78298U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x78318; ?NukeStaleEEInfoIfNecessary@@YAXJ@Z; PDB internal.
inline void global_NukeStaleEEInfoIfNecessary(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78318U)));
    target(p0);
}

// RVA 0x78930; ?Ndr64SimpleTypeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEE@Z; PDB internal.
inline void global_Ndr64SimpleTypeUnmarshall(void* p0, void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78930U)));
    target(p0, p1, p2);
}

// RVA 0x78AA0; ?Ndr64UDTSimpleTypeUnmarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78AA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x78D70; ?Ndr64ComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78D70U)));
    target(p0, p1, p2, p3);
}

// RVA 0x79360; ?StringCharSearchWithEscape@@YAPEAGPEAGI@Z; PDB internal.
[[nodiscard]] inline void* global_StringCharSearchWithEscape(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79360U)));
    return target(p0, p1);
}

// RVA 0x793A0; ?Ndr64EmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x793A0U)));
    target(p0, p1, p2);
}

// RVA 0x79690; ?Ndr64SimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64SimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79690U)));
    target(p0, p1, p2, p3);
}

// RVA 0x79714; ?Ndr64pEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_Ndr64pEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79714U)));
    target(p0, p1, p2);
}

// RVA 0x79820; ?NdrComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79820U)));
    target(p0, p1, p2);
}

// RVA 0x79C20; ?Ndr64ComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79C20U)));
    target(p0, p1, p2, p3);
}

// RVA 0x79F7C; ?NewContext@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVMINICOMPUTE_QUEUE_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_NewContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79F7CU)));
    return target(self);
}

// RVA 0x79FD0; ?Ndr64pClientMiniComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pClientMiniComputeConformanceSetup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79FD0U)));
    target(p0);
}

// RVA 0x7A200; ?Ndr64PointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64PointerComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A200U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7A2B0; ?Ndr64ComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A2B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7A3C8; ?UnBlockNewCallsIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_UnBlockNewCallsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A3C8U)));
    target(self);
}

// RVA 0x7A400; ?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_SCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A400U)));
    target(self, p0, p1);
}

// RVA 0x7A750; ?DispatchRPCCall@OSF_SCALL@@QEAAHE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DispatchRPCCall(void* self, std::uint8_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A750U)));
    return target(self, p0);
}

// RVA 0x7A8F8; ?DispatchHelper@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DispatchHelper(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A8F8U)));
    target(self);
}

// RVA 0x7AD10; ?RevertToSelf@OSF_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AD10U)));
    return target(self);
}

// RVA 0x7AD80; ?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AD80U)));
    return target(self, p0, p1);
}

// RVA 0x7AE40; ?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AE40U)));
    return target(self, p0);
}

// RVA 0x7B2AC; ?SetSendBufferSizeIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B2ACU)));
    target(self);
}

// RVA 0x7B328; ?SendNextFragment@OSF_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendNextFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B328U)));
    return target(self);
}

// RVA 0x7B684; ?GetAdditionalSpaceForSecurity@OSF_SCALL@@QEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAdditionalSpaceForSecurity(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B684U)));
    return target(self);
}

// RVA 0x7B6A8; ?CleanupCallAndSendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_CleanupCallAndSendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B6A8U)));
    target(self, p0, p1);
}

// RVA 0x7B728; ?SendFragment@OSF_SCONNECTION@@QEAAJPEAUrpcconn_common@@IIIPEAEHPEAXPEAVOSF_SCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendFragment(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, std::int32_t p5, void* p6, void* p7, std::int32_t p8) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B728U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x7BB74; ?IsSecureSendFragment@OSF_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSecureSendFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BB74U)));
    return target(self);
}

// RVA 0x7BBA8; ?GetAuthLevel@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAuthLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BBA8U)));
    return target(self);
}

// RVA 0x7BBC8; ?CleanupCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BBC8U)));
    target(self);
}

// RVA 0x7BDCC; ?DeactivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DeactivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BDCCU)));
    target(self);
}

// RVA 0x7BDF4; ?SignOrSeal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SignOrSeal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BDF4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x7BF30; ?DeletePac@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_DeletePac(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BF30U)));
    target(self);
}

// RVA 0x7BF90; ?RpcpErrorAddRecord@@YAXKJGKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_6(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BF90U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x7BFD4; ?RevertToSelf@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_RevertToSelf(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BFD4U)));
    target(self);
}

// RVA 0x7C1E4; ?NdrReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@KH@Z; PDB internal.
inline void global_NdrReceive(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C1E4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7C3F4; ?NdrpRaisePipeException@@YAXPEAU_NDR_PIPE_DESC@@J@Z; PDB internal.
inline void global_NdrpRaisePipeException(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C3F4U)));
    target(p0, p1);
}

// RVA 0x7C884; ?GetImpersonationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetImpersonationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C884U)));
    return target(self);
}

// RVA 0x7CA48; ?LogEEInfoToEtw@@YAXXZ; PDB internal.
inline void global_LogEEInfoToEtw() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CA48U)));
    target();
}

// RVA 0x7CBA8; ?RemoveCredentialsFromCache@@YAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RemoveCredentialsFromCache(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CBA8U)));
    return target(p0);
}

// RVA 0x7CC3C; ?RegisterAuthInformation@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInformation(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CC3CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x7CD68; ?FindServerCredentials@@YAJP6AXPEAXPEAGKPEAPEAXPEAJ@Z0KK1PEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindServerCredentials(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CD68U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x7CFD0; ?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CFD0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x7D81C; ?AcquireCredentialsForClient@SECURITY_CREDENTIALS@@QEAAJPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_AcquireCredentialsForClient(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D81CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x7DA20; ?RegisterAuthInfoHelper@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInfoHelper(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DA20U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x7DC6C; ?FindSecurityPackage@@YAJKKPEAI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindSecurityPackage(std::uint32_t p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DC6CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7E0E4; ?InsureSecuritySupportLoaded@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InsureSecuritySupportLoaded() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E0E4U)));
    return target();
}

// RVA 0x7E274; ?RpcGetSecurityProviderInfo@@YAJKPEAPEAGPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcGetSecurityProviderInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E274U)));
    return target(p0, p1, p2);
}

// RVA 0x7E4A4; ?ReferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_ReferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E4A4U)));
    target(self);
}

// RVA 0x7E4FC; ?InitSecurityFunctionTable@@YAXPEAU_SECURITY_FUNCTION_TABLE_W@@0PEAVDLL@@@Z; PDB internal.
inline void global_InitSecurityFunctionTable(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E4FCU)));
    target(p0, p1, p2);
}

// RVA 0x7E7EC; ?AutoRegisterAuthSvc@RPC_SERVER@@QEAAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AutoRegisterAuthSvc(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E7ECU)));
    return target(self, p0, p1);
}

// RVA 0x7E89C; ?InquireDefaultPrincName@SECURITY_CREDENTIALS@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_InquireDefaultPrincName(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E89CU)));
    return target(self, p0);
}

// RVA 0x7E9F0; ?LogEEInfoRecordToEtw@@YAJPEAUtagRPC_ERROR_ENUM_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LogEEInfoRecordToEtw(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E9F0U)));
    return target(p0);
}

// RVA 0x7ED40; ?DuplicateAuthIdentity@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7ED40U)));
    return target(p0);
}

// RVA 0x7EDD4; ?ConvertPrivateEEInfoToPublicEEInfo@@YAJPEAUtagExtendedErrorInfo@@HPEAUtagRPC_EXTENDED_ERROR_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateEEInfoToPublicEEInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7EDD4U)));
    return target(p0, p1, p2);
}

// RVA 0x7EF98; ?ConvertPrivateParamToPublicParam@@YAJPEAUtagParam@@HPEAUtagRPC_EE_INFO_PARAM@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateParamToPublicParam(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7EF98U)));
    return target(p0, p1, p2);
}

// RVA 0x7F034; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEUString@@HPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F034U)));
    return target(p0, p1, p2);
}

// RVA 0x7F0C0; ?CompareAuthIdentity@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CompareAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F0C0U)));
    return target(p0, p1);
}

// RVA 0x7F2B0; ?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F2B0U)));
    target(self, p0);
}

// RVA 0x7FE80; ?Next@SIMPLE_DICT@@QEAAPEAXAEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Next(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FE80U)));
    return target(self, p0);
}

// RVA 0x7FEB0; ?Ndr64ConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FEB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x80360; ?Ndr64EmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80360U)));
    target(p0, p1);
}

// RVA 0x80650; ?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* OICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80650U)));
    return target(self);
}

// RVA 0x80710; ?Ndr64ConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80710U)));
    target(p0, p1, p2);
}

// RVA 0x80C50; ?Ndr64UnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnionUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80C50U)));
    target(p0, p1, p2, p3);
}

// RVA 0x81460; ?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81460U)));
    return target(self);
}

// RVA 0x8152C; ?BasePrepareCallForCaching@LRPC_BIND_CCALL@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_BasePrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8152CU)));
    return target(self);
}

// RVA 0x816CC; ?RemoveFromCausalFlowNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_RemoveFromCausalFlowNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x816CCU)));
    target(self);
}

// RVA 0x8172C; ?RemoveFromFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_RemoveFromFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8172CU)));
    target(self, p0);
}

// RVA 0x817B0; ?Ndr64SimpleStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SimpleStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x817B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x81C20; ?EndAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_EndAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81C20U)));
    target(self, p0);
}

// RVA 0x81D80; ?LookupBinding@LRPC_SASSOCIATION@@QEAAPEAVLRPC_SBINDING@@K@Z; PDB internal.
[[nodiscard]] inline void* LRPC_SASSOCIATION_LookupBinding(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81D80U)));
    return target(self, p0);
}

// RVA 0x81E60; ?StringCopyWithEscape@@YAXPEAG0@Z; PDB internal.
inline void global_StringCopyWithEscape(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81E60U)));
    target(p0, p1);
}

// RVA 0x81EE0; ?BeginAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_BeginAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81EE0U)));
    target(self, p0);
}

// RVA 0x82050; ?Ndr64EmbeddedPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82050U)));
    target(p0, p1, p2);
}

// RVA 0x82280; ?Ndr64UnmarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnmarshallHandle(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82280U)));
    target(p0, p1, p2, p3);
}

// RVA 0x82A20; ?ObjectInqType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectInqType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82A20U)));
    return target(p0, p1);
}

// RVA 0x82B70; ?Ndr64pPointerLayoutMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMemorySize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82B70U)));
    target(p0, p1, p2, p3);
}

// RVA 0x82CF0; ?Ndr64ConformantArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82CF0U)));
    target(p0, p1);
}

// RVA 0x82F80; ?Ndr64SimpleStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82F80U)));
    target(p0, p1);
}

// RVA 0x83380; ?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83380U)));
    return target(self, p0);
}

// RVA 0x834D0; ?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x834D0U)));
    target(self, p0);
}

// RVA 0x83910; ?NdrpConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83910U)));
    target(p0, p1, p2);
}

// RVA 0x83A40; ?NdrpConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83A40U)));
    target(p0, p1, p2);
}

// RVA 0x83B28; ?NdrpComputeVariance@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComputeVariance(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83B28U)));
    target(p0, p1, p2);
}

// RVA 0x85080; ?SafeReferenceFromDictionary@LRPC_CASSOCIATION@@CAPEAV1@PEAVHANDLE_TABLE_VERIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_SafeReferenceFromDictionary(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85080U)));
    return target(p0);
}

// RVA 0x850C0; ?Ndr64FixedArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x850C0U)));
    target(p0, p1, p2);
}

// RVA 0x852A8; ?Ndr64pPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x852A8U)));
    target(p0, p1, p2);
}

// RVA 0x854C0; ?Ndr64ConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x854C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x85A80; ?Ndr64pCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85A80U)));
    target(p0, p1);
}

// RVA 0x85BD0; ?FindAndAddRefContextHandle@@YAPEAVServerContextHandle@@PEAVContextCollection@@PEAVWIRE_CONTEXT@@PEAXPEAH@Z; PDB internal.
[[nodiscard]] inline void* global_FindAndAddRefContextHandle(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85BD0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x85D04; ?AddReference@ServerContextHandle@@QEAAXXZ; PDB internal.
inline void ServerContextHandle_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85D04U)));
    target(self);
}

// RVA 0x863F0; ?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x863F0U)));
    return target(self);
}

// RVA 0x864A0; ?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x864A0U)));
    target(self, p0);
}

// RVA 0x86760; ?NdrMesTypeFree@@YAXPEAXPEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_NdrMesTypeFree(void* p0, const void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86760U)));
    target(p0, p1, p2, p3);
}

// RVA 0x86D78; ?GetAssociationContextCollection@ASSOCIATION_HANDLE@@QEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ASSOCIATION_HANDLE_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86D78U)));
    return target(self, p0);
}

// RVA 0x86DC0; ?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86DC0U)));
    return target(self, p0);
}

// RVA 0x86E1C; ?NDRSContextInitializeCollection@@YAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NDRSContextInitializeCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86E1CU)));
    return target(p0);
}

// RVA 0x86E68; ?AllocateContextCollection@ContextCollection@@SAJPEAPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ContextCollection_AllocateContextCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86E68U)));
    return target(p0);
}

// RVA 0x86F30; ?Decrement@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Decrement(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86F30U)));
    return target(self);
}

// RVA 0x86F70; ?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86F70U)));
    target(self, p0);
}

// RVA 0x87170; ?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87170U)));
    return target(self);
}

// RVA 0x871A0; ?NdrpRecordCustomUnmarshal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEBEE@Z; PDB internal.
inline void global_NdrpRecordCustomUnmarshal(void* p0, void* p1, void* p2, const void* p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x871A0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x87410; ?NdrpUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEPEAK@Z; PDB internal.
inline void global_NdrpUserMarshalMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87410U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8761C; ?AddActiveCall@LRPC_SASSOCIATION@@QEAAHPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddActiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8761CU)));
    return target(self, p0);
}

// RVA 0x876E0; ?Ndr64FixedArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64FixedArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x876E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x877D0; ?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x877D0U)));
    return target(self);
}

// RVA 0x87868; ?BasePrepareCallForCaching@LRPC_BASE_CCALL@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_BasePrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87868U)));
    return target(self);
}

// RVA 0x878D0; ?Ndr64ConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x878D0U)));
    target(p0, p1, p2);
}

// RVA 0x87C20; ?ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87C20U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x87DB0; ?Ndr64ConformantStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87DB0U)));
    target(p0, p1, p2);
}

// RVA 0x87F90; ?Ndr64FixedArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87F90U)));
    target(p0, p1);
}

// RVA 0x88040; ?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void OICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88040U)));
    target(self, p0);
}

// RVA 0x88064; ?CheckForCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckForCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88064U)));
    return target(self, p0, p1);
}

// RVA 0x88170; ?CheckLrpcBinding@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBinding(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88170U)));
    return target(p0, p1);
}

// RVA 0x8824C; ?Ndr64pPointerMemorySizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8824CU)));
    target(p0, p1, p2);
}

// RVA 0x88410; ?Ndr64ConformantStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88410U)));
    target(p0, p1, p2);
}

// RVA 0x88594; ?GetSelectedTransferSyntaxAndDispatchTable@RPC_INTERFACE@@QEAAXHPEAPEAU_RPC_SYNTAX_IDENTIFIER@@PEAPEAURPC_DISPATCH_TABLE@@@Z; PDB internal.
inline void RPC_INTERFACE_GetSelectedTransferSyntaxAndDispatchTable(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88594U)));
    target(self, p0, p1, p2);
}

// RVA 0x885E0; ?I_RpcBindingInqCurrentModifiedId@@YAJPEAXPEAU_LUID@@@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcBindingInqCurrentModifiedId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x885E0U)));
    return target(p0, p1);
}

// RVA 0x88670; ?NdrpConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88670U)));
    target(p0, p1, p2);
}

// RVA 0x89230; ?GetLoadedClientTransportInfoFromId@@YAPEAVTRANS_INFO@@G@Z; PDB internal.
[[nodiscard]] inline void* global_GetLoadedClientTransportInfoFromId(std::uint16_t p0) {
    using Fn = void* (*)(std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89230U)));
    return target(p0);
}

// RVA 0x892C0; ?Ndr64VaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x892C0U)));
    target(p0, p1, p2);
}

// RVA 0x893B0; ?Ndr64TopLevelUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x893B0U)));
    target(p0, p1, p2);
}

// RVA 0x894F8; ?Ndr64UserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x894F8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8965C; ?Ndr64UserMarshallMarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallMarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8965CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x897C0; ?Ndr64FixedArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x897C0U)));
    target(p0, p1, p2);
}

// RVA 0x8987C; ?_LockSpin@CSpinLock@@AEAAXXZ; PDB internal.
inline void CSpinLock__LockSpin(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8987CU)));
    target(self);
}

// RVA 0x89990; ?SleepTime@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SleepTime(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89990U)));
    return target(p0);
}

// RVA 0x899B0; ?SwitchOrSleep@@YAXK@Z; PDB internal.
inline void global_SwitchOrSleep(std::uint32_t p0) {
    using Fn = void (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x899B0U)));
    target(p0);
}

// RVA 0x899E8; ?NdrFreeTypeMemory@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrFreeTypeMemory(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x899E8U)));
    target(p0, p1);
}

// RVA 0x89A78; ?AdvanceRecord@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_AdvanceRecord(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89A78U)));
    target(self, p0, p1);
}

// RVA 0x89C20; ?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89C20U)));
    target(self, p0);
}

// RVA 0x89EC0; ?Ndr64pRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89EC0U)));
    target(p0, p1, p2);
}

// RVA 0x8A000; ?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A000U)));
    return target(self, p0, p1);
}

// RVA 0x8A030; ?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A030U)));
    return target(self, p0, p1);
}

// RVA 0x8A050; ?NdrpUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A050U)));
    target(p0, p1, p2);
}

// RVA 0x8A238; ?CloseCapturedToken@@YAXPEAX@Z; PDB internal.
inline void global_CloseCapturedToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A238U)));
    target(p0);
}

// RVA 0x8A270; ?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A270U)));
    target(self, p0);
}

// RVA 0x8A2E8; ?Ndr64CorrelationPass@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64CorrelationPass(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A2E8U)));
    target(p0);
}

// RVA 0x8A480; ?Ndr64pRangeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pRangeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A480U)));
    target(p0, p1);
}

// RVA 0x8A534; ?DoAsyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoAsyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A534U)));
    return target(self, p0);
}

// RVA 0x8A648; ?RpcpSetThreadContext@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSetThreadContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A648U)));
    target(p0);
}

// RVA 0x8A694; ?GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A694U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x8A840; ?Ndr64VaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64VaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A840U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8A9C0; ?Ndr64VaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A9C0U)));
    target(p0, p1, p2);
}

// RVA 0x8ABA4; ?NdrpGetLHBackwardCompatOption@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpGetLHBackwardCompatOption(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8ABA4U)));
    return target(p0);
}

// RVA 0x8ADC0; ?Ndr64ConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8ADC0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8AF40; ?Ndr64FixedArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AF40U)));
    target(p0, p1, p2);
}

// RVA 0x8B060; ?NMP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B060U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x8B5E4; ?DuplicateString2@@YAPEAGPEBG0@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString2(const void* p0, const void* p1) {
    using Fn = void* (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B5E4U)));
    return target(p0, p1);
}

// RVA 0x8B6B8; ?NMP_SetSecurity@@YAJPEAUNMP_ADDRESS@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SetSecurity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B6B8U)));
    return target(p0, p1);
}

// RVA 0x8B9A0; ?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B9A0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x8BA18; ?GetClientName@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetClientName(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BA18U)));
    return target(self, p0, p1, p2);
}

// RVA 0x8BD48; ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_GetUserNameW(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BD48U)));
    return target(self, p0, p1);
}

// RVA 0x8BE20; ?GetClientSid@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetClientSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BE20U)));
    return target(self, p0);
}

// RVA 0x8BF50; ?GetClientSid@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetClientSid(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BF50U)));
    return target(self, p0, p1);
}

// RVA 0x8C144; ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_LookupUser(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C144U)));
    return target(p0, p1);
}

// RVA 0x8C444; ?NMP_CreateDisconnectPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateDisconnectPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C444U)));
    return target(p0);
}

// RVA 0x8C5D8; ?CaptureModifiedIdEx@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedIdEx(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C5D8U)));
    return target(p0);
}

// RVA 0x8C778; ?IsSecurityCallbackReqd@RPC_INTERFACE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecurityCallbackReqd(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C778U)));
    return target(self, p0);
}

// RVA 0x8C7C0; ?Ndr64GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C7C0U)));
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

// RVA 0x8E9A0; ?MatchInterfaceIdentifier@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_MatchInterfaceIdentifier(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E9A0U)));
    return target(self, p0);
}

// RVA 0x8E9F8; ?AlpcVerifyServerSid@LRPC_CASSOCIATION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcVerifyServerSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E9F8U)));
    return target(self, p0);
}

// RVA 0x8EAD4; ?IterateAndVerify@LPC_NORMALIZED_SID@@QEAAJPEAV1@PEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_IterateAndVerify(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EAD4U)));
    return target(self, p0, p1);
}

// RVA 0x8EBA0; ?NdrpConformantArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EBA0U)));
    return target(p0, p1);
}

// RVA 0x8EFB0; ?Ndr64ConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EFB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8F134; ?Ndr64pEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F134U)));
    target(p0);
}

// RVA 0x8F290; ?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F290U)));
    return target(self);
}

// RVA 0x8F2B0; ?Ndr64TopLevelTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F2B0U)));
    target(p0, p1);
}

// RVA 0x8F450; ?Ndr64UserMarshalFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshalFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F450U)));
    target(p0, p1, p2);
}

// RVA 0x8F820; ?Ndr64VaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F820U)));
    target(p0, p1, p2);
}

// RVA 0x8F990; ?DuplicatePrivateString@@YAJPEAUtagEEUString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F990U)));
    return target(p0, p1);
}

// RVA 0x8FA00; ?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FA00U)));
    return target(self, p0);
}

// RVA 0x8FA98; ?SetAsyncHandle@CALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FA98U)));
    return target(self, p0);
}

// RVA 0x8FB4C; ?NdrpUnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJ@Z; PDB internal.
inline void global_NdrpUnionFree(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FB4CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x8FC30; ?GlobalMutexRequest@@YAXXZ; PDB internal.
inline void global_GlobalMutexRequest() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FC30U)));
    target();
}

// RVA 0x8FD50; ?NdrSupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FD50U)));
    target(p0, p1, p2);
}

// RVA 0x8FDE0; ?GetPresentationContext@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FDE0U)));
    return target(self);
}

// RVA 0x8FE00; ?NdrSupplementUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FE00U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x8FF60; ?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF60U)));
    target(self, p0);
}

// RVA 0x8FF60; ?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF60U)));
    target(self, p0);
}

// RVA 0x8FF80; ?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void LRPC_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF80U)));
    target(self, p0);
}

// RVA 0x8FF90; ?Ndr64UserMarshallBufferSizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallBufferSizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF90U)));
    target(p0, p1, p2);
}

// RVA 0x90060; ?SelectTransferSyntax@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@I0PEAH11@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_SelectTransferSyntax(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::uint32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90060U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x901C0; ?NdrpSimpleTypeEnum16Marshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeEnum16Marshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x901C0U)));
    target(p0, p1);
}

// RVA 0x9020C; ?Ndr64UserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9020CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x9028C; ?MatchSyntaxIdentifiers@@YAIPEAU_RPC_SYNTAX_IDENTIFIER@@0@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MatchSyntaxIdentifiers(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9028CU)));
    return target(p0, p1);
}

// RVA 0x902D4; ?ImpersonateClientEx@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientEx(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x902D4U)));
    return target(self, p0);
}

// RVA 0x90390; ?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90390U)));
    return target(self, p0, p1);
}

// RVA 0x9061C; ?Clone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Clone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9061CU)));
    return target(self, p0);
}

// RVA 0x9072C; ?BaseClone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_BaseClone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9072CU)));
    return target(self, p0);
}

// RVA 0x907E8; ?FindOrCreateAssociation@OSF_BINDING_HANDLE@@QEAAPEAVOSF_CASSOCIATION@@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_FindOrCreateAssociation(void* self, void* p0, void* p1, void* p2) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x907E8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x90D18; ?CompareWithDceBinding@OSF_CASSOCIATION@@QEAAHPEAVDCE_BINDING@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CompareWithDceBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90D18U)));
    return target(self, p0, p1);
}

// RVA 0x90DA4; ?IncrementCount@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_IncrementCount(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90DA4U)));
    target(self);
}

// RVA 0x90DE0; ?CompareWithoutSecurityOptions@DCE_BINDING@@QEAAHPEAV1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_CompareWithoutSecurityOptions(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90DE0U)));
    return target(self, p0, p1);
}

// RVA 0x90ED0; ?Ndr64TopLevelUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90ED0U)));
    target(p0, p1, p2);
}

// RVA 0x90F40; ?Ndr64SystemHandleMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90F40U)));
    target(p0, p1, p2);
}

// RVA 0x91030; ?Ndr64SystemHandleUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SystemHandleUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91030U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91150; ?FromAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_FromAlpcHandleAttribute(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91150U)));
    return target(self, p0, p1, p2);
}

// RVA 0x91310; ?LrpcServerIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcServerIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91310U)));
    target(p0, p1);
}

// RVA 0x91330; ?NdrConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91330U)));
    target(p0, p1, p2);
}

// RVA 0x91450; ?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91450U)));
    return target(self, p0);
}

// RVA 0x91520; ?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91520U)));
    target(self);
}

// RVA 0x91550; ?NdrpRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91550U)));
    target(p0, p1, p2);
}

// RVA 0x91724; ?AttemptRetry@LRPC_BIND_CCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AttemptRetry(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91724U)));
    return target(self, p0);
}

// RVA 0x918B0; ?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x918B0U)));
    return target(self, p0);
}

// RVA 0x918D0; ?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x918D0U)));
    target(self);
}

// RVA 0x91910; ?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91910U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x919F0; ?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x919F0U)));
    return target(self);
}

// RVA 0x91A50; ?NdrSystemHandleMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91A50U)));
    return target(p0, p1, p2);
}

// RVA 0x91A74; ?NdrpSystemHandleMarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EKPEAE@Z; PDB internal.
inline void global_NdrpSystemHandleMarshallCommon(void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91A74U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91C30; ?NdrSystemHandleUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91C30U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x91CA8; ?NdrpSystemHandleUnmarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEEK@Z; PDB internal.
inline void global_NdrpSystemHandleUnmarshallCommon(void* p0, void* p1, std::uint8_t p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91CA8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91DD0; ?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91DD0U)));
    return target(self, p0, p1);
}

// RVA 0x91F40; ?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91F40U)));
    return target(self);
}

// RVA 0x91F5C; ?NdrCheckAsyncPipeStatus@@YAJPEAXPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrCheckAsyncPipeStatus(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91F5CU)));
    return target(p0, p1);
}

// RVA 0x921B0; ?IsSyncCall@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x921B0U)));
    return target(self);
}

// RVA 0x921B0; ?IsSyncCall@OSF_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x921B0U)));
    return target(self);
}

// RVA 0x921D0; ?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x921D0U)));
    target(self, p0);
}

// RVA 0x92260; ?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92260U)));
    target(self, p0);
}

// RVA 0x924C0; ?TCP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x924C0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x92588; ?EndpointToPortNumber@@YAJPEAGAEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EndpointToPortNumber(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92588U)));
    return target(p0, p1);
}

// RVA 0x925F0; ?TCPOrHTTP_Open@@YAJPEAVWS_CONNECTION@@PEAGGIIIPEAVTCPResolverHint@@HKHP6AJ11K@Z@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCPOrHTTP_Open(void* p0, void* p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, std::int32_t p7, std::uint32_t p8, std::int32_t p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x925F0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x92C70; ?NextAddress@IP_ADDRESS_RESOLVER@@QEAAJPEAUsockaddr_storage@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t IP_ADDRESS_RESOLVER_NextAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92C70U)));
    return target(self, p0);
}

// RVA 0x92E90; ?CompRpcpErrorAddRecord@@YAXKKG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92E90U)));
    target(p0, p1, p2);
}

// RVA 0x92F18; ?CompRpcpErrorAddRecord@@YAXKKGPEAG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_2(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92F18U)));
    target(p0, p1, p2, p3);
}

// RVA 0x930AC; ?ConvertPublicEEInfoToPrivateEEInfo@@YAJPEAUtagRPC_EXTENDED_ERROR_INFO@@PEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicEEInfoToPrivateEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x930ACU)));
    return target(p0, p1);
}

// RVA 0x931A8; ?ConvertPublicParamToPrivateParam@@YAJPEAUtagRPC_EE_INFO_PARAM@@PEAUtagParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicParamToPrivateParam(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x931A8U)));
    return target(p0, p1);
}

// RVA 0x93298; ?RpcpGetAndLockEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndLockEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93298U)));
    return target();
}

// RVA 0x932C0; ?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x932C0U)));
    target(self, p0);
}

// RVA 0x932E0; ?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x932E0U)));
    target(self, p0);
}

// RVA 0x93398; ?RpcpShouldFreeHandle@@YAHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpShouldFreeHandle(std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93398U)));
    return target(p0, p1);
}

// RVA 0x93420; ?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93420U)));
    return target(self, p0, p1);
}

// RVA 0x934D0; ?SafeAllocFreeProc@@YAXPEAX@Z; PE export.
inline void global_SafeAllocFreeProc(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x934D0U)));
    target(p0);
}

// RVA 0x93618; ?AsyncCliCallStartVerify@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStartVerify(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93618U)));
    return target(p0);
}

// RVA 0x93660; ?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BASE_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93660U)));
    return target(self);
}

// RVA 0x93670; ?NdrpPerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93670U)));
    return target();
}

// RVA 0x93680; ?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93680U)));
    return target(self);
}

// RVA 0x936EC; ?AlpcGetDirectMessageStatus@LRPC_CASSOCIATION@@QEAAJPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcGetDirectMessageStatus(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x936ECU)));
    return target(self, p0);
}

// RVA 0x937C0; ?Ndr64EmbeddedUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x937C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x937E0; ?Ndr64TopLevelUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x937E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x937FC; ?Ndr64UserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64UserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x937FCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x93908; ?AlpcFreeSection@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93908U)));
    target(self, p0);
}

// RVA 0x93990; ?Ndr64SystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93990U)));
    target(p0, p1, p2);
}

// RVA 0x93AB0; ?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93AB0U)));
    return target(self);
}

// RVA 0x93BF8; ?Ndr64pCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64pCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93BF8U)));
    target(p0, p1, p2);
}

// RVA 0x93C90; ?NdrpRangeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpRangeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93C90U)));
    return target(p0, p1);
}

// RVA 0x93D74; ?AsyncCliCallStateTransitionCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateTransitionCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93D74U)));
    return target(p0);
}

// RVA 0x93DB0; ?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93DB0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x93E40; ?Ndr64SystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E40U)));
    target(p0, p1, p2);
}

// RVA 0x93E40; ?NdrSystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E40U)));
    target(p0, p1, p2);
}

// RVA 0x93E80; ?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E80U)));
    return target(self, p0);
}

// RVA 0x93F90; ?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93F90U)));
    return target(self, p0, p1, p2);
}

// RVA 0x941A8; ?RequestPartialReceiveQuota@BASE_CONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RequestPartialReceiveQuota(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x941A8U)));
    return target(self, p0);
}

// RVA 0x942C0; ?ReleasePartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x942C0U)));
    target(self);
}

// RVA 0x94320; ?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94320U)));
    return target(self, p0, p1);
}

// RVA 0x94358; ?BasePrepareForRetry@LRPC_BASE_BINDING_HANDLE@@QEAAJJPEAVLRPC_BIND_CCALL@@PEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BasePrepareForRetry(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94358U)));
    return target(self, p0, p1, p2);
}

// RVA 0x943C0; ?NdrpCheckMIDLRobust@@YAKPEBU_MIDL_SERVER_INFO_@@KH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpCheckMIDLRobust(const void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(const void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x943C0U)));
    return target(p0, p1, p2);
}

// RVA 0x944C0; ?I_RpcAPCRoutine@@YAXPEAX00@Z; PDB internal.
inline void global_I_RpcAPCRoutine(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x944C0U)));
    target(p0, p1, p2);
}

// RVA 0x94590; ?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_BROKEN_FLOW_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94590U)));
    target(self);
}

// RVA 0x94590; ?FreeObject@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94590U)));
    target(self);
}

// RVA 0x945EC; ?Attach@CHeapAnsi@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapAnsi_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x945ECU)));
    return target(self, p0);
}

// RVA 0x94670; ?ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94670U)));
    return target(p0, p1, p2);
}

// RVA 0x946DC; ?MakePartiallyBound@DCE_BINDING@@QEAAXXZ; PDB internal.
inline void DCE_BINDING_MakePartiallyBound(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x946DCU)));
    target(self);
}

// RVA 0x9474C; ?InitializeRpcAllocator@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcAllocator() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9474CU)));
    return target();
}

// RVA 0x94A38; ?RecordDispatchedCall@LRPC_SCAUSAL_FLOW@@QEAAXXZ; PDB internal.
inline void LRPC_SCAUSAL_FLOW_RecordDispatchedCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94A38U)));
    target(self);
}

// RVA 0x94E34; ?CancelAndWaitToDisappear@CLIENT_IO_PROVIDER@@IEAAXPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_CancelAndWaitToDisappear(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94E34U)));
    target(self, p0, p1);
}

// RVA 0x94EC0; ?IsClientIoInList@CLIENT_IO_PROVIDER@@IEAAHPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_IsClientIoInList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94EC0U)));
    return target(self, p0);
}

// RVA 0x94EEC; ?UnregisterWithHandleLastIo@CLIENT_IO_PROVIDER@@QEAAHPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_UnregisterWithHandleLastIo(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94EECU)));
    return target(self, p0, p1, p2);
}

// RVA 0x94FCC; ?SignalBrokenFlow@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94FCCU)));
    target(self, p0);
}

// RVA 0x950A0; ?HandleReservedMessageReply@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleReservedMessageReply(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x950A0U)));
    target(self, p0);
}

// RVA 0x9516C; ?SetReservedMessageAvailable@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SetReservedMessageAvailable(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9516CU)));
    target(self);
}

// RVA 0x951A0; ?SendReservedMessage@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SendReservedMessage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x951A0U)));
    target(self);
}

// RVA 0x95810; ?AckCallsWithPendingBrokenFlowAck@LRPC_CASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@PEAH@Z; PDB internal.
inline void LRPC_CASSOCIATION_AckCallsWithPendingBrokenFlowAck(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95810U)));
    target(self, p0, p1);
}

// RVA 0x95A10; ?HandleReservedMessageRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReservedMessageRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95A10U)));
    target(self, p0, p1);
}

// RVA 0x95A90; ?ParseReservedMessage@@YAHPEAXPEAU_PORT_MESSAGE@@PEBU_LRPC_PARSE_RESERVED_MSG_CALLBACK_IF@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseReservedMessage(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95A90U)));
    return target(p0, p1, p2);
}

// RVA 0x95BE0; ?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95BE0U)));
    return target(self);
}

// RVA 0x95C00; ?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95C00U)));
    target(self);
}

// RVA 0x95C20; ?GetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95C20U)));
    return target(self);
}

// RVA 0x95C20; ?GetEndpointUnsafe@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95C20U)));
    return target(self);
}

// RVA 0x95C30; ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_ce6d86b7f9ff7052(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95C30U)));
    return target(self, p0);
}

// RVA 0x95C94; ?OsfDeleteIdleConnections@OSF_CCONNECTION@@SAXXZ; PDB internal.
inline void OSF_CCONNECTION_OsfDeleteIdleConnections() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95C94U)));
    target();
}

// RVA 0x95D9C; ?FindIdleConnection@OSF_CASSOCIATION@@QEAAPEAVOSF_CCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CASSOCIATION_FindIdleConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95D9CU)));
    return target(self);
}

// RVA 0x95FB4; ?ShutdownRequested@OSF_CASSOCIATION@@QEAAXJPEAVOSF_CCONNECTION@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ShutdownRequested(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95FB4U)));
    target(self, p0, p1);
}

// RVA 0x96110; ?DereferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DereferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96110U)));
    target(self, p0);
}

// RVA 0x961D0; ?CleanupConnectionList@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_CleanupConnectionList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x961D0U)));
    target(self, p0);
}

// RVA 0x96290; ?IsIdle@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_IsIdle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96290U)));
    return target(self);
}

// RVA 0x962C4; ?DeleteConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_DeleteConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x962C4U)));
    target(self);
}

// RVA 0x962F0; ?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x962F0U)));
    target(self);
}

// RVA 0x964C0; ?NMP_ConnectionQueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x964C0U)));
    return target(p0, p1);
}

// RVA 0x965AC; ?NMP_GetClientProcessBuffer@@YAJPEAXPEAU_FILE_PIPE_CLIENT_PROCESS_BUFFER_V2@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_GetClientProcessBuffer(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x965ACU)));
    return target(p0, p1);
}

// RVA 0x96690; ?CleanupOrphanedCasaulFlowEntries@LRPC_BINDING_HANDLE@@AEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_CleanupOrphanedCasaulFlowEntries(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96690U)));
    target(self);
}

// RVA 0x96778; ?Ndr64UserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96778U)));
    target(p0, p1, p2);
}

// RVA 0x96890; ?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96890U)));
    target(self, p0, p1);
}

// RVA 0x968A0; ?ValidatePacketBasic@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacketBasic(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x968A0U)));
    return target(p0, p1);
}

// RVA 0x968E0; ?MinPacketLength@@YAIPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MinPacketLength(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x968E0U)));
    return target(p0);
}

// RVA 0x9693C; ?Ndr64UserMarshallPointeeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXE@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9693CU)));
    target(p0, p1, p2);
}

// RVA 0x96AC0; ?NdrSystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96AC0U)));
    target(p0, p1, p2);
}

// RVA 0x96B04; ?NdrFreeSystemHandleCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EPEAX@Z; PDB internal.
inline void global_NdrFreeSystemHandleCommon(void* p0, std::uint8_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B04U)));
    target(p0, p1, p2);
}

// RVA 0x96B60; ?GetCurrentInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B60U)));
    return target(self);
}

// RVA 0x96B60; ?GetCurrentInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B60U)));
    return target(self);
}

// RVA 0x96B60; ?GetInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B60U)));
    return target(self);
}

// RVA 0x96B60; ?GetInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B60U)));
    return target(self);
}

// RVA 0x96BC0; ?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_FAST_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96BC0U)));
    target(self, p0);
}

// RVA 0x96C48; ?UTIL_ReadFile@@YAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_ReadFile(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96C48U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x96D00; ?Ndr64ContextHandleSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96D00U)));
    target(p0, p1, p2);
}

// RVA 0x96D50; ?Ndr64ConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96D50U)));
    target(p0, p1, p2, p3);
}

// RVA 0x96E50; ?AddEndpoint@DCE_BINDING@@QEAAXPEAG@Z; PDB internal.
inline void DCE_BINDING_AddEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96E50U)));
    target(self, p0);
}

// RVA 0x96E90; ?LrpcBaseProviderComplete@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBaseProviderComplete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96E90U)));
    target(p0);
}

// RVA 0x96EF0; ?LrpcCAssociationConnectIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcCAssociationConnectIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96EF0U)));
    target(p0, p1);
}

// RVA 0x96F10; ?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSend(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96F10U)));
    return target(self, p0, p1);
}

// RVA 0x97040; ?Ndr64pDcomClientExceptionHandling@@YAXPEAU_MIDL_STUB_MESSAGE@@KJPEAT_CLIENT_CALL_RETURN@@@Z; PDB internal.
inline void global_Ndr64pDcomClientExceptionHandling(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97040U)));
    target(p0, p1, p2, p3);
}

// RVA 0x971F0; ?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x971F0U)));
    target(self);
}

// RVA 0x97518; ?RpcpErrorAddRecord@@YAXKJGKFKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_7(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97518U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x975B0; ?BindingHandleIsDestroyed@CCALL@@UEAAXXZ; PE export.
inline void CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PE export.
inline void NDR_PIPE_HELPER32_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?CheckCompletionListUsage@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?CleanupIdleSContexts@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?CleanupSparsePipes@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?CompleteConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER64_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0, p1);
}

// RVA 0x975B0; ?CopyBindingHandleWithoutFailurePath@LRPC_BASE_BINDING_HANDLE@@UEAAXPEAV1@@Z; PE export.
inline void LRPC_BASE_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?DoNothing@BASE_ASYNC_OBJECT@@UEAAXXZ; PE export.
inline void BASE_ASYNC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?DoNothing@GENERIC_OBJECT@@UEAAXXZ; PE export.
inline void GENERIC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?EncourageCallCleanup@RPC_ADDRESS@@UEAAXPEAVRPC_INTERFACE@@@Z; PE export.
inline void RPC_ADDRESS_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_499222f9cfd4d9a1(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1);
}

// RVA 0x975B0; ?Free@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_6d32c59b5c8552f2(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1);
}

// RVA 0x975B0; ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ce4de7d63e742dee(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1);
}

// RVA 0x975B0; ?Free@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_62b0d623fce98144(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1);
}

// RVA 0x975B0; ?FreeAPCInfo@CALL@@UEAAXPEAURPC_APC_INFO@@@Z; PE export.
inline void CALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?FreeBuffer@BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_FAST_BIND_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?FreePipeBuffer@MESSAGE_OBJECT@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void MESSAGE_OBJECT_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?GlobalMutexVerifyOwned@@YAXXZ; PE export.
inline void global_GlobalMutexVerifyOwned() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target();
}

// RVA 0x975B0; ?LockUnlockMachineAccountProvider@@YAXHPEAX@Z; PE export.
inline void global_LockUnlockMachineAccountProvider(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1);
}

// RVA 0x975B0; ?MarshallChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER32_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0, p1);
}

// RVA 0x975B0; ?Ndr64NoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64NoopComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x975B0; ?Ndr64VaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64VaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x975B0; ?Ndr64pNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2);
}

// RVA 0x975B0; ?Ndr64pRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2);
}

// RVA 0x975B0; ?NdrNoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrNoopComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2);
}

// RVA 0x975B0; ?NdrVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2);
}

// RVA 0x975B0; ?NdrpNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2);
}

// RVA 0x975B0; ?NdrpRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1, p2);
}

// RVA 0x975B0; ?NdrpSimpleTypeIgnoreMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PE export.
inline void global_NdrpSimpleTypeIgnoreMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0, p1);
}

// RVA 0x975B0; ?NullAddressChangeFn@@YAXPEAX@Z; PE export.
inline void global_NullAddressChangeFn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0);
}

// RVA 0x975B0; ?PnpNotify@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?PostDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?PreDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?PrepareConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?ProcessEvent@CALL@@UEAAXXZ; PE export.
inline void CALL_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?ProcessResponse@CALL@@UEAAXH@Z; PE export.
inline void CALL_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?ProcessSendComplete@REFERENCED_OBJECT@@UEAAXJPEAE@Z; PE export.
inline void REFERENCED_OBJECT_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0, p1);
}

// RVA 0x975B0; ?ReleaseAuditCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?ReleaseCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self, p0);
}

// RVA 0x975B0; ?TransportProtocol__AssertProtocolListIntegrity@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PE export.
inline void global_TransportProtocol__AssertProtocolListIntegrity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(p0);
}

// RVA 0x975B0; ?Unbind@BINDING_HANDLE@@UEAAXXZ; PE export.
inline void BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?UnregisterCallForCancels@LRPC_BASE_CCALL@@UEAAXXZ; PE export.
inline void LRPC_BASE_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975B0; ?WaitForCalls@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975B0U)));
    target(self);
}

// RVA 0x975C0; ?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x975C0U)));
    return target(self, p0);
}

// RVA 0x97650; ?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97650U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x977E8; ?ActuallySetupAddress@LRPC_ADDRESS@@AEAAJPEAGPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ActuallySetupAddress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x977E8U)));
    return target(self, p0, p1);
}

// RVA 0x97A6C; ?Next@SIMPLE_DICT2@@QEAAPEAXAEAIH@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Next(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97A6CU)));
    return target(self, p0, p1);
}

// RVA 0x97AC0; ?Ndr64ContextHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97AC0U)));
    target(p0, p1);
}

// RVA 0x97B40; ?FreeObject@OSF_SCONNECTION@@UEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97B40U)));
    target(self);
}

// RVA 0x97B94; ?RemoveConnection@OSF_ASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_ASSOCIATION_RemoveConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97B94U)));
    target(self);
}

// RVA 0x97C2C; ?RemoveConnectionUnsafe@OSF_ASSOCIATION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ASSOCIATION_RemoveConnectionUnsafe(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97C2CU)));
    return target(self);
}

// RVA 0x97C7C; ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_c934374ccab1d2ba(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97C7CU)));
    return target(self);
}

// RVA 0x97CB0; ?CreateOsfBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateOsfBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97CB0U)));
    return target(p0, p1, p2);
}

// RVA 0x97F20; ?AddAssociation@OSF_ADDRESS@@QEAAHPEAVOSF_ASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_AddAssociation(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97F20U)));
    return target(self, p0);
}

// RVA 0x97FE0; ?ReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAV1@@Z@Z; PDB internal.
inline void LRPC_CLIENT_IO_ReinitAsync(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97FE0U)));
    target(self, p0);
}

// RVA 0x98020; ?TestCancel@LRPC_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98020U)));
    return target(self);
}

// RVA 0x98034; ?LrpcMapRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcMapRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98034U)));
    return target(p0);
}

// RVA 0x982CC; ?UuidGetValues@@YAJPEAU_UUID_CACHED_VALUES_STRUCT@@PECE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UuidGetValues(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x982CCU)));
    return target(p0, p1);
}

// RVA 0x98580; ?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98580U)));
    return target(self, p0);
}

// RVA 0x98580; ?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98580U)));
    return target(self, p0);
}

// RVA 0x98580; ?IsServerLocal@LRPC_BASE_BINDING_HANDLE@@MEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98580U)));
    return target(self, p0);
}

// RVA 0x98590; ?SwitchToTree@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_76ca0977688f4ef9(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98590U)));
    target(self);
}

// RVA 0x986A0; ?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x986A0U)));
    target(self);
}

// RVA 0x987D0; ?GetCallBatchesPerUnitOfTime@LRPC_ADDRESS@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_ADDRESS_GetCallBatchesPerUnitOfTime(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x987D0U)));
    return target(self);
}

// RVA 0x9892C; ?VerifyOrUnseal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@HHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyOrUnseal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9892CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x98CB0; ?ThreadPoolInvokeCallback@LRPC_CLIENT_IO@@SAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void LRPC_CLIENT_IO_ThreadPoolInvokeCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98CB0U)));
    target(p0, p1);
}

// RVA 0x98CE0; ?CallBound@LRPC_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98CE0U)));
    return target(self, p0);
}

// RVA 0x98D5C; ?NdrCleanupAllSystemHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrCleanupAllSystemHandles(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98D5CU)));
    target(p0);
}

// RVA 0x98D98; ?IsRetryErrorCode@LRPC_BASE_RETRY_THUNK@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_RETRY_THUNK_IsRetryErrorCode(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98D98U)));
    return target(self, p0);
}

// RVA 0x98DD0; ?Ndr64NonConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98DD0U)));
    target(p0, p1);
}

// RVA 0x98E94; ?ReadPolicySettings@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPolicySettings() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98E94U)));
    return target();
}

// RVA 0x99450; ?CredentialsMatch@CLIENT_AUTH_INFO@@QEBAHPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CredentialsMatch(const void* self, void* p0) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99450U)));
    return target(self, p0);
}

// RVA 0x9947C; ?SetCommonFaultFields@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetCommonFaultFields(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9947CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x994C0; ?NMP_ConnectionImpersonateClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionImpersonateClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x994C0U)));
    return target(p0);
}

// RVA 0x99610; ?InitializeDefaultSecurityDescriptor@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeDefaultSecurityDescriptor() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99610U)));
    return target();
}

// RVA 0x99770; ?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_BASE_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99770U)));
    return target(self);
}

// RVA 0x99780; ?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99780U)));
    return target(self, p0);
}

// RVA 0x998B0; ?Ndr64ContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x998B0U)));
    target(p0, p1, p2);
}

// RVA 0x999A0; ?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x999A0U)));
    return target(self);
}

// RVA 0x99A90; ?InquireProcNum@LRPC_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99A90U)));
    return target(self);
}

// RVA 0x99AA0; ?CheckOsfBindingForDestruction@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckOsfBindingForDestruction(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99AA0U)));
    return target(p0, p1);
}

// RVA 0x99AF0; ?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99AF0U)));
    target(self, p0);
}

// RVA 0x99B10; ?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_ADDRESS_TransSecondarySize(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B10U)));
    return target(self);
}

// RVA 0x99B30; ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f6a27e623d3d3b40(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B30U)));
    return target(p0, p1);
}

// RVA 0x99B30; ?Allocate@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_4e3a749fbfcb3e9b(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B30U)));
    return target(p0, p1);
}

// RVA 0x99B30; ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_0ed4a4229381f5c7(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B30U)));
    return target(p0, p1);
}

// RVA 0x99B30; ?Allocate@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_f070c8eeea27e795(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B30U)));
    return target(p0, p1);
}

// RVA 0x99B44; ?SwitchToTree@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_86cde7e7414cb9af(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B44U)));
    target(self);
}

// RVA 0x99CC0; ?NdrComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99CC0U)));
    target(p0, p1, p2);
}

// RVA 0x99DE0; ?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99DE0U)));
    return target(self);
}

// RVA 0x99E10; ?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99E10U)));
    return target(self);
}

// RVA 0x99E40; ?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99E40U)));
    return target(self);
}

// RVA 0x99E68; ?GetDceBinding@OSF_BINDING_HANDLE@@AEAAPEAVDCE_BINDING@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99E68U)));
    return target(self);
}

// RVA 0x99E8C; ?TransQueryClientProcess@OSF_SCONNECTION@@QEAAHPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientProcess(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99E8CU)));
    return target(self, p0);
}

// RVA 0x99EE0; ?NMP_ConnectionRevertToSelf@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionRevertToSelf(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99EE0U)));
    return target(p0);
}

// RVA 0x99F70; ?CO_Recv@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Recv(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99F70U)));
    return target(p0);
}

// RVA 0x99FB0; ?GetAssociationID@LRPC_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99FB0U)));
    return target(self);
}

// RVA 0x99FC4; ?NotifyConnectionBindCompleted@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionBindCompleted(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99FC4U)));
    target(self);
}

// RVA 0x9A05C; ?GetBasicSystemInfo@@YAHPEAUtagBasicSystemInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetBasicSystemInfo(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A05CU)));
    return target(p0);
}

// RVA 0x9A140; ?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void SVR_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A140U)));
    target(self);
}

// RVA 0x9A190; ?RpcpStrictAlpcToRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpStrictAlpcToRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A190U)));
    return target(p0);
}

// RVA 0x9A1E4; ?Insert@BITSET@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BITSET_Insert(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A1E4U)));
    return target(self, p0);
}

// RVA 0x9A2C4; ?EnableGCOnCounter@@YAJKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableGCOnCounter(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A2C4U)));
    return target(p0, p1);
}

// RVA 0x9A300; ?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A300U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A380; ?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A380U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A3A0; ?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A3A0U)));
    target(self);
}

// RVA 0x9A3C0; ?NMP_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A3C0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9A434; ?NdrpCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A434U)));
    target(p0, p1, p2);
}

// RVA 0x9A574; ?Cleanup@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A574U)));
    target(self);
}

// RVA 0x9A730; ?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A730U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A750; ?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A750U)));
    target(self, p0, p1);
}

// RVA 0x9A760; ?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A760U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9A760; ?Receive@WS_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A760U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9A760; ?WS_CONNECTION__Receive@@YAJPEAVWS_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Receive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A760U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9A790; ?Cancel@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0);
}

// RVA 0x9A790; ?CancelAsyncCall@CALL@@UEAAJH@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0);
}

// RVA 0x9A790; ?CleanupSystemHandles@CALL@@UEAAHK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0);
}

// RVA 0x9A790; ?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetBindingOptions@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetBindingOptions@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetCallStatus@LRPC_SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetDefaultEffectiveOnly@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetEndpointUnsafe@SVR_BINDING_HANDLE@@UEAAPEAGXZ; PE export.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetNetworkAddress@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetNetworkAddress@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?GetProtSeq@SVR_BINDING_HANDLE@@UEAAKXZ; PE export.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?HandleCallbackSequence@LRPC_BASE_CCALL@@MEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0);
}

// RVA 0x9A790; ?HandlePipeAckBuffer@LRPC_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0);
}

// RVA 0x9A790; ?IsCallbackDataPresent@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?IsClientReceiver@LRPC_PIPE_RECEIVER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?IsClientSender@LRPC_SERVER_PIPE_SENDER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?IsFastBindingHandle@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?IsSystemHandleSet@CALL@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t CALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?PrepareBindingHandle@SVR_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PE export.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0, p1);
}

// RVA 0x9A790; ?PrepareCallForCaching@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?RestoreKeepAlivesIfNecessary@BASE_CONNECTION@@UEAAJPEAXH@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0, p1);
}

// RVA 0x9A790; ?TestCancel@CALL@@UEAAIXZ; PE export.
[[nodiscard]] inline std::uint32_t CALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self);
}

// RVA 0x9A790; ?TurnOnKeepAlivesTemp@BASE_CONNECTION@@UEAAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A790U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A800; ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_5e43a2661d3569aa(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A800U)));
    target(self);
}

// RVA 0x9A910; ?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A910U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A9E0; ?SwapTokenIfNecessary@@YAHPEAVOSF_BINDING_HANDLE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenIfNecessary(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A9E0U)));
    return target(p0, p1);
}

// RVA 0x9AA20; ?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AA20U)));
    target(self, p0);
}

// RVA 0x9AA60; ?IsIoStarting@BASE_CONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_IsIoStarting(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AA60U)));
    return target(self);
}

// RVA 0x9AA90; ?NdrpFreeMemoryList@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeMemoryList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AA90U)));
    target(p0);
}

// RVA 0x9ABF4; ?RpcpApplyIFEOConfigurations@@YAXXZ; PDB internal.
inline void global_RpcpApplyIFEOConfigurations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ABF4U)));
    target();
}

// RVA 0x9AC54; ?HandleConnectionClose@LRPC_CASSOCIATION@@AEAAXKH@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleConnectionClose(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AC54U)));
    target(self, p0, p1);
}

// RVA 0x9AD18; ?AddPContext@OSF_CCONNECTION@@QEAAHPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddPContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD18U)));
    return target(self, p0);
}

// RVA 0x9AD60; ?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD60U)));
    target(self, p0);
}

// RVA 0x9AD8C; ?FreeSCall@OSF_SCONNECTION@@QEAAXPEAVOSF_SCALL@@H@Z; PDB internal.
inline void OSF_SCONNECTION_FreeSCall(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD8CU)));
    target(self, p0, p1);
}

// RVA 0x9AED4; ?IsRpcProtocolSequenceSupported@@YAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsRpcProtocolSequenceSupported(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AED4U)));
    return target(p0);
}

// RVA 0x9B00C; ?RpcConfigInquireProtocolSequences@@YAJPEAPEAU_RPC_PROTSEQ_VECTORW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcConfigInquireProtocolSequences(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B00CU)));
    return target(p0);
}

// RVA 0x9B1EC; ?HandlePipeAck@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandlePipeAck(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B1ECU)));
    target(self, p0, p1, p2);
}

// RVA 0x9B2A4; ?HandlePipeAckOrPull@LRPC_SASSOCIATION@@QEAAJPEAPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B2A4U)));
    return target(self, p0);
}

// RVA 0x9B3C4; ?HandleCommonFailure@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCommonFailure(void* self, std::int32_t p0, void* p1, void* p2, std::int32_t p3, std::int32_t p4, std::int32_t p5) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B3C4U)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x9B430; ?HandleFailureNoAssociation@LRPC_ADDRESS@@QEAAXJPEAU_PORT_MESSAGE@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleFailureNoAssociation(void* self, std::int32_t p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B430U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9B500; ?NdrConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B500U)));
    target(p0, p1, p2);
}

// RVA 0x9B660; ?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B660U)));
    target(self, p0);
}

// RVA 0x9B670; ?CheckLrpcBindingAndUseNDR20@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBindingAndUseNDR20(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B670U)));
    return target(p0, p1);
}

// RVA 0x9B734; ?TransferDefaultSecurityContextToCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransferDefaultSecurityContextToCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B734U)));
    target(self, p0);
}

// RVA 0x9B77C; ?AlpcCreateReservedMessage@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcCreateReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B77CU)));
    return target(self);
}

// RVA 0x9B8E0; ?FreeObject@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B8E0U)));
    target(self);
}

// RVA 0x9B918; ?Free@BCache2@@QEAAXPEAX@Z; PDB internal.
inline void BCache2_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B918U)));
    target(self, p0);
}

// RVA 0x9BA00; ?GetRpcIdleTimerWindow@@YAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetRpcIdleTimerWindow() {
    using Fn = std::uint32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BA00U)));
    return target();
}

// RVA 0x9BA70; ?CompleteListen@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BA70U)));
    return target(self);
}

// RVA 0x9BB40; ?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BB40U)));
    target(self);
}

// RVA 0x9BC90; ?CancelCallIfThere@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_CancelCallIfThere(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BC90U)));
    target(self, p0);
}

// RVA 0x9BD28; ?TakeOffQueue@QUEUE@@QEAAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline void* QUEUE_TakeOffQueue(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BD28U)));
    return target(self, p0);
}

// RVA 0x9BDDC; ?AlpcFreeView@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BDDCU)));
    target(self, p0);
}

// RVA 0x9BE30; ?ReceiveReply@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReceiveReply(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BE30U)));
    return target(self, p0, p1);
}

// RVA 0x9C0E0; ?TransReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReceive(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C0E0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9C19C; ?SignalSync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalSync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C19CU)));
    target(self, p0);
}

// RVA 0x9C1F0; ?I_RpcInitNdrImports@@YAXPEAPEBU_NDR_CALLBACK_ROUTINES_TABLE@@@Z; PE export.
inline void global_I_RpcInitNdrImports(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C1F0U)));
    target(p0);
}

// RVA 0x9C240; ?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C240U)));
    return target(self);
}

// RVA 0x9C270; ?CompareSPNAndSID@CLIENT_AUTH_INFO@@QEBAJPEBU1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CompareSPNAndSID(const void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C270U)));
    return target(self, p0, p1);
}

// RVA 0x9C3B0; ?CO_Send@@YAJPEAXIPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Send(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C3B0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9C4F0; ?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C4F0U)));
    return target(self, p0);
}

// RVA 0x9C5D8; ?RetryCall@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_RetryCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C5D8U)));
    return target(self);
}

// RVA 0x9C6D0; ?Ndr64EmbeddedUserMarshallBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshallBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C6D0U)));
    target(p0, p1, p2);
}

// RVA 0x9C6E0; ?Ndr64NonConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64NonConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C6E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x9C750; ?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncSend(void* self, void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C750U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9C8E8; ?GetListOfAvaialbleBindings@OSF_CCALL@@QEAAPEAVOSF_BINDING@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetListOfAvaialbleBindings(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C8E8U)));
    return target(self, p0);
}

// RVA 0x9C910; ?EndActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_EndActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C910U)));
    target(self);
}

// RVA 0x9C99C; ?RestartIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_RestartIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C99CU)));
    target(self);
}

// RVA 0x9C9E0; ?RpcpInterfaceGroupIdleTimerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_RpcpInterfaceGroupIdleTimerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C9E0U)));
    target(p0, p1, p2);
}

// RVA 0x9CA2C; ?BeginActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_BeginActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CA2CU)));
    target(self);
}

// RVA 0x9CADC; ?PostIdleChangeNotification@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PostIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CADCU)));
    target(self);
}

// RVA 0x9CB1C; ?HandleReply@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CB1CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9CBB0; ?HandleCallbackReply@LRPC_SCALL@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SCALL_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CBB0U)));
    target(self, p0, p1, p2);
}

// RVA 0x9CC0C; ?ValidateCallbackReply@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@PEAPEAVCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackReply(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC0CU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x9CD88; ?FreePeerResponseIfNecessary@LRPC_CALLBACK@@QEAAXXZ; PDB internal.
inline void LRPC_CALLBACK_FreePeerResponseIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CD88U)));
    target(self);
}

// RVA 0x9CDD0; ?FatalLookupErrorEncountered@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_FatalLookupErrorEncountered(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CDD0U)));
    return target(self);
}

// RVA 0x9CFA0; ?HandleCallbackRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCallbackRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CFA0U)));
    target(self, p0, p1, p2);
}

// RVA 0x9D02C; ?HandleCallbackRequest@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D02CU)));
    target(self, p0, p1);
}

// RVA 0x9D13C; ?ValidateCallbackRequest@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@HPEAPEAU_LRPC_RESPONSE_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackRequest(void* p0, void* p1, void* p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D13CU)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9D28C; ?HandleCallbackRequest@LRPC_CALLBACK@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D28CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9D300; ?FreeEmergencyOrNormalMessageWithCompletionList@@YAXPEAVLRPC_ADDRESS@@PEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessageWithCompletionList(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D300U)));
    target(p0, p1);
}

// RVA 0x9D330; ?IsSecure@RPC_INTERFACE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecure(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D330U)));
    return target(self);
}

// RVA 0x9D3E8; ?TransQueryClientNetworkAddress@OSF_SCONNECTION@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientNetworkAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D3E8U)));
    return target(self, p0);
}

// RVA 0x9D410; ?GetRpcVerifierSettings@@YAPEAU_tRpcVerifierSettings@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetRpcVerifierSettings() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D410U)));
    return target();
}

// RVA 0x9D420; ?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D420U)));
    return target(self);
}

// RVA 0x9D458; ?FindInterfaceManager@RPC_INTERFACE@@QEAAPEAVRPC_INTERFACE_MANAGER@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_FindInterfaceManager(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D458U)));
    return target(self, p0);
}

// RVA 0x9D4A0; ?I_RpcMgmtQueryDedicatedThreadPool@@YAEXZ; PE export.
[[nodiscard]] inline std::uint8_t global_I_RpcMgmtQueryDedicatedThreadPool() {
    using Fn = std::uint8_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D4A0U)));
    return target();
}

// RVA 0x9D568; ?RemoveAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@HPEAV2@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_RemoveAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D568U)));
    return target(self, p0, p1);
}

// RVA 0x9D5D0; ?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D5D0U)));
    return target(self, p0, p1);
}

// RVA 0x9D73C; ?GetCoalescedBuffer@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetCoalescedBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D73CU)));
    return target(self, p0);
}

// RVA 0x9D970; ?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D970U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9D970; ?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D970U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9D970; ?WS_CONNECTION__Send@@YAJPEAVWS_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Send(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D970U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9D9A0; ?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D9A0U)));
    return target(self, p0);
}

// RVA 0x9D9C0; ?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D9C0U)));
    return target(self, p0);
}

// RVA 0x9DA10; ?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void OSF_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DA10U)));
    target(self, p0);
}

// RVA 0x9DA28; ?CompletionListNeedsActivating@LRPC_ADDRESS@@QEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompletionListNeedsActivating(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DA28U)));
    target(self);
}

// RVA 0x9DC88; ?AddAddressToLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_AddAddressToLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DC88U)));
    target(self);
}

// RVA 0x9DCFC; ?FindAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@KPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_FindAssociation(void* self, std::uint32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DCFCU)));
    return target(self, p0, p1);
}

// RVA 0x9DDC4; ?IsMyAssocGroupId@OSF_ASSOCIATION@@QEAAHKPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ASSOCIATION_IsMyAssocGroupId(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DDC4U)));
    return target(self, p0, p1);
}

// RVA 0x9DEA0; ?ServerListen@RPC_SERVER@@QEAAJIII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ServerListen(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DEA0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9E000; ?NdrSupplementComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E000U)));
    target(p0, p1, p2);
}

// RVA 0x9E080; ?Ndr64EmbeddedUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E080U)));
    target(p0, p1);
}

// RVA 0x9E0D8; ?WS_TurnOnOffKeepAlivesWorker@@YAJPEAXHHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_TurnOnOffKeepAlivesWorker(void* p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E0D8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x9E260; ?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E260U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9E438; ?IsSupportedHttpTransAuthInfo@CLIENT_AUTH_INFO@@QEBAHPEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsSupportedHttpTransAuthInfo(const void* self, const void* p0) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E438U)));
    return target(self, p0);
}

// RVA 0x9E4A0; ?TransConnectionAllocatePacket@@YAPEAEPEAXI@Z; PE export.
[[nodiscard]] inline void* global_TransConnectionAllocatePacket(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E4A0U)));
    return target(p0, p1);
}

// RVA 0x9E4C4; ?InitializeThirdLeg@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@KPEAU_SecBufferDesc@@1@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeThirdLeg(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E4C4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9E880; ?InitializeFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAGKPEAU_SecBufferDesc@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeFirstTime(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E880U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9ECE8; ?SetMaximumLengths@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SetMaximumLengths(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ECE8U)));
    return target(self);
}

// RVA 0x9EEA0; ?PerformIdleChangeNotification@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PerformIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EEA0U)));
    target(self);
}

// RVA 0x9EF70; ?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EF70U)));
    return target(self);
}

// RVA 0x9EF80; ?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EF80U)));
    target(self, p0);
}

// RVA 0x9F070; ?NdrContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F070U)));
    target(p0, p1, p2);
}

// RVA 0x9F1B0; ?Ndr64EmbeddedUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F1B0U)));
    target(p0, p1, p2);
}

// RVA 0x9F1C0; ?HandleCallbackReply@LRPC_CALLBACK@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F1C0U)));
    target(self, p0, p1, p2);
}

// RVA 0x9F360; ?RemoveAddressFromLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RemoveAddressFromLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F360U)));
    target(self);
}

// RVA 0x9F3E0; ?GetDefaultEffectiveOnly@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F3E0U)));
    return target(self);
}

// RVA 0x9F3E0; ?IsClientReceiver@LRPC_CLIENT_PIPE_RECEIVER@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CLIENT_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F3E0U)));
    return target(self);
}

// RVA 0x9F3E0; ?IsClientSender@LRPC_PIPE_SENDER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F3E0U)));
    return target(self);
}

// RVA 0x9F3E0; ?IsFastBindingHandle@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F3E0U)));
    return target(self);
}

// RVA 0x9F3E0; ?IsSyncCall@MESSAGE_OBJECT@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F3E0U)));
    return target(self);
}

// RVA 0x9F400; ?SaveHeader@@YAHPEAPEAXPEAKPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SaveHeader(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F400U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9F490; ?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z; PE export.
inline void OSF_SCALL_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F490U)));
    target(self, p0);
}

// RVA 0x9F490; ?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z; PE export.
inline void OSF_SCONNECTION_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F490U)));
    target(self, p0);
}

// RVA 0x9F4A0; ?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F4A0U)));
    return target(self, p0);
}

// RVA 0x9F560; ?GlobalMutexClear@@YAXXZ; PDB internal.
inline void global_GlobalMutexClear() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F560U)));
    target();
}

// RVA 0x9F5DC; ?EnableLrpcSecurityCacheCleanup@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableLrpcSecurityCacheCleanup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F5DCU)));
    return target();
}

// RVA 0x9F630; ?Ndr64SystemHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F630U)));
    target(p0, p1);
}

// RVA 0x9F730; ?LrpcEpResolveCompleteRoutine@@YAXPEAVEP_LOOKUP@@@Z; PDB internal.
inline void global_LrpcEpResolveCompleteRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F730U)));
    target(p0);
}

// RVA 0x9F748; ?FindSecurityContext@OSF_SCONNECTION@@QEAAPEAVSSECURITY_CONTEXT@@KKK@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindSecurityContext(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void* (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F748U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9F818; ?Server2003NegotiateDisable@@YAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Server2003NegotiateDisable(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F818U)));
    return target(p0);
}

// RVA 0x9F8D8; ?HandleRumpMessage@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F8D8U)));
    target(self, p0);
}

// RVA 0x9FA60; ?RpcpSignalEventRundownRoutine@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSignalEventRundownRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA60U)));
    target(p0);
}

// RVA 0x9FE48; ?FreeCell@CellHeap@@QEAAXPEAXPEAH@Z; PDB internal.
inline void CellHeap_FreeCell(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FE48U)));
    target(self, p0, p1);
}

// RVA 0xA00B0; ?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA00B0U)));
    return target(self, p0);
}

// RVA 0xA02C0; ?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void LRPC_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA02C0U)));
    target(self, p0, p1);
}

// RVA 0xA03CC; ?GetStatusForTimeout@OSF_CCALL@@AEAAJPEAVOSF_BINDING_HANDLE@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetStatusForTimeout(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA03CCU)));
    return target(self, p0, p1, p2);
}

// RVA 0xA0440; ?HVSOCKET_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0440U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0xA05C8; ?HVSOCKET_ResolveVmId@@YAJPEAGPEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveVmId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA05C8U)));
    return target(p0, p1);
}

// RVA 0xA06B0; ?COMMON_TowerConstruct@@YAJPEAD00PEAGPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerConstruct(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA06B0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xA0988; ?MapProtseq@@YAHPEBD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq_2(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0988U)));
    return target(p0);
}

// RVA 0xA0A50; ?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0A50U)));
    return target(self, p0);
}

// RVA 0xA0A90; ?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0A90U)));
    return target(self, p0, p1);
}

// RVA 0xA0B94; ?SetFlagInterlockedOnce@CompositeFlags@@QEAAHI@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedOnce(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B94U)));
    return target(self, p0);
}

// RVA 0xA0D20; ?RundownContextHandles@RPCP_INTERFACE_GROUP@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void RPCP_INTERFACE_GROUP_RundownContextHandles(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0D20U)));
    target(self, p0, p1);
}

// RVA 0xA0D90; ?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0D90U)));
    return target(self);
}

// RVA 0xA0E20; ?OsfMapRpcProtocolSequence@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_OsfMapRpcProtocolSequence(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0E20U)));
    return target(p0, p1);
}

// RVA 0xA114C; ?HandleAckOrNackCallback@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleAckOrNackCallback(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA114CU)));
    target(self, p0, p1);
}

// RVA 0xA11AC; ?HandleAckOrNackCallback@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA11ACU)));
    target(self, p0);
}

// RVA 0xA1278; ?HandleAckOrNackCallback@LRPC_SCALL@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1278U)));
    target(self, p0);
}

// RVA 0xA13A0; ?TransQueryServerIpAddress@OSF_CCONNECTION@@AEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransQueryServerIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA13A0U)));
    target(self, p0);
}

// RVA 0xA14F0; ?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA14F0U)));
    return target(self, p0);
}

// RVA 0xA14F0; ?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA14F0U)));
    return target(self, p0);
}

// RVA 0xA1530; ?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1530U)));
    target(self, p0);
}

// RVA 0xA15B0; ?IsSecureClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsSecureClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA15B0U)));
    return target(p0);
}

// RVA 0xA1648; ?TransSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSend(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1648U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA1828; ?RpcpCopyUuidVector@@YAJPEAPEAU_UUID_VECTOR@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyUuidVector(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1828U)));
    return target(p0, p1);
}

// RVA 0xA18E0; ?GetMachineAccountSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetMachineAccountSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA18E0U)));
    return target(p0);
}

// RVA 0xA1FE0; ?SANSend@SAN_CONNECTION@@QEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANSend(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1FE0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA2050; ?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2050U)));
    return target(self, p0);
}

// RVA 0xA20C0; ?WS_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA20C0U)));
    return target(p0, p1);
}

// RVA 0xA2580; ?WS_SetSocketSendBuffersize@@YAJPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SetSocketSendBuffersize(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2580U)));
    return target(p0, p1);
}

// RVA 0xA2740; ?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2740U)));
    target(self, p0);
}

// RVA 0xA2780; ?Abort@NMP_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2780U)));
    return target(self);
}

// RVA 0xA2780; ?NMP_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2780U)));
    return target(p0);
}

// RVA 0xA2780; ?NMP_CONNECTION__Abort@@YAJPEAVNMP_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2780U)));
    return target(p0);
}

// RVA 0xA2790; ?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2790U)));
    target(self, p0);
}

// RVA 0xA298C; ?FreeSecurityQOSThunk@@YAXPEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
inline void global_FreeSecurityQOSThunk(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA298CU)));
    target(p0);
}

// RVA 0xA2A10; ?TCP_QueryLocalAddress@@YAJPEAX0PEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryLocalAddress(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2A10U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA2A78; ?MapStatusCode@@YAJJQEBJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapStatusCode(std::int32_t p0, const void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, const void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2A78U)));
    return target(p0, p1, p2);
}

// RVA 0xA2C10; ?LrpcServerHandleDeleteFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_DELETE_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleDeleteFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2C10U)));
    target(p0, p1, p2);
}

// RVA 0xA2C28; ?GetProtocolSequence@OSF_BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2C28U)));
    return target(self);
}

// RVA 0xA2C50; ?NdrUDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrUDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2C50U)));
    target(p0, p1, p2);
}

// RVA 0xA2CB0; ?RpcpClearThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpClearThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2CB0U)));
    target();
}

// RVA 0xA2D70; ?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2D70U)));
    return target(self);
}

// RVA 0xA2D90; ?RpcpSetThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpSetThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2D90U)));
    target();
}

// RVA 0xA2E54; ?AddObjectToList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2E54U)));
    target(self, p0);
}

// RVA 0xA2EC0; ?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2EC0U)));
    return target(self);
}

// RVA 0xA2EF0; ?InternalAllocate@NONOICF_POINTER_QUEUE_STATE@@AEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_InternalAllocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2EF0U)));
    return target(self);
}

// RVA 0xA2FE0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FE0U)));
    return target(self, p0);
}

// RVA 0xA2FE0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FE0U)));
    return target(self, p0);
}

// RVA 0xA2FE0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FE0U)));
    return target(self, p0);
}

// RVA 0xA2FF0; ?GetNextNormalizedSid@@YAHPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetNextNormalizedSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2FF0U)));
    return target(p0, p1);
}

// RVA 0xA3040; ?NdrUDTSimpleTypeMarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3040U)));
    return target(p0, p1, p2);
}

// RVA 0xA3080; ?OsfCreateRpcAddress@@YAPEAVRPC_ADDRESS@@PEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline void* global_OsfCreateRpcAddress(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3080U)));
    return target(p0);
}

// RVA 0xA3370; ?WS_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3370U)));
    return target(p0, p1);
}

// RVA 0xA33EC; ?GetEntryPoint@DLL@@QEAAPEAXPEAD@Z; PDB internal.
[[nodiscard]] inline void* DLL_GetEntryPoint(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA33ECU)));
    return target(self, p0);
}

// RVA 0xA3410; ?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3410U)));
    return target(self, p0, p1);
}

// RVA 0xA3504; ?NMP_BuildDefaultDaclForPipe@@YAJPEAXPEAPEAU_ACL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_BuildDefaultDaclForPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3504U)));
    return target(p0, p1);
}

// RVA 0xA3990; ?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3990U)));
    return target(self, p0);
}

// RVA 0xA39B0; ?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA39B0U)));
    return target(self, p0, p1);
}

// RVA 0xA3A20; ?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3A20U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA3AD0; ?SANReceive@SAN_CONNECTION@@QEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3AD0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA3B60; ?HandlePipeFault@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeFault(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3B60U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA3C70; ?AsyncPipeReceive@LRPC_BASE_CCALL@@IEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncPipeReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3C70U)));
    return target(self, p0, p1);
}

// RVA 0xA3F74; ?KillPipe@LRPC_BASE_CCALL@@QEAAXJH@Z; PDB internal.
inline void LRPC_BASE_CCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3F74U)));
    target(self, p0, p1);
}

// RVA 0xA433C; ?KillPipe@LRPC_C_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_OUT_PIPE_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA433CU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA4470; ?AckAndFreePipeBuffers@LRPC_BASE_CCALL@@IEAAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AckAndFreePipeBuffers(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4470U)));
    return target(self, p0);
}

// RVA 0xA4670; ?KillPipe@LRPC_PIPE_ERROR_INFO@@QEAAXJPEAUtagExtendedErrorInfo@@H@Z; PDB internal.
inline void LRPC_PIPE_ERROR_INFO_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4670U)));
    target(self, p0, p1, p2);
}

// RVA 0xA46EC; ?KillPipe@LRPC_S_OUT_PIPE@@QEAAXJHPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_S_OUT_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA46ECU)));
    target(self, p0, p1, p2);
}

// RVA 0xA47D0; ?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA47D0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA49B0; ?ConvertRuntimeTimeoutToWSTimeout@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_ConvertRuntimeTimeoutToWSTimeout(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA49B0U)));
    return target(p0);
}

// RVA 0xA49C4; ?DestroyContextHandlesForInterface@ASSOCIATION_HANDLE@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void ASSOCIATION_HANDLE_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA49C4U)));
    target(self, p0, p1);
}

// RVA 0xA49F0; ?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA49F0U)));
    return target(self, p0, p1);
}

// RVA 0xA4A18; ?GetActualAuthService@OSF_SCALL@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetActualAuthService(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4A18U)));
    return target(self, p0);
}

// RVA 0xA4A60; ?TCP_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4A60U)));
    return target(p0, p1);
}

// RVA 0xA4B04; ?AlpcSetPortFlags@@YAXPEAXK@Z; PDB internal.
inline void global_AlpcSetPortFlags(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4B04U)));
    target(p0, p1);
}

// RVA 0xA4B98; ?ResolveEndpointWithEpMapper@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveEndpointWithEpMapper(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4B98U)));
    return target(self, p0);
}

// RVA 0xA4BF0; ?ValidateAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4BF0U)));
    return target(p0);
}

// RVA 0xA4C1C; ?COMMON_ListenForPNPNotifications@@YAXXZ; PDB internal.
inline void global_COMMON_ListenForPNPNotifications() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4C1CU)));
    target();
}

// RVA 0xA4E64; ?AllocateCCall@OSF_CCONNECTION@@QEAAJPEAPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AllocateCCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4E64U)));
    return target(self, p0);
}

// RVA 0xA4F70; ?IfgroupIdleChangeNotificationWorkerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z; PDB internal.
inline void global_IfgroupIdleChangeNotificationWorkerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4F70U)));
    target(p0, p1, p2);
}

// RVA 0xA4F80; ?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4F80U)));
    return target(self);
}

// RVA 0xA4FD0; ?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4FD0U)));
    return target(self, p0);
}

// RVA 0xA4FF0; ?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4FF0U)));
    return target(self, p0, p1);
}

// RVA 0xA5004; ?HandlePnPStateChange@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_HandlePnPStateChange() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5004U)));
    return target();
}

// RVA 0xA50EC; ?HandleProtocolChange@TransportProtocol@@QEAAXPEAU_WSAPROTOCOL_INFOW@@HH@Z; PDB internal.
inline void TransportProtocol_HandleProtocolChange(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA50ECU)));
    target(self, p0, p1, p2);
}

// RVA 0xA53B0; ?WS_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA53B0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA53F0; ?NMP_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA53F0U)));
    return target(p0);
}

// RVA 0xA53F0; ?WS_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_WS_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA53F0U)));
    return target(p0);
}

// RVA 0xA5400; ?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5400U)));
    return target(self, p0);
}

// RVA 0xA5420; ?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5420U)));
    target(self, p0);
}

// RVA 0xA5540; ?WS_SubmitAccept@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_WS_SubmitAccept(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5540U)));
    target(p0);
}

// RVA 0xA572C; ?NdrPipesInitialize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAVNDR_PIPE_HELPER@@PEAU_NDR_ALLOCA_CONTEXT@@@Z; PDB internal.
inline void global_NdrPipesInitialize(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA572CU)));
    target(p0, p1, p2);
}

// RVA 0xA5C70; ?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5C70U)));
    target(self);
}

// RVA 0xA5D24; ?HandleCallbackReplyResponse@LRPC_CCALL@@QEAAHJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackReplyResponse(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5D24U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA5D9C; ?GetSelectiveBindingSettings@@YAKPEAW4SB_VER@@PEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSettings(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5D9CU)));
    return target(p0, p1, p2);
}

// RVA 0xA5E44; ?GetSelectiveBindingBuffer@@YAKPEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingBuffer(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5E44U)));
    return target(p0, p1);
}

// RVA 0xA60BC; ?ValidateHttpCredentialsCommon@@YAJPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateHttpCredentialsCommon(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA60BCU)));
    return target(p0);
}

// RVA 0xA61A0; ?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA61A0U)));
    return target(self, p0);
}

// RVA 0xA61B4; ?ThunkSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@PEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ThunkSecurityQOS(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA61B4U)));
    return target(p0, p1);
}

// RVA 0xA6540; ?FreeObject@OSF_CCALL@@UEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6540U)));
    target(self);
}

// RVA 0xA6560; ?AsyncPipeSend@LRPC_SCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncPipeSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6560U)));
    return target(self, p0);
}

// RVA 0xA67C0; ?FreePipeChunk@LRPC_SCALL@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1K@Z; PDB internal.
inline void LRPC_SCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA67C0U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA682C; ?HandlePipeAck@LRPC_BASE_CCALL@@QEAAXPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeAck(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA682CU)));
    target(self, p0, p1, p2);
}

// RVA 0xA6A28; ?PipeAckReceived@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@PEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@PEA_KPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_PipeAckReceived(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6A28U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA6CA8; ?ClearPipeMutex@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_ClearPipeMutex(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6CA8U)));
    target(self);
}

// RVA 0xA6CC8; ?RequestPipeMutex@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_RequestPipeMutex(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6CC8U)));
    target(self);
}

// RVA 0xA6CE8; ?RpcpErrorAddRecord@@YAXKJGPEAG0@Z; PDB internal.
inline void global_RpcpErrorAddRecord_8(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6CE8U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA6E30; ?NdrTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6E30U)));
    target(p0, p1, p2);
}

// RVA 0xA7000; ?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void NONOICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7000U)));
    target(self, p0);
}

// RVA 0xA7020; ?WS_Open@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Open(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7020U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA7088; ?CFCallDispatchFailure@LRPC_SASSOCIATION@@QEAAHPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_CFCallDispatchFailure(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7088U)));
    return target(self, p0);
}

// RVA 0xA7160; ?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7160U)));
    target(self);
}

// RVA 0xA719C; ?RemoveObjectFromList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_RemoveObjectFromList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA719CU)));
    target(self, p0);
}

// RVA 0xA7210; ?NdrpPipesInitialize32@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize32(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7210U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA72E4; ?NdrpPipesInitialize64@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize64(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA72E4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA756C; ?HandlePipeChunk@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeChunk(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA756CU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA787C; ?CleanupFailedCall@OSF_SCALL@@QEAAHJPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CleanupFailedCall(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA787CU)));
    return target(self, p0, p1);
}

// RVA 0xA79B0; ?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA79B0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA79D0; ?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA79D0U)));
    return target(self, p0);
}

// RVA 0xA79E0; ?RemoveRecursiveCall@LRPC_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RemoveRecursiveCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA79E0U)));
    target(self, p0);
}

// RVA 0xA7A40; ?COMMON_ResubmitListenCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_COMMON_ResubmitListenCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7A40U)));
    target(p0, p1, p2);
}

// RVA 0xA7A6C; ?SendAlterContextPDU@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendAlterContextPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7A6CU)));
    return target(self);
}

// RVA 0xA7BA0; ?RpcpGetEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7BA0U)));
    return target();
}

// RVA 0xA7C1C; ?NdrPartialSend@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrPartialSend(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7C1CU)));
    target(p0, p1);
}

// RVA 0xA7CBC; ?ReleaseCausalOrder@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_ReleaseCausalOrder(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7CBCU)));
    target(self);
}

// RVA 0xA7D18; ?HandlePipePull@LRPC_BASE_CCALL@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipePull(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7D18U)));
    target(self, p0, p1, p2);
}

// RVA 0xA7DE4; ?GetSelectiveBindingVersion@@YAKKPEAXPEAW4SB_VER@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingVersion(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7DE4U)));
    return target(p0, p1, p2);
}

// RVA 0xA7E44; ?AckAndFreePipeBuffers@LRPC_SCALL@@AEAAXPEAU_LIST_ENTRY@@HJ@Z; PDB internal.
inline void LRPC_SCALL_AckAndFreePipeBuffers(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7E44U)));
    target(self, p0, p1, p2);
}

// RVA 0xA80C8; ?NdrpProcHeaderUnmarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA80C8U)));
    target(p0);
}

// RVA 0xA81E0; ?CompleteSecurityToken@SECURITY_CONTEXT@@QEAAJPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CompleteSecurityToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA81E0U)));
    return target(self, p0);
}

// RVA 0xA8360; ?RejectNewConnectionRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_RejectNewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8360U)));
    target(self, p0, p1);
}

// RVA 0xA8410; ?InquireProcNum@OSF_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t OSF_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8410U)));
    return target(self);
}

// RVA 0xA885C; ?InitializeCellHeap@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeCellHeap() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA885CU)));
    return target();
}

// RVA 0xA8AE0; ?OsfBindToServer@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfBindToServer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8AE0U)));
    target(p0, p1);
}

// RVA 0xA8B10; ?NdrpLogAllocateLeakEvent@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpLogAllocateLeakEvent(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8B10U)));
    target(p0);
}

// RVA 0xA8BE4; ?SqmCallRecv@@YAXHKHK@Z; PDB internal.
inline void global_SqmCallRecv(std::int32_t p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8BE4U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA8D00; ?NdrpComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8D00U)));
    target(p0, p1, p2);
}

// RVA 0xA9360; ?NdrSystemHandleMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9360U)));
    return target(p0, p1);
}

// RVA 0xA93AC; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_195a20b003b6b8fb(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA93ACU)));
    target(p0, p1, p2, p3);
}

// RVA 0xA95F0; ?SqmCallRecvNdr@@YAXHH@Z; PDB internal.
inline void global_SqmCallRecvNdr(std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA95F0U)));
    target(p0, p1);
}

// RVA 0xA9664; ?UpdateDataPoint@@YAXPECKK@Z; PDB internal.
inline void global_UpdateDataPoint(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9664U)));
    target(p0, p1);
}

// RVA 0xA96A4; ?ProcessFaultPacket@@YAJPEAUrpcconn_fault@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ProcessFaultPacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA96A4U)));
    return target(p0, p1);
}

// RVA 0xA9854; ?ProcessComplexTSend@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTSend(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9854U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA98D0; ?IsAsyncPipeCallBeforePull@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePull(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA98D0U)));
    return target(self);
}

// RVA 0xA995C; ?InqRemoteConnAddress@OSF_SCONNECTION@@QEAAJPEAXPEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_InqRemoteConnAddress(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA995CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xA9A28; ?GetCreateAllocationContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetCreateAllocationContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9A28U)));
    return target();
}

// RVA 0xA9AF4; ?GetAllocContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetAllocContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9AF4U)));
    return target();
}

// RVA 0xA9B84; ?RecordCausalFlowOOMDispatchFailure@LRPC_SCAUSAL_FLOW@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordCausalFlowOOMDispatchFailure(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9B84U)));
    return target(self, p0);
}

// RVA 0xA9C94; ?MakeSureWeHaveNonPipeArgs@@YAXPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_MakeSureWeHaveNonPipeArgs(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9C94U)));
    target(p0, p1);
}

// RVA 0xA9D20; ?AcquireCredentials@RPC_SERVER@@QEAAJKKPEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AcquireCredentials(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9D20U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA9DE4; ?DeletePContext@OSF_CCONNECTION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CCONNECTION_DeletePContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9DE4U)));
    target(self, p0);
}

// RVA 0xA9E50; ?NdrOiSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrOiSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9E50U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA9FAC; ?RpcpLookupAccountSid@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9FACU)));
    return target(p0, p1);
}

// RVA 0xAA268; ?NdrIsAppDoneWithPipes@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrIsAppDoneWithPipes(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA268U)));
    target(p0);
}

// RVA 0xAA2C0; ?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA2C0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAA3E0; ?RpcpErrorAddRecord@@YAXKJGKKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_9(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA3E0U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xAA468; ?ShouldSkipLogging@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ShouldSkipLogging(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA468U)));
    return target(p0);
}

// RVA 0xAA4B0; ?SendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA4B0U)));
    target(self, p0, p1);
}

// RVA 0xAA500; ?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA500U)));
    return target(self);
}

// RVA 0xAA50C; ?FreeSendContextFromReceive@LRPC_BASE_CCALL@@IEAAXPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeSendContextFromReceive(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA50CU)));
    target(self, p0);
}

// RVA 0xAA548; ?MaybeQueueThisCall@OSF_SCONNECTION@@QEAAHPEAVOSF_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_MaybeQueueThisCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA548U)));
    return target(self, p0);
}

// RVA 0xAA604; ?RpcpErrorAddRecord@@YAXKJGKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_10(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA604U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xAA67C; ?SameSecurityDescriptor@RPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA67CU)));
    return target(self, p0);
}

// RVA 0xAA738; ?NdrpGetDisableClientHardeningAndLog@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpGetDisableClientHardeningAndLog() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA738U)));
    return target();
}

// RVA 0xAA784; ?NdrpLogMCCPEvent@@YAXXZ; PDB internal.
inline void global_NdrpLogMCCPEvent() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA784U)));
    target();
}

// RVA 0xAA818; ?GetAnonymousToken@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_GetAnonymousToken() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA818U)));
    return target();
}

// RVA 0xAA888; ?AbortCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_AbortCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA888U)));
    target(self);
}

// RVA 0xAA990; ?LrpcServerHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA990U)));
    target(p0, p1, p2);
}

// RVA 0xAA9A0; ?Ndr64ConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA9A0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xAAA44; ?AnsiToUnicodeString@@YAJPEAEPEAU_UNICODE_STRING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AnsiToUnicodeString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA44U)));
    return target(p0, p1);
}

// RVA 0xAAA9C; ?RemoveInterface@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RemoveInterface(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAA9CU)));
    return target(self, p0);
}

// RVA 0xAAAC4; ?NotifyAssociationClosePendingForCallback@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_NotifyAssociationClosePendingForCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAAC4U)));
    target(self);
}

// RVA 0xAAB2C; ?DoesBindingForInterfaceExist@OSF_CASSOCIATION@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_DoesBindingForInterfaceExist(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAB2CU)));
    return target(self, p0);
}

// RVA 0xAAC24; ?SetExtendedError@@YAXJ@Z; PDB internal.
inline void global_SetExtendedError(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAC24U)));
    target(p0);
}

// RVA 0xAAC5C; ?WaitServerListen@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitServerListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAC5CU)));
    return target(self);
}

// RVA 0xAACD8; ?FullReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAX@Z0@Z; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitAsync(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAACD8U)));
    target(self, p0, p1);
}

// RVA 0xAAD24; ?TransQueryClientIpAddress@OSF_SCONNECTION@@QEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_SCONNECTION_TransQueryClientIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAD24U)));
    target(self, p0);
}

// RVA 0xAAD54; ?Cleanup@RPCP_ALPC_HANDLE_ATTR@@QEAAXXZ; PDB internal.
inline void RPCP_ALPC_HANDLE_ATTR_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAD54U)));
    target(self);
}

// RVA 0xAAD90; ?TransConnectionReallocPacket@@YAJPEAXPEAPEAEII@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransConnectionReallocPacket(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAD90U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xAAD9C; ?NdrpDisableClientHarden@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpDisableClientHarden() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAD9CU)));
    return target();
}

// RVA 0xAAEA0; ?NMP_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_NMP_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAEA0U)));
    target(p0);
}

// RVA 0xAAF4C; ?DoWork@BCache2@@QEAAXXZ; PDB internal.
inline void BCache2_DoWork(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAF4CU)));
    target(self);
}

// RVA 0xAAFA0; ?InitRpcTLS@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitRpcTLS() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAFA0U)));
    return target();
}

// RVA 0xAAFC0; ?PrepareMachineAccountSid@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareMachineAccountSid() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAFC0U)));
    return target();
}

// RVA 0xAAFF8; ?ImpersonateFromCallbackData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateFromCallbackData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAFF8U)));
    return target(self);
}

// RVA 0xAB040; ?ThreadHandle@THREAD@@QEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* THREAD_ThreadHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB040U)));
    return target(self);
}

// RVA 0xAB078; ?RemoveObjectFromProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB078U)));
    target(p0);
}

// RVA 0xAB0D8; ?NdrpCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrpCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB0D8U)));
    target(p0, p1, p2);
}

// RVA 0xAB1A0; ?DecryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DecryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB1A0U)));
    return target(p0);
}

// RVA 0xAB1C8; ?Ndr64pIsStructStringTerminator@@YAHPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pIsStructStringTerminator(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB1C8U)));
    return target(p0, p1);
}

// RVA 0xAB1F0; ?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB1F0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB210; ?NdrGetPipeBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@KPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NdrGetPipeBuffer(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB210U)));
    return target(p0, p1, p2);
}

// RVA 0xAB294; ?TransSetSendBufferSize@OSF_SCONNECTION@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSetSendBufferSize(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB294U)));
    return target(self, p0);
}

// RVA 0xAB2B8; ?CheckVerificationTrailer@OSF_SCALL@@QEAAHPEAE0PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CheckVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB2B8U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB314; ?NdrpUserMemoryValidate@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpUserMemoryValidate(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB314U)));
    target(p0, p1, p2);
}

// RVA 0xAB360; ?AcceptThirdLeg@OSF_SCONNECTION@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB360U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAB44C; ?DuplicateHttpTransportCredentials@@YAPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_V3_W@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateHttpTransportCredentials(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB44CU)));
    return target(p0);
}

// RVA 0xAB470; ?SAN_CONNECTION__SANSend@@YAJPEAVSAN_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANSend(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB470U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xAB470; ?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB470U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAB470; ?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB470U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAC148; ?InitializeRpcVerifier@@YAXXZ; PDB internal.
inline void global_InitializeRpcVerifier() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC148U)));
    target();
}

// RVA 0xAC9F4; ?LoadRpcShim@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadRpcShim() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC9F4U)));
    return target();
}

// RVA 0xAD6B8; ?AgeOldestCachedSContext@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_AgeOldestCachedSContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD6B8U)));
    target(self);
}

// RVA 0xAD920; ?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD920U)));
    return target(self, p0, p1);
}

// RVA 0xADB00; ?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADB00U)));
    target(self);
}

// RVA 0xADB38; ?CleanupSparsePipes@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADB38U)));
    target(self);
}

// RVA 0xADD1C; ?FaultAlpcPipeAck@LRPC_ADDRESS@@QEAAXPEAU_LRPC_PIPE_ACK@@J@Z; PDB internal.
inline void LRPC_ADDRESS_FaultAlpcPipeAck(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADD1CU)));
    target(self, p0, p1);
}

// RVA 0xADE00; ?AbortAsyncCall@CALL@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?AbortAsyncCall@MESSAGE_OBJECT@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?AsyncReceive@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1);
}

// RVA 0xADE00; ?AsyncSend@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?Bind@BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1);
}

// RVA 0xADE00; ?FindOrCreateAuditCacheEntry@SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1);
}

// RVA 0xADE00; ?GetCallStatus@MESSAGE_OBJECT@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self);
}

// RVA 0xADE00; ?GetSystemHandle@CALL@@UEAAJKEKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xADE00; ?ImpersonateClientContainer@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self);
}

// RVA 0xADE00; ?InqClientTransportIdentity@SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?InqSecurityContext@CALL@@UEAAJPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?InqSecurityContextKeyInfo@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?IsServerLocal@BINDING_HANDLE@@UEAAJPEAI@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?MarshalBindingHandleAndInterfaceForNDF@BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xADE00; ?ReallocPipeBuffer@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1);
}

// RVA 0xADE00; ?RevertContainerImpersonation@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self);
}

// RVA 0xADE00; ?SetAsyncHandle@MESSAGE_OBJECT@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0);
}

// RVA 0xADE00; ?TurnOnOffKeepAlives@SCALL@@UEAAJHKK@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE00U)));
    return target(self, p0, p1, p2);
}

// RVA 0xADE10; ?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE10U)));
    target(self, p0);
}

// RVA 0xADE50; ?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE50U)));
    return target(self, p0, p1);
}

// RVA 0xADEB0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADEB0U)));
    return target(self, p0);
}

// RVA 0xADEB0; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADEB0U)));
    return target(self, p0);
}

// RVA 0xADEEC; ?HandleBrokenPipeMessage@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleBrokenPipeMessage(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADEECU)));
    target(self, p0, p1);
}

// RVA 0xADFBC; ?HandlePipeAckOrPull@LRPC_SCALL@@QEAAJPEAPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADFBCU)));
    return target(self, p0);
}

// RVA 0xAE0C8; ?HandleRumpMessage@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE0C8U)));
    target(self, p0);
}

// RVA 0xAE150; ?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE150U)));
    return target(self, p0);
}

// RVA 0xAE1FC; ?ImpersonateClientContainer@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientContainer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE1FCU)));
    return target(self, p0);
}

// RVA 0xAE2B0; ?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2B0U)));
    return target(self);
}

// RVA 0xAE2CC; ?InitOutPipeData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InitOutPipeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2CCU)));
    return target(self);
}

// RVA 0xAE4E0; ?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void LRPC_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE4E0U)));
    target(self, p0);
}

// RVA 0xAE500; ?LrpcSAssociationIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcSAssociationIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE500U)));
    target(p0, p1);
}

// RVA 0xAE520; ?LrpcServerHandleBrokenPipeMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenPipeMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE520U)));
    target(p0, p1, p2);
}

// RVA 0xAE5D0; ?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE5D0U)));
    target(self, p0);
}

// RVA 0xAE670; ?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE670U)));
    return target(self, p0, p1);
}

// RVA 0xAE870; ?Receive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE870U)));
    return target(self, p0, p1);
}

// RVA 0xAE870; ?Send@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE870U)));
    return target(self, p0);
}

// RVA 0xAE974; ?RecordSuccessfulPipeSend@LRPC_SCALL@@AEAAXH@Z; PDB internal.
inline void LRPC_SCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE974U)));
    target(self, p0);
}

// RVA 0xAE9E4; ?ReplyWithPipeFault@LRPC_SCALL@@AEAAJPEAU_LRPC_FAULT_MESSAGE@@HJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithPipeFault(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE9E4U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAEAB0; ?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEAB0U)));
    return target(self);
}

// RVA 0xAEAE0; ?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEAE0U)));
    target(self);
}

// RVA 0xAEB00; ?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB00U)));
    target(self);
}

// RVA 0xAEB20; ?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB20U)));
    target(self);
}

// RVA 0xAEB30; ?SparsePipeDetected@LRPC_SASSOCIATION@@AEAAJPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_SparsePipeDetected(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB30U)));
    return target(self, p0);
}

// RVA 0xAED50; ?I_RpcFixTransferSyntax@@YAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void global_I_RpcFixTransferSyntax(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAED50U)));
    target(p0);
}

// RVA 0xAEEB4; ?FwExtCliConnectToBFEIfNecessary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtCliConnectToBFEIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEEB4U)));
    return target();
}

// RVA 0xAEF54; ?FwExtGetLogonIdFromCurrentThread@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtGetLogonIdFromCurrentThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF54U)));
    return target(p0);
}

// RVA 0xAEF70; ?I_RpcFwThisIsTheManager@@YAXXZ; PE export.
inline void global_I_RpcFwThisIsTheManager() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF70U)));
    target();
}

// RVA 0xAEF9C; ?LoadFirewallExtensionInternal@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionInternal() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF9CU)));
    return target();
}

// RVA 0xAEFF0; ?I_RpcInitFwImports@@YAXPEAU_RPC_HELPER_FW_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitFwImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEFF0U)));
    target(p0);
}

// RVA 0xAF080; ?I_RpcInitImports@@YAXPEAU_RPC_HELPER_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF080U)));
    target(p0);
}

// RVA 0xAF140; ?I_RpcServerTurnOnOffKeepalives@@YAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcServerTurnOnOffKeepalives(void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF140U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xB0260; ?I_RpcVerifierCorruptionExpected@@YAHXZ; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcVerifierCorruptionExpected() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0260U)));
    return target();
}

// RVA 0xB0270; ?IsCurrentUserAdmin@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCurrentUserAdmin() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0270U)));
    return target();
}

// RVA 0xB0354; ?IsInterfaceExempt@@YAHPEAU_GUID@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsInterfaceExempt(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0354U)));
    return target(p0, p1);
}

// RVA 0xB03A0; ?NDRVerifierGetExtendedRpcMessageBufferLength@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NDRVerifierGetExtendedRpcMessageBufferLength(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB03A0U)));
    return target(p0);
}

// RVA 0xB03E0; ?PrintCurrentStackTrace@@YAXII@Z; PDB internal.
inline void global_PrintCurrentStackTrace(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB03E0U)));
    target(p0, p1);
}

// RVA 0xB0580; ?RpcCertMatchPrincipalName@@YAJPEBU_CERT_CONTEXT@@PEAG@Z; PE export.
[[nodiscard]] inline std::int32_t global_RpcCertMatchPrincipalName(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0580U)));
    return target(p0, p1);
}

// RVA 0xB0944; ?ValidateSChannelFullAuthIdentity@@YAJKPEAU_SEC_WINNT_AUTH_IDENTITY_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSChannelFullAuthIdentity(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0944U)));
    return target(p0, p1);
}

// RVA 0xB0DE4; ?AcquireCausalOrder@OSF_CCONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AcquireCausalOrder(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0DE4U)));
    return target(self, p0);
}

// RVA 0xB0E6C; ?AddRecursiveEntry@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AddRecursiveEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0E6CU)));
    return target(self, p0, p1);
}

// RVA 0xB0F70; ?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0F70U)));
    target(self);
}

// RVA 0xB0FD4; ?AddToSequenceForThisThread@OsfCCallSequence@@SAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OsfCCallSequence_AddToSequenceForThisThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0FD4U)));
    return target(p0);
}

// RVA 0xB1098; ?AllocateCCallAsync@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCallAsync(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1098U)));
    return target(self, p0);
}

// RVA 0xB1200; ?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1200U)));
    return target(self, p0);
}

// RVA 0xB1248; ?AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@HPEAVOSF_BINDING_HANDLE@@JPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_AutoRetryCall(void* p0, std::int32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1248U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xB13A0; ?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB13A0U)));
    return target(self);
}

// RVA 0xB1494; ?CalculateSendLength@OSF_CCALL@@AEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_CalculateSendLength(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1494U)));
    return target(self);
}

// RVA 0xB14F4; ?CallCancelled@OSF_CCONNECTION@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_CallCancelled(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB14F4U)));
    return target(self, p0);
}

// RVA 0xB1560; ?Cancel@OSF_CCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1560U)));
    return target(self, p0);
}

// RVA 0xB1580; ?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1580U)));
    return target(self, p0);
}

// RVA 0xB1838; ?CheckPipeSendForIncompleteBuffer@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckPipeSendForIncompleteBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1838U)));
    return target(self, p0);
}

// RVA 0xB18A0; ?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB18A0U)));
    return target(self, p0);
}

// RVA 0xB1920; ?DealWithAlterContextResp@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAH2@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_DealWithAlterContextResp(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1920U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB1B74; ?DealWithCallback@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_DealWithCallback(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1B74U)));
    return target(self, p0, p1);
}

// RVA 0xB1D18; ?EatAuthInfoFromDroppedPacket@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_EatAuthInfoFromDroppedPacket(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1D18U)));
    return target(self, p0, p1);
}

// RVA 0xB1F04; ?EpResolve@OSF_CCALL@@QEAAXXZ; PDB internal.
inline void OSF_CCALL_EpResolve(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1F04U)));
    target(self);
}

// RVA 0xB2144; ?ForceIdleLeastEfficientConnection@OSF_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ForceIdleLeastEfficientConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2144U)));
    target(self);
}

// RVA 0xB2230; ?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2230U)));
    target(self, p0);
}

// RVA 0xB2260; ?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void CALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2260U)));
    target(self, p0);
}

// RVA 0xB2280; ?AsyncReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?AsyncSend@LRPC_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?BindingCopy@MESSAGE_OBJECT@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?ConstructSPN@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?GetBuffer@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?GetBuffer@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?HandleAsyncSendFailure@LRPC_BASE_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?HandleReinitSecurityAttributes@LRPC_BASE_CCALL@@MEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?HandleSendReceiveFailure@LRPC_BASE_CCALL@@MEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?NegotiateTransferSyntax@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?PrepareBindingHandle@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?Receive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0, p1);
}

// RVA 0xB2280; ?Send@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?SendReceive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2280; ?SendReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2280U)));
    return target(self, p0);
}

// RVA 0xB2290; ?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2290U)));
    return target(self, p0, p1);
}

// RVA 0xB2788; ?GetBufferDo@OSF_CCALL@@QEAAJIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferDo(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2788U)));
    return target(self, p0, p1);
}

// RVA 0xB27F0; ?GetCallStatus@CALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB27F0U)));
    return target(self);
}

// RVA 0xB2800; ?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2800U)));
    return target(self, p0);
}

// RVA 0xB2820; ?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2820U)));
    return target(self, p0);
}

// RVA 0xB283C; ?InqSecurityContextKeyInfo@SECURITY_CONTEXT@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB283CU)));
    return target(self, p0);
}

// RVA 0xB28FC; ?IsAsyncPipeCallBeforePush@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePush(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB28FCU)));
    return target(self);
}

// RVA 0xB291C; ?IsBindingReset@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsBindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB291CU)));
    return target(self);
}

// RVA 0xB2954; ?IsEndpointResolved@OSF_BINDING_HANDLE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsEndpointResolved(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2954U)));
    return target(self);
}

// RVA 0xB29B0; ?IsLoopback@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsLoopback(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB29B0U)));
    return target(self);
}

// RVA 0xB2A04; ?IsRefCountZero@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_IsRefCountZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2A04U)));
    return target(self);
}

// RVA 0xB2A60; ?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2A60U)));
    return target(self, p0);
}

// RVA 0xB2AAC; ?KeepConnectionOnAccessDenied@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_KeepConnectionOnAccessDenied(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2AACU)));
    return target(self);
}

// RVA 0xB2B20; ?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2B20U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB3040; ?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3040U)));
    return target(self, p0);
}

// RVA 0xB305C; ?NegotiateTransferSyntaxAndGetBuffer@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_NegotiateTransferSyntaxAndGetBuffer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB305CU)));
    return target(p0, p1, p2);
}

// RVA 0xB3150; ?OsfEpResolve@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfEpResolve(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3150U)));
    target(p0, p1);
}

// RVA 0xB3268; ?PacketMissedNotification@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_PacketMissedNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3268U)));
    target(self);
}

// RVA 0xB3290; ?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3290U)));
    return target(self, p0, p1);
}

// RVA 0xB3380; ?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3380U)));
    return target(self, p0, p1);
}

// RVA 0xB3518; ?ReferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ReferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3518U)));
    target(self, p0);
}

// RVA 0xB3578; ?RemoveRecursiveCall@OSF_BINDING_HANDLE@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_BINDING_HANDLE_RemoveRecursiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3578U)));
    target(self, p0);
}

// RVA 0xB3610; ?ResetCallId@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ResetCallId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3610U)));
    return target(self, p0);
}

// RVA 0xB3690; ?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3690U)));
    return target(self, p0);
}

// RVA 0xB36D8; ?SendCancelPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendCancelPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB36D8U)));
    return target(self);
}

// RVA 0xB376C; ?SendFault@OSF_CCALL@@AEAAXJH@Z; PDB internal.
inline void OSF_CCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB376CU)));
    target(self, p0, p1);
}

// RVA 0xB3830; ?SendOrphanPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendOrphanPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3830U)));
    return target(self);
}

// RVA 0xB38C0; ?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB38C0U)));
    return target(self, p0);
}

// RVA 0xB39E4; ?SetRdrData@OSF_BINDING_HANDLE@@QEAAJPEBVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SetRdrData(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB39E4U)));
    return target(self, p0);
}

// RVA 0xB3A60; ?SetSystemHandle@CALL@@UEAAJPEAXEKPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3A60U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB3A78; ?SupportedPContextLocked@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContextLocked(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3A78U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB3B00; ?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ToStringBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3B00U)));
    return target(self, p0, p1);
}

// RVA 0xB3B38; ?TransReallocBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReallocBuffer(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3B38U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB3BAC; ?TransSetSendBufferSize@OSF_CCONNECTION@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSetSendBufferSize(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3BACU)));
    return target(self, p0);
}

// RVA 0xB3BD4; ?TransferEEInfoToThread@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_TransferEEInfoToThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3BD4U)));
    target(self);
}

// RVA 0xB3C1C; ?WaitForSend@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_WaitForSend(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3C1CU)));
    target(self);
}

// RVA 0xB47A0; ?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB47A0U)));
    return target(self, p0);
}

// RVA 0xB4844; ?AbortQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4844U)));
    target(self);
}

// RVA 0xB4900; ?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4900U)));
    return target(self, p0, p1);
}

// RVA 0xB4A60; ?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4A60U)));
    return target(self, p0);
}

// RVA 0xB4B78; ?AuditInboundRpcCall@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4B78U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB4C08; ?AuditInboundRpcCall_new@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall_new(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4C08U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB4EA0; ?AuditInboundRpcCall_old@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall_old(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4EA0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB514C; ?AuditRemoteRpcCall@OSF_SCALL@@QEAAXPEAUrpcconn_request@@KI@Z; PDB internal.
inline void OSF_SCALL_AuditRemoteRpcCall(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB514CU)));
    target(self, p0, p1, p2);
}

// RVA 0xB52C8; ?AuditRemoteRpcCallBlocked@OSF_SCALL@@QEAAXJI@Z; PDB internal.
inline void OSF_SCALL_AuditRemoteRpcCallBlocked(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB52C8U)));
    target(self, p0, p1);
}

// RVA 0xB5430; ?Cancel@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5430U)));
    return target(self, p0);
}

// RVA 0xB5450; ?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5450U)));
    target(self);
}

// RVA 0xB54B0; ?CompleteListen@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB54B0U)));
    return target(self);
}

// RVA 0xB5640; ?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5640U)));
    target(self);
}

// RVA 0xB5680; ?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void OSF_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5680U)));
    target(self, p0, p1);
}

// RVA 0xB57E4; ?DispatchQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_DispatchQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB57E4U)));
    target(self);
}

// RVA 0xB5894; ?DoSecurityCallbackAndAccessCheck@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DoSecurityCallbackAndAccessCheck(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5894U)));
    return target(self, p0, p1);
}

// RVA 0xB5CA4; ?EatAuthInfoFromPacket@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5CA4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB5D0C; ?EatAuthInfoFromPacket_new@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket_new(void* self, void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5D0CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB6328; ?EatAuthInfoFromPacket_old@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket_old(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6328U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB6934; ?ExtractIpFromString@@YAHPEAGPEAVRPC_CLIENT_IP_ADDRESS@@PEAU_FwRpcAddr@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ExtractIpFromString(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6934U)));
    return target(p0, p1, p2);
}

// RVA 0xB6A50; ?FindCall@OSF_SCONNECTION@@QEAAPEAVOSF_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindCall(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6A50U)));
    return target(self, p0);
}

// RVA 0xB6AD0; ?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6AD0U)));
    return target(self, p0, p1);
}

// RVA 0xB6B90; ?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6B90U)));
    target(self, p0);
}

// RVA 0xB6BA4; ?FwFilter@OSF_SCALL@@QEAAJPEAU_GUID@@GPEAGPEAHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FwFilter(void* self, void* p0, std::uint16_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6BA4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB7010; ?GetAssociationID@OSF_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7010U)));
    return target(self);
}

// RVA 0xB7030; ?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7030U)));
    return target(self, p0, p1);
}

// RVA 0xB708C; ?GetBufferDo@OSF_SCALL@@QEAAJPEAPEAXIHIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBufferDo(void* self, void* p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB708CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB7110; ?GetCoalescedBuffer@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetCoalescedBuffer(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7110U)));
    return target(self, p0, p1);
}

// RVA 0xB732C; ?GetProtocolSequence@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB732CU)));
    return target(self);
}

// RVA 0xB7364; ?GetRpcCallAuditParmeters@OSF_SCALL@@QEAAHPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetRpcCallAuditParmeters(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7364U)));
    return target(self, p0);
}

// RVA 0xB7420; ?GetRpcCallConnectionAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
inline void OSF_SCALL_GetRpcCallConnectionAuditParmeters(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7420U)));
    target(self, p0);
}

// RVA 0xB7564; ?GetServerPrincipalName@OSF_SCALL@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetServerPrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7564U)));
    return target(self, p0, p1);
}

// RVA 0xB75F0; ?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB75F0U)));
    return target(self, p0);
}

// RVA 0xB7630; ?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7630U)));
    return target(self, p0);
}

// RVA 0xB7650; ?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7650U)));
    return target(self, p0);
}

// RVA 0xB7670; ?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7670U)));
    target(self, p0);
}

// RVA 0xB7690; ?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCONNECTION_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7690U)));
    target(self, p0);
}

// RVA 0xB76A0; ?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB76A0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB7790; ?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7790U)));
    target(self, p0);
}

// RVA 0xB77B4; ?IsExemptCall@OSF_SCALL@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsExemptCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB77B4U)));
    return target(self, p0);
}

// RVA 0xB77F0; ?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z; PDB internal.
inline void OSF_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB77F0U)));
    target(self, p0);
}

// RVA 0xB7850; ?PnpNotify@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7850U)));
    target(self);
}

// RVA 0xB7870; ?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7870U)));
    return target(self);
}

// RVA 0xB7920; ?ProcessVerificationTrailer@OSF_SCALL@@QEAAHPEAUrpc_sec_verification_trailer_command@@PEAEPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7920U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB7AA0; ?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7AA0U)));
    return target(self, p0, p1);
}

// RVA 0xB7B60; ?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B60U)));
    return target(self, p0, p1);
}

// RVA 0xB7C58; ?ReleaseRpcCallAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
inline void OSF_SCALL_ReleaseRpcCallAuditParmeters(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7C58U)));
    target(self, p0);
}

// RVA 0xB7CA0; ?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7CA0U)));
    target(self);
}

// RVA 0xB7D00; ?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7D00U)));
    return target(self, p0);
}

// RVA 0xB7F7C; ?SendRequestOrResponse@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@E@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendRequestOrResponse(void* self, void* p0, std::uint8_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7F7CU)));
    return target(self, p0, p1);
}

// RVA 0xB8190; ?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8190U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB81F0; ?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB81F0U)));
    target(self);
}

// RVA 0xB8230; ?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8230U)));
    target(self);
}

// RVA 0xB8240; ?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8240U)));
    return target(self, p0);
}

// RVA 0xB82E0; ?TestCancel@OSF_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB82E0U)));
    return target(self);
}

// RVA 0xB82F0; ?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB82F0U)));
    return target(self, p0);
}

// RVA 0xB8380; ?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8380U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB83F4; ?ValidateUpgradeCriteria@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_ValidateUpgradeCriteria(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB83F4U)));
    target(self);
}

// RVA 0xB8420; ?WakeUpPipeThreadIfNecessary@OSF_SCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_WakeUpPipeThreadIfNecessary(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8420U)));
    return target(self, p0);
}

// RVA 0xB8AC8; ?CancelCall@THREAD@@QEAAJHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_CancelCall(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8AC8U)));
    return target(self, p0, p1);
}

// RVA 0xB8B60; ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_LrpcCancelThread(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8B60U)));
    return target(p0, p1);
}

// RVA 0xB8CCC; ?ThreadFreed@OsfCCallSequence@@QEAAXXZ; PDB internal.
inline void OsfCCallSequence_ThreadFreed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8CCCU)));
    target(self);
}

// RVA 0xB8E90; ?DoesThisProcessCmdLineStartWithThisString@@YAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesThisProcessCmdLineStartWithThisString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8E90U)));
    return target(p0, p1);
}

// RVA 0xB8EE0; ?EpAddError@@YAXKPEAG0PEAU_GUID@@J@Z; PDB internal.
inline void global_EpAddError(std::uint32_t p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8EE0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xB8F60; ?GetDefaultSecurityDll@@YAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultSecurityDll(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8F60U)));
    return target(p0, p1);
}

// RVA 0xB9060; ?IsThisProcessAnException@@YAJPEAUHKEY__@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsThisProcessAnException(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9060U)));
    return target(p0, p1);
}

// RVA 0xB9294; ?ReadPackageLegInfo@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPackageLegInfo() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9294U)));
    return target();
}

// RVA 0xB9984; ?CheckAuditCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckAuditCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9984U)));
    return target(self, p0, p1);
}

// RVA 0xB99DC; ?CompleteAsyncSecurityCallback@SCALL@@QEAAXJ@Z; PDB internal.
inline void SCALL_CompleteAsyncSecurityCallback(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB99DCU)));
    target(self, p0);
}

// RVA 0xB9B08; ?CreateOrUpdateAddresses@RPC_SERVER@@QEAAXXZ; PDB internal.
inline void RPC_SERVER_CreateOrUpdateAddresses(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9B08U)));
    target(self);
}

// RVA 0xB9DB0; ?DelayedDispatch@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_DelayedDispatch(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9DB0U)));
    target(p0, p1);
}

// RVA 0xB9E10; ?DoAuditCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoAuditCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9E10U)));
    target(self, p0, p1);
}

// RVA 0xB9E54; ?EpAdd@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAdd(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9E54U)));
    target(self, p0);
}

// RVA 0xB9F4C; ?FwEpEndpoint@@YAPEAGPEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* global_FwEpEndpoint(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9F4CU)));
    return target(p0);
}

// RVA 0xB9F64; ?FwEpEndpointFlags@@YAKPEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_FwEpEndpointFlags(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9F64U)));
    return target(p0);
}

// RVA 0xB9F78; ?GetEpAddAddrForEp@RPC_INTERFACE@@QEAAPEAVRPC_ADDRESS@@PEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_GetEpAddAddrForEp(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9F78U)));
    return target(self, p0);
}

// RVA 0xBA050; ?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA050U)));
    return target(self);
}

// RVA 0xBA060; ?InquireInterfaceId@RPC_INTERFACE@@QEAAPEAU_RPC_IF_ID@@XZ; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_InquireInterfaceId(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA060U)));
    return target(self);
}

// RVA 0xBA0AC; ?InquireInterfaceIds@RPC_SERVER@@QEAAJPEAPEAURPC_IF_ID_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireInterfaceIds(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA0ACU)));
    return target(self, p0);
}

// RVA 0xBA1B0; ?InquireManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InquireManagerEpv(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA1B0U)));
    return target(self, p0, p1);
}

// RVA 0xBA274; ?IsAuditCacheEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditCacheEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA274U)));
    return target();
}

// RVA 0xBA2A8; ?IsEndpointRegistered@RPC_SERVER@@QEAAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_IsEndpointRegistered(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA2A8U)));
    return target(self, p0, p1);
}

// RVA 0xBA3A0; ?Link@MTMLinkSymmetric@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLinkSymmetric_Link(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA3A0U)));
    return target(self, p0);
}

// RVA 0xBA3F4; ?LinkToInterfaceIfNecessary@RPC_ADDRESS@@QEAAHPEAVMTMLinkSymmetric@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_LinkToInterfaceIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA3F4U)));
    return target(self, p0);
}

// RVA 0xBA42C; ?NeedsUnregistration@RPC_INTERFACE@@QEAAHPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_NeedsUnregistration(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA42CU)));
    return target(self, p0);
}

// RVA 0xBA4C8; ?OutLink@MTMLink@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLink_OutLink(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA4C8U)));
    return target(self, p0);
}

// RVA 0xBA4F4; ?PruneForEpRegistration@RPCP_INTERFACE_GROUP@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPCP_INTERFACE_GROUP_PruneForEpRegistration(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA4F4U)));
    return target(self);
}

// RVA 0xBA6EC; ?ReadAuditPolicySetting@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadAuditPolicySetting() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA6ECU)));
    return target();
}

// RVA 0xBA7CC; ?RestartAddress@RPC_ADDRESS@@QEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_RestartAddress(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA7CCU)));
    return target(self, p0, p1);
}

// RVA 0xBA8AC; ?UnLink@MTMLinkSymmetric@@QEAAXPEAV1@@Z; PDB internal.
inline void MTMLinkSymmetric_UnLink(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA8ACU)));
    target(self, p0);
}

// RVA 0xBA8DC; ?WaitForValue@WAITABLE_INTERLOCKED_INTEGER@@QEAAXJ@Z; PDB internal.
inline void WAITABLE_INTERLOCKED_INTEGER_WaitForValue(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA8DCU)));
    target(self, p0);
}

// RVA 0xBAA00; ?AddComputerNameToChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_AddComputerNameToChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAA00U)));
    target(p0);
}

// RVA 0xBAB60; ?ConvertPrivateBlobToPublicBlob@@YAJPEAUtagBinaryEEInfo@@HPEAUtagBinaryParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateBlobToPublicBlob(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAB60U)));
    return target(p0, p1, p2);
}

// RVA 0xBABC8; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEAString@@HPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString_2(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBABC8U)));
    return target(p0, p1, p2);
}

// RVA 0xBAC2C; ?ConvertPublicBlobToPrivateBlob@@YAJPEAUtagBinaryParam@@PEAUtagBinaryEEInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicBlobToPrivateBlob(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAC2CU)));
    return target(p0, p1);
}

// RVA 0xBAC7C; ?ConvertPublicStringToPrivateString@@YAJPEBDPEAUtagEEAString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString_2(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAC7CU)));
    return target(p0, p1);
}

// RVA 0xBAD0C; ?DuplicateBlob@@YAJPEAXFPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicateBlob(void* p0, std::int16_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAD0CU)));
    return target(p0, p1, p2);
}

// RVA 0xBAD70; ?DuplicatePrivateString@@YAJPEAUtagEEAString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString_2(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAD70U)));
    return target(p0, p1);
}

// RVA 0xBADC4; ?FreePublicInfoMemory@@YAXPEAX@Z; PDB internal.
inline void global_FreePublicInfoMemory(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBADC4U)));
    target(p0);
}

// RVA 0xBADE8; ?GetLengthOfPickledEEInfo@@YAJPEAUtagExtendedErrorInfo@@PEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLengthOfPickledEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBADE8U)));
    return target(p0, p1);
}

// RVA 0xBAF34; ?KnockOffLastButOneEEInfoRecord@@YAHPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_KnockOffLastButOneEEInfoRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAF34U)));
    return target(p0);
}

// RVA 0xBB13C; ?RpcpErrorAddRecord@@YAXKJGKKPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_11(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB13CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBB1FC; ?RpcpErrorAddRecord@@YAXKJGPEAD0G@Z; PDB internal.
inline void global_RpcpErrorAddRecord_12(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint16_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB1FCU)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xBB2EC; ?RpcpErrorAddRecord@@YAXKJGPEAD@Z; PDB internal.
inline void global_RpcpErrorAddRecord_13(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB2ECU)));
    target(p0, p1, p2, p3);
}

// RVA 0xBB348; ?RpcpErrorAddRecord@@YAXKJGPEAG000@Z; PDB internal.
inline void global_RpcpErrorAddRecord_14(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB348U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBB554; ?StripComputerNameIfRedundant@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_StripComputerNameIfRedundant(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB554U)));
    target(p0);
}

// RVA 0xBBC6C; ?LookupFailedCleanup@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupFailedCleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBC6CU)));
    target(self);
}

// RVA 0xBBC98; ?SqmPortAllocation@@YAXXZ; PDB internal.
inline void global_SqmPortAllocation() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBC98U)));
    target();
}

// RVA 0xBCD88; ?CommonConstructor@RPC_HTTP_RDR_DATA@@AEAAJPEBU_GUID@@PEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@0H@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_CommonConstructor(void* self, const void* p0, const void* p1, const void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCD88U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBCE20; ?ConvertAuthIdentity@@YAPEAU_SEC_WINNT_AUTH_IDENTITY_W@@PEAU_SEC_WINNT_AUTH_IDENTITY_A@@@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCE20U)));
    return target(p0);
}

// RVA 0xBCFC0; ?EncodeAuthIdentityAsStrings@@YAJPEAXPEAPEBG11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncodeAuthIdentityAsStrings(void* p0, const void* p1, const void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCFC0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBD080; ?EncryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD080U)));
    return target(p0);
}

// RVA 0xBD0B0; ?FreeAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_FreeAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD0B0U)));
    target(p0);
}

// RVA 0xBD0D4; ?GetDecryptedAuthIdentity@BINDING_HANDLE@@KAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_GetDecryptedAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD0D4U)));
    return target(p0, p1);
}

// RVA 0xBD130; ?InqPrivateOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD130U)));
    return target(self, p0, p1);
}

// RVA 0xBD140; ?IsEqual@RPC_HTTP_RDR_DATA@@QEAAHPEBV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_IsEqual(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD140U)));
    return target(self, p0);
}

// RVA 0xBD20C; ?IsGetMachineAccountErrorFatal@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsGetMachineAccountErrorFatal(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD20CU)));
    return target(p0);
}

// RVA 0xBD240; ?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD240U)));
    return target(self, p0);
}

// RVA 0xBD24C; ?SetCookieAuth@RPC_HTTP_RDR_DATA@@QEAAJPEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetCookieAuth(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD24CU)));
    return target(self, p0);
}

// RVA 0xBD310; ?SetResourceTypeUuid@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetResourceTypeUuid(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD310U)));
    return target(self, p0);
}

// RVA 0xBD370; ?SetSessionId@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetSessionId(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD370U)));
    return target(self, p0);
}

// RVA 0xBD3D4; ?TestForEmptyAuthIdentity@@YAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TestForEmptyAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD3D4U)));
    return target(p0, p1);
}

// RVA 0xBD4B0; ?WipeAndFreeEncodedString@@YAXPEBG@Z; PDB internal.
inline void global_WipeAndFreeEncodedString(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD4B0U)));
    target(p0);
}

// RVA 0xBD4E0; ?WipeOutAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_WipeOutAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD4E0U)));
    target(p0);
}

// RVA 0xBD504; ?SqmCallMade@@YAXHHHKK@Z; PDB internal.
inline void global_SqmCallMade(std::int32_t p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD504U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xBD650; ?UploadAllSqmData@@YAXXZ; PDB internal.
inline void global_UploadAllSqmData() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD650U)));
    target();
}

// RVA 0xBD9C0; ?ProcessDeferredNotifyThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessDeferredNotifyThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD9C0U)));
    target(p0, p1);
}

// RVA 0xBD9F0; ?SbFilterProcedure_AeNamespace@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_AeNamespace(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD9F0U)));
    return target(p0);
}

// RVA 0xBDBE0; ?AllocateCellSection@CellHeap@@AEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_AllocateCellSection(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDBE0U)));
    return target(self, p0);
}

// RVA 0xBDC30; ?AllocateCellSection@CellSection@@SAPEAV1@PEAJHPEAU_SECURITY_DESCRIPTOR@@PEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline void* CellSection_AllocateCellSection(void* p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDC30U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBDEDC; ?CreateSecurityDescriptor@CellHeap@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_CreateSecurityDescriptor(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDEDCU)));
    return target(self);
}

// RVA 0xBDFC8; ?ExtendSection@CellSection@@AEAAJPEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellSection_ExtendSection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDFC8U)));
    return target(self, p0);
}

// RVA 0xBE070; ?InitializeNewPage@CellSection@@AEAAXPEAX@Z; PDB internal.
inline void CellSection_InitializeNewPage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE070U)));
    target(self, p0);
}

// RVA 0xBE0CC; ?InitializeServerSideCellHeap@CellHeap@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_InitializeServerSideCellHeap(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE0CCU)));
    return target(self);
}

// RVA 0xBE140; ?SectionCreatedNotify@CellHeap@@QEAAJPEAVCellSection@@PEAKPEAUtagDebugFreeCell@@2@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_SectionCreatedNotify(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE140U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBE3F0; ?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE3F0U)));
    return target(self, p0);
}

// RVA 0xBE420; ?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE420U)));
    return target(self, p0);
}

// RVA 0xBE450; ?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE450U)));
    return target(self, p0);
}

// RVA 0xBE494; ?KillPipe@LRPC_C_IN_PIPE@@QEAAXJHPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE494U)));
    target(self, p0, p1, p2);
}

// RVA 0xBE550; ?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE550U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBE5D0; ?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE5D0U)));
    target(self, p0);
}

// RVA 0xBE5F0; ?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE5F0U)));
    target(self, p0);
}

// RVA 0xBE668; ?PullData@LRPC_PIPE_RECEIVER@@QEAAJKPEAKPEAPEAX0PEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_PullData(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE668U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBE858; ?RequestBufferReceived@LRPC_PIPE_RECEIVER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAXKPEAU_PORT_MESSAGE@@PEAH3@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_RequestBufferReceived(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE858U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBEA70; ?RequestBufferSend@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KKH1PEA_KPEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_RequestBufferSend(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEA70U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xBEC58; ?ResetSenderState@LRPC_PIPE_SENDER@@QEAAXXZ; PDB internal.
inline void LRPC_PIPE_SENDER_ResetSenderState(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEC58U)));
    target(self);
}

// RVA 0xBECCC; ?UpdateSequentialSegment@LRPC_PIPE_RECEIVER@@AEAAXPEAVLRPC_RECV_PIPE_BUFFER_DESCRIPTOR@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_UpdateSequentialSegment(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBECCCU)));
    target(self, p0);
}

// RVA 0xBED24; ?LogFwRejectEvent@@YAXPEAU_GUID@@0@Z; PDB internal.
inline void global_LogFwRejectEvent(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBED24U)));
    target(p0, p1);
}

// RVA 0xBEF30; ?ContinueAlpcConnectAfterSidNormalize@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_ContinueAlpcConnectAfterSidNormalize(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEF30U)));
    target(self);
}

// RVA 0xBF0B0; ?LockUnlockAssociation@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociation(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF0B0U)));
    target(p0, p1);
}

// RVA 0xBF100; ?LockUnlockAssociationConnectParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociationConnectParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF100U)));
    target(p0, p1);
}

// RVA 0xBF160; ?LrpcClientHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcClientHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF160U)));
    target(p0, p1, p2);
}

// RVA 0xBF180; ?LrpcRetryAlpcConnect@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryAlpcConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF180U)));
    target(p0);
}

// RVA 0xBF1C0; ?LrpcRetryConnectFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryConnectFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF1C0U)));
    return target(p0, p1, p2);
}

// RVA 0xBF23C; ?SignalBrokenPipe@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BROKEN_PIPE_DATA@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenPipe(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF23CU)));
    target(self, p0);
}

// RVA 0xBF2C4; ?CallbackSendReceive@LRPC_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallbackSendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF2C4U)));
    return target(self, p0);
}

// RVA 0xBF4F0; ?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF4F0U)));
    return target(self, p0);
}

// RVA 0xBF630; ?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF630U)));
    return target(self, p0);
}

// RVA 0xBF670; ?HandleCallbackRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF670U)));
    target(self, p0, p1, p2);
}

// RVA 0xBF730; ?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF730U)));
    return target(self);
}

// RVA 0xBF750; ?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF750U)));
    return target(self, p0);
}

// RVA 0xBF840; ?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF840U)));
    return target(self, p0);
}

// RVA 0xBF854; ?AddNetworkOption@DCE_BINDING@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_AddNetworkOption(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF854U)));
    return target(self, p0);
}

// RVA 0xBF8C4; ?MaybeMakePartiallyBound@DCE_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_MaybeMakePartiallyBound(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF8C4U)));
    return target(self, p0, p1);
}

// RVA 0xBF920; ?ProcessComplexTReceive@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTReceive(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF920U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBF9BC; ?ProcessNewAddressEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessNewAddressEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF9BCU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBFD30; ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFD30U)));
    return target(self, p0);
}

// RVA 0xBFD80; ?AsyncSend@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFD80U)));
    return target(self, p0);
}

// RVA 0xBFD80; ?SendReceive@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFD80U)));
    return target(self, p0);
}

// RVA 0xBFDC0; ?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFDC0U)));
    return target(self, p0);
}

// RVA 0xBFE08; ?ForceCallFailure@LRPC_FAST_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_FAST_CCALL_ForceCallFailure(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFE08U)));
    target(self);
}

// RVA 0xBFF10; ?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFF10U)));
    target(self, p0);
}

// RVA 0xBFF30; ?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFF30U)));
    target(self, p0);
}

// RVA 0xC0000; ?FreePipeChunk@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0000U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC0080; ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0080U)));
    return target(self, p0, p1);
}

// RVA 0xC0080; ?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0080U)));
    return target(self, p0, p1);
}

// RVA 0xC00E0; ?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC00E0U)));
    return target(self);
}

// RVA 0xC0314; ?InitializeInPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeInPipeRequestAndAttributes(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4, std::int32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0314U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC0524; ?InitializeOutPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_InitializeOutPipeRequestAndAttributes(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0524U)));
    target(self, p0, p1);
}

// RVA 0xC05D0; ?LrpcSyncCancelCallback@@YAXPEAXE@Z; PDB internal.
inline void global_LrpcSyncCancelCallback(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC05D0U)));
    target(p0, p1);
}

// RVA 0xC0640; ?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0640U)));
    return target(self, p0);
}

// RVA 0xC0664; ?ProcessDeferredNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_ProcessDeferredNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0664U)));
    target(self);
}

// RVA 0xC0730; ?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0730U)));
    return target(self, p0, p1);
}

// RVA 0xC0940; ?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0940U)));
    return target(self, p0, p1);
}

// RVA 0xC0A1C; ?RecordSuccessfulPipeSend@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0A1CU)));
    target(self, p0);
}

// RVA 0xC0AD0; ?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0AD0U)));
    return target(self, p0);
}

// RVA 0xC0BB0; ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0BB0U)));
    return target(self, p0);
}

// RVA 0xC0BB0; ?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0BB0U)));
    return target(self, p0);
}

// RVA 0xC0BB0; ?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0BB0U)));
    return target(self, p0);
}

// RVA 0xC0C00; ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0C00U)));
    return target(self, p0);
}

// RVA 0xC0C50; ?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0C50U)));
    return target(self, p0);
}

// RVA 0xC0F10; ?FwRtBindToFwMan@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtBindToFwMan(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0F10U)));
    return target(p0);
}

// RVA 0xC0F60; ?FwRtDisableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtDisableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0F60U)));
    target(p0);
}

// RVA 0xC11C0; ?FwRtEnableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtEnableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC11C0U)));
    target(p0);
}

// RVA 0xC11E0; ?FwRtEpAdd@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAdd(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC11E0U)));
    target(p0);
}

// RVA 0xC1200; ?FwRtEpAddOn@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAddOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1200U)));
    target(p0);
}

// RVA 0xC1220; ?FwRtEpDelete@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpDelete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1220U)));
    target(p0);
}

// RVA 0xC1240; ?FwRtGetServerMutex@@YAPEAVMUTEX@@XZ; PDB internal.
[[nodiscard]] inline void* global_FwRtGetServerMutex() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1240U)));
    return target();
}

// RVA 0xC1250; ?FwRtRegisterAllInterfaces@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtRegisterAllInterfaces() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1250U)));
    return target();
}

// RVA 0xC12A0; ?FwRtSyncEpAddAddresses@@YAXXZ; PDB internal.
inline void global_FwRtSyncEpAddAddresses() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC12A0U)));
    target();
}

// RVA 0xC12C0; ?FwRtSyncInterfaceFiltering@@YAXXZ; PDB internal.
inline void global_FwRtSyncInterfaceFiltering() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC12C0U)));
    target();
}

// RVA 0xC12E0; ?FwRtUmFilteringForInterfaceOn@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtUmFilteringForInterfaceOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC12E0U)));
    target(p0);
}

// RVA 0xC1300; ?FwRtUpdateIfDictCopy@@YAXXZ; PDB internal.
inline void global_FwRtUpdateIfDictCopy() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1300U)));
    target();
}

// RVA 0xC13CC; ?UnLockIfDictIfNecessary@@YAXXZ; PDB internal.
inline void global_UnLockIfDictIfNecessary() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC13CCU)));
    target();
}

// RVA 0xC1400; ?UpdateIfDictCopy@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UpdateIfDictCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1400U)));
    return target(self, p0);
}

// RVA 0xC14D4; ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ba922ccafa68bdb5(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC14D4U)));
    target(self);
}

// RVA 0xC1604; ?AcceptFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1604U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xC195C; ?AcceptThirdLeg@SECURITY_CONTEXT@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC195CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC1D24; ?GetAccessToken@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetAccessToken(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1D24U)));
    return target(self, p0, p1);
}

// RVA 0xC1E38; ?GetDceInfo@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetDceInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1E38U)));
    return target(self, p0, p1);
}

// RVA 0xC1F00; ?InqMarshalledTargetInfo@SECURITY_CONTEXT@@QEAAJPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqMarshalledTargetInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1F00U)));
    return target(self, p0, p1);
}

// RVA 0xC1F98; ?VerifyCertificate@SECURITY_CONTEXT@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyCertificate(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1F98U)));
    return target(self);
}

// RVA 0xC2070; ?Remove@SID_CACHE@@QEAAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Remove(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2070U)));
    return target(self, p0);
}

// RVA 0xC2120; ?FreeHttpTransportCredentials@@YAXPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_V3_W@@@Z; PDB internal.
inline void global_FreeHttpTransportCredentials(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2120U)));
    target(p0);
}

// RVA 0xC2138; ?LoadHttpExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2138U)));
    return target();
}

// RVA 0xC219C; ?LoadHttpTransportInterface@@YAJPEAPEBURPC_CONNECTION_TRANSPORT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpTransportInterface(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC219CU)));
    return target(p0);
}

// RVA 0xC21D0; ?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC21D0U)));
    return target(self);
}

// RVA 0xC2210; ?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void SVR_BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2210U)));
    target(self, p0);
}

// RVA 0xC2250; ?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2250U)));
    return target(self, p0, p1);
}

// RVA 0xC22B0; ?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC22B0U)));
    return target(self, p0);
}

// RVA 0xC22F4; ?InsureRealBindingHandle@SVR_BINDING_HANDLE@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InsureRealBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC22F4U)));
    return target(self);
}

// RVA 0xC2360; ?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2360U)));
    return target(self, p0);
}

// RVA 0xC23B0; ?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC23B0U)));
    return target(self, p0);
}

// RVA 0xC2400; ?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2400U)));
    return target(self, p0);
}

// RVA 0xC2444; ?ToStaticStringBinding@SVR_BINDING_HANDLE@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStaticStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2444U)));
    return target(self, p0);
}

// RVA 0xC2560; ?EnableAuditPrivilege@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableAuditPrivilege(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2560U)));
    return target(p0);
}

// RVA 0xC2680; ?GetLogonIdFromToken@@YAHPEAXPEA_J@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLogonIdFromToken(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2680U)));
    return target(p0, p1);
}

// RVA 0xC274C; ?GetSidFromToken@@YAHPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetSidFromToken(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC274CU)));
    return target(p0, p1);
}

// RVA 0xC2840; ?IsAuditPrivilegeEnabled@@YAHHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditPrivilegeEnabled(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2840U)));
    return target(p0, p1);
}

// RVA 0xC29A4; ?PrepareForAuditEvent@@YAHHPEAW4_AuditEventPrepareActions@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareForAuditEvent(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC29A4U)));
    return target(p0, p1);
}

// RVA 0xC2B10; ?RpcpGenerateInboundRpcCallAudit@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXG11H@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, void* p9, void* p10, std::int32_t p11) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2B10U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

// RVA 0xC2C14; ?RpcpGenerateInboundRpcCallAudit_new@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXG11H@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit_new(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, void* p9, void* p10, std::int32_t p11) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2C14U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

// RVA 0xC2EB8; ?RpcpGenerateInboundRpcCallAudit_old@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXGH@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit_old(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, std::int32_t p9) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2EB8U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

// RVA 0xC311C; ?RpcpGenerateIntegrityViolationAudit@@YAXPEAG0JH@Z; PDB internal.
inline void global_RpcpGenerateIntegrityViolationAudit(void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC311CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC32F4; ?RpcpGetSidAndLogonIdFromCurrentThread@@YAHPEAPEAXPEA_J@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpGetSidAndLogonIdFromCurrentThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC32F4U)));
    return target(p0, p1);
}

// RVA 0xC3384; ?PrepareCaching@BCache2@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BCache2_PrepareCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3384U)));
    return target(self);
}

// RVA 0xC3438; ?PurgeBucket@BCache2Cache@@QEAAXI@Z; PDB internal.
inline void BCache2Cache_PurgeBucket(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3438U)));
    target(self, p0);
}

// RVA 0xC347C; ?UpdateStatsIfNecessary@BCache2Stats@@QEAAXXZ; PDB internal.
inline void BCache2Stats_UpdateStatsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC347CU)));
    target(self);
}

// RVA 0xC36B0; ?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC36B0U)));
    return target(self);
}

// RVA 0xC36F0; ?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC36F0U)));
    return target(self);
}

// RVA 0xC37B0; ?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC37B0U)));
    return target(self);
}

// RVA 0xC37C0; ?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC37C0U)));
    return target(self, p0, p1);
}

// RVA 0xC37E0; ?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC37E0U)));
    return target(self, p0);
}

// RVA 0xC37F0; ?LrpcRetryEpResolve@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryEpResolve(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC37F0U)));
    target(p0);
}

// RVA 0xC3830; ?LrpcRetryEpResolveFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryEpResolveFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3830U)));
    return target(p0, p1, p2);
}

// RVA 0xC38A0; ?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC38A0U)));
    target(self, p0);
}

// RVA 0xC38C0; ?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC38C0U)));
    target(self, p0);
}

// RVA 0xC38E0; ?SafeFreeNormalizedIo@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_SafeFreeNormalizedIo(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC38E0U)));
    target(self);
}

// RVA 0xC3A00; ?GetMachineAccountSidWorker@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_GetMachineAccountSidWorker(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3A00U)));
    target(p0);
}

// RVA 0xC3AA0; ?LockUnlockMachineAccountParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockMachineAccountParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3AA0U)));
    target(p0, p1);
}

// RVA 0xC3B10; ?LrpcCompleteVerify@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcCompleteVerify(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3B10U)));
    target(p0);
}

// RVA 0xC3BD0; ?LrpcpMachineAccountProviderInit@@YAKPEAT_RTL_RUN_ONCE@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_LrpcpMachineAccountProviderInit(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3BD0U)));
    return target(p0, p1, p2);
}

// RVA 0xC3C80; ?MachineAccountRetryFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MachineAccountRetryFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3C80U)));
    return target(p0, p1, p2);
}

// RVA 0xC3CD0; ?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3CD0U)));
    target(self, p0);
}

// RVA 0xC3D30; ?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_FAST_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3D30U)));
    target(self, p0);
}

// RVA 0xC3D74; ?NDRSContextEmergencyCleanup@@YAXPEAXPEAU_NDR_SCONTEXT@@P6AX0@Z0H@Z; PDB internal.
inline void global_NDRSContextEmergencyCleanup(void* p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3D74U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xC4060; ?NdrFullPointerInsertRefId@@YAXPEAU_FULL_PTR_XLAT_TABLES@@KPEAEPEAX@Z; PE export.
inline void global_NdrFullPointerInsertRefId(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4060U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC4110; ?NdrFullPointerQueryPointer@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAXPEAEEPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryPointer(void* p0, void* p1, void* p2, std::uint8_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4110U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC42E0; ?NdrFullPointerQueryRefId@@YAHPEAU_FULL_PTR_XLAT_TABLES@@KEPEAPEAXPEAPEAE@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryRefId(void* p0, std::uint32_t p1, std::uint8_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC42E0U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC43F4; ?NdrpEmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC43F4U)));
    target(p0, p1, p2);
}

// RVA 0xC4488; ?NdrpEmbeddedRepeatPointerFree@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4488U)));
    return target(p0, p1, p2);
}

// RVA 0xC4580; ?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Print(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4580U)));
    target(self);
}

// RVA 0xC4820; ?NdrpSimpleTypeInvalidMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeInvalidMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4820U)));
    target(p0, p1);
}

// RVA 0xC4BF0; ?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4BF0U)));
    target(self, p0);
}

// RVA 0xC4C0C; ?NdrpEmbeddedRepeatPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4C0CU)));
    target(p0, p1, p2);
}

// RVA 0xC5020; ?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5020U)));
    target(self, p0);
}

// RVA 0xC56A0; ?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC56A0U)));
    target(self, p0);
}

// RVA 0xC56BC; ?NdrpAreFullPointerFormatsEquivalent@@YAEPEBE0@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_NdrpAreFullPointerFormatsEquivalent(const void* p0, const void* p1) {
    using Fn = std::uint8_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC56BCU)));
    return target(p0, p1);
}

// RVA 0xC5718; ?NdrpUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE1@Z; PDB internal.
inline void global_NdrpUserMarshalUnmarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5718U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC5810; ?NdrpXmitOrRepAsPtrUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpXmitOrRepAsPtrUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5810U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xC6F04; ?NdrpDataBufferInit@@YAXPEAU_MIDL_ES_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpDataBufferInit(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6F04U)));
    target(p0, p1);
}

// RVA 0xC6F40; ?NdrpProcHeaderMarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6F40U)));
    target(p0);
}

// RVA 0xC7024; ?NdrpProcHeaderMarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7024U)));
    target(p0);
}

// RVA 0xC7118; ?NdrpProcHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7118U)));
    target(p0);
}

// RVA 0xC7DC0; ?NdrpLogIIDMisMatchEvent@@YAXPEFAU_GUID@@PEAU1@@Z; PDB internal.
inline void global_NdrpLogIIDMisMatchEvent(const void* p0, void* p1) {
    using Fn = void (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7DC0U)));
    target(p0, p1);
}

// RVA 0xC7EE4; ?NdrpPrivateAllocate@@YAPEAXPEAU_NDR_ALLOCA_CONTEXT@@I@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpPrivateAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7EE4U)));
    return target(p0, p1);
}

// RVA 0xC8310; ?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8310U)));
    target(self, p0);
}

// RVA 0xC8580; ?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8580U)));
    target(self, p0);
}

// RVA 0xC8610; ?NdrUDTSimpleTypeMemsize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrUDTSimpleTypeMemsize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8610U)));
    return target(p0, p1);
}

// RVA 0xC869C; ?NdrpEmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC869CU)));
    target(p0, p1);
}

// RVA 0xC8780; ?NdrpEmbeddedRepeatPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8780U)));
    target(p0, p1);
}

// RVA 0xC8C88; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_04f2c75c2090d51a(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8C88U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC8D94; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__15686ca7946e9323(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8D94U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC8EB0; ?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_CONVERT_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8EB0U)));
    target(self, p0);
}

// RVA 0xC8EF0; ?NdrByteCountPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrByteCountPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8EF0U)));
    target(p0, p1, p2);
}

// RVA 0xC8F30; ?NdrComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8F30U)));
    target(p0, p1, p2);
}

// RVA 0xC8FD0; ?NdrComplexStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8FD0U)));
    target(p0, p1, p2);
}

// RVA 0xC9240; ?NdrConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9240U)));
    target(p0, p1, p2);
}

// RVA 0xC92B0; ?NdrConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC92B0U)));
    target(p0, p1, p2);
}

// RVA 0xC9320; ?NdrConformantStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9320U)));
    target(p0, p1, p2);
}

// RVA 0xC94C0; ?NdrConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC94C0U)));
    target(p0, p1, p2);
}

// RVA 0xC9530; ?NdrContextHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrContextHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9530U)));
    target(p0, p1, p2);
}

// RVA 0xC9570; ?NdrEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9570U)));
    target(p0, p1, p2);
}

// RVA 0xC9590; ?NdrFixedArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrFixedArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9590U)));
    target(p0, p1, p2);
}

// RVA 0xC9650; ?NdrInterfacePointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrInterfacePointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9650U)));
    target(p0, p1, p2);
}

// RVA 0xC9730; ?NdrNonConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9730U)));
    target(p0, p1, p2);
}

// RVA 0xC9910; ?NdrNonEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9910U)));
    target(p0, p1, p2);
}

// RVA 0xC9940; ?NdrPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9940U)));
    target(p0, p1, p2);
}

// RVA 0xC99B0; ?NdrSimpleStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSimpleStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC99B0U)));
    target(p0, p1, p2);
}

// RVA 0xC9A40; ?NdrSupplementConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSupplementConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9A40U)));
    target(p0, p1, p2);
}

// RVA 0xC9A90; ?NdrUDTSimpeTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUDTSimpeTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9A90U)));
    target(p0, p1, p2);
}

// RVA 0xC9AE0; ?NdrUserMarshalConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUserMarshalConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9AE0U)));
    target(p0, p1, p2);
}

// RVA 0xC9BF0; ?NdrVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9BF0U)));
    target(p0, p1, p2);
}

// RVA 0xC9CE0; ?NdrXmitOrRepAsConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrXmitOrRepAsConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9CE0U)));
    target(p0, p1, p2);
}

// RVA 0xC9D38; ?NdrpArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEJE@Z; PDB internal.
inline void global_NdrpArrayConvert(void* p0, const void* p1, std::int32_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9D38U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9FA0; ?NdrpComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9FA0U)));
    target(p0, p1, p2);
}

// RVA 0xCA200; ?NdrpConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA200U)));
    target(p0, p1, p2);
}

// RVA 0xCA2B0; ?NdrpConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA2B0U)));
    target(p0, p1, p2);
}

// RVA 0xCA394; ?NdrpEmbeddedPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerConvert(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA394U)));
    target(p0, p1);
}

// RVA 0xCA448; ?NdrpEmbeddedRepeatPointerConvert@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerConvert(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA448U)));
    return target(p0, p1);
}

// RVA 0xCA510; ?NdrpPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvert(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA510U)));
    target(p0, p1, p2);
}

// RVA 0xCA540; ?NdrpPointerConvertInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvertInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA540U)));
    target(p0, p1, p2);
}

// RVA 0xCA610; ?NdrpRangeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpRangeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA610U)));
    target(p0, p1, p2);
}

// RVA 0xCA63C; ?NdrpStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE1E@Z; PDB internal.
inline void global_NdrpStructConvert(void* p0, const void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA63CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xCA880; ?NdrpSystemHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpSystemHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA880U)));
    target(p0, p1, p2);
}

// RVA 0xCA8B8; ?NdrpUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEEE@Z; PDB internal.
inline void global_NdrpUnionConvert(void* p0, const void* p1, std::uint8_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA8B8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCACC4; ?NdrShallowCopyInterpreterInfo@@YAJKPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrShallowCopyInterpreterInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCACC4U)));
    return target(p0, p1, p2);
}

// RVA 0xCB174; ?SetAllocContext@@YAXPEAU_ALLOCATION_CONTEXT@@@Z; PDB internal.
inline void global_SetAllocContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB174U)));
    target(p0);
}

// RVA 0xCB760; ?NdrpArrayElements@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayElements(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB760U)));
    return target(p0, p1, p2);
}

// RVA 0xCB840; ?NdrpSkipPointerLayout@@YAPEBEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpSkipPointerLayout(const void* p0) {
    using Fn = const void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB840U)));
    return target(p0);
}

// RVA 0xCB894; ?NdrpStringStructLen@@YAJPEAEJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpStringStructLen(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB894U)));
    return target(p0, p1);
}

// RVA 0xCB920; ?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB920U)));
    target(self, p0);
}

// RVA 0xCB960; ?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB960U)));
    target(self, p0, p1, p2);
}

// RVA 0xCBA40; ?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBA40U)));
    target(self, p0, p1);
}

// RVA 0xCBAF0; ?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBAF0U)));
    return target(self);
}

// RVA 0xCBB10; ?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER32_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBB10U)));
    return target(self);
}

// RVA 0xCBB70; ?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER32_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBB70U)));
    return target(self);
}

// RVA 0xCBB90; ?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBB90U)));
    return target(self);
}

// RVA 0xCBB90; ?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBB90U)));
    return target(self);
}

// RVA 0xCBBA0; ?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBBA0U)));
    return target(self);
}

// RVA 0xCBBD0; ?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBBD0U)));
    return target(self);
}

// RVA 0xCBBE0; ?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBBE0U)));
    return target(self);
}

// RVA 0xCBBE0; ?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBBE0U)));
    return target(self);
}

// RVA 0xCBC00; ?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBC00U)));
    target(self, p0);
}

// RVA 0xCBCC0; ?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBCC0U)));
    target(self, p0, p1);
}

// RVA 0xCBD10; ?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBD10U)));
    target(self, p0, p1, p2);
}

// RVA 0xCBDE0; ?NdrAsyncPipeAlloc@@YAJPEADKPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBDE0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCBE20; ?NdrAsyncPipePull@@YAJPEADPEAXKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBE20U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCBE90; ?NdrAsyncPipePush@@YAJPEADPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBE90U)));
    return target(p0, p1, p2);
}

// RVA 0xCBEC4; ?NdrPartialReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_NdrPartialReceive(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBEC4U)));
    target(p0, p1, p2);
}

// RVA 0xCBF50; ?NdrPipeAlloc@@YAXPEADKPEAPEAXPEAK@Z; PDB internal.
inline void global_NdrPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF50U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC000; ?NdrPipePull@@YAXPEADPEAXKPEAK@Z; PDB internal.
inline void global_NdrPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC000U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC140; ?NdrPipePush@@YAXPEADPEAXK@Z; PDB internal.
inline void global_NdrPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC140U)));
    target(p0, p1, p2);
}

// RVA 0xCC374; ?NdrPipeSendReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrPipeSendReceive(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC374U)));
    target(p0, p1);
}

// RVA 0xCC4E0; ?NdrReadPipeElements@@YAHPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrReadPipeElements(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC4E0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCC6B0; ?NdrpAsyncHandlePipeError@@YAXPEAXJ@Z; PDB internal.
inline void global_NdrpAsyncHandlePipeError(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC6B0U)));
    target(p0, p1);
}

// RVA 0xCC778; ?NdrpPipeElementBufferSize@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpPipeElementBufferSize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC778U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCC814; ?NdrpPipeElementConvertAndUnmarshal@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpPipeElementConvertAndUnmarshal(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC814U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCC914; ?NdrpPullPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPullPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC914U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xCCAAC; ?NdrpPushPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPushPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCAACU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCCDE8; ?NdrpReadPipeElementsFromBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpReadPipeElementsFromBuffer(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCDE8U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCD210; ?NdrpVerifyPipe@@YAXPEAX@Z; PDB internal.
inline void global_NdrpVerifyPipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD210U)));
    target(p0);
}

// RVA 0xCD2A0; ?ResetToDispatchBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_ResetToDispatchBuffer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD2A0U)));
    target(p0, p1);
}

// RVA 0xCD2C0; ?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD2C0U)));
    return target(self, p0, p1);
}

// RVA 0xCD360; ?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD360U)));
    target(self, p0, p1, p2);
}

// RVA 0xCD430; ?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD430U)));
    return target(self);
}

// RVA 0xCD430; ?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD430U)));
    return target(self, p0, p1);
}

// RVA 0xCD43C; ?NdrpEmbeddedRepeatPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD43CU)));
    return target(p0, p1, p2);
}

// RVA 0xCD540; ?NdrConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD540U)));
    target(p0, p1, p2);
}

// RVA 0xCD5C0; ?NdrConformantVaryingStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD5C0U)));
    target(p0, p1, p2);
}

// RVA 0xCD680; ?NdrSimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD680U)));
    target(p0, p1, p2);
}

// RVA 0xCD6E4; ?NdrpEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD6E4U)));
    target(p0, p1, p2);
}

// RVA 0xCD77C; ?NdrpEmbeddedPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD77CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCD8B4; ?NdrpEmbeddedRepeatPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD8B4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCDA10; ?cvt_vax_f_to_ieee_single@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_f_to_ieee_single(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDA10U)));
    target(p0, p1, p2);
}

// RVA 0xCDC6C; ?cvt_ibm_d_to_ieee_double@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_d_to_ieee_double(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDC6CU)));
    target(p0);
}

// RVA 0xCDD44; ?cvt_ibm_f_to_ieee_single@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_f_to_ieee_single(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDD44U)));
    target(p0);
}

// RVA 0xCDDD0; ?cvt_vax_g_to_ieee_double@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_g_to_ieee_double(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDDD0U)));
    target(p0, p1, p2);
}

// RVA 0xCE0B0; ?BASE_CONNECTION__Initialize@@YAXPEAVBASE_CONNECTION@@@Z; PDB internal.
inline void global_BASE_CONNECTION__Initialize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE0B0U)));
    target(p0);
}

// RVA 0xCE100; ?BASE_CONNECTION__ProcessRead@@YAJPEAVBASE_CONNECTION@@KPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BASE_CONNECTION__ProcessRead(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE100U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCE110; ?I_RpcInitHttpImports@@YAXPEAU_RUNTIME_IMPORT_TABLE@@@Z; PE export.
inline void global_I_RpcInitHttpImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE110U)));
    target(p0);
}

// RVA 0xCE670; ?InitializeIfNecessaryExp@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeIfNecessaryExp() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE670U)));
    return target();
}

// RVA 0xCE690; ?RpcpErrorAddRecord_LPWSTR_ULONG@@YAXKKGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_LPWSTR_ULONG(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE690U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCE6A0; ?RpcpTestThreadHoldsParentLock@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpTestThreadHoldsParentLock() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6A0U)));
    return target();
}

// RVA 0xCE6C0; ?SAN_CONNECTION__SANReceive@@YAJPEAVSAN_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANReceive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6C0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xCE6D0; ?TransportProtocol__AddObjectToProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6D0U)));
    target(p0);
}

// RVA 0xCE6E0; ?TransportProtocol__RemoveObjectFromProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6E0U)));
    target(p0);
}

// RVA 0xCE6F0; ?WS_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6F0U)));
    return target(p0);
}

// RVA 0xCE6F0; ?WS_CONNECTION__Abort@@YAJPEAVWS_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6F0U)));
    return target(p0);
}

// RVA 0xCE6FC; ?FunctionalProtocolDetected@TransportProtocol@@SAXH@Z; PDB internal.
inline void TransportProtocol_FunctionalProtocolDetected(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6FCU)));
    target(p0);
}

// RVA 0xCE808; ?HVSOCKET_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_BuildAddressVector(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE808U)));
    return target(p0);
}

// RVA 0xCE980; ?HVSOCKET_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE980U)));
    return target(p0, p1);
}

// RVA 0xCE9A0; ?HVSOCKET_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE9A0U)));
    return target(p0, p1);
}

// RVA 0xCE9EC; ?HVSOCKET_ResolveServerEndpoint@@YAJPEAGPEATWS_SOCKADDR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveServerEndpoint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE9ECU)));
    return target(p0, p1);
}

// RVA 0xCEAE0; ?HVSOCKET_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEAE0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xCEBD4; ?IP_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@KPEAGPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IP_BuildAddressVector(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEBD4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCEE4C; ?Lock@KASettings@@QEAAXXZ; PDB internal.
inline void KASettings_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEE4CU)));
    target(self);
}

// RVA 0xCEE90; ?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEE90U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xCEEB0; ?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEEB0U)));
    return target(self, p0, p1);
}

// RVA 0xCEFB0; ?TCP_CompareResolverHint@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_CompareResolverHint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEFB0U)));
    return target(p0, p1);
}

// RVA 0xCF000; ?TCP_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF000U)));
    return target(p0, p1);
}

// RVA 0xCF020; ?TCP_QueryClientIpAddress@@YAJPEAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientIpAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF020U)));
    return target(p0, p1);
}

// RVA 0xCF060; ?TCP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF060U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xCF0A0; ?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF0A0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xCF0D0; ?WS_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF0D0U)));
    target(p0);
}

// RVA 0xCF120; ?WS_ConvertClientAddress@@YAJPEBUsockaddr@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ConvertClientAddress(const void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF120U)));
    return target(p0, p1, p2);
}

// RVA 0xCF274; ?WS_DeactivateAddress@@YAXPEAUWS_ADDRESS@@@Z; PDB internal.
inline void global_WS_DeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF274U)));
    target(p0);
}

// RVA 0xCF3D0; ?WS_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_WS_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF3D0U)));
    return target(p0);
}

// RVA 0xCF3F0; ?WS_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF3F0U)));
    return target(p0);
}

// RVA 0xCF514; ?WS_ReactivateAddress@@YAJPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ReactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF514U)));
    return target(p0);
}

// RVA 0xCF5D0; ?WS_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF5D0U)));
    target(p0);
}

// RVA 0xCF640; ?WS_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF640U)));
    target(p0);
}

// RVA 0xCF730; ?WS_ServerCompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerCompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF730U)));
    target(p0);
}

// RVA 0xCF880; ?CO_RecvInlineCompletion@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_RecvInlineCompletion(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF880U)));
    target(p0, p1);
}

// RVA 0xCF8B0; ?ReleasePartialReceiveReserveIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveReserveIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF8B0U)));
    target(self);
}

// RVA 0xCF8F0; ?CO_NmpDirectConnectThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_NmpDirectConnectThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF8F0U)));
    target(p0, p1);
}

// RVA 0xCF920; ?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF920U)));
    target(self);
}

// RVA 0xCF980; ?NMP_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF980U)));
    target(p0);
}

// RVA 0xCF9B0; ?NMP_CompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF9B0U)));
    target(p0);
}

// RVA 0xCFB90; ?NMP_ConnectionQueryClientTransportSecId@@YAJPEAXPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientTransportSecId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFB90U)));
    return target(p0, p1);
}

// RVA 0xCFBC0; ?NMP_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFBC0U)));
    return target(p0);
}

// RVA 0xCFBD0; ?NMP_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFBD0U)));
    return target(p0);
}

// RVA 0xCFCD0; ?NMP_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCD0U)));
    target(p0);
}

// RVA 0xCFCF0; ?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCF0U)));
    target(self);
}

// RVA 0xCFDD0; ?COMMON_ServerCompleteListen@@YAXPEAX@Z; PDB internal.
inline void global_COMMON_ServerCompleteListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFDD0U)));
    target(p0);
}

// RVA 0xCFE00; ?ConvertAndSaveHelper@@YAHPEAUVER_INDICES_SETTINGS@@PEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertAndSaveHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFE00U)));
    return target(p0, p1);
}

// RVA 0xCFF30; ?GetIpAddrTableHelper@@YAKPEAPEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetIpAddrTableHelper(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF30U)));
    return target(p0);
}

// RVA 0xD003C; ?CancelAddressChangeRequestIfNecessary@TransportProtocol@@AEAAXHH@Z; PDB internal.
inline void TransportProtocol_CancelAddressChangeRequestIfNecessary(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD003CU)));
    target(self, p0, p1);
}

// RVA 0xD00C0; ?DoesAddressSocketHaveAddress@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_DoesAddressSocketHaveAddress(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD00C0U)));
    return target(self, p0);
}

// RVA 0xD01B4; ?FirewallTableNeedsUpdating@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_FirewallTableNeedsUpdating(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD01B4U)));
    return target(self);
}

// RVA 0xD01D4; ?InitNewAddresses@TransportProtocol@@QEAAXH@Z; PDB internal.
inline void TransportProtocol_InitNewAddresses(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD01D4U)));
    target(self, p0);
}

// RVA 0xD02E0; ?IsAddressChangeFnDefined@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeFnDefined(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD02E0U)));
    return target(self);
}

// RVA 0xD0308; ?IsAddressChangeMonitoringOn@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeMonitoringOn(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0308U)));
    return target(self, p0);
}

// RVA 0xD033C; ?MirrorProtocolState@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_MirrorProtocolState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD033CU)));
    target(self, p0);
}

// RVA 0xD0390; ?MonitorFunctionalProtocolForAddressChange@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_MonitorFunctionalProtocolForAddressChange(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0390U)));
    return target(self, p0);
}

// RVA 0xD03F8; ?OpenAddressChangeRequestSocket@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_OpenAddressChangeRequestSocket(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD03F8U)));
    return target(self, p0);
}

// RVA 0xD04C0; ?RestartProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_RestartProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD04C0U)));
    target(self, p0);
}

// RVA 0xD0528; ?ResubmitQueriesIfNecessary@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_ResubmitQueriesIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0528U)));
    return target();
}

// RVA 0xD0678; ?SetStateToLoadedAndMonitorProtocolIfNecessary@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_SetStateToLoadedAndMonitorProtocolIfNecessary(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0678U)));
    target(self, p0);
}

// RVA 0xD06B4; ?SubmitAddressChangeQuery@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_SubmitAddressChangeQuery(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD06B4U)));
    return target(self);
}

// RVA 0xD0784; ?UnloadProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_UnloadProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0784U)));
    target(self, p0);
}

// RVA 0xD082C; ?VerifyProtocolIsFunctional@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_VerifyProtocolIsFunctional(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD082CU)));
    return target(self, p0);
}

// RVA 0xD08E0; ?FixupFloorForMac@@YAJPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixupFloorForMac(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD08E0U)));
    return target(p0, p1);
}

// RVA 0xD09B8; ?GenerateSectionName@@YAXPEAGHKPEAK@Z; PDB internal.
inline void global_GenerateSectionName(void* p0, std::int32_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD09B8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD0B20; ?CloseDbgSection@@YAXPEAX0@Z; PDB internal.
inline void global_CloseDbgSection(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0B20U)));
    target(p0, p1);
}

// RVA 0xD0B60; ?Ndr64MesTypeFree@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeFree(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0B60U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD16C0; ?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD16C0U)));
    target(self, p0);
}

// RVA 0xD1700; ?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1700U)));
    target(self, p0);
}

// RVA 0xD1760; ?Ndr64EmbeddedXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1760U)));
    target(p0, p1);
}

// RVA 0xD1770; ?Ndr64TopLevelPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1770U)));
    target(p0, p1);
}

// RVA 0xD17E0; ?Ndr64TopLevelUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD17E0U)));
    target(p0, p1);
}

// RVA 0xD17F0; ?Ndr64TopLevelXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD17F0U)));
    target(p0, p1);
}

// RVA 0xD1800; ?Ndr64XmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1800U)));
    target(p0, p1, p2);
}

// RVA 0xD18D4; ?Ndr64pEnquePointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD18D4U)));
    target(p0, p1, p2);
}

// RVA 0xD1A00; ?Ndr64XmitOrRepAsFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1A00U)));
    target(p0, p1, p2);
}

// RVA 0xD1A50; ?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1A50U)));
    target(self, p0);
}

// RVA 0xD1A90; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1A90U)));
    target(self, p0);
}

// RVA 0xD1AB0; ?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1AB0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD1B80; ?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1B80U)));
    return target(self);
}

// RVA 0xD1BA0; ?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER64_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1BA0U)));
    return target(self);
}

// RVA 0xD1C00; ?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER64_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1C00U)));
    return target(self);
}

// RVA 0xD1C10; ?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1C10U)));
    return target(self);
}

// RVA 0xD1C40; ?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1C40U)));
    target(self, p0);
}

// RVA 0xD1CC0; ?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1CC0U)));
    target(self, p0, p1);
}

// RVA 0xD1D10; ?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1D10U)));
    target(self, p0, p1);
}

// RVA 0xD1D60; ?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1D60U)));
    target(self, p0, p1, p2);
}

// RVA 0xD1E20; ?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1E20U)));
    return target(self, p0, p1);
}

// RVA 0xD1E80; ?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1E80U)));
    target(self, p0, p1, p2);
}

// RVA 0xD1F40; ?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1F40U)));
    return target(self, p0, p1);
}

// RVA 0xD1FC0; ?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1FC0U)));
    target(self, p0);
}

// RVA 0xD1FE0; ?Ndr64EmbeddedXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1FE0U)));
    target(p0, p1, p2);
}

// RVA 0xD1FF0; ?Ndr64TopLevelXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1FF0U)));
    target(p0, p1, p2);
}

// RVA 0xD2000; ?Ndr64XmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2000U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2180; ?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2180U)));
    target(self, p0);
}

// RVA 0xD21A0; ?Ndr64EmbeddedXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD21A0U)));
    target(p0, p1, p2);
}

// RVA 0xD21B0; ?Ndr64TopLevelXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD21B0U)));
    target(p0, p1, p2);
}

// RVA 0xD21C0; ?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD21C0U)));
    target(self, p0);
}

// RVA 0xD21E0; ?Ndr64EmbeddedXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD21E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2200; ?Ndr64TopLevelXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2200U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD221C; ?Ndr64UserMarshallPointeeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_N@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeUnmarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD221CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD22E8; ?Ndr64UserMarshallUnmarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_N@Z; PDB internal.
inline void global_Ndr64UserMarshallUnmarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD22E8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD23EC; ?Ndr64XmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD23ECU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD26B0; ?Ndr64pAreFullPointerFormatsEquivalent@@YAEPEBX0@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_Ndr64pAreFullPointerFormatsEquivalent(const void* p0, const void* p1) {
    using Fn = std::uint8_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD26B0U)));
    return target(p0, p1);
}

// RVA 0xD2700; ?Ndr64ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2700U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD27A0; ?Ndr64ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD27A0U)));
    return target(p0, p1, p2);
}

// RVA 0xD2994; ?GetSelectiveBindingIndices@@YAKKPEAXPEAKPEAPEAUVER_INDICES_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingIndices(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2994U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2A2C; ?GetSelectiveBindingSubnets@@YAKKPEAXPEAKPEAPEAUVER_SUBNETS_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSubnets(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2A2CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD2A9C; ?NextIndex@@YAKPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NextIndex(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2A9CU)));
    return target(p0);
}

// RVA 0xD2AD0; ?SetSelectiveBindingBuffer@@YAKKPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingBuffer(std::uint32_t p0, void* p1) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2AD0U)));
    return target(p0, p1);
}

// RVA 0xD2B84; ?SetSelectiveBindingSubnets@@YAKKPEAKH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingSubnets(std::uint32_t p0, void* p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2B84U)));
    return target(p0, p1, p2);
}

// RVA 0xD2C14; ?SqmSelectiveBindingUsage@@YAXXZ; PDB internal.
inline void global_SqmSelectiveBindingUsage() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2C14U)));
    target();
}

// RVA 0xD2CC4; ?ConvertProtocolIdToString@@YAPEAGK@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertProtocolIdToString(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2CC4U)));
    return target(p0);
}

// RVA 0xD2D10; ?DbgPrintUUID@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_DbgPrintUUID(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2D10U)));
    target(p0);
}

// RVA 0xD2DD4; ?DuplicateStringA@@YAPEADPEBD@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateStringA(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2DD4U)));
    return target(p0);
}

// RVA 0xD2E3C; ?RPC_STATUSFromHRESULT@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_STATUSFromHRESULT(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2E3CU)));
    return target(p0);
}

// RVA 0xD2EA8; ?PutOnFrontOfQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnFrontOfQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2EA8U)));
    return target(self, p0, p1);
}

// RVA 0xD2F54; ?ValidatePContextList@@YAJPEAUp_cont_list_t@@KP6AJPEAXPEBU_RPC_SYNTAX_IDENTIFIER@@@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePContextList(void* p0, std::uint32_t p1, const void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2F54U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD31DC; ?CompRpcpErrorAddRecord@@YAXKKGK@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_3(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD31DCU)));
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

// RVA 0xDAE64; ?Ndr64pCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAE64U)));
    return target(p0, p1, p2);
}

// RVA 0xDB010; ?Ndr64pCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_Ndr64pCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB010U)));
    target(p0, p1, p2);
}

// RVA 0xDB0C0; ?Ndr64ClearOutParameters@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAE@Z; PDB internal.
inline void global_Ndr64ClearOutParameters(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB0C0U)));
    target(p0, p1, p2);
}

// RVA 0xDB1D4; ?Ndr64pAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB1D4U)));
    return target(p0, p1, p2, p3);
}

} // namespace windissect_calls
