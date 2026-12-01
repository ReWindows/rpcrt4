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
if (live_timestamp != 3576497467U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "35fa5f92f985cba9b33bc5f17968211d84ebb910d639ba2db8f35596befca6a6"; }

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

// RVA 0x1AF1C; ?DoPostDispatchProcessing@SCALL@@QEAAXXZ; PDB internal.
inline void SCALL_DoPostDispatchProcessing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1AF1CU)));
    target(self);
}

// RVA 0x1B0E8; ?FinishUsingContextHandle@@YAXPEAVSCALL@@PEAVServerContextHandle@@H@Z; PDB internal.
inline void global_FinishUsingContextHandle(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B0E8U)));
    target(p0, p1, p2);
}

// RVA 0x1B394; ?RemoveReference@ServerContextHandle@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t ServerContextHandle_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B394U)));
    return target(self);
}

// RVA 0x1B4A0; ?GetContextCollection@@YAPEAVContextCollection@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GetContextCollection(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B4A0U)));
    return target(p0);
}

// RVA 0x1B538; ?AddToActiveContextHandles@SCALL@@QEAAJPEAVServerContextHandle@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SCALL_AddToActiveContextHandles(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B538U)));
    return target(self, p0);
}

// RVA 0x1B6A0; ?UpdateTargetResource@@YAGPECJG@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_UpdateTargetResource(void* p0, std::uint16_t p1) {
    using Fn = std::uint16_t (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B6A0U)));
    return target(p0, p1);
}

// RVA 0x1B710; ?CompleteBind@LRPC_CASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@PEAUtagLRPC_BIND_DATA@@PEAPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_CompleteBind(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B710U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1B9A0; ?LrpcBHDriveStateForwardRoutine@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBHDriveStateForwardRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B9A0U)));
    target(p0);
}

// RVA 0x1BA58; ?DeleteCausalFlowEntry@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@H@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteCausalFlowEntry(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BA58U)));
    target(self, p0, p1);
}

// RVA 0x1BAE8; ?CompleteOnePart@LRPC_CASSOCIATION@@QEAAXJJPEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
inline void LRPC_CASSOCIATION_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BAE8U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x1BEC8; ?SignalAllIos@CLIENT_IO_PROVIDER@@QEAAXJPEAVMUTEX@@H@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_SignalAllIos(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BEC8U)));
    target(self, p0, p1, p2);
}

// RVA 0x1C03C; ?HandleConnectionClose@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleConnectionClose(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C03CU)));
    target(self, p0);
}

// RVA 0x1C098; ?NotifyAllActiveCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_NotifyAllActiveCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C098U)));
    target(self);
}

// RVA 0x1C138; ?NotifyAssociationClosePending@LRPC_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NotifyAssociationClosePending(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C138U)));
    return target(self);
}

// RVA 0x1C644; ?FreeOldSid@LPC_NORMALIZED_SID@@AEAAXXZ; PDB internal.
inline void LPC_NORMALIZED_SID_FreeOldSid(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C644U)));
    target(self);
}

// RVA 0x1C688; ?FreeAllCausalFlows@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeAllCausalFlows(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C688U)));
    target(self);
}

// RVA 0x1C788; ?DestroyContextHandlesForGuard@@YAXPEAXH0@Z; PDB internal.
inline void global_DestroyContextHandlesForGuard(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C788U)));
    target(p0, p1, p2);
}

// RVA 0x1C8C0; ?RpcpCreateThreadIfThreadPoolIsRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateThreadIfThreadPoolIsRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C8C0U)));
    return target();
}

// RVA 0x1C8F0; ?RemoveFromAddressDictionary@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_RemoveFromAddressDictionary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C8F0U)));
    target(self);
}

// RVA 0x1C99C; ?Delete@SIMPLE_DICT@@QEAAPEAXI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Delete(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C99CU)));
    return target(self, p0);
}

// RVA 0x1C9C4; ?BlockForcedRundown@ASSOCIATION_HANDLE@@QEAAXXZ; PDB internal.
inline void ASSOCIATION_HANDLE_BlockForcedRundown(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C9C4U)));
    target(self);
}

// RVA 0x1C9E4; ?Remove@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAEAEA_K@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_048e1720361c878c(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1C9E4U)));
    return target(self, p0);
}

// RVA 0x1CA68; ?SetFlagInterlockedConditional@CompositeFlags@@QEAAHII@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedConditional(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CA68U)));
    return target(self, p0, p1);
}

// RVA 0x1CA90; ?FreeCachedCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CA90U)));
    target(self);
}

// RVA 0x1CB10; ?RpcpCloneAndAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpCloneAndAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CB10U)));
    target(p0);
}

// RVA 0x1CB44; ?SignalAsync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalAsync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CB44U)));
    target(self, p0);
}

// RVA 0x1CB80; ?DecrementPeriodicGarbageCollectItems@@YAXXZ; PDB internal.
inline void global_DecrementPeriodicGarbageCollectItems() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CB80U)));
    target();
}

// RVA 0x1CBC0; ?RpcpAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CBC0U)));
    target(p0);
}

// RVA 0x1CC04; ?DriveStateForwardAsyncCallback@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForwardAsyncCallback(void* self, std::int32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CC04U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x1CD40; ?TrimCachedViews@LRPC_CASSOCIATION@@AEAAXH@Z; PDB internal.
inline void LRPC_CASSOCIATION_TrimCachedViews(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CD40U)));
    target(self, p0);
}

// RVA 0x1CDC4; ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_FetchViewsForFreeing(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1CDC4U)));
    target(self, p0, p1);
}

// RVA 0x1D08C; ?SanitizeErrorCodeFromServer@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SanitizeErrorCodeFromServer(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D08CU)));
    return target(p0);
}

// RVA 0x1D0B0; ?UnpickleEEInfoFromFault@LRPC_CASSOCIATION@@QEAAPEAUtagExtendedErrorInfo@@PEAU_LRPC_FAULT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_UnpickleEEInfoFromFault(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D0B0U)));
    return target(self, p0);
}

// RVA 0x1D110; ?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D110U)));
    target(self);
}

// RVA 0x1D1E8; ?BlockForcedRundownOnContextCollection@@YAXPEAX@Z; PDB internal.
inline void global_BlockForcedRundownOnContextCollection(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D1E8U)));
    target(p0);
}

// RVA 0x1D2C0; ?RpcpIsFatalError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsFatalError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D2C0U)));
    return target(p0);
}

// RVA 0x1D2F0; ?LrpcTrimCachedViews@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcTrimCachedViews() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D2F0U)));
    target();
}

// RVA 0x1D67C; ?AlpcFreeSection@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D67CU)));
    target(self, p0);
}

// RVA 0x1D6D0; ?AlpcFreeView@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D6D0U)));
    target(self, p0);
}

// RVA 0x1D724; ?Remove@ContextCollection@@QEAAXPEAVServerContextHandle@@@Z; PDB internal.
inline void ContextCollection_Remove(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D724U)));
    target(self, p0);
}

// RVA 0x1D7F8; ?NDRSRundownContextHandle@@YAXPEAVServerContextHandle@@@Z; PDB internal.
inline void global_NDRSRundownContextHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D7F8U)));
    target(p0);
}

// RVA 0x1D824; ?ConnectionAborted@OSF_CASSOCIATION@@QEAAHPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ConnectionAborted(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D824U)));
    return target(self, p0);
}

// RVA 0x1D8E0; ?DeleteFlowsFromRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_DELETE_FLOW_INFO@@K@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteFlowsFromRequest(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D8E0U)));
    target(self, p0, p1);
}

// RVA 0x1D9D4; ?UnBind@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_UnBind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1D9D4U)));
    target(self);
}

// RVA 0x1DD10; ?RemoveReference@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DD10U)));
    target(self);
}

// RVA 0x1E008; ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9333db21cba5a947(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E008U)));
    return target(self, p0);
}

// RVA 0x1E080; ?RemoveReference@HashedSecurityCacheEntry@@QEAAXXZ; PDB internal.
inline void HashedSecurityCacheEntry_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E080U)));
    target(self);
}

// RVA 0x1E0C0; ?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PDB internal.
inline void LRPC_SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E0C0U)));
    target(self, p0);
}

// RVA 0x1E124; ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f3101102c9e23700(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E124U)));
    return target(self, p0);
}

// RVA 0x1E154; ?CleanupIdleSContexts@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E154U)));
    target(self);
}

// RVA 0x1E24C; ?InitializeProcCount@SecurityCacheEntry@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SecurityCacheEntry_InitializeProcCount(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E24CU)));
    return target(self, p0);
}

// RVA 0x1E300; ?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E300U)));
    return target(self, p0, p1);
}

// RVA 0x1E614; ?GetCurrentModifiedId@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetCurrentModifiedId(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E614U)));
    return target(self, p0, p1);
}

// RVA 0x1E728; ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9f39c8e540f1d4ca(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E728U)));
    target(self, p0);
}

// RVA 0x1E79C; ?PostDispatchCleanup@LRPC_SCALL@@AEAAXJH@Z; PDB internal.
inline void LRPC_SCALL_PostDispatchCleanup(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E79CU)));
    target(self, p0, p1);
}

// RVA 0x1EBAC; ?Insert@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_301f53b4f91f7039(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EBACU)));
    target(self, p0);
}

// RVA 0x1EC2C; ?SingleThreadedAddMultipleReferences@REFERENCED_OBJECT@@QEAAXJ@Z; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddMultipleReferences(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EC2CU)));
    target(self, p0);
}

// RVA 0x1EC6C; ?MessageReceivedWithClosePending@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EC6CU)));
    target(self);
}

// RVA 0x1ED04; ?RemoveActiveCall@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_RemoveActiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1ED04U)));
    target(self, p0);
}

// RVA 0x1EE90; ?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EE90U)));
    target(self);
}

// RVA 0x1EFC0; ?MaybeQueueCall@LRPC_SCAUSAL_FLOW@@QEAAJPEAVLRPC_SCALL@@PEAH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EFC0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1F204; ?MaybeQueueCall@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAHPEAPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F204U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1F42C; ?KillPipe@LRPC_SCALL@@QEAAXJHH@Z; PDB internal.
inline void LRPC_SCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F42CU)));
    target(self, p0, p1, p2);
}

// RVA 0x1F7B0; ?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F7B0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x1F9A0; ?QueueOrDispatchCall@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_QueueOrDispatchCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F9A0U)));
    target(self);
}

// RVA 0x20380; ?IsEEInfoEtwEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsEEInfoEtwEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20380U)));
    return target();
}

// RVA 0x203C0; ?AlpcSendWaitReceivePort@LRPC_CASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x203C0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x20570; ?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20570U)));
    return target(self, p0);
}

// RVA 0x20850; ?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20850U)));
    target(self, p0);
}

// RVA 0x20BC0; ?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20BC0U)));
    return target(self, p0);
}

// RVA 0x20E70; ?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20E70U)));
    target(self, p0);
}

// RVA 0x20FF0; ?DoSendReceive@LRPC_BASE_CCALL@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoSendReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x20FF0U)));
    return target(self);
}

// RVA 0x213D0; ?InitializeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeRequestAndAttributes(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x213D0U)));
    return target(self, p0);
}

// RVA 0x21700; ?UnpackResponse@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_UnpackResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21700U)));
    return target(self, p0, p1, p2);
}

// RVA 0x21AC0; ?CleanupSystemHandles@LRPC_SYSTEM_HANDLE_DATA@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21AC0U)));
    return target(self, p0);
}

// RVA 0x21C60; ?MessageReceived@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21C60U)));
    target(self);
}

// RVA 0x21DA0; ?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21DA0U)));
    target(self);
}

// RVA 0x21FB4; ?ToAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAXPEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
inline void LRPC_SYSTEM_HANDLE_DATA_ToAlpcHandleAttribute(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21FB4U)));
    target(self, p0);
}

// RVA 0x21FF8; ?DropMsgAttributes@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@K@Z; PDB internal.
inline void LRPC_CASSOCIATION_DropMsgAttributes(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21FF8U)));
    target(self, p0, p1);
}

// RVA 0x22160; ?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22160U)));
    return target(self, p0, p1, p2);
}

// RVA 0x22520; ?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22520U)));
    return target(self, p0, p1, p2);
}

// RVA 0x22790; ?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22790U)));
    return target(self, p0);
}

// RVA 0x228F0; ?DoAsyncSend@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAsyncSend(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x228F0U)));
    return target(self, p0);
}

// RVA 0x22EA0; ?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22EA0U)));
    return target(self, p0, p1);
}

// RVA 0x23164; ?AskForReservedMessage@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AskForReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23164U)));
    return target(self);
}

// RVA 0x23320; ?AlpcNonPipeSend@LRPC_BASE_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcNonPipeSend(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23320U)));
    return target(self);
}

// RVA 0x23388; ?AlpcSend@LRPC_BASE_CCALL@@QEAAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcSend(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23388U)));
    return target(self, p0, p1);
}

// RVA 0x23698; ?RpcpLogCorrelation@@YAXAEBU_GUID@@0@Z; PDB internal.
inline void global_RpcpLogCorrelation(const void* p0, const void* p1) {
    using Fn = void (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23698U)));
    target(p0, p1);
}

// RVA 0x236C0; ?MessageReceivedWithClosePending@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x236C0U)));
    target(self);
}

// RVA 0x23784; ?SendCausalFlowListForCleanup@LRPC_CASSOCIATION@@QEAAXPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SendCausalFlowListForCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23784U)));
    target(self, p0);
}

// RVA 0x23844; ?Complete@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Complete(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23844U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x23A68; ?InvokeCallback@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_InvokeCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23A68U)));
    target(self);
}

// RVA 0x23A8C; ?AddEEInfoFromThread@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_AddEEInfoFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23A8CU)));
    target(self);
}

// RVA 0x23AD4; ?CompleteOnePart@CLIENT_IO_PROVIDER@@QEAAXXZ; PDB internal.
inline void CLIENT_IO_PROVIDER_CompleteOnePart(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23AD4U)));
    target(self);
}

// RVA 0x23B4C; ?RpcpCloneCurrentEEInfoChain@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpCloneCurrentEEInfoChain() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23B4CU)));
    return target();
}

// RVA 0x23B9C; ?FindOrCreateCausalFlow@LRPC_BINDING_HANDLE@@AEAAJPEAPEAVLRPC_CAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_FindOrCreateCausalFlow(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23B9CU)));
    return target(self, p0);
}

// RVA 0x23D08; ?InitializeAsyncLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeAsyncLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23D08U)));
    return target();
}

// RVA 0x23DC0; ?AllocateCall@LRPC_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_CAUSAL_FLOW@@PEAPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23DC0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x24390; ?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x24390U)));
    return target(self, p0);
}

// RVA 0x25770; ?DriveStateForward@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForward(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25770U)));
    return target(self, p0, p1, p2);
}

// RVA 0x26598; ?RegisterCallForCancels@LRPC_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_RegisterCallForCancels(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26598U)));
    return target(self);
}

// RVA 0x26654; ?FullReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26654U)));
    target(self);
}

// RVA 0x26690; ?EnableAsyncIfNecessary@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_EnableAsyncIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26690U)));
    return target(self);
}

// RVA 0x2674C; ?CloneEEInfoChain@@YAJPEAUtagExtendedErrorInfo@@KPEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoChain(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2674CU)));
    return target(p0, p1, p2);
}

// RVA 0x26A18; ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_b92637d6c3bf3f1b(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26A18U)));
    return target(self, p0);
}

// RVA 0x26A90; ?PickAssociation@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PickAssociation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x26A90U)));
    return target(self);
}

// RVA 0x27290; ?DispatchToStubWithObject@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@PEAVRPC_UUID@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWithObject(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27290U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x27988; ?AllocateExtendedErrorInfoRecord@@YAPEAUtagExtendedErrorInfo@@K@Z; PDB internal.
[[nodiscard]] inline void* global_AllocateExtendedErrorInfoRecord(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27988U)));
    return target(p0);
}

// RVA 0x27A08; ?InitializePrivateEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_InitializePrivateEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27A08U)));
    target(p0);
}

// RVA 0x27A58; ?AddPrivateRecord@@YAJPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AddPrivateRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27A58U)));
    return target(p0);
}

// RVA 0x27AA0; ?FreeObject@LRPC_SCALL@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27AA0U)));
    target(self);
}

// RVA 0x27F40; ?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27F40U)));
    return target(self, p0);
}

// RVA 0x27FD8; ?BeginNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_BeginNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27FD8U)));
    target(self);
}

// RVA 0x28110; ?AddReference@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28110U)));
    return target(self);
}

// RVA 0x28228; ?Increment@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Increment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28228U)));
    return target(self);
}

// RVA 0x28480; ?RpcpErrorAddRecord@@YAXKJGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_2(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28480U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x285A4; ?ConvertPublicStringToPrivateString@@YAJPEAGPEAUtagEEUString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x285A4U)));
    return target(p0, p1);
}

// RVA 0x28650; ?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28650U)));
    return target(self, p0);
}

// RVA 0x28988; ?Connect@LRPC_CASSOCIATION@@QEAAJPEAVLRPC_CLIENT_IO@@HKPEAVLPC_NORMALIZED_SID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_Connect(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28988U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x28F00; ?GetShutdownError@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_GetShutdownError(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28F00U)));
    return target(self);
}

// RVA 0x28F4C; ?ImpersonateClient@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClient(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28F4CU)));
    return target(self, p0);
}

// RVA 0x291C8; ?EndCall@RPC_INTERFACE@@QEAAXIH@Z; PDB internal.
inline void RPC_INTERFACE_EndCall(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x291C8U)));
    target(self, p0, p1);
}

// RVA 0x29210; ?EndNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_EndNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29210U)));
    target(self);
}

// RVA 0x29348; ?SetAssociation@LRPC_BASE_CCALL@@QEAAXPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_SetAssociation(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29348U)));
    target(self, p0);
}

// RVA 0x293C4; ?RpcpSetEEInfoUnsafe@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpSetEEInfoUnsafe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x293C4U)));
    target(p0);
}

// RVA 0x29400; ?RpcpGetAndClearEEInfoFromThread@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndClearEEInfoFromThread() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29400U)));
    return target();
}

// RVA 0x29430; ?RpcpGetThreadPointer@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadPointer() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29430U)));
    return target();
}

// RVA 0x29474; ?BaseBindingCopy@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BaseBindingCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29474U)));
    return target(self, p0);
}

// RVA 0x29AA0; ?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29AA0U)));
    return target(self, p0, p1);
}

// RVA 0x29FD0; ?NdrSend@@YAJPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrSend(void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29FD0U)));
    return target(p0, p1, p2);
}

// RVA 0x2A4B8; ?GarbageCollectionNeeded@@YAHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GarbageCollectionNeeded(std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A4B8U)));
    return target(p0, p1);
}

// RVA 0x2A600; ?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A600U)));
    return target(self, p0, p1);
}

// RVA 0x2A6A0; ?TriggerCloseClientPort@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_TriggerCloseClientPort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A6A0U)));
    target(self);
}

// RVA 0x2A758; ?DeleteElement@HANDLE_TABLE@@QEAAXK@Z; PDB internal.
inline void HANDLE_TABLE_DeleteElement(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A758U)));
    target(self, p0);
}

// RVA 0x2A77C; ?DuplicateSID@@YAPEAXQEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateSID(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A77CU)));
    return target(p0);
}

// RVA 0x2AB70; ?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2AB70U)));
    target(self, p0);
}

// RVA 0x2AED0; ?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2AED0U)));
    target(self);
}

// RVA 0x2B2BC; ?BaseUnbind@LRPC_BASE_BINDING_HANDLE@@QEAAXHPEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BaseUnbind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B2BCU)));
    target(self, p0, p1);
}

// RVA 0x2B580; ?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B580U)));
    target(self);
}

// RVA 0x2B5B0; ?FreeCachedCalls@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B5B0U)));
    target(self);
}

// RVA 0x2B6D0; ?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B6D0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x2BB70; ?SetAuthInformation@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BB70U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x2C694; ?CreateBindingHandle@DCE_BINDING@@QEAAPEAVBINDING_HANDLE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_CreateBindingHandle(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C694U)));
    return target(self, p0);
}

// RVA 0x2C810; ?LrpcCreateBindingHandle@@YAJPEAPEAVBINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcCreateBindingHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C810U)));
    return target(p0);
}

// RVA 0x2CE10; ?DuplicateString@@YAPEAGPEBG@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CE10U)));
    return target(p0);
}

// RVA 0x2D590; ?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D590U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2DB2C; ?CleanupBindingsUsedForBind@LRPC_CASSOCIATION@@AEAAXHPEAPEAVLRPC_BINDING@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CleanupBindingsUsedForBind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DB2CU)));
    target(self, p0, p1);
}

// RVA 0x2DBD8; ?CreateLrpcBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateLrpcBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DBD8U)));
    return target(p0, p1, p2);
}

// RVA 0x2F5A0; ?FreeWrapper@@YAXPEAX@Z; PDB internal.
inline void global_FreeWrapper(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F5A0U)));
    target(p0);
}

// RVA 0x30880; ?DispatchToStub@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStub(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30880U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x31720; ?DispatchToStubWorker@RPC_INTERFACE@@AEAAJPEAU_RPC_MESSAGE@@IHPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWorker(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31720U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x31DC4; ?ClearThreadSecurityContext@@YAPEAVSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_ClearThreadSecurityContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31DC4U)));
    return target();
}

// RVA 0x31DF4; ?RpcpGetThreadContext@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31DF4U)));
    return target();
}

// RVA 0x31E20; ?DispatchRequest@LRPC_SCALL@@QEAAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_DispatchRequest(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31E20U)));
    return target(self, p0);
}

// RVA 0x332A0; ?ThreadSelf@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_ThreadSelf() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x332A0U)));
    return target();
}

// RVA 0x33D30; ?RpcpPurgeEEInfoFromThreadIfNecessary@@YAXPEAVTHREAD@@@Z; PDB internal.
inline void global_RpcpPurgeEEInfoFromThreadIfNecessary(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33D30U)));
    target(p0);
}

// RVA 0x33E80; ?LrpcIoComplete@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_ALPC@@1@Z; PDB internal.
inline void global_LrpcIoComplete(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33E80U)));
    target(p0, p1, p2, p3);
}

// RVA 0x34520; ?Free@BCACHE@@QEAAXPEAX@Z; PDB internal.
inline void BCACHE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34520U)));
    target(self, p0);
}

// RVA 0x34850; ?RevertToSelf@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34850U)));
    return target(self);
}

// RVA 0x348BC; ?RpcFreeLrpcAddressBuffer@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_RpcFreeLrpcAddressBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x348BCU)));
    target(self, p0);
}

// RVA 0x34CB0; ?ProcessIO@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_ProcessIO(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34CB0U)));
    target(self, p0);
}

// RVA 0x35A70; ?HandleRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@0H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRequest(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35A70U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x363C0; ?RpcFreeBuffer@@YAXPEAX@Z; PE export.
inline void global_RpcFreeBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x363C0U)));
    target(p0);
}

// RVA 0x363E0; ?RpcpConvertToLongRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpConvertToLongRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x363E0U)));
    return target();
}

// RVA 0x365C0; ?SingleThreadedAddReference@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x365C0U)));
    target(self);
}

// RVA 0x366C0; ?DoSyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x366C0U)));
    return target(self, p0);
}

// RVA 0x368D0; ?DoSecurityCallbackHelper@RPC_INTERFACE@@QEAAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSecurityCallbackHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x368D0U)));
    return target(self, p0, p1);
}

// RVA 0x36AD4; ?AllocateCall@LRPC_SASSOCIATION@@AEAAJPEAPEAVLRPC_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36AD4U)));
    return target(self, p0, p1);
}

// RVA 0x37058; ?UnlockCompletionListZone@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_UnlockCompletionListZone(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37058U)));
    target(self);
}

// RVA 0x37170; ?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37170U)));
    return target(self, p0);
}

// RVA 0x374A4; ?RpcpErrorAddRecord@@YAXKJGHPEAUtagParam@@@Z; PDB internal.
inline void global_RpcpErrorAddRecord_3(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x374A4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x375E8; ?DoCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x375E8U)));
    target(self, p0, p1);
}

// RVA 0x37648; ?RememberCall@SecurityCacheEntry@@QEAAXKK@Z; PDB internal.
inline void SecurityCacheEntry_RememberCall(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37648U)));
    target(self, p0, p1);
}

// RVA 0x379FC; ?SetFaultPacket@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetFaultPacket(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x379FCU)));
    target(p0, p1, p2, p3);
}

// RVA 0x37AC0; ?MessageReceived@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37AC0U)));
    target(self);
}

// RVA 0x37BF0; ?IsBufferInCompletionList@LRPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_IsBufferInCompletionList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37BF0U)));
    return target(self, p0);
}

// RVA 0x37C1C; ?ProcessCausalFlowGapBatch@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapBatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37C1CU)));
    target(self, p0);
}

// RVA 0x37D2C; ?FreeEmergencyOrNormalMessage@@YAXPEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37D2CU)));
    target(p0);
}

// RVA 0x37D54; ?SendReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37D54U)));
    target(self);
}

// RVA 0x37F30; ?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37F30U)));
    return target(self, p0);
}

// RVA 0x37FC0; ?RpcpAlpcpGetHeaderSize@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RpcpAlpcpGetHeaderSize(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37FC0U)));
    return target(p0);
}

// RVA 0x3802C; ?ReplyWithLargeData@LRPC_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithLargeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3802CU)));
    return target(self);
}

// RVA 0x38164; ?IoCompleted@LRPC_CASSOCIATION@@QEAAXPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_IoCompleted(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38164U)));
    target(self, p0);
}

// RVA 0x3897C; ?IsPortWithSharedSection@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsPortWithSharedSection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3897CU)));
    return target(p0);
}

// RVA 0x389D8; ?RpcpPurgeEEInfo@@YAXXZ; PDB internal.
inline void global_RpcpPurgeEEInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x389D8U)));
    target();
}

// RVA 0x38A54; ?HandleReply@LRPC_CASSOCIATION@@QEAAHJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38A54U)));
    return target(self, p0, p1, p2);
}

// RVA 0x38AD8; ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_FAST_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@PEAPEAVLRPC_FAST_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38AD8U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x38F98; ?PrepareIterationInternal@LPC_NORMALIZED_SID@@AEAAJPEAV1@PEAVLRPC_CASSOCIATION@@HPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_PrepareIterationInternal(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38F98U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x39070; ?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39070U)));
    return target(self, p0, p1);
}

// RVA 0x392B4; ?AsyncCliCallStateInCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateInCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x392B4U)));
    return target(p0);
}

// RVA 0x39308; ?HandleBindRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleBindRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39308U)));
    target(self, p0, p1, p2);
}

// RVA 0x393FC; ?AddBinding@LRPC_SASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x393FCU)));
    return target(self, p0);
}

// RVA 0x39A14; ?SetDropMsgAttributes@@YAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@K@Z; PDB internal.
inline void global_SetDropMsgAttributes(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39A14U)));
    target(p0, p1);
}

// RVA 0x39AB0; ?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39AB0U)));
    return target(self, p0);
}

// RVA 0x39B7C; ?ReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_ReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39B7CU)));
    target(self);
}

// RVA 0x39BC8; ?ResolveEndpoint@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAVLRPC_CLIENT_IO@@PEAU_RPC_CLIENT_INTERFACE@@HK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveEndpoint(void* self, void* p0, void* p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39BC8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x39F64; ?SubmitResolveEndpointRequest@LRPC_BASE_BINDING_HANDLE@@QEAAJHPEAUCLIENT_AUTH_INFO@@PEAVRPC_UUID@@PEAU_RPC_CLIENT_INTERFACE@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SubmitResolveEndpointRequest(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39F64U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x3A238; ?Register@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Register(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A238U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x3A4A8; ?ResetLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_ResetLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A4A8U)));
    target(self);
}

// RVA 0x3A6A8; ?ResolveEndpoint@EP_LOOKUP_DATA@@QEAAJPEAG00IKKPEAVRPC_HTTP_RDR_DATA@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ResolveEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A6A8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x3A9E0; ?LookupNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_LookupNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A9E0U)));
    return target(self);
}

// RVA 0x3B2D8; ?ProcessNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ProcessNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B2D8U)));
    return target(self);
}

// RVA 0x3B648; ?CompleteOnePart@LRPC_BASE_BINDING_HANDLE@@QEAAXJJPEAVLRPC_CLIENT_IO@@HHPEAG@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B648U)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x3B78C; ?CommonInit@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_CommonInit(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B78CU)));
    target(self);
}

// RVA 0x3BA34; ?ValidateSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@HPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSecurityQOS(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BA34U)));
    return target(p0, p1, p2);
}

// RVA 0x3C118; ?SetObjectUuid@BINDING_HANDLE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void BINDING_HANDLE_SetObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C118U)));
    target(self, p0);
}

// RVA 0x3C158; ?ReturnLookupValues@EP_LOOKUP_DATA@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ReturnLookupValues(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C158U)));
    return target(self, p0);
}

// RVA 0x3C6F0; ?RpcpErrorAddRecord@@YAXKJGPEAG0KK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_4(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C6F0U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x3C800; ?ResolveEndpointComplete@LRPC_BASE_BINDING_HANDLE@@QEAAXJ@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_ResolveEndpointComplete(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C800U)));
    target(self, p0);
}

// RVA 0x3C988; ?SetAuthInformation@@YAJPEAXPEAGPEAUCLIENT_AUTH_INFO@@KPEAVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetAuthInformation(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C988U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x3CF88; ?LookupNotifyRoutine@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupNotifyRoutine(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CF88U)));
    target(self);
}

// RVA 0x3D3DC; ?Attach@CHeapUnicode@@QEAAJPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapUnicode_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D3DCU)));
    return target(self, p0);
}

// RVA 0x3D430; ?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D430U)));
    return target(self, p0);
}

// RVA 0x3D490; ?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D490U)));
    return target(self, p0);
}

// RVA 0x3D610; ?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D610U)));
    return target(self, p0);
}

// RVA 0x3D6B0; ?InquireBinding@RPC_ADDRESS@@QEAAPEAVBINDING_HANDLE@@PEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_InquireBinding(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D6B0U)));
    return target(self, p0);
}

// RVA 0x3D880; ?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D880U)));
    return target(self, p0);
}

// RVA 0x3D8E0; ?StringCopyEscapeCharacters@@YAPEAGPEAG0@Z; PDB internal.
[[nodiscard]] inline void* global_StringCopyEscapeCharacters(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D8E0U)));
    return target(p0, p1);
}

// RVA 0x3D950; ?StringLengthWithEscape@@YAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StringLengthWithEscape(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D950U)));
    return target(p0);
}

// RVA 0x3D9A8; ?EnforceInterfaceSecurityDescriptor@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_EnforceInterfaceSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D9A8U)));
    return target(self, p0);
}

// RVA 0x3DDAC; ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_ConvertFromString(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DDACU)));
    return target(self, p0);
}

// RVA 0x3E3B0; ?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E3B0U)));
    return target(self, p0);
}

// RVA 0x3E3E4; ?DuplicateDceBinding@DCE_BINDING@@QEAAPEAV1@XZ; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_DuplicateDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E3E4U)));
    return target(self);
}

// RVA 0x3E560; ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_UUID_ConvertToString(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E560U)));
    return target(self, p0);
}

// RVA 0x3EA10; ?StringBindingCompose@DCE_BINDING@@QEAAPEAGPEAVRPC_UUID@@H@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_StringBindingCompose(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EA10U)));
    return target(self, p0, p1);
}

// RVA 0x3FFA0; ?NdrpValidateMesHandleReturnStatus@@YAJPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateMesHandleReturnStatus(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FFA0U)));
    return target(p0);
}

// RVA 0x3FFF0; ?NdrpHandleAllocate@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpHandleAllocate(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FFF0U)));
    return target(p0);
}

// RVA 0x40194; ?PerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40194U)));
    return target();
}

// RVA 0x40B18; ?RpcpGetDefaultSecurityProviderInfo@@YAXXZ; PDB internal.
inline void global_RpcpGetDefaultSecurityProviderInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40B18U)));
    target();
}

// RVA 0x40ED0; ?W2AAttachHelper@@YAJPEBGPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_W2AAttachHelper(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40ED0U)));
    return target(p0, p1);
}

// RVA 0x40F90; ?I_NdrMesMessageInit@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_I_NdrMesMessageInit(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40F90U)));
    target(p0);
}

// RVA 0x41650; ?CreateDummyResourceManagerIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_CreateDummyResourceManagerIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41650U)));
    return target();
}

// RVA 0x416A8; ?RpcpCreateResourceManager@@YAJPEAPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateResourceManager(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x416A8U)));
    return target(p0);
}

// RVA 0x419D8; ?Convert@CNlDelUnicodeAnsi@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CNlDelUnicodeAnsi_Convert(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x419D8U)));
    return target(self);
}

// RVA 0x41EAC; ?A2WAttachHelper@@YAJPEADPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_A2WAttachHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41EACU)));
    return target(p0, p1);
}

// RVA 0x41F50; ?GetDefaultLevel@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultLevel() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41F50U)));
    return target();
}

// RVA 0x420A8; ?NDRSConvertUserContextToContextHandle@@YAPEAVServerContextHandle@@PEAVSCALL@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NDRSConvertUserContextToContextHandle(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x420A8U)));
    return target(p0, p1);
}

// RVA 0x422F0; ?InvalidHandle@GENERIC_OBJECT@@QEAAIH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t GENERIC_OBJECT_InvalidHandle(void* self, std::int32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x422F0U)));
    return target(self, p0);
}

// RVA 0x42318; ?InquirePrincipalName@RPC_SERVER@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquirePrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42318U)));
    return target(self, p0, p1);
}

// RVA 0x423C4; ?IsStdCredsSecurityProvider@CLIENT_AUTH_INFO@@SAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsStdCredsSecurityProvider(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x423C4U)));
    return target(p0);
}

// RVA 0x42760; ?I_RpcOpenClientThread@@YAJPEAXKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcOpenClientThread(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42760U)));
    return target(p0, p1, p2);
}

// RVA 0x42940; ?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42940U)));
    return target(self, p0);
}

// RVA 0x42A70; ?BindingAndIfToTower@@YAJPEAX0PEAPEAU_twr_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BindingAndIfToTower(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42A70U)));
    return target(p0, p1, p2);
}

// RVA 0x42F64; ?CancelCall@LRPC_BASE_CCALL@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_CancelCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42F64U)));
    target(self);
}

// RVA 0x430A0; ?AlpcSendCancelMessage@LRPC_CASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcSendCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x430A0U)));
    target(self, p0);
}

// RVA 0x43868; ?InterfaceExported@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InterfaceExported(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43868U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x438C4; ?FindOrCreateInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterface(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x438C4U)));
    return target(self, p0, p1);
}

// RVA 0x43B30; ?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_TransSecondary(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43B30U)));
    return target(self, p0, p1);
}

// RVA 0x43B94; ?UnicodeToAnsiString@@YAPEAEPEBGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* global_UnicodeToAnsiString(const void* p0, void* p1) {
    using Fn = void* (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43B94U)));
    return target(p0, p1);
}

// RVA 0x43C50; ?InterfaceExported@RPC_INTERFACE@@QEAAJPEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InterfaceExported(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43C50U)));
    return target(self, p0, p1, p2);
}

// RVA 0x43E0C; ?ActivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ActivateInterfaceGroup(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43E0CU)));
    return target(self, p0, p1);
}

// RVA 0x443A4; ?UseRpcProtocolSequence@RPC_SERVER@@QEAAJPEAG0I0PEAXKKPEAPEAGHPEAVMTMLinkSymmetric@@PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UseRpcProtocolSequence(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x443A4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x44D44; ?AstLogRpcUseProtocolSequence@@YAXPEAGPEAX00@Z; PDB internal.
inline void global_AstLogRpcUseProtocolSequence(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44D44U)));
    target(p0, p1, p2, p3);
}

// RVA 0x44EA0; ?LrpcCreateRpcAddress@@YAPEAVRPC_ADDRESS@@XZ; PDB internal.
[[nodiscard]] inline void* global_LrpcCreateRpcAddress() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44EA0U)));
    return target();
}

// RVA 0x44F34; ?SetEndpointAndStuff@RPC_ADDRESS@@QEAAJPEAG00IIPEAXKKPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SetEndpointAndStuff(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6, std::uint32_t p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44F34U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x44FC8; ?AddAddress@RPC_SERVER@@QEAAHPEAVRPC_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AddAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44FC8U)));
    return target(self, p0);
}

// RVA 0x45284; ?SameEndpointAndProtocolSequence@RPC_ADDRESS@@QEAAHPEAG00@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameEndpointAndProtocolSequence(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45284U)));
    return target(self, p0, p1, p2);
}

// RVA 0x456A8; ?IdlePeriodInSeconds@RPCP_INTERFACE_GROUP@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t RPCP_INTERFACE_GROUP_IdlePeriodInSeconds(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x456A8U)));
    return target(self);
}

// RVA 0x45734; ?InquireBindings@RPC_SERVER@@QEAAJPEAPEAU_RPC_BINDING_VECTOR@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireBindings(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45734U)));
    return target(self, p0, p1, p2);
}

// RVA 0x4590C; ?InquireBindingSkipRpcAddress@@YAHPEAVRPC_ADDRESS@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InquireBindingSkipRpcAddress(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4590CU)));
    return target(p0, p1, p2);
}

// RVA 0x45B4C; ?GetCurrentUserSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetCurrentUserSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45B4CU)));
    return target(p0);
}

// RVA 0x45CF4; ?InitializeServerSideCellHeapIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerSideCellHeapIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45CF4U)));
    return target();
}

// RVA 0x45D1C; ?EquivalentDynamicEndpoint@RPC_ADDRESS@@QEAAJPEAG0PEAU_SECURITY_DESCRIPTOR@@KPEAVRPCP_INTERFACE_GROUP@@IPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_EquivalentDynamicEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45D1CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x45E88; ?EndActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_EndActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45E88U)));
    target(self);
}

// RVA 0x45F14; ?RestartIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_RestartIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45F14U)));
    target(self);
}

// RVA 0x463E0; ?LoadableTransportInfo@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadableTransportInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x463E0U)));
    return target(p0, p1);
}

// RVA 0x46484; ?MapProtocol@LOADABLE_TRANSPORT@@QEAAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LOADABLE_TRANSPORT_MapProtocol(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46484U)));
    return target(self, p0, p1);
}

// RVA 0x46750; ?NMP_ConnectionQueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46750U)));
    return target(p0, p1);
}

// RVA 0x4688C; ?MapProtseq@@YAHPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4688CU)));
    return target(p0);
}

// RVA 0x46958; ?WS_TransportLoad@@YAPEBURPC_CONNECTION_TRANSPORT@@H@Z; PDB internal.
[[nodiscard]] inline const void* global_WS_TransportLoad(std::int32_t p0) {
    using Fn = const void* (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46958U)));
    return target(p0);
}

// RVA 0x469F0; ?RPC_WSAStartup@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_WSAStartup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x469F0U)));
    return target();
}

// RVA 0x46A5C; ?SetDebugClientCallInformation@CCALL@@IEAAJPEAPEAUtagDebugClientCallInfo@@PEAHPEAPEAUtagDebugCallTargetInfo@@1PEAU_RPC_MESSAGE@@PEAUtagDebugThreadInfo@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CCALL_SetDebugClientCallInformation(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46A5CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x46B9C; ?AllocateCell@CellHeap@@QEAAPEAUtagDebugFreeCell@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* CellHeap_AllocateCell(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46B9CU)));
    return target(self, p0);
}

// RVA 0x46D30; ?OsfCreateRpcAddress@@YAPEAVRPC_ADDRESS@@PEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline void* global_OsfCreateRpcAddress(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46D30U)));
    return target(p0);
}

// RVA 0x46F10; ?TCP_ServerListenEx@@YAJPEAXPEAGPEAPEAGI0KKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListenEx(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::int32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46F10U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x476D0; ?WS_ServerListenCommon@@YAJPEAUWS_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ServerListenCommon(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x476D0U)));
    return target(p0, p1);
}

// RVA 0x47B1C; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_180cb70d44ae65c5(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47B1CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x47D18; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_6f0ae0ce6e728599(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47D18U)));
    target(p0, p1, p2, p3);
}

// RVA 0x48264; ?NdrpUnionMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpUnionMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = std::uint32_t (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48264U)));
    return target(p0, p1, p2);
}

// RVA 0x485A0; ?NdrSupplementMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSupplementMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x485A0U)));
    return target(p0, p1);
}

// RVA 0x48640; ?NdrpPointerMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48640U)));
    return target(p0, p1, p2);
}

// RVA 0x488C0; ?NdrTypeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrTypeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x488C0U)));
    return target(p0, p1);
}

// RVA 0x48C00; ?NdrpGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48C00U)));
    return target(p0, p1);
}

// RVA 0x490D0; ?NdrpPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_NdrpPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x490D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x49450; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__197cd76b05addfb4(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49450U)));
    target(p0, p1, p2, p3);
}

// RVA 0x49724; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_2147b9b75482b5d1(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49724U)));
    target(p0, p1, p2, p3);
}

// RVA 0x49848; ?NdrpAllocPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpAllocPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49848U)));
    target(p0, p1);
}

// RVA 0x499D0; ?Ndr64RangeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64RangeUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x499D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4AB50; ?NdrpUnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionMarshall(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AB50U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x4AD30; ?NdrSupplementMarshal@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementMarshal(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AD30U)));
    return target(p0, p1, p2);
}

// RVA 0x4AFC0; ?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AFC0U)));
    target(self, p0);
}

// RVA 0x4B660; ?NdrpEmbeddedPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B660U)));
    return target(p0, p1, p2);
}

// RVA 0x4BA0C; ?NdrpEmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BA0CU)));
    target(p0, p1, p2);
}

// RVA 0x4BADC; ?NdrSimpleTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@E@Z; PDB internal.
inline void global_NdrSimpleTypeConvert(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BADCU)));
    target(p0, p1);
}

// RVA 0x4BF30; ?NdrGetPartialBuffer@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrGetPartialBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BF30U)));
    target(p0);
}

// RVA 0x4F380; ?NdrSupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F380U)));
    target(p0, p1, p2);
}

// RVA 0x4F968; ?NdrpPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F968U)));
    target(p0, p1, p2);
}

// RVA 0x4FD5C; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__f0ecb8b24690d07c(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4FD5CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x4FF88; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__b018809f79af3e48(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4FF88U)));
    target(p0, p1, p2, p3);
}

// RVA 0x501C0; ?NdrpComplexArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x501C0U)));
    return target(p0, p1);
}

// RVA 0x509E4; ?Ndr64pEnquePointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x509E4U)));
    target(p0, p1, p2);
}

// RVA 0x50C14; ?Ndr64pEnquePointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50C14U)));
    target(p0, p1, p2, p3);
}

// RVA 0x50E60; ?Dispatch@NDR_POINTER_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_POINTER_QUEUE_Dispatch(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50E60U)));
    target(self);
}

// RVA 0x52210; ?Ndr64SimpleStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52210U)));
    target(p0, p1, p2);
}

// RVA 0x5295C; ?NdrpValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_NdrpValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5295CU)));
    target(p0);
}

// RVA 0x5299C; ?NdrpCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5299CU)));
    target(p0);
}

// RVA 0x530C0; ?NdrpComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x530C0U)));
    target(p0, p1, p2);
}

// RVA 0x53900; ?NdrpConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53900U)));
    target(p0, p1, p2);
}

// RVA 0x54010; ?ULongAdd@@YAJKKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ULongAdd(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54010U)));
    return target(p0, p1, p2);
}

// RVA 0x54030; ?Ndr64pPointerLayoutBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutBufferSize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54030U)));
    target(p0, p1, p2, p3);
}

// RVA 0x54690; ?Ndr64UDTSimpleTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54690U)));
    target(p0, p1);
}

// RVA 0x54BA0; ?Ndr64ConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54BA0U)));
    target(p0, p1, p2);
}

// RVA 0x54E60; ?Ndr64ConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54E60U)));
    target(p0, p1, p2, p3);
}

// RVA 0x54F90; ?NdrpConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54F90U)));
    target(p0, p1, p2);
}

// RVA 0x55100; ?Ndr64ConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55100U)));
    target(p0, p1, p2);
}

// RVA 0x55270; ?Ndr64UnionMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UnionMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55270U)));
    target(p0, p1);
}

// RVA 0x557B0; ?Ndr64UnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x557B0U)));
    target(p0, p1, p2);
}

// RVA 0x55AB0; ?Ndr64UDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55AB0U)));
    target(p0, p1, p2);
}

// RVA 0x55B10; ?NdrpConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55B10U)));
    target(p0, p1, p2);
}

// RVA 0x569E0; ?Ndr64pCommonStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBUNDR64_STRING_HEADER_FORMAT@@_NI@Z; PDB internal.
inline void global_Ndr64pCommonStringUnmarshall(void* p0, void* p1, const void* p2, bool p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, bool, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x569E0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x56FB0; ?NdrpComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpComplexArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56FB0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x57CF0; ?Ndr64pPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57CF0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x57EF0; ?Ndr64ConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57EF0U)));
    target(p0, p1, p2);
}

// RVA 0x581F0; ?Ndr64SimpleStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x581F0U)));
    target(p0, p1, p2);
}

// RVA 0x58CB8; ?Ndr64pPointerLayoutMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58CB8U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x58FA0; ?NdrpConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58FA0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x59600; ?Ndr64ConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59600U)));
    target(p0, p1, p2);
}

// RVA 0x59EF8; ?NdrpCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59EF8U)));
    target(p0, p1);
}

// RVA 0x5A118; ?GetVarianceDescriptor@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_GetVarianceDescriptor(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A118U)));
    return target(p0, p1);
}

// RVA 0x5A23C; ?NdrpUnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE2@Z; PDB internal.
inline void global_NdrpUnionUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, const void* p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A23CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5A710; ?EndContextIfNecessary@NDR_MINICOMPUTE_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_EndContextIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A710U)));
    target(self);
}

// RVA 0x5A800; ?NdrpEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A800U)));
    target(p0);
}

// RVA 0x5A830; ?NdrpPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpPointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A830U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5B2C0; ?NdrpConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B2C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5B76C; ?NdrpCheckBound@@YAXKI@Z; PDB internal.
inline void global_NdrpCheckBound(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B76CU)));
    target(p0, p1);
}

// RVA 0x5BDC0; ?Ndr64ConformantStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BDC0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5C0D4; ?Ndr64pPointerLayoutUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutUnmarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C0D4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5C290; ?NdrUDTSimpleTypeUnmarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C290U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x5C2B0; ?NdrpConformantStringMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C2B0U)));
    return target(p0, p1);
}

// RVA 0x5C4A0; ?NdrpConformantVaryingArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C4A0U)));
    return target(p0, p1);
}

// RVA 0x5C620; ?Ndr64UnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C620U)));
    target(p0, p1, p2);
}

// RVA 0x5C780; ?Ndr64SupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C780U)));
    target(p0, p1, p2);
}

// RVA 0x5C800; ?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C800U)));
    target(self, p0);
}

// RVA 0x5C8B0; ?Ndr64EmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C8B0U)));
    target(p0, p1, p2);
}

// RVA 0x5CA80; ?Ndr64ComplexStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CA80U)));
    target(p0, p1, p2);
}

// RVA 0x5D6C0; ?Ndr64TopLevelPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D6C0U)));
    target(p0, p1, p2);
}

// RVA 0x5D890; ?Ndr64SimpleStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D890U)));
    target(p0, p1, p2);
}

// RVA 0x5D9D0; ?Ndr64ComplexArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D9D0U)));
    target(p0, p1, p2);
}

// RVA 0x5DF70; ?Ndr64ComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DF70U)));
    target(p0, p1, p2);
}

// RVA 0x5E550; ?Ndr64pMemoryIncrement@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXH@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pMemoryIncrement(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E550U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x5EAF0; ?Ndr64PointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EAF0U)));
    target(p0, p1, p2);
}

// RVA 0x5EE00; ?Ndr64PointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EE00U)));
    target(p0, p1, p2);
}

// RVA 0x5F1D4; ?Ndr64EnquePointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EnquePointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F1D4U)));
    target(p0, p1, p2);
}

// RVA 0x5F410; ?Ndr64ComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F410U)));
    target(p0, p1, p2);
}

// RVA 0x5F9F0; ?Ndr64ComplexStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F9F0U)));
    target(p0, p1, p2);
}

// RVA 0x600D0; ?Ndr64UnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x600D0U)));
    target(p0, p1, p2);
}

// RVA 0x60350; ?Ndr64UDTSimpleTypeMarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60350U)));
    target(p0, p1, p2);
}

// RVA 0x603A0; ?NdrpSimpleTypeLongMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeLongMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x603A0U)));
    target(p0, p1);
}

// RVA 0x603D0; ?NdrpSimpleTypeShortMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeShortMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x603D0U)));
    target(p0, p1);
}

// RVA 0x60404; ?Ndr64pFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60404U)));
    target(p0, p1, p2);
}

// RVA 0x60580; ?Ndr64ConformantArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60580U)));
    target(p0, p1, p2);
}

// RVA 0x60760; ?Ndr64pRangeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60760U)));
    target(p0, p1, p2);
}

// RVA 0x607B0; ?Ndr64ConformantVaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x607B0U)));
    target(p0, p1, p2);
}

// RVA 0x60940; ?NdrFullPointerFree@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerFree(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60940U)));
    return target(p0, p1);
}

// RVA 0x60A10; ?NdrpSimpleTypeHyperMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeHyperMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60A10U)));
    target(p0, p1);
}

// RVA 0x60A70; ?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60A70U)));
    target(self, p0);
}

// RVA 0x60D60; ?Ndr64SupplementMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60D60U)));
    target(p0, p1, p2);
}

// RVA 0x60DE0; ?Ndr64TopLevelPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60DE0U)));
    target(p0, p1, p2);
}

// RVA 0x613B0; ?Ndr64MesTypeEncode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBEPEBX@Z; PDB internal.
inline void global_Ndr64MesTypeEncode(void* p0, const void* p1, const void* p2, const void* p3, const void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x613B0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x61730; ?Ndr64pCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61730U)));
    target(p0);
}

// RVA 0x61920; ?Ndr64pCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61920U)));
    target(p0);
}

// RVA 0x61AF0; ?Ndr64pMesTypeInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PROC_CONTEXT@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64pMesTypeInit(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61AF0U)));
    target(p0, p1, p2);
}

// RVA 0x61DF0; ?Ndr64MesTypeDecode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeDecode(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61DF0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x62020; ?NdrpReadPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpReadPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62020U)));
    target(p0, p1);
}

// RVA 0x62160; ?Ndr64pValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_Ndr64pValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62160U)));
    target(p0);
}

// RVA 0x621B0; ?Ndr64SupplementUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SupplementUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x621B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x62230; ?Ndr64TopLevelPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62230U)));
    target(p0, p1, p2, p3);
}

// RVA 0x62940; ?Ndr64ComplexStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62940U)));
    target(p0, p1, p2, p3);
}

// RVA 0x63330; ?GenericHandleUnbind@@YAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
inline void global_GenericHandleUnbind(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63330U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x636BC; ?Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__FULL_PTR_TO_REFID_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x636BCU)));
    return target(self);
}

// RVA 0x637B8; ?Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__REFID_TO_FULLPTR_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x637B8U)));
    return target(self);
}

// RVA 0x63A18; ?Ndr64OutInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAPEAE@Z; PDB internal.
inline void global_Ndr64OutInit(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63A18U)));
    target(p0, p1, p2);
}

// RVA 0x63EE0; ?NdrUnmarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUnmarshallHandle(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63EE0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x64324; ?NdrSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64324U)));
    target(p0, p1, p2, p3);
}

// RVA 0x64520; ?Init@?$NDRHash@U_CONTEXT_HANDLE_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__CONTEXT_HANDLE_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64520U)));
    return target(self);
}

// RVA 0x6462C; ?NDRCContextUnmarshallInternal@@YAXPEAPEAXPEAX11K@Z; PDB internal.
inline void global_NDRCContextUnmarshallInternal(void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6462CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x64EB0; ?ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64EB0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x65034; ?DeactivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXHHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroup(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65034U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x65454; ?CloseInterfaceGroup@RPC_SERVER@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CloseInterfaceGroup(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65454U)));
    return target(self, p0);
}

// RVA 0x65610; ?CancelIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_CancelIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65610U)));
    target(self);
}

// RVA 0x6572C; ?DeactivateInterfaceGroupEndpoints@RPC_SERVER@@AEAAJPEAVRPCP_INTERFACE_GROUP@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroupEndpoints(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6572CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x658A0; ?ShutdownAddress@LRPC_ADDRESS@@AEAAXH@Z; PDB internal.
inline void LRPC_ADDRESS_ShutdownAddress(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x658A0U)));
    target(self, p0);
}

// RVA 0x65AA0; ?DisconnectAlpcPort@LRPC_ADDRESS@@AEAAXPEAXPEAK@Z; PDB internal.
inline void LRPC_ADDRESS_DisconnectAlpcPort(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65AA0U)));
    target(self, p0, p1);
}

// RVA 0x65B04; ?DeleteAddressIfNecessary@RPC_SERVER@@QEAAXPEAVRPC_ADDRESS@@@Z; PDB internal.
inline void RPC_SERVER_DeleteAddressIfNecessary(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65B04U)));
    target(self, p0);
}

// RVA 0x65B4C; ?DeleteItemByBruteForce@SIMPLE_DICT@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_DeleteItemByBruteForce(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65B4CU)));
    return target(self, p0);
}

// RVA 0x65B7C; ?RundownContextHandles@RPCP_INTERFACE_GROUP@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void RPCP_INTERFACE_GROUP_RundownContextHandles(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65B7CU)));
    target(self, p0, p1);
}

// RVA 0x65EE0; ?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65EE0U)));
    target(self, p0);
}

// RVA 0x6625C; ?FixWireRepForDComVerGTE54@@YAHPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixWireRepForDComVerGTE54(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6625CU)));
    return target(p0);
}

// RVA 0x662BC; ?NdrpCheckPossibleIncorrectWireFormat@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEPEAW4UDTAlignmentWorkaroundAction@@@Z; PDB internal.
inline void global_NdrpCheckPossibleIncorrectWireFormat(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x662BCU)));
    target(p0, p1, p2);
}

// RVA 0x67D34; ?NdrpLoadNdrOleExtension@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpLoadNdrOleExtension() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67D34U)));
    return target();
}

// RVA 0x68150; ?Ndr64ComplexStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68150U)));
    target(p0, p1, p2);
}

// RVA 0x68840; ?Ndr64SupplementMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SupplementMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68840U)));
    target(p0, p1);
}

// RVA 0x688BC; ?Ndr64pGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x688BCU)));
    return target(p0, p1);
}

// RVA 0x68AA0; ?Ndr64ConformantVaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68AA0U)));
    target(p0, p1);
}

// RVA 0x68C30; ?Ndr64ComplexStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68C30U)));
    target(p0, p1);
}

// RVA 0x69350; ?Ndr64ComplexArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69350U)));
    target(p0, p1);
}

// RVA 0x69EA0; ?Ndr64EmbeddedPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69EA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6A570; ?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A570U)));
    return target(self, p0, p1);
}

// RVA 0x6AA20; ?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA20U)));
    return target(self, p0, p1);
}

// RVA 0x6AD80; ?FreeObject@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD80U)));
    target(self);
}

// RVA 0x6AFC0; ?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AFC0U)));
    target(self);
}

// RVA 0x6B148; ?FreeAlpcSectionAndView@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeAlpcSectionAndView(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B148U)));
    target(self, p0);
}

// RVA 0x6B380; ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_InsertView(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B380U)));
    target(self, p0, p1);
}

// RVA 0x6B438; ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_IncreaseNumberOfItemsInCache(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B438U)));
    target(self);
}

// RVA 0x6B50C; ?CloseSecurityContext@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_C_SECURITY_CONTEXT@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CloseSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B50CU)));
    target(self, p0);
}

// RVA 0x6B5B0; ?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5B0U)));
    return target(self, p0);
}

// RVA 0x6B980; ?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B980U)));
    return target(self, p0);
}

// RVA 0x6BFA8; ?PrepareForCallbackIfNecessary@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BFA8U)));
    return target(self);
}

// RVA 0x6C068; ?AlpcSendWaitReceivePort@LRPC_SASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C068U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6C0FC; ?SendReceiveLoop@LRPC_CALLBACK@@QEAAJHPEAU_RPC_SYNTAX_IDENTIFIER@@PEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@KHPEAVRPC_UUID@@PEAVLRPC_SBINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CALLBACK_SendReceiveLoop(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C0FCU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x6C750; ?Wait@SEMAPHORE_EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t SEMAPHORE_EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C750U)));
    return target(self, p0);
}

// RVA 0x6C780; ?DispatchCallback@@YAJPEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DispatchCallback(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C780U)));
    return target(p0, p1, p2);
}

// RVA 0x6C9D0; ?PrepareForCallbackIfNecessary@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C9D0U)));
    return target(self);
}

// RVA 0x6CA74; ?PrepareForCallbackIfNecessary@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CA74U)));
    return target(self);
}

// RVA 0x6CB14; ?PrepareForCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CB14U)));
    return target(self);
}

// RVA 0x6CCCC; ?SaveClientToken@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SaveClientToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CCCCU)));
    return target(self, p0);
}

// RVA 0x6CEB8; ?EnableCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_EnableCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CEB8U)));
    return target(self);
}

// RVA 0x6CF1C; ?EnableCallbacksIfNecessary@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_EnableCallbacksIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CF1CU)));
    target(self);
}

// RVA 0x6D500; ?CaptureThreadToken@@YAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureThreadToken(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D500U)));
    return target(p0, p1);
}

// RVA 0x6D5B8; ?AddToFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_AddToFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D5B8U)));
    target(self, p0);
}

// RVA 0x6D6DC; ?RestoreOldThreadToken@@YAXPEAX@Z; PDB internal.
inline void global_RestoreOldThreadToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D6DCU)));
    target(p0);
}

// RVA 0x6D768; ?AddRecursiveCall@LRPC_BINDING_HANDLE@@QEAAHPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AddRecursiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D768U)));
    return target(self, p0);
}

// RVA 0x6D7D0; ?Ndr64NonConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D7D0U)));
    target(p0, p1, p2);
}

// RVA 0x6D890; ?Ndr64NonConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D890U)));
    target(p0, p1, p2);
}

// RVA 0x6D8F0; ?Ndr64pCommonStringSize@@YAIPEAU_MIDL_STUB_MESSAGE@@PEAEPEBUNDR64_STRING_HEADER_FORMAT@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_Ndr64pCommonStringSize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D8F0U)));
    return target(p0, p1, p2);
}

// RVA 0x6D9E8; ?SendBindNak@OSF_SCONNECTION@@QEAAHGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendBindNak(void* self, std::uint16_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D9E8U)));
    return target(self, p0, p1);
}

// RVA 0x6DB14; ?ConnectionAborted@OSF_CCONNECTION@@QEAAXJH@Z; PDB internal.
inline void OSF_CCONNECTION_ConnectionAborted(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DB14U)));
    target(self, p0, p1);
}

// RVA 0x6DD50; ?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DD50U)));
    return target(self, p0);
}

// RVA 0x6DE30; ?ResolveBindingWorker@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBindingWorker(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DE30U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6DF8C; ?FinishSecurityContextSetup@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAIPEAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_FinishSecurityContextSetup(void* self, void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DF8CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6E2D8; ?CheckForFailedThirdLeg@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CheckForFailedThirdLeg(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E2D8U)));
    return target(self);
}

// RVA 0x6E368; ?SendFault@OSF_SCONNECTION@@QEAAXJHKG@Z; PDB internal.
inline void OSF_SCONNECTION_SendFault(void* self, std::int32_t p0, std::int32_t p1, std::uint32_t p2, std::uint16_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E368U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x6E5C8; ?UpdateAdditionalSpaceForSecurity@SECURITY_CONTEXT@@QEAAXH@Z; PDB internal.
inline void SECURITY_CONTEXT_UpdateAdditionalSpaceForSecurity(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E5C8U)));
    target(self, p0);
}

// RVA 0x6E624; ?AcceptFirstTime@OSF_SCONNECTION@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E624U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6E728; ?CaptureModifiedId@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedId(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E728U)));
    return target(p0);
}

// RVA 0x6E790; ?GetTokenStats@@YAJPEAU_TOKEN_STATISTICS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetTokenStats(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E790U)));
    return target(p0);
}

// RVA 0x6E840; ?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E840U)));
    return target(self);
}

// RVA 0x6E9D0; ?AddActiveCall@OSF_CCONNECTION@@QEAAJKPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddActiveCall(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E9D0U)));
    return target(self, p0, p1);
}

// RVA 0x6EA78; ?AlterContextRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AlterContextRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EA78U)));
    return target(self, p0, p1);
}

// RVA 0x6F33C; ?FreeCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_FreeCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F33CU)));
    target(self);
}

// RVA 0x6F490; ?ActivateCallWithoutConnection@OSF_CCALL@@QEAAXPEAVOSF_BINDING_HANDLE@@H@Z; PDB internal.
inline void OSF_CCALL_ActivateCallWithoutConnection(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F490U)));
    target(self, p0, p1);
}

// RVA 0x6FAC0; ?FreeOldLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_FreeOldLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FAC0U)));
    target(self);
}

// RVA 0x6FBA0; ?DereferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_DereferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FBA0U)));
    target(self);
}

// RVA 0x6FC1C; ?FindOrCreateToken@OSF_CASSOCIATION@@QEAAJPEAXPEAU_LUID@@PEAPEAVRPC_TOKEN@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_FindOrCreateToken(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FC1CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6FD50; ?AcquireTokenForTransport@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireTokenForTransport(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FD50U)));
    return target(self, p0);
}

// RVA 0x6FDF4; ?AcquireCredentialsForTokenIfNecessary@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireCredentialsForTokenIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FDF4U)));
    return target(self, p0);
}

// RVA 0x6FF50; ?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FF50U)));
    return target(self, p0);
}

// RVA 0x7020C; ?AllocateCCall@OSF_BINDING_HANDLE@@QEAAJPEAPEAVOSF_CCALL@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7020CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x70C28; ?InitCCallWithAssociation@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InitCCallWithAssociation(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70C28U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x70E0C; ?AllocateOrInitCCall@OSF_CASSOCIATION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_AllocateOrInitCCall(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70E0CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x71958; ?AddReference@OSF_BINDING@@QEAAXXZ; PDB internal.
inline void OSF_BINDING_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71958U)));
    target(self);
}

// RVA 0x71D24; ?IsCertBasedAuthnService@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCertBasedAuthnService(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71D24U)));
    return target(p0);
}

// RVA 0x71D40; ?CreateConnection@OSF_CASSOCIATION@@AEAAJPEAVOSF_BINDING_HANDLE@@HHHPEAPEAVOSF_CCALL@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CreateConnection(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3, void* p4, void* p5, std::int32_t p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71D40U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x72340; ?IsHttpTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsHttpTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72340U)));
    return target(self);
}

// RVA 0x72370; ?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72370U)));
    return target(self, p0, p1);
}

// RVA 0x7243C; ?IsNamedPipeTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNamedPipeTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7243CU)));
    return target(self);
}

// RVA 0x7246C; ?IsNullEndpoint@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNullEndpoint(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7246CU)));
    return target(self);
}

// RVA 0x729E4; ?SupportedPContext@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContext(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x729E4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x72B84; ?Lock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72B84U)));
    target(self);
}

// RVA 0x72CC0; ?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72CC0U)));
    return target(self, p0, p1);
}

// RVA 0x73234; ?SetActivityIDFromThread@CALL@@QEAAXXZ; PDB internal.
inline void CALL_SetActivityIDFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73234U)));
    target(self);
}

// RVA 0x7326C; ?InitializeServerDLL@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerDLL() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7326CU)));
    return target();
}

// RVA 0x732B4; ?InitializeRpcProtocolOfsClient@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolOfsClient() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x732B4U)));
    return target();
}

// RVA 0x73364; ?GetMaxRpcSize@@YAXXZ; PDB internal.
inline void global_GetMaxRpcSize() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73364U)));
    target();
}

// RVA 0x73410; ?InitializeObjectDictionary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeObjectDictionary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73410U)));
    return target();
}

// RVA 0x73478; ?RpcpLookupAccountName@@YAJPEBGPEAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountName(const void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73478U)));
    return target(p0, p1, p2);
}

// RVA 0x7351C; ?Query@SID_CACHE@@QEAAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Query(void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7351CU)));
    return target(self, p0, p1);
}

// RVA 0x73634; ?RpcpLookupAccountNameDirect@@YAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountNameDirect(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73634U)));
    return target(p0, p1);
}

// RVA 0x737A0; ?InitializeRpcServer@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcServer() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x737A0U)));
    return target();
}

// RVA 0x73988; ?Add@SID_CACHE@@QEAAJPEBGPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Add(void* self, const void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73988U)));
    return target(self, p0, p1, p2);
}

// RVA 0x742F0; ?InitializeRpcProtocolLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x742F0U)));
    return target();
}

// RVA 0x743D4; ?IntLogBase2@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_IntLogBase2(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x743D4U)));
    return target(p0);
}

// RVA 0x74788; ?ReferenceCredentials@CLIENT_AUTH_INFO@@QEBAXXZ; PDB internal.
inline void CLIENT_AUTH_INFO_ReferenceCredentials(const void* self) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74788U)));
    target(self);
}

// RVA 0x747A0; ?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x747A0U)));
    return target(self, p0);
}

// RVA 0x74894; ?RpcpAsyncSetRuntimeInfo@@YAXPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
inline void global_RpcpAsyncSetRuntimeInfo(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74894U)));
    target(p0, p1);
}

// RVA 0x748F0; ?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x748F0U)));
    target(self, p0, p1);
}

// RVA 0x74950; ?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74950U)));
    target(self, p0, p1);
}

// RVA 0x749F0; ?AbortAssociation@LRPC_CASSOCIATION@@QEAAXJ@Z; PDB internal.
inline void LRPC_CASSOCIATION_AbortAssociation(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x749F0U)));
    target(self, p0);
}

// RVA 0x74A7C; ?ResetBindState@LRPC_FAST_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_ResetBindState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74A7CU)));
    target(self, p0);
}

// RVA 0x74C64; ?ProcessCausalFlowGapSingle@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOW_ELEMENT@@HPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapSingle(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74C64U)));
    target(self, p0, p1, p2);
}

// RVA 0x74D38; ?RecordGapInFlow@LRPC_SCAUSAL_FLOW@@QEAAJKPEAVLRPC_SASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordGapInFlow(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74D38U)));
    return target(self, p0, p1);
}

// RVA 0x74F6C; ?FailQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXJH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_FailQueuedCalls(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x74F6CU)));
    target(self, p0, p1);
}

// RVA 0x75134; ?SaveAsyncEpResolutionData@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SaveAsyncEpResolutionData(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75134U)));
    return target(self, p0, p1, p2);
}

// RVA 0x75380; ?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75380U)));
    target(self, p0);
}

// RVA 0x753E0; ?ProcessCausalFlowGapThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessCausalFlowGapThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x753E0U)));
    target(p0, p1);
}

// RVA 0x75530; ?DispatchQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXHKPEAH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_DispatchQueuedCalls(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75530U)));
    target(self, p0, p1, p2);
}

// RVA 0x757B0; ?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x757B0U)));
    return target(self, p0);
}

// RVA 0x7585C; ?AsyncSendFailureAndAbort@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailureAndAbort(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7585CU)));
    target(self, p0);
}

// RVA 0x7588C; ?AsyncSendFailure@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailure(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7588CU)));
    target(self, p0);
}

// RVA 0x759B4; ?PrepareViewDataForFreeing@LRPC_SCALL@@AEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareViewDataForFreeing(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x759B4U)));
    return target(self, p0);
}

// RVA 0x759F8; ?RpcpErrorAddRecord@@YAXKJGKFK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_5(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x759F8U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x75A78; ?NukeStaleEEInfoIfNecessary@@YAXJ@Z; PDB internal.
inline void global_NukeStaleEEInfoIfNecessary(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75A78U)));
    target(p0);
}

// RVA 0x75B20; ?NdrSupplementComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75B20U)));
    target(p0, p1, p2);
}

// RVA 0x75BA0; ?Ndr64SimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64SimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75BA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x75C24; ?Ndr64pEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_Ndr64pEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75C24U)));
    target(p0, p1, p2);
}

// RVA 0x75D30; ?NdrComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x75D30U)));
    target(p0, p1, p2);
}

// RVA 0x76130; ?Ndr64ComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76130U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7648C; ?NewContext@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVMINICOMPUTE_QUEUE_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_NewContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7648CU)));
    return target(self);
}

// RVA 0x764E0; ?Ndr64pClientMiniComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pClientMiniComputeConformanceSetup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x764E0U)));
    target(p0);
}

// RVA 0x76710; ?Ndr64PointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64PointerComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76710U)));
    target(p0, p1, p2, p3);
}

// RVA 0x767C0; ?Ndr64ComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x767C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x76C90; ?NdrpClientMiniComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpClientMiniComputeConformanceSetup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76C90U)));
    target(p0);
}

// RVA 0x76F20; ?NdrConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76F20U)));
    target(p0, p1, p2);
}

// RVA 0x77040; ?NdrPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77040U)));
    target(p0, p1, p2);
}

// RVA 0x77760; ?Ndr64SimpleTypeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEE@Z; PDB internal.
inline void global_Ndr64SimpleTypeUnmarshall(void* p0, void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77760U)));
    target(p0, p1, p2);
}

// RVA 0x778D0; ?Ndr64UDTSimpleTypeUnmarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x778D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x77BA0; ?Ndr64ComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77BA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x78190; ?StringCharSearchWithEscape@@YAPEAGPEAGI@Z; PDB internal.
[[nodiscard]] inline void* global_StringCharSearchWithEscape(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78190U)));
    return target(p0, p1);
}

// RVA 0x781D0; ?Ndr64EmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x781D0U)));
    target(p0, p1, p2);
}

// RVA 0x784C0; ?UnBlockNewCallsIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_UnBlockNewCallsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x784C0U)));
    target(self);
}

// RVA 0x784F0; ?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_SCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x784F0U)));
    target(self, p0, p1);
}

// RVA 0x78840; ?DispatchRPCCall@OSF_SCALL@@QEAAHE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DispatchRPCCall(void* self, std::uint8_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78840U)));
    return target(self, p0);
}

// RVA 0x789E8; ?DispatchHelper@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DispatchHelper(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x789E8U)));
    target(self);
}

// RVA 0x78E00; ?RevertToSelf@OSF_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78E00U)));
    return target(self);
}

// RVA 0x78E70; ?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78E70U)));
    return target(self, p0, p1);
}

// RVA 0x78F30; ?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78F30U)));
    return target(self, p0);
}

// RVA 0x7939C; ?SetSendBufferSizeIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7939CU)));
    target(self);
}

// RVA 0x79418; ?SendNextFragment@OSF_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendNextFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79418U)));
    return target(self);
}

// RVA 0x79774; ?GetAdditionalSpaceForSecurity@OSF_SCALL@@QEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAdditionalSpaceForSecurity(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79774U)));
    return target(self);
}

// RVA 0x79798; ?CleanupCallAndSendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_CleanupCallAndSendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79798U)));
    target(self, p0, p1);
}

// RVA 0x79818; ?SendFragment@OSF_SCONNECTION@@QEAAJPEAUrpcconn_common@@IIIPEAEHPEAXPEAVOSF_SCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendFragment(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, std::int32_t p5, void* p6, void* p7, std::int32_t p8) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79818U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x79C64; ?IsSecureSendFragment@OSF_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSecureSendFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79C64U)));
    return target(self);
}

// RVA 0x79C98; ?GetAuthLevel@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAuthLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79C98U)));
    return target(self);
}

// RVA 0x79CB8; ?CleanupCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79CB8U)));
    target(self);
}

// RVA 0x79EBC; ?DeactivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DeactivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79EBCU)));
    target(self);
}

// RVA 0x79EE4; ?SignOrSeal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SignOrSeal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x79EE4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x7A020; ?DeletePac@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_DeletePac(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A020U)));
    target(self);
}

// RVA 0x7A0D0; ?RpcpErrorAddRecord@@YAXKJGKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_6(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A0D0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x7A114; ?RevertToSelf@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_RevertToSelf(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A114U)));
    target(self);
}

// RVA 0x7A324; ?NdrReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@KH@Z; PDB internal.
inline void global_NdrReceive(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A324U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7A534; ?NdrpRaisePipeException@@YAXPEAU_NDR_PIPE_DESC@@J@Z; PDB internal.
inline void global_NdrpRaisePipeException(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A534U)));
    target(p0, p1);
}

// RVA 0x7A9C4; ?GetImpersonationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetImpersonationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7A9C4U)));
    return target(self);
}

// RVA 0x7AB88; ?LogEEInfoToEtw@@YAXXZ; PDB internal.
inline void global_LogEEInfoToEtw() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AB88U)));
    target();
}

// RVA 0x7ACE8; ?RemoveCredentialsFromCache@@YAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RemoveCredentialsFromCache(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7ACE8U)));
    return target(p0);
}

// RVA 0x7AD7C; ?RegisterAuthInformation@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInformation(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AD7CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x7AEA8; ?FindServerCredentials@@YAJP6AXPEAXPEAGKPEAPEAXPEAJ@Z0KK1PEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindServerCredentials(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7AEA8U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x7B110; ?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B110U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x7B95C; ?AcquireCredentialsForClient@SECURITY_CREDENTIALS@@QEAAJPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_AcquireCredentialsForClient(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7B95CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x7BB60; ?RegisterAuthInfoHelper@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInfoHelper(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BB60U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x7BDAC; ?FindSecurityPackage@@YAJKKPEAI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindSecurityPackage(std::uint32_t p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7BDACU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7C224; ?InsureSecuritySupportLoaded@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InsureSecuritySupportLoaded() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C224U)));
    return target();
}

// RVA 0x7C3B4; ?RpcGetSecurityProviderInfo@@YAJKPEAPEAGPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcGetSecurityProviderInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C3B4U)));
    return target(p0, p1, p2);
}

// RVA 0x7C5E4; ?ReferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_ReferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C5E4U)));
    target(self);
}

// RVA 0x7C63C; ?InitSecurityFunctionTable@@YAXPEAU_SECURITY_FUNCTION_TABLE_W@@0PEAVDLL@@@Z; PDB internal.
inline void global_InitSecurityFunctionTable(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C63CU)));
    target(p0, p1, p2);
}

// RVA 0x7C92C; ?AutoRegisterAuthSvc@RPC_SERVER@@QEAAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AutoRegisterAuthSvc(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C92CU)));
    return target(self, p0, p1);
}

// RVA 0x7C9DC; ?InquireDefaultPrincName@SECURITY_CREDENTIALS@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_InquireDefaultPrincName(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C9DCU)));
    return target(self, p0);
}

// RVA 0x7CB30; ?LogEEInfoRecordToEtw@@YAJPEAUtagRPC_ERROR_ENUM_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LogEEInfoRecordToEtw(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CB30U)));
    return target(p0);
}

// RVA 0x7CE80; ?DuplicateAuthIdentity@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CE80U)));
    return target(p0);
}

// RVA 0x7CF14; ?ConvertPrivateEEInfoToPublicEEInfo@@YAJPEAUtagExtendedErrorInfo@@HPEAUtagRPC_EXTENDED_ERROR_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateEEInfoToPublicEEInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7CF14U)));
    return target(p0, p1, p2);
}

// RVA 0x7D0D8; ?ConvertPrivateParamToPublicParam@@YAJPEAUtagParam@@HPEAUtagRPC_EE_INFO_PARAM@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateParamToPublicParam(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D0D8U)));
    return target(p0, p1, p2);
}

// RVA 0x7D174; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEUString@@HPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D174U)));
    return target(p0, p1, p2);
}

// RVA 0x7D200; ?CompareAuthIdentity@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CompareAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D200U)));
    return target(p0, p1);
}

// RVA 0x7D3F0; ?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7D3F0U)));
    target(self, p0);
}

// RVA 0x7DFC0; ?Ndr64SupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7DFC0U)));
    target(p0, p1, p2);
}

// RVA 0x7E040; ?Ndr64TopLevelPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E040U)));
    target(p0, p1, p2);
}

// RVA 0x7E2E0; ?Next@SIMPLE_DICT@@QEAAPEAXAEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Next(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E2E0U)));
    return target(self, p0);
}

// RVA 0x7E310; ?Ndr64ConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E310U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7E7C0; ?Ndr64EmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7E7C0U)));
    target(p0, p1);
}

// RVA 0x7EAB0; ?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* OICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7EAB0U)));
    return target(self);
}

// RVA 0x7EB70; ?Ndr64ConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7EB70U)));
    target(p0, p1, p2);
}

// RVA 0x7F0B0; ?Ndr64UnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnionUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F0B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x7F430; ?NdrpArrayDimensions@@YAJPEAU_MIDL_STUB_MESSAGE@@PEBEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayDimensions(void* p0, const void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F430U)));
    return target(p0, p1, p2);
}

// RVA 0x7F7E0; ?NdrpEnquePointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpEnquePointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7F7E0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x7FCE0; ?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FCE0U)));
    return target(self);
}

// RVA 0x7FDAC; ?BasePrepareCallForCaching@LRPC_BIND_CCALL@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_BasePrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FDACU)));
    return target(self);
}

// RVA 0x7FF4C; ?RemoveFromCausalFlowNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_RemoveFromCausalFlowNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FF4CU)));
    target(self);
}

// RVA 0x7FFAC; ?RemoveFromFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_RemoveFromFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7FFACU)));
    target(self, p0);
}

// RVA 0x80030; ?Ndr64SimpleStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SimpleStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80030U)));
    target(p0, p1, p2, p3);
}

// RVA 0x804A0; ?EndAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_EndAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x804A0U)));
    target(self, p0);
}

// RVA 0x80600; ?LookupBinding@LRPC_SASSOCIATION@@QEAAPEAVLRPC_SBINDING@@K@Z; PDB internal.
[[nodiscard]] inline void* LRPC_SASSOCIATION_LookupBinding(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80600U)));
    return target(self, p0);
}

// RVA 0x806E0; ?StringCopyWithEscape@@YAXPEAG0@Z; PDB internal.
inline void global_StringCopyWithEscape(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x806E0U)));
    target(p0, p1);
}

// RVA 0x80760; ?BeginAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_BeginAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80760U)));
    target(self, p0);
}

// RVA 0x808D0; ?Ndr64EmbeddedPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x808D0U)));
    target(p0, p1, p2);
}

// RVA 0x80B00; ?Ndr64UnmarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnmarshallHandle(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x80B00U)));
    target(p0, p1, p2, p3);
}

// RVA 0x812A0; ?ObjectInqType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectInqType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x812A0U)));
    return target(p0, p1);
}

// RVA 0x813F0; ?Ndr64pPointerLayoutMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMemorySize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x813F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x81570; ?Ndr64ConformantArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81570U)));
    target(p0, p1);
}

// RVA 0x81800; ?Ndr64SimpleStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81800U)));
    target(p0, p1);
}

// RVA 0x81C00; ?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81C00U)));
    return target(self, p0);
}

// RVA 0x81D50; ?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x81D50U)));
    target(self, p0);
}

// RVA 0x82190; ?NdrpConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x82190U)));
    target(p0, p1, p2);
}

// RVA 0x822C0; ?NdrpConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x822C0U)));
    target(p0, p1, p2);
}

// RVA 0x823A8; ?NdrpComputeVariance@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComputeVariance(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x823A8U)));
    target(p0, p1, p2);
}

// RVA 0x83770; ?NdrpUnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionBufferSize(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83770U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x83E10; ?SafeReferenceFromDictionary@LRPC_CASSOCIATION@@CAPEAV1@PEAVHANDLE_TABLE_VERIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_SafeReferenceFromDictionary(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83E10U)));
    return target(p0);
}

// RVA 0x83E50; ?Ndr64FixedArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83E50U)));
    target(p0, p1, p2);
}

// RVA 0x84038; ?Ndr64pPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84038U)));
    target(p0, p1, p2);
}

// RVA 0x84250; ?Ndr64ConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84250U)));
    target(p0, p1, p2, p3);
}

// RVA 0x84810; ?Ndr64pCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84810U)));
    target(p0, p1);
}

// RVA 0x84960; ?FindAndAddRefContextHandle@@YAPEAVServerContextHandle@@PEAVContextCollection@@PEAVWIRE_CONTEXT@@PEAXPEAH@Z; PDB internal.
[[nodiscard]] inline void* global_FindAndAddRefContextHandle(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84960U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x84A94; ?AddReference@ServerContextHandle@@QEAAXXZ; PDB internal.
inline void ServerContextHandle_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84A94U)));
    target(self);
}

// RVA 0x84E20; ?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84E20U)));
    return target(self);
}

// RVA 0x84ED0; ?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84ED0U)));
    target(self, p0);
}

// RVA 0x85190; ?NdrMesTypeFree@@YAXPEAXPEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_NdrMesTypeFree(void* p0, const void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85190U)));
    target(p0, p1, p2, p3);
}

// RVA 0x85608; ?GetAssociationContextCollection@ASSOCIATION_HANDLE@@QEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ASSOCIATION_HANDLE_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85608U)));
    return target(self, p0);
}

// RVA 0x85650; ?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85650U)));
    return target(self, p0);
}

// RVA 0x856AC; ?NDRSContextInitializeCollection@@YAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NDRSContextInitializeCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x856ACU)));
    return target(p0);
}

// RVA 0x856F8; ?AllocateContextCollection@ContextCollection@@SAJPEAPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ContextCollection_AllocateContextCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x856F8U)));
    return target(p0);
}

// RVA 0x857C0; ?Decrement@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Decrement(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x857C0U)));
    return target(self);
}

// RVA 0x85800; ?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85800U)));
    return target(self);
}

// RVA 0x85830; ?NdrpRecordCustomUnmarshal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEBEE@Z; PDB internal.
inline void global_NdrpRecordCustomUnmarshal(void* p0, void* p1, void* p2, const void* p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85830U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x85AA0; ?NdrpUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEPEAK@Z; PDB internal.
inline void global_NdrpUserMarshalMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85AA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x85CAC; ?AddActiveCall@LRPC_SASSOCIATION@@QEAAHPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddActiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85CACU)));
    return target(self, p0);
}

// RVA 0x85D70; ?Ndr64FixedArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64FixedArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85D70U)));
    target(p0, p1, p2, p3);
}

// RVA 0x85E60; ?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85E60U)));
    return target(self);
}

// RVA 0x85EF8; ?BasePrepareCallForCaching@LRPC_BASE_CCALL@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_BasePrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85EF8U)));
    return target(self);
}

// RVA 0x85F60; ?Ndr64ConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x85F60U)));
    target(p0, p1, p2);
}

// RVA 0x86210; ?Ndr64ConformantStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86210U)));
    target(p0, p1, p2);
}

// RVA 0x863F0; ?Ndr64FixedArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x863F0U)));
    target(p0, p1);
}

// RVA 0x864A0; ?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void OICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x864A0U)));
    target(self, p0);
}

// RVA 0x864C4; ?CheckForCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckForCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x864C4U)));
    return target(self, p0, p1);
}

// RVA 0x865D0; ?CheckLrpcBinding@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBinding(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x865D0U)));
    return target(p0, p1);
}

// RVA 0x866AC; ?Ndr64pPointerMemorySizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x866ACU)));
    target(p0, p1, p2);
}

// RVA 0x86870; ?Ndr64ConformantStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86870U)));
    target(p0, p1, p2);
}

// RVA 0x869F4; ?GetSelectedTransferSyntaxAndDispatchTable@RPC_INTERFACE@@QEAAXHPEAPEAU_RPC_SYNTAX_IDENTIFIER@@PEAPEAURPC_DISPATCH_TABLE@@@Z; PDB internal.
inline void RPC_INTERFACE_GetSelectedTransferSyntaxAndDispatchTable(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x869F4U)));
    target(self, p0, p1, p2);
}

// RVA 0x86A40; ?I_RpcBindingInqCurrentModifiedId@@YAJPEAXPEAU_LUID@@@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcBindingInqCurrentModifiedId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86A40U)));
    return target(p0, p1);
}

// RVA 0x86AD0; ?NdrpConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86AD0U)));
    target(p0, p1, p2);
}

// RVA 0x86DC0; ?NdrpConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantStringUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86DC0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x87C60; ?GetLoadedClientTransportInfoFromId@@YAPEAVTRANS_INFO@@G@Z; PDB internal.
[[nodiscard]] inline void* global_GetLoadedClientTransportInfoFromId(std::uint16_t p0) {
    using Fn = void* (*)(std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87C60U)));
    return target(p0);
}

// RVA 0x87CF0; ?Ndr64VaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87CF0U)));
    target(p0, p1, p2);
}

// RVA 0x87DE0; ?Ndr64TopLevelUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87DE0U)));
    target(p0, p1, p2);
}

// RVA 0x87F28; ?Ndr64UserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87F28U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8808C; ?Ndr64UserMarshallMarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallMarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8808CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x881F0; ?Ndr64FixedArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x881F0U)));
    target(p0, p1, p2);
}

// RVA 0x882AC; ?_LockSpin@CSpinLock@@AEAAXXZ; PDB internal.
inline void CSpinLock__LockSpin(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x882ACU)));
    target(self);
}

// RVA 0x883C0; ?SleepTime@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SleepTime(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x883C0U)));
    return target(p0);
}

// RVA 0x883E0; ?SwitchOrSleep@@YAXK@Z; PDB internal.
inline void global_SwitchOrSleep(std::uint32_t p0) {
    using Fn = void (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x883E0U)));
    target(p0);
}

// RVA 0x88418; ?NdrFreeTypeMemory@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrFreeTypeMemory(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88418U)));
    target(p0, p1);
}

// RVA 0x884A8; ?AdvanceRecord@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_AdvanceRecord(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x884A8U)));
    target(self, p0, p1);
}

// RVA 0x88650; ?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88650U)));
    target(self, p0);
}

// RVA 0x888F0; ?Ndr64pRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x888F0U)));
    target(p0, p1, p2);
}

// RVA 0x88AC0; ?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88AC0U)));
    return target(self, p0, p1);
}

// RVA 0x88AF0; ?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88AF0U)));
    return target(self, p0, p1);
}

// RVA 0x88B10; ?NdrpUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88B10U)));
    target(p0, p1, p2);
}

// RVA 0x88CF8; ?CloseCapturedToken@@YAXPEAX@Z; PDB internal.
inline void global_CloseCapturedToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88CF8U)));
    target(p0);
}

// RVA 0x88D30; ?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88D30U)));
    target(self, p0);
}

// RVA 0x88DA8; ?Ndr64CorrelationPass@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64CorrelationPass(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88DA8U)));
    target(p0);
}

// RVA 0x88F40; ?Ndr64pRangeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pRangeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88F40U)));
    target(p0, p1);
}

// RVA 0x88FF4; ?DoAsyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoAsyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88FF4U)));
    return target(self, p0);
}

// RVA 0x89108; ?RpcpSetThreadContext@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSetThreadContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89108U)));
    target(p0);
}

// RVA 0x89154; ?GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89154U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x89300; ?Ndr64VaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64VaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89300U)));
    target(p0, p1, p2, p3);
}

// RVA 0x89480; ?Ndr64VaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89480U)));
    target(p0, p1, p2);
}

// RVA 0x89664; ?NdrpGetLHBackwardCompatOption@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpGetLHBackwardCompatOption(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89664U)));
    return target(p0);
}

// RVA 0x89880; ?Ndr64ConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89880U)));
    target(p0, p1, p2, p3);
}

// RVA 0x89A00; ?Ndr64FixedArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89A00U)));
    target(p0, p1, p2);
}

// RVA 0x89B20; ?NMP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89B20U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x8A0A4; ?DuplicateString2@@YAPEAGPEBG0@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString2(const void* p0, const void* p1) {
    using Fn = void* (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A0A4U)));
    return target(p0, p1);
}

// RVA 0x8A178; ?NMP_SetSecurity@@YAJPEAUNMP_ADDRESS@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SetSecurity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A178U)));
    return target(p0, p1);
}

// RVA 0x8A460; ?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A460U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x8A4D8; ?GetClientName@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetClientName(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A4D8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x8A808; ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_GetUserNameW(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A808U)));
    return target(self, p0, p1);
}

// RVA 0x8A8E0; ?GetClientSid@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetClientSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8A8E0U)));
    return target(self, p0);
}

// RVA 0x8AA10; ?GetClientSid@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetClientSid(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AA10U)));
    return target(self, p0, p1);
}

// RVA 0x8AC04; ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_LookupUser(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AC04U)));
    return target(p0, p1);
}

// RVA 0x8AF04; ?NMP_CreateDisconnectPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateDisconnectPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8AF04U)));
    return target(p0);
}

// RVA 0x8B160; ?NdrpRangeMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B160U)));
    return target(p0, p1, p2);
}

// RVA 0x8B18C; ?CaptureModifiedIdEx@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedIdEx(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B18CU)));
    return target(p0);
}

// RVA 0x8B32C; ?IsSecurityCallbackReqd@RPC_INTERFACE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecurityCallbackReqd(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B32CU)));
    return target(self, p0);
}

// RVA 0x8B374; ?Ndr64GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B374U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x8B510; ?GenerateRandomNumber@@YAJPEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GenerateRandomNumber(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B510U)));
    return target(p0, p1);
}

// RVA 0x8B710; ?GetEndpoint@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B710U)));
    return target(self);
}

// RVA 0x8B710; ?GetEndpointUnsafe@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B710U)));
    return target(self);
}

// RVA 0x8B724; ?NdrpCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B724U)));
    target(p0);
}

// RVA 0x8B760; ?GetSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B760U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x8B8FC; ?RpcpSystemHandleAccessRightsCheck@@YAJKKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpSystemHandleAccessRightsCheck(std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B8FCU)));
    return target(p0, p1, p2);
}

// RVA 0x8B97C; ?AddSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_AddSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8B97CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x8BDA8; ?RpcpGetFileDeviceType@@YAJPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpGetFileDeviceType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BDA8U)));
    return target(p0, p1);
}

// RVA 0x8BE00; ?RpcpNamedPipeHandleDisableImpersonation@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNamedPipeHandleDisableImpersonation(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BE00U)));
    return target(p0);
}

// RVA 0x8BF14; ?Ndr64UserMarshallPointeeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8BF14U)));
    target(p0, p1, p2);
}

// RVA 0x8C0C0; ?COMMON_TowerExplode@@YAJPEAE0KPEAPEAD11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerExplode(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C0C0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x8C5D0; ?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C5D0U)));
    target(self);
}

// RVA 0x8C610; ?NdrpSimpleTypeCharMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeCharMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C610U)));
    target(p0, p1);
}

// RVA 0x8C630; ?Ndr64ContextHandleInitialize@@YAPEAU_NDR_SCONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ContextHandleInitialize(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C630U)));
    return target(p0, p1);
}

// RVA 0x8C6F0; ?Ndr64ConformantStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C6F0U)));
    target(p0, p1, p2);
}

// RVA 0x8C838; ?Remove@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAEAEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_f3478632e4fc2128(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C838U)));
    return target(self, p0);
}

// RVA 0x8C8B0; ?ListFind@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_8e29ca01721fcfa3(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C8B0U)));
    return target(self, p0);
}

// RVA 0x8C8E0; ?Ndr64VaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C8E0U)));
    target(p0, p1);
}

// RVA 0x8C9D0; ?Ndr64ConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8C9D0U)));
    target(p0, p1);
}

// RVA 0x8CB5C; ?DeQue@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVNDR_MINICOMPUTE_QUEUE_ELEMENT@@H@Z; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_DeQue(void* self, std::int32_t p0) {
    using Fn = void* (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CB5CU)));
    return target(self, p0);
}

// RVA 0x8CBE0; ?Ndr64ConformantStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CBE0U)));
    target(p0, p1);
}

// RVA 0x8CD00; ?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CD00U)));
    return target(self);
}

// RVA 0x8CEE0; ?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CEE0U)));
    target(self, p0);
}

// RVA 0x8CFE0; ?MatchInterfaceIdentifier@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_MatchInterfaceIdentifier(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8CFE0U)));
    return target(self, p0);
}

// RVA 0x8D038; ?AlpcVerifyServerSid@LRPC_CASSOCIATION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcVerifyServerSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D038U)));
    return target(self, p0);
}

// RVA 0x8D114; ?IterateAndVerify@LPC_NORMALIZED_SID@@QEAAJPEAV1@PEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_IterateAndVerify(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D114U)));
    return target(self, p0, p1);
}

// RVA 0x8D1E0; ?NdrpConformantArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D1E0U)));
    return target(p0, p1);
}

// RVA 0x8D5F0; ?Ndr64ConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D5F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8D774; ?Ndr64pEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D774U)));
    target(p0);
}

// RVA 0x8D8D0; ?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D8D0U)));
    return target(self);
}

// RVA 0x8D8F0; ?Ndr64TopLevelTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D8F0U)));
    target(p0, p1);
}

// RVA 0x8DA90; ?Ndr64UserMarshalFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshalFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8DA90U)));
    target(p0, p1, p2);
}

// RVA 0x8DE60; ?Ndr64VaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8DE60U)));
    target(p0, p1, p2);
}

// RVA 0x8DFD0; ?DuplicatePrivateString@@YAJPEAUtagEEUString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8DFD0U)));
    return target(p0, p1);
}

// RVA 0x8E040; ?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E040U)));
    return target(self, p0);
}

// RVA 0x8E0D8; ?SetAsyncHandle@CALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E0D8U)));
    return target(self, p0);
}

// RVA 0x8E18C; ?NdrpUnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJ@Z; PDB internal.
inline void global_NdrpUnionFree(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E18CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x8E270; ?GlobalMutexRequest@@YAXXZ; PDB internal.
inline void global_GlobalMutexRequest() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E270U)));
    target();
}

// RVA 0x8E390; ?NdrSupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E390U)));
    target(p0, p1, p2);
}

// RVA 0x8E420; ?GetPresentationContext@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E420U)));
    return target(self);
}

// RVA 0x8E440; ?NdrSupplementUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E440U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x8E5A0; ?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E5A0U)));
    target(self, p0);
}

// RVA 0x8E5A0; ?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E5A0U)));
    target(self, p0);
}

// RVA 0x8E5C0; ?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void LRPC_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E5C0U)));
    target(self, p0);
}

// RVA 0x8E5D0; ?Ndr64UserMarshallBufferSizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallBufferSizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E5D0U)));
    target(p0, p1, p2);
}

// RVA 0x8E6A0; ?SelectTransferSyntax@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@I0PEAH11@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_SelectTransferSyntax(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::uint32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E6A0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x8E800; ?NdrpSimpleTypeEnum16Marshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeEnum16Marshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E800U)));
    target(p0, p1);
}

// RVA 0x8E84C; ?Ndr64UserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E84CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x8E8CC; ?MatchSyntaxIdentifiers@@YAIPEAU_RPC_SYNTAX_IDENTIFIER@@0@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MatchSyntaxIdentifiers(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E8CCU)));
    return target(p0, p1);
}

// RVA 0x8E914; ?ImpersonateClientEx@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientEx(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E914U)));
    return target(self, p0);
}

// RVA 0x8E9D0; ?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8E9D0U)));
    return target(self, p0, p1);
}

// RVA 0x8EC5C; ?Clone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Clone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EC5CU)));
    return target(self, p0);
}

// RVA 0x8ED6C; ?BaseClone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_BaseClone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8ED6CU)));
    return target(self, p0);
}

// RVA 0x8EE28; ?FindOrCreateAssociation@OSF_BINDING_HANDLE@@QEAAPEAVOSF_CASSOCIATION@@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_FindOrCreateAssociation(void* self, void* p0, void* p1, void* p2) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8EE28U)));
    return target(self, p0, p1, p2);
}

// RVA 0x8F358; ?CompareWithDceBinding@OSF_CASSOCIATION@@QEAAHPEAVDCE_BINDING@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CompareWithDceBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F358U)));
    return target(self, p0, p1);
}

// RVA 0x8F3E4; ?IncrementCount@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_IncrementCount(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F3E4U)));
    target(self);
}

// RVA 0x8F420; ?CompareWithoutSecurityOptions@DCE_BINDING@@QEAAHPEAV1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_CompareWithoutSecurityOptions(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F420U)));
    return target(self, p0, p1);
}

// RVA 0x8F510; ?Ndr64TopLevelUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F510U)));
    target(p0, p1, p2);
}

// RVA 0x8F580; ?Ndr64SystemHandleMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F580U)));
    target(p0, p1, p2);
}

// RVA 0x8F670; ?Ndr64SystemHandleUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SystemHandleUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F670U)));
    target(p0, p1, p2, p3);
}

// RVA 0x8F790; ?FromAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_FromAlpcHandleAttribute(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F790U)));
    return target(self, p0, p1, p2);
}

// RVA 0x8F950; ?LrpcServerIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcServerIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F950U)));
    target(p0, p1);
}

// RVA 0x8F970; ?NdrConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8F970U)));
    target(p0, p1, p2);
}

// RVA 0x8FA90; ?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FA90U)));
    return target(self, p0);
}

// RVA 0x8FB60; ?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FB60U)));
    target(self);
}

// RVA 0x8FB90; ?NdrpRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FB90U)));
    target(p0, p1, p2);
}

// RVA 0x8FD64; ?AttemptRetry@LRPC_BIND_CCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AttemptRetry(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FD64U)));
    return target(self, p0);
}

// RVA 0x8FEF0; ?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FEF0U)));
    return target(self, p0);
}

// RVA 0x8FF10; ?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF10U)));
    target(self);
}

// RVA 0x8FF50; ?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8FF50U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x90030; ?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90030U)));
    return target(self);
}

// RVA 0x90090; ?NdrSystemHandleMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90090U)));
    return target(p0, p1, p2);
}

// RVA 0x900B4; ?NdrpSystemHandleMarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EKPEAE@Z; PDB internal.
inline void global_NdrpSystemHandleMarshallCommon(void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x900B4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x90270; ?NdrSystemHandleUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90270U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x902E8; ?NdrpSystemHandleUnmarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEEK@Z; PDB internal.
inline void global_NdrpSystemHandleUnmarshallCommon(void* p0, void* p1, std::uint8_t p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x902E8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x90410; ?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90410U)));
    return target(self, p0, p1);
}

// RVA 0x90580; ?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90580U)));
    return target(self);
}

// RVA 0x9059C; ?NdrCheckAsyncPipeStatus@@YAJPEAXPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrCheckAsyncPipeStatus(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9059CU)));
    return target(p0, p1);
}

// RVA 0x907F0; ?IsSyncCall@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x907F0U)));
    return target(self);
}

// RVA 0x907F0; ?IsSyncCall@OSF_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x907F0U)));
    return target(self);
}

// RVA 0x90810; ?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90810U)));
    target(self, p0);
}

// RVA 0x908A0; ?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x908A0U)));
    target(self, p0);
}

// RVA 0x90B00; ?TCP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90B00U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x90BC8; ?EndpointToPortNumber@@YAJPEAGAEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EndpointToPortNumber(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90BC8U)));
    return target(p0, p1);
}

// RVA 0x90C30; ?TCPOrHTTP_Open@@YAJPEAVWS_CONNECTION@@PEAGGIIIPEAVTCPResolverHint@@HKHP6AJ11K@Z@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCPOrHTTP_Open(void* p0, void* p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, std::int32_t p7, std::uint32_t p8, std::int32_t p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x90C30U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x912B0; ?NextAddress@IP_ADDRESS_RESOLVER@@QEAAJPEAUsockaddr_storage@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t IP_ADDRESS_RESOLVER_NextAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x912B0U)));
    return target(self, p0);
}

// RVA 0x914D0; ?CompRpcpErrorAddRecord@@YAXKKG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x914D0U)));
    target(p0, p1, p2);
}

// RVA 0x91558; ?CompRpcpErrorAddRecord@@YAXKKGPEAG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_2(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91558U)));
    target(p0, p1, p2, p3);
}

// RVA 0x916EC; ?ConvertPublicEEInfoToPrivateEEInfo@@YAJPEAUtagRPC_EXTENDED_ERROR_INFO@@PEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicEEInfoToPrivateEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x916ECU)));
    return target(p0, p1);
}

// RVA 0x917E8; ?ConvertPublicParamToPrivateParam@@YAJPEAUtagRPC_EE_INFO_PARAM@@PEAUtagParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicParamToPrivateParam(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x917E8U)));
    return target(p0, p1);
}

// RVA 0x918D8; ?RpcpGetAndLockEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndLockEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x918D8U)));
    return target();
}

// RVA 0x91900; ?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91900U)));
    target(self, p0);
}

// RVA 0x91920; ?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91920U)));
    target(self, p0);
}

// RVA 0x919D8; ?RpcpShouldFreeHandle@@YAHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpShouldFreeHandle(std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x919D8U)));
    return target(p0, p1);
}

// RVA 0x91A60; ?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91A60U)));
    return target(self, p0, p1);
}

// RVA 0x91B10; ?SafeAllocFreeProc@@YAXPEAX@Z; PE export.
inline void global_SafeAllocFreeProc(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91B10U)));
    target(p0);
}

// RVA 0x91B68; ?AsyncCliCallStartVerify@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStartVerify(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91B68U)));
    return target(p0);
}

// RVA 0x91BB0; ?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BASE_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91BB0U)));
    return target(self);
}

// RVA 0x91BC0; ?NdrpPerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91BC0U)));
    return target();
}

// RVA 0x91BD0; ?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91BD0U)));
    return target(self);
}

// RVA 0x91C3C; ?AlpcGetDirectMessageStatus@LRPC_CASSOCIATION@@QEAAJPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcGetDirectMessageStatus(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91C3CU)));
    return target(self, p0);
}

// RVA 0x91D0C; ?NdrpFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91D0CU)));
    target(p0, p1, p2);
}

// RVA 0x91D70; ?Ndr64EmbeddedUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91D70U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91D90; ?Ndr64TopLevelUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91D90U)));
    target(p0, p1, p2, p3);
}

// RVA 0x91DAC; ?Ndr64UserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64UserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91DACU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x91EB8; ?AlpcFreeSection@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91EB8U)));
    target(self, p0);
}

// RVA 0x91F40; ?Ndr64SystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x91F40U)));
    target(p0, p1, p2);
}

// RVA 0x92060; ?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92060U)));
    return target(self);
}

// RVA 0x921A8; ?Ndr64pCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64pCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x921A8U)));
    target(p0, p1, p2);
}

// RVA 0x92240; ?NdrpRangeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpRangeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92240U)));
    return target(p0, p1);
}

// RVA 0x92324; ?AsyncCliCallStateTransitionCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateTransitionCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92324U)));
    return target(p0);
}

// RVA 0x92360; ?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92360U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x923F0; ?Ndr64SystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x923F0U)));
    target(p0, p1, p2);
}

// RVA 0x923F0; ?NdrSystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x923F0U)));
    target(p0, p1, p2);
}

// RVA 0x92430; ?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92430U)));
    return target(self, p0);
}

// RVA 0x92540; ?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92540U)));
    return target(self, p0, p1);
}

// RVA 0x92578; ?BasePrepareForRetry@LRPC_BASE_BINDING_HANDLE@@QEAAJJPEAVLRPC_BIND_CCALL@@PEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BasePrepareForRetry(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92578U)));
    return target(self, p0, p1, p2);
}

// RVA 0x925E0; ?NdrpCheckMIDLRobust@@YAKPEBU_MIDL_SERVER_INFO_@@KH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpCheckMIDLRobust(const void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(const void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x925E0U)));
    return target(p0, p1, p2);
}

// RVA 0x926E0; ?I_RpcAPCRoutine@@YAXPEAX00@Z; PDB internal.
inline void global_I_RpcAPCRoutine(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x926E0U)));
    target(p0, p1, p2);
}

// RVA 0x927B0; ?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_BROKEN_FLOW_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x927B0U)));
    target(self);
}

// RVA 0x927B0; ?FreeObject@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x927B0U)));
    target(self);
}

// RVA 0x9280C; ?Attach@CHeapAnsi@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapAnsi_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9280CU)));
    return target(self, p0);
}

// RVA 0x92890; ?ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92890U)));
    return target(p0, p1, p2);
}

// RVA 0x928FC; ?MakePartiallyBound@DCE_BINDING@@QEAAXXZ; PDB internal.
inline void DCE_BINDING_MakePartiallyBound(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x928FCU)));
    target(self);
}

// RVA 0x9296C; ?InitializeRpcAllocator@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcAllocator() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9296CU)));
    return target();
}

// RVA 0x92C58; ?RecordDispatchedCall@LRPC_SCAUSAL_FLOW@@QEAAXXZ; PDB internal.
inline void LRPC_SCAUSAL_FLOW_RecordDispatchedCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x92C58U)));
    target(self);
}

// RVA 0x93054; ?CancelAndWaitToDisappear@CLIENT_IO_PROVIDER@@IEAAXPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_CancelAndWaitToDisappear(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93054U)));
    target(self, p0, p1);
}

// RVA 0x930E0; ?IsClientIoInList@CLIENT_IO_PROVIDER@@IEAAHPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_IsClientIoInList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x930E0U)));
    return target(self, p0);
}

// RVA 0x9310C; ?UnregisterWithHandleLastIo@CLIENT_IO_PROVIDER@@QEAAHPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_UnregisterWithHandleLastIo(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9310CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x931EC; ?SignalBrokenFlow@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x931ECU)));
    target(self, p0);
}

// RVA 0x932C0; ?HandleReservedMessageReply@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleReservedMessageReply(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x932C0U)));
    target(self, p0);
}

// RVA 0x9338C; ?SetReservedMessageAvailable@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SetReservedMessageAvailable(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9338CU)));
    target(self);
}

// RVA 0x933C0; ?SendReservedMessage@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SendReservedMessage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x933C0U)));
    target(self);
}

// RVA 0x93A30; ?AckCallsWithPendingBrokenFlowAck@LRPC_CASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@PEAH@Z; PDB internal.
inline void LRPC_CASSOCIATION_AckCallsWithPendingBrokenFlowAck(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93A30U)));
    target(self, p0, p1);
}

// RVA 0x93C30; ?HandleReservedMessageRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReservedMessageRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93C30U)));
    target(self, p0, p1);
}

// RVA 0x93CB0; ?ParseReservedMessage@@YAHPEAXPEAU_PORT_MESSAGE@@PEBU_LRPC_PARSE_RESERVED_MSG_CALLBACK_IF@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseReservedMessage(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93CB0U)));
    return target(p0, p1, p2);
}

// RVA 0x93E00; ?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E00U)));
    return target(self);
}

// RVA 0x93E20; ?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E20U)));
    target(self);
}

// RVA 0x93E40; ?GetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E40U)));
    return target(self);
}

// RVA 0x93E40; ?GetEndpointUnsafe@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E40U)));
    return target(self);
}

// RVA 0x93E50; ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_ce6d86b7f9ff7052(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93E50U)));
    return target(self, p0);
}

// RVA 0x93EB4; ?OsfDeleteIdleConnections@OSF_CCONNECTION@@SAXXZ; PDB internal.
inline void OSF_CCONNECTION_OsfDeleteIdleConnections() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93EB4U)));
    target();
}

// RVA 0x93FBC; ?FindIdleConnection@OSF_CASSOCIATION@@QEAAPEAVOSF_CCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CASSOCIATION_FindIdleConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93FBCU)));
    return target(self);
}

// RVA 0x941D4; ?ShutdownRequested@OSF_CASSOCIATION@@QEAAXJPEAVOSF_CCONNECTION@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ShutdownRequested(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x941D4U)));
    target(self, p0, p1);
}

// RVA 0x94330; ?DereferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DereferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94330U)));
    target(self, p0);
}

// RVA 0x943F0; ?CleanupConnectionList@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_CleanupConnectionList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x943F0U)));
    target(self, p0);
}

// RVA 0x944B0; ?IsIdle@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_IsIdle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x944B0U)));
    return target(self);
}

// RVA 0x944E4; ?DeleteConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_DeleteConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x944E4U)));
    target(self);
}

// RVA 0x94510; ?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94510U)));
    target(self);
}

// RVA 0x946E0; ?NMP_ConnectionQueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x946E0U)));
    return target(p0, p1);
}

// RVA 0x947CC; ?NMP_GetClientProcessBuffer@@YAJPEAXPEAU_FILE_PIPE_CLIENT_PROCESS_BUFFER_V2@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_GetClientProcessBuffer(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x947CCU)));
    return target(p0, p1);
}

// RVA 0x948B0; ?CleanupOrphanedCasaulFlowEntries@LRPC_BINDING_HANDLE@@AEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_CleanupOrphanedCasaulFlowEntries(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x948B0U)));
    target(self);
}

// RVA 0x94998; ?Ndr64UserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94998U)));
    target(p0, p1, p2);
}

// RVA 0x94AB0; ?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94AB0U)));
    target(self, p0, p1);
}

// RVA 0x94AC0; ?ValidatePacketBasic@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacketBasic(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94AC0U)));
    return target(p0, p1);
}

// RVA 0x94B00; ?MinPacketLength@@YAIPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MinPacketLength(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94B00U)));
    return target(p0);
}

// RVA 0x94B5C; ?Ndr64UserMarshallPointeeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXE@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94B5CU)));
    target(p0, p1, p2);
}

// RVA 0x94CE0; ?NdrSystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94CE0U)));
    target(p0, p1, p2);
}

// RVA 0x94D24; ?NdrFreeSystemHandleCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EPEAX@Z; PDB internal.
inline void global_NdrFreeSystemHandleCommon(void* p0, std::uint8_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94D24U)));
    target(p0, p1, p2);
}

// RVA 0x94D80; ?GetCurrentInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94D80U)));
    return target(self);
}

// RVA 0x94D80; ?GetCurrentInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94D80U)));
    return target(self);
}

// RVA 0x94D80; ?GetInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94D80U)));
    return target(self);
}

// RVA 0x94D80; ?GetInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94D80U)));
    return target(self);
}

// RVA 0x94DE0; ?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_FAST_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94DE0U)));
    target(self, p0);
}

// RVA 0x94E68; ?UTIL_ReadFile@@YAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_ReadFile(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94E68U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x94F20; ?Ndr64ContextHandleSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94F20U)));
    target(p0, p1, p2);
}

// RVA 0x94F70; ?Ndr64ConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x94F70U)));
    target(p0, p1, p2, p3);
}

// RVA 0x95070; ?AddEndpoint@DCE_BINDING@@QEAAXPEAG@Z; PDB internal.
inline void DCE_BINDING_AddEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95070U)));
    target(self, p0);
}

// RVA 0x950B0; ?LrpcBaseProviderComplete@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBaseProviderComplete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x950B0U)));
    target(p0);
}

// RVA 0x95110; ?LrpcCAssociationConnectIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcCAssociationConnectIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95110U)));
    target(p0, p1);
}

// RVA 0x95130; ?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSend(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95130U)));
    return target(self, p0, p1);
}

// RVA 0x95260; ?Ndr64pDcomClientExceptionHandling@@YAXPEAU_MIDL_STUB_MESSAGE@@KJPEAT_CLIENT_CALL_RETURN@@@Z; PDB internal.
inline void global_Ndr64pDcomClientExceptionHandling(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95260U)));
    target(p0, p1, p2, p3);
}

// RVA 0x95410; ?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95410U)));
    target(self);
}

// RVA 0x95738; ?RpcpErrorAddRecord@@YAXKJGKFKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_7(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95738U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x957D0; ?BindingHandleIsDestroyed@CCALL@@UEAAXXZ; PE export.
inline void CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PE export.
inline void NDR_PIPE_HELPER32_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?CheckCompletionListUsage@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?CleanupIdleSContexts@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?CleanupSparsePipes@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?CompleteConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER64_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0, p1);
}

// RVA 0x957D0; ?CopyBindingHandleWithoutFailurePath@LRPC_BASE_BINDING_HANDLE@@UEAAXPEAV1@@Z; PE export.
inline void LRPC_BASE_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?DoNothing@BASE_ASYNC_OBJECT@@UEAAXXZ; PE export.
inline void BASE_ASYNC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?DoNothing@GENERIC_OBJECT@@UEAAXXZ; PE export.
inline void GENERIC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?EncourageCallCleanup@RPC_ADDRESS@@UEAAXPEAVRPC_INTERFACE@@@Z; PE export.
inline void RPC_ADDRESS_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_499222f9cfd4d9a1(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1);
}

// RVA 0x957D0; ?Free@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_6d32c59b5c8552f2(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1);
}

// RVA 0x957D0; ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ce4de7d63e742dee(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1);
}

// RVA 0x957D0; ?Free@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_62b0d623fce98144(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1);
}

// RVA 0x957D0; ?FreeAPCInfo@CALL@@UEAAXPEAURPC_APC_INFO@@@Z; PE export.
inline void CALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?FreeBuffer@BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_FAST_BIND_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?FreePipeBuffer@MESSAGE_OBJECT@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void MESSAGE_OBJECT_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?GlobalMutexVerifyOwned@@YAXXZ; PE export.
inline void global_GlobalMutexVerifyOwned() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target();
}

// RVA 0x957D0; ?LockUnlockMachineAccountProvider@@YAXHPEAX@Z; PE export.
inline void global_LockUnlockMachineAccountProvider(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1);
}

// RVA 0x957D0; ?MarshallChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER32_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0, p1);
}

// RVA 0x957D0; ?Ndr64NoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64NoopComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x957D0; ?Ndr64VaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64VaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x957D0; ?Ndr64pNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2);
}

// RVA 0x957D0; ?Ndr64pRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2);
}

// RVA 0x957D0; ?NdrNoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrNoopComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2);
}

// RVA 0x957D0; ?NdrVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2);
}

// RVA 0x957D0; ?NdrpNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2);
}

// RVA 0x957D0; ?NdrpRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1, p2);
}

// RVA 0x957D0; ?NdrpSimpleTypeIgnoreMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PE export.
inline void global_NdrpSimpleTypeIgnoreMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0, p1);
}

// RVA 0x957D0; ?NullAddressChangeFn@@YAXPEAX@Z; PE export.
inline void global_NullAddressChangeFn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0);
}

// RVA 0x957D0; ?PnpNotify@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?PostDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?PreDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?PrepareConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?ProcessEvent@CALL@@UEAAXXZ; PE export.
inline void CALL_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?ProcessResponse@CALL@@UEAAXH@Z; PE export.
inline void CALL_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?ProcessSendComplete@REFERENCED_OBJECT@@UEAAXJPEAE@Z; PE export.
inline void REFERENCED_OBJECT_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0, p1);
}

// RVA 0x957D0; ?ReleaseAuditCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?ReleaseCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self, p0);
}

// RVA 0x957D0; ?TransportProtocol__AssertProtocolListIntegrity@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PE export.
inline void global_TransportProtocol__AssertProtocolListIntegrity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(p0);
}

// RVA 0x957D0; ?Unbind@BINDING_HANDLE@@UEAAXXZ; PE export.
inline void BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?UnregisterCallForCancels@LRPC_BASE_CCALL@@UEAAXXZ; PE export.
inline void LRPC_BASE_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957D0; ?WaitForCalls@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957D0U)));
    target(self);
}

// RVA 0x957E0; ?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x957E0U)));
    return target(self, p0);
}

// RVA 0x95870; ?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95870U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x95A08; ?ActuallySetupAddress@LRPC_ADDRESS@@AEAAJPEAGPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ActuallySetupAddress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95A08U)));
    return target(self, p0, p1);
}

// RVA 0x95C8C; ?Next@SIMPLE_DICT2@@QEAAPEAXAEAIH@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Next(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95C8CU)));
    return target(self, p0, p1);
}

// RVA 0x95CE0; ?Ndr64ContextHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95CE0U)));
    target(p0, p1);
}

// RVA 0x95D60; ?FreeObject@OSF_SCONNECTION@@UEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95D60U)));
    target(self);
}

// RVA 0x95DB4; ?RemoveConnection@OSF_ASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_ASSOCIATION_RemoveConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95DB4U)));
    target(self);
}

// RVA 0x95E4C; ?RemoveConnectionUnsafe@OSF_ASSOCIATION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ASSOCIATION_RemoveConnectionUnsafe(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95E4CU)));
    return target(self);
}

// RVA 0x95E9C; ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_c934374ccab1d2ba(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95E9CU)));
    return target(self);
}

// RVA 0x95ED0; ?CreateOsfBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateOsfBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x95ED0U)));
    return target(p0, p1, p2);
}

// RVA 0x96140; ?AddAssociation@OSF_ADDRESS@@QEAAHPEAVOSF_ASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_AddAssociation(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96140U)));
    return target(self, p0);
}

// RVA 0x96200; ?ReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAV1@@Z@Z; PDB internal.
inline void LRPC_CLIENT_IO_ReinitAsync(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96200U)));
    target(self, p0);
}

// RVA 0x96240; ?TestCancel@LRPC_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96240U)));
    return target(self);
}

// RVA 0x96254; ?LrpcMapRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcMapRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96254U)));
    return target(p0);
}

// RVA 0x964EC; ?UuidGetValues@@YAJPEAU_UUID_CACHED_VALUES_STRUCT@@PECE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UuidGetValues(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x964ECU)));
    return target(p0, p1);
}

// RVA 0x967A0; ?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x967A0U)));
    return target(self, p0);
}

// RVA 0x967A0; ?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x967A0U)));
    return target(self, p0);
}

// RVA 0x967A0; ?IsServerLocal@LRPC_BASE_BINDING_HANDLE@@MEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x967A0U)));
    return target(self, p0);
}

// RVA 0x967B0; ?SwitchToTree@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_76ca0977688f4ef9(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x967B0U)));
    target(self);
}

// RVA 0x968C0; ?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x968C0U)));
    target(self);
}

// RVA 0x969F0; ?GetCallBatchesPerUnitOfTime@LRPC_ADDRESS@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_ADDRESS_GetCallBatchesPerUnitOfTime(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x969F0U)));
    return target(self);
}

// RVA 0x96B4C; ?VerifyOrUnseal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@HHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyOrUnseal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96B4CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x96ED0; ?ThreadPoolInvokeCallback@LRPC_CLIENT_IO@@SAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void LRPC_CLIENT_IO_ThreadPoolInvokeCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96ED0U)));
    target(p0, p1);
}

// RVA 0x96F00; ?CallBound@LRPC_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96F00U)));
    return target(self, p0);
}

// RVA 0x96F7C; ?NdrCleanupAllSystemHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrCleanupAllSystemHandles(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96F7CU)));
    target(p0);
}

// RVA 0x96FB8; ?IsRetryErrorCode@LRPC_BASE_RETRY_THUNK@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_RETRY_THUNK_IsRetryErrorCode(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96FB8U)));
    return target(self, p0);
}

// RVA 0x96FF0; ?Ndr64NonConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x96FF0U)));
    target(p0, p1);
}

// RVA 0x970B4; ?ReadPolicySettings@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPolicySettings() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x970B4U)));
    return target();
}

// RVA 0x97670; ?CredentialsMatch@CLIENT_AUTH_INFO@@QEBAHPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CredentialsMatch(const void* self, void* p0) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97670U)));
    return target(self, p0);
}

// RVA 0x9769C; ?SetCommonFaultFields@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetCommonFaultFields(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9769CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x976E0; ?NMP_ConnectionImpersonateClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionImpersonateClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x976E0U)));
    return target(p0);
}

// RVA 0x97830; ?InitializeDefaultSecurityDescriptor@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeDefaultSecurityDescriptor() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97830U)));
    return target();
}

// RVA 0x97990; ?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_BASE_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97990U)));
    return target(self);
}

// RVA 0x979A0; ?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x979A0U)));
    return target(self, p0);
}

// RVA 0x97AD0; ?Ndr64ContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97AD0U)));
    target(p0, p1, p2);
}

// RVA 0x97BC0; ?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97BC0U)));
    return target(self);
}

// RVA 0x97CB0; ?InquireProcNum@LRPC_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97CB0U)));
    return target(self);
}

// RVA 0x97CC0; ?CheckOsfBindingForDestruction@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckOsfBindingForDestruction(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97CC0U)));
    return target(p0, p1);
}

// RVA 0x97D10; ?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D10U)));
    target(self, p0);
}

// RVA 0x97D30; ?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_ADDRESS_TransSecondarySize(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D30U)));
    return target(self);
}

// RVA 0x97D50; ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f6a27e623d3d3b40(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D50U)));
    return target(p0, p1);
}

// RVA 0x97D50; ?Allocate@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_4e3a749fbfcb3e9b(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D50U)));
    return target(p0, p1);
}

// RVA 0x97D50; ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_0ed4a4229381f5c7(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D50U)));
    return target(p0, p1);
}

// RVA 0x97D50; ?Allocate@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_f070c8eeea27e795(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D50U)));
    return target(p0, p1);
}

// RVA 0x97D64; ?SwitchToTree@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_86cde7e7414cb9af(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97D64U)));
    target(self);
}

// RVA 0x97EE0; ?NdrComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x97EE0U)));
    target(p0, p1, p2);
}

// RVA 0x98000; ?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98000U)));
    return target(self);
}

// RVA 0x98030; ?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98030U)));
    return target(self);
}

// RVA 0x98060; ?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98060U)));
    return target(self);
}

// RVA 0x98088; ?GetDceBinding@OSF_BINDING_HANDLE@@AEAAPEAVDCE_BINDING@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98088U)));
    return target(self);
}

// RVA 0x980AC; ?TransQueryClientProcess@OSF_SCONNECTION@@QEAAHPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientProcess(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x980ACU)));
    return target(self, p0);
}

// RVA 0x980FC; ?ReleasePartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x980FCU)));
    target(self);
}

// RVA 0x98160; ?NMP_ConnectionRevertToSelf@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionRevertToSelf(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98160U)));
    return target(p0);
}

// RVA 0x981F0; ?CO_Recv@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Recv(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x981F0U)));
    return target(p0);
}

// RVA 0x98230; ?GetAssociationID@LRPC_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98230U)));
    return target(self);
}

// RVA 0x98244; ?NotifyConnectionBindCompleted@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionBindCompleted(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98244U)));
    target(self);
}

// RVA 0x982DC; ?GetBasicSystemInfo@@YAHPEAUtagBasicSystemInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetBasicSystemInfo(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x982DCU)));
    return target(p0);
}

// RVA 0x983C0; ?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void SVR_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x983C0U)));
    target(self);
}

// RVA 0x98410; ?RpcpStrictAlpcToRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpStrictAlpcToRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98410U)));
    return target(p0);
}

// RVA 0x98464; ?Insert@BITSET@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BITSET_Insert(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98464U)));
    return target(self, p0);
}

// RVA 0x98544; ?EnableGCOnCounter@@YAJKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableGCOnCounter(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98544U)));
    return target(p0, p1);
}

// RVA 0x98580; ?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98580U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x98600; ?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98600U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x98620; ?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98620U)));
    target(self);
}

// RVA 0x98640; ?NMP_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98640U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x986B4; ?NdrpCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x986B4U)));
    target(p0, p1, p2);
}

// RVA 0x987F4; ?Cleanup@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x987F4U)));
    target(self);
}

// RVA 0x989B0; ?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x989B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x989D0; ?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x989D0U)));
    target(self, p0, p1);
}

// RVA 0x989E0; ?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x989E0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x989E0; ?Receive@WS_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x989E0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x989E0; ?WS_CONNECTION__Receive@@YAJPEAVWS_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Receive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x989E0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x98A10; ?Cancel@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0);
}

// RVA 0x98A10; ?CancelAsyncCall@CALL@@UEAAJH@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0);
}

// RVA 0x98A10; ?CleanupSystemHandles@CALL@@UEAAHK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0);
}

// RVA 0x98A10; ?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetBindingOptions@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetBindingOptions@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetCallStatus@LRPC_SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetDefaultEffectiveOnly@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetEndpointUnsafe@SVR_BINDING_HANDLE@@UEAAPEAGXZ; PE export.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetNetworkAddress@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetNetworkAddress@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?GetProtSeq@SVR_BINDING_HANDLE@@UEAAKXZ; PE export.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?HandleCallbackSequence@LRPC_BASE_CCALL@@MEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0);
}

// RVA 0x98A10; ?HandlePipeAckBuffer@LRPC_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0);
}

// RVA 0x98A10; ?IsCallbackDataPresent@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?IsClientReceiver@LRPC_PIPE_RECEIVER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?IsClientSender@LRPC_SERVER_PIPE_SENDER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?IsFastBindingHandle@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?IsSystemHandleSet@CALL@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t CALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?PrepareBindingHandle@SVR_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PE export.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0, p1);
}

// RVA 0x98A10; ?PrepareCallForCaching@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?RestoreKeepAlivesIfNecessary@BASE_CONNECTION@@UEAAJPEAXH@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0, p1);
}

// RVA 0x98A10; ?TestCancel@CALL@@UEAAIXZ; PE export.
[[nodiscard]] inline std::uint32_t CALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self);
}

// RVA 0x98A10; ?TurnOnKeepAlivesTemp@BASE_CONNECTION@@UEAAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A10U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x98A80; ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_5e43a2661d3569aa(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98A80U)));
    target(self);
}

// RVA 0x98B90; ?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98B90U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x98C60; ?SwapTokenIfNecessary@@YAHPEAVOSF_BINDING_HANDLE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenIfNecessary(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98C60U)));
    return target(p0, p1);
}

// RVA 0x98CA0; ?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98CA0U)));
    target(self, p0);
}

// RVA 0x98CE0; ?IsIoStarting@BASE_CONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_IsIoStarting(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98CE0U)));
    return target(self);
}

// RVA 0x98D10; ?NdrpFreeMemoryList@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeMemoryList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98D10U)));
    target(p0);
}

// RVA 0x98E74; ?RpcpApplyIFEOConfigurations@@YAXXZ; PDB internal.
inline void global_RpcpApplyIFEOConfigurations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98E74U)));
    target();
}

// RVA 0x98ED4; ?HandleConnectionClose@LRPC_CASSOCIATION@@AEAAXKH@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleConnectionClose(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98ED4U)));
    target(self, p0, p1);
}

// RVA 0x98F98; ?AddPContext@OSF_CCONNECTION@@QEAAHPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddPContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98F98U)));
    return target(self, p0);
}

// RVA 0x98FE0; ?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98FE0U)));
    target(self, p0);
}

// RVA 0x9900C; ?FreeSCall@OSF_SCONNECTION@@QEAAXPEAVOSF_SCALL@@H@Z; PDB internal.
inline void OSF_SCONNECTION_FreeSCall(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9900CU)));
    target(self, p0, p1);
}

// RVA 0x99154; ?IsRpcProtocolSequenceSupported@@YAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsRpcProtocolSequenceSupported(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99154U)));
    return target(p0);
}

// RVA 0x9928C; ?RpcConfigInquireProtocolSequences@@YAJPEAPEAU_RPC_PROTSEQ_VECTORW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcConfigInquireProtocolSequences(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9928CU)));
    return target(p0);
}

// RVA 0x9946C; ?HandlePipeAck@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandlePipeAck(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9946CU)));
    target(self, p0, p1, p2);
}

// RVA 0x99524; ?HandlePipeAckOrPull@LRPC_SASSOCIATION@@QEAAJPEAPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99524U)));
    return target(self, p0);
}

// RVA 0x99644; ?HandleCommonFailure@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCommonFailure(void* self, std::int32_t p0, void* p1, void* p2, std::int32_t p3, std::int32_t p4, std::int32_t p5) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99644U)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x996B0; ?HandleFailureNoAssociation@LRPC_ADDRESS@@QEAAXJPEAU_PORT_MESSAGE@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleFailureNoAssociation(void* self, std::int32_t p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x996B0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x99780; ?NdrConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99780U)));
    target(p0, p1, p2);
}

// RVA 0x998E0; ?NdrOiMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrOiMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x998E0U)));
    return target(p0, p1, p2);
}

// RVA 0x99A30; ?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99A30U)));
    target(self, p0);
}

// RVA 0x99A40; ?CheckLrpcBindingAndUseNDR20@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBindingAndUseNDR20(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99A40U)));
    return target(p0, p1);
}

// RVA 0x99B04; ?TransferDefaultSecurityContextToCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransferDefaultSecurityContextToCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B04U)));
    target(self, p0);
}

// RVA 0x99B4C; ?AlpcCreateReservedMessage@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcCreateReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99B4CU)));
    return target(self);
}

// RVA 0x99CB0; ?FreeObject@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99CB0U)));
    target(self);
}

// RVA 0x99CE8; ?Free@BCache2@@QEAAXPEAX@Z; PDB internal.
inline void BCache2_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99CE8U)));
    target(self, p0);
}

// RVA 0x99DD0; ?GetRpcIdleTimerWindow@@YAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetRpcIdleTimerWindow() {
    using Fn = std::uint32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99DD0U)));
    return target();
}

// RVA 0x99E40; ?CompleteListen@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99E40U)));
    return target(self);
}

// RVA 0x99F10; ?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x99F10U)));
    target(self);
}

// RVA 0x9A060; ?CancelCallIfThere@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_CancelCallIfThere(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A060U)));
    target(self, p0);
}

// RVA 0x9A0F8; ?TakeOffQueue@QUEUE@@QEAAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline void* QUEUE_TakeOffQueue(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A0F8U)));
    return target(self, p0);
}

// RVA 0x9A1AC; ?AlpcFreeView@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A1ACU)));
    target(self, p0);
}

// RVA 0x9A200; ?ReceiveReply@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReceiveReply(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A200U)));
    return target(self, p0, p1);
}

// RVA 0x9A4B0; ?TransReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReceive(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A4B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9A56C; ?SignalSync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalSync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A56CU)));
    target(self, p0);
}

// RVA 0x9A5C0; ?I_RpcInitNdrImports@@YAXPEAPEBU_NDR_CALLBACK_ROUTINES_TABLE@@@Z; PE export.
inline void global_I_RpcInitNdrImports(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A5C0U)));
    target(p0);
}

// RVA 0x9A610; ?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A610U)));
    return target(self);
}

// RVA 0x9A640; ?CompareSPNAndSID@CLIENT_AUTH_INFO@@QEBAJPEBU1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CompareSPNAndSID(const void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A640U)));
    return target(self, p0, p1);
}

// RVA 0x9A780; ?CO_Send@@YAJPEAXIPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Send(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A780U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9A8C0; ?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A8C0U)));
    return target(self, p0);
}

// RVA 0x9A9A8; ?RetryCall@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_RetryCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9A9A8U)));
    return target(self);
}

// RVA 0x9AAA0; ?Ndr64EmbeddedUserMarshallBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshallBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AAA0U)));
    target(p0, p1, p2);
}

// RVA 0x9AAB0; ?Ndr64NonConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64NonConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AAB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x9AB20; ?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncSend(void* self, void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AB20U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9ACB8; ?GetListOfAvaialbleBindings@OSF_CCALL@@QEAAPEAVOSF_BINDING@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetListOfAvaialbleBindings(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ACB8U)));
    return target(self, p0);
}

// RVA 0x9ACE0; ?RpcpInterfaceGroupIdleTimerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_RpcpInterfaceGroupIdleTimerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ACE0U)));
    target(p0, p1, p2);
}

// RVA 0x9AD2C; ?BeginActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_BeginActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AD2CU)));
    target(self);
}

// RVA 0x9ADDC; ?PostIdleChangeNotification@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PostIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ADDCU)));
    target(self);
}

// RVA 0x9AE1C; ?HandleReply@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AE1CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9AEB0; ?HandleCallbackReply@LRPC_SCALL@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SCALL_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AEB0U)));
    target(self, p0, p1, p2);
}

// RVA 0x9AF0C; ?ValidateCallbackReply@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@PEAPEAVCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackReply(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9AF0CU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x9B088; ?FreePeerResponseIfNecessary@LRPC_CALLBACK@@QEAAXXZ; PDB internal.
inline void LRPC_CALLBACK_FreePeerResponseIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B088U)));
    target(self);
}

// RVA 0x9B0D0; ?FatalLookupErrorEncountered@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_FatalLookupErrorEncountered(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B0D0U)));
    return target(self);
}

// RVA 0x9B2A0; ?HandleCallbackRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCallbackRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B2A0U)));
    target(self, p0, p1, p2);
}

// RVA 0x9B32C; ?HandleCallbackRequest@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B32CU)));
    target(self, p0, p1);
}

// RVA 0x9B43C; ?ValidateCallbackRequest@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@HPEAPEAU_LRPC_RESPONSE_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackRequest(void* p0, void* p1, void* p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B43CU)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9B58C; ?HandleCallbackRequest@LRPC_CALLBACK@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B58CU)));
    target(self, p0, p1, p2);
}

// RVA 0x9B600; ?FreeEmergencyOrNormalMessageWithCompletionList@@YAXPEAVLRPC_ADDRESS@@PEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessageWithCompletionList(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B600U)));
    target(p0, p1);
}

// RVA 0x9B630; ?IsSecure@RPC_INTERFACE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecure(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B630U)));
    return target(self);
}

// RVA 0x9B668; ?TransQueryClientNetworkAddress@OSF_SCONNECTION@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientNetworkAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B668U)));
    return target(self, p0);
}

// RVA 0x9B690; ?GetRpcVerifierSettings@@YAPEAU_tRpcVerifierSettings@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetRpcVerifierSettings() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B690U)));
    return target();
}

// RVA 0x9B6A0; ?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B6A0U)));
    return target(self);
}

// RVA 0x9B6D8; ?FindInterfaceManager@RPC_INTERFACE@@QEAAPEAVRPC_INTERFACE_MANAGER@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_FindInterfaceManager(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B6D8U)));
    return target(self, p0);
}

// RVA 0x9B720; ?I_RpcMgmtQueryDedicatedThreadPool@@YAEXZ; PE export.
[[nodiscard]] inline std::uint8_t global_I_RpcMgmtQueryDedicatedThreadPool() {
    using Fn = std::uint8_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B720U)));
    return target();
}

// RVA 0x9B7E8; ?RemoveAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@HPEAV2@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_RemoveAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B7E8U)));
    return target(self, p0, p1);
}

// RVA 0x9B850; ?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B850U)));
    return target(self, p0, p1);
}

// RVA 0x9B9BC; ?GetCoalescedBuffer@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetCoalescedBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B9BCU)));
    return target(self, p0);
}

// RVA 0x9BBF0; ?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BBF0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9BBF0; ?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BBF0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9BBF0; ?WS_CONNECTION__Send@@YAJPEAVWS_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Send(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BBF0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9BC20; ?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BC20U)));
    return target(self, p0);
}

// RVA 0x9BC40; ?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BC40U)));
    return target(self, p0);
}

// RVA 0x9BC90; ?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void OSF_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BC90U)));
    target(self, p0);
}

// RVA 0x9BCA8; ?CompletionListNeedsActivating@LRPC_ADDRESS@@QEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompletionListNeedsActivating(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BCA8U)));
    target(self);
}

// RVA 0x9BF08; ?AddAddressToLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_AddAddressToLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BF08U)));
    target(self);
}

// RVA 0x9BF7C; ?FindAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@KPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_FindAssociation(void* self, std::uint32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9BF7CU)));
    return target(self, p0, p1);
}

// RVA 0x9C044; ?IsMyAssocGroupId@OSF_ASSOCIATION@@QEAAHKPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ASSOCIATION_IsMyAssocGroupId(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C044U)));
    return target(self, p0, p1);
}

// RVA 0x9C120; ?ServerListen@RPC_SERVER@@QEAAJIII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ServerListen(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C120U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9C280; ?Ndr64EmbeddedUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C280U)));
    target(p0, p1);
}

// RVA 0x9C2D8; ?WS_TurnOnOffKeepAlivesWorker@@YAJPEAXHHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_TurnOnOffKeepAlivesWorker(void* p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C2D8U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x9C460; ?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C460U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9C638; ?IsSupportedHttpTransAuthInfo@CLIENT_AUTH_INFO@@QEBAHPEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsSupportedHttpTransAuthInfo(const void* self, const void* p0) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C638U)));
    return target(self, p0);
}

// RVA 0x9C6A0; ?TransConnectionAllocatePacket@@YAPEAEPEAXI@Z; PE export.
[[nodiscard]] inline void* global_TransConnectionAllocatePacket(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C6A0U)));
    return target(p0, p1);
}

// RVA 0x9C730; ?PerformIdleChangeNotification@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PerformIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C730U)));
    target(self);
}

// RVA 0x9C800; ?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C800U)));
    return target(self);
}

// RVA 0x9C810; ?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C810U)));
    target(self, p0);
}

// RVA 0x9C900; ?NdrContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C900U)));
    target(p0, p1, p2);
}

// RVA 0x9C9F0; ?Ndr64EmbeddedUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9C9F0U)));
    target(p0, p1, p2);
}

// RVA 0x9CA00; ?HandleCallbackReply@LRPC_CALLBACK@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CA00U)));
    target(self, p0, p1, p2);
}

// RVA 0x9CBA0; ?RemoveAddressFromLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RemoveAddressFromLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CBA0U)));
    target(self);
}

// RVA 0x9CC20; ?GetDefaultEffectiveOnly@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC20U)));
    return target(self);
}

// RVA 0x9CC20; ?IsClientReceiver@LRPC_CLIENT_PIPE_RECEIVER@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CLIENT_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC20U)));
    return target(self);
}

// RVA 0x9CC20; ?IsClientSender@LRPC_PIPE_SENDER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC20U)));
    return target(self);
}

// RVA 0x9CC20; ?IsFastBindingHandle@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC20U)));
    return target(self);
}

// RVA 0x9CC20; ?IsSyncCall@MESSAGE_OBJECT@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC20U)));
    return target(self);
}

// RVA 0x9CC40; ?SaveHeader@@YAHPEAPEAXPEAKPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SaveHeader(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CC40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x9CCD0; ?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z; PE export.
inline void OSF_SCALL_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CCD0U)));
    target(self, p0);
}

// RVA 0x9CCD0; ?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z; PE export.
inline void OSF_SCONNECTION_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CCD0U)));
    target(self, p0);
}

// RVA 0x9CCE0; ?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CCE0U)));
    return target(self, p0);
}

// RVA 0x9CDA0; ?GlobalMutexClear@@YAXXZ; PDB internal.
inline void global_GlobalMutexClear() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CDA0U)));
    target();
}

// RVA 0x9CDBC; ?EnableLrpcSecurityCacheCleanup@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableLrpcSecurityCacheCleanup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CDBCU)));
    return target();
}

// RVA 0x9CE10; ?Ndr64SystemHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CE10U)));
    target(p0, p1);
}

// RVA 0x9CF10; ?LrpcEpResolveCompleteRoutine@@YAXPEAVEP_LOOKUP@@@Z; PDB internal.
inline void global_LrpcEpResolveCompleteRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CF10U)));
    target(p0);
}

// RVA 0x9CF28; ?FindSecurityContext@OSF_SCONNECTION@@QEAAPEAVSSECURITY_CONTEXT@@KKK@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindSecurityContext(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void* (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CF28U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9CFF8; ?Server2003NegotiateDisable@@YAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Server2003NegotiateDisable(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9CFF8U)));
    return target(p0);
}

// RVA 0x9D0B8; ?HandleRumpMessage@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D0B8U)));
    target(self, p0);
}

// RVA 0x9D240; ?RpcpSignalEventRundownRoutine@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSignalEventRundownRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D240U)));
    target(p0);
}

// RVA 0x9D560; ?InitializeThirdLeg@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@KPEAU_SecBufferDesc@@1@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeThirdLeg(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D560U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x9D91C; ?SetMaximumLengths@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SetMaximumLengths(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D91CU)));
    return target(self);
}

// RVA 0x9DA68; ?FreeCell@CellHeap@@QEAAXPEAXPEAH@Z; PDB internal.
inline void CellHeap_FreeCell(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DA68U)));
    target(self, p0, p1);
}

// RVA 0x9DCD0; ?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DCD0U)));
    return target(self, p0);
}

// RVA 0x9DEE0; ?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void LRPC_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DEE0U)));
    target(self, p0, p1);
}

// RVA 0x9DF78; ?GetStatusForTimeout@OSF_CCALL@@AEAAJPEAVOSF_BINDING_HANDLE@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetStatusForTimeout(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DF78U)));
    return target(self, p0, p1, p2);
}

// RVA 0x9DFF0; ?HVSOCKET_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DFF0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x9E178; ?HVSOCKET_ResolveVmId@@YAJPEAGPEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveVmId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E178U)));
    return target(p0, p1);
}

// RVA 0x9E260; ?COMMON_TowerConstruct@@YAJPEAD00PEAGPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerConstruct(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E260U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x9E538; ?MapProtseq@@YAHPEBD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq_2(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E538U)));
    return target(p0);
}

// RVA 0x9E600; ?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E600U)));
    return target(self, p0);
}

// RVA 0x9E640; ?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E640U)));
    return target(self, p0, p1);
}

// RVA 0x9E744; ?SetFlagInterlockedOnce@CompositeFlags@@QEAAHI@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedOnce(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E744U)));
    return target(self, p0);
}

// RVA 0x9E820; ?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E820U)));
    return target(self);
}

// RVA 0x9E8B0; ?OsfMapRpcProtocolSequence@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_OsfMapRpcProtocolSequence(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E8B0U)));
    return target(p0, p1);
}

// RVA 0x9EBDC; ?HandleAckOrNackCallback@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleAckOrNackCallback(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EBDCU)));
    target(self, p0, p1);
}

// RVA 0x9EC3C; ?HandleAckOrNackCallback@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EC3CU)));
    target(self, p0);
}

// RVA 0x9ED08; ?HandleAckOrNackCallback@LRPC_SCALL@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9ED08U)));
    target(self, p0);
}

// RVA 0x9EE30; ?TransQueryServerIpAddress@OSF_CCONNECTION@@AEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransQueryServerIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EE30U)));
    target(self, p0);
}

// RVA 0x9EF80; ?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EF80U)));
    return target(self, p0);
}

// RVA 0x9EF80; ?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EF80U)));
    return target(self, p0);
}

// RVA 0x9EFC0; ?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9EFC0U)));
    target(self, p0);
}

// RVA 0x9F040; ?IsSecureClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsSecureClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F040U)));
    return target(p0);
}

// RVA 0x9F0D8; ?TransSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSend(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F0D8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x9F2B8; ?RpcpCopyUuidVector@@YAJPEAPEAU_UUID_VECTOR@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyUuidVector(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F2B8U)));
    return target(p0, p1);
}

// RVA 0x9F370; ?GetMachineAccountSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetMachineAccountSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F370U)));
    return target(p0);
}

// RVA 0x9FA70; ?SANSend@SAN_CONNECTION@@QEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANSend(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FA70U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x9FAE0; ?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FAE0U)));
    return target(self, p0);
}

// RVA 0x9FB50; ?WS_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9FB50U)));
    return target(p0, p1);
}

// RVA 0xA0010; ?WS_SetSocketSendBuffersize@@YAJPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SetSocketSendBuffersize(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0010U)));
    return target(p0, p1);
}

// RVA 0xA01D0; ?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA01D0U)));
    target(self, p0);
}

// RVA 0xA0210; ?Abort@NMP_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0210U)));
    return target(self);
}

// RVA 0xA0210; ?NMP_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0210U)));
    return target(p0);
}

// RVA 0xA0210; ?NMP_CONNECTION__Abort@@YAJPEAVNMP_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0210U)));
    return target(p0);
}

// RVA 0xA0220; ?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0220U)));
    target(self, p0);
}

// RVA 0xA041C; ?FreeSecurityQOSThunk@@YAXPEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
inline void global_FreeSecurityQOSThunk(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA041CU)));
    target(p0);
}

// RVA 0xA04A0; ?TCP_QueryLocalAddress@@YAJPEAX0PEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryLocalAddress(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA04A0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA0508; ?MapStatusCode@@YAJJQEBJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapStatusCode(std::int32_t p0, const void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, const void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0508U)));
    return target(p0, p1, p2);
}

// RVA 0xA0640; ?LrpcServerHandleDeleteFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_DELETE_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleDeleteFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0640U)));
    target(p0, p1, p2);
}

// RVA 0xA0658; ?GetProtocolSequence@OSF_BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0658U)));
    return target(self);
}

// RVA 0xA0680; ?Ndr64XmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0680U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA07C0; ?NdrUDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrUDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA07C0U)));
    target(p0, p1, p2);
}

// RVA 0xA0820; ?RpcpClearThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpClearThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0820U)));
    target();
}

// RVA 0xA08E0; ?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA08E0U)));
    return target(self);
}

// RVA 0xA0900; ?RpcpSetThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpSetThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0900U)));
    target();
}

// RVA 0xA09C4; ?AddObjectToList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA09C4U)));
    target(self, p0);
}

// RVA 0xA0A30; ?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0A30U)));
    return target(self);
}

// RVA 0xA0A60; ?InternalAllocate@NONOICF_POINTER_QUEUE_STATE@@AEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_InternalAllocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0A60U)));
    return target(self);
}

// RVA 0xA0B50; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B50U)));
    return target(self, p0);
}

// RVA 0xA0B50; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B50U)));
    return target(self, p0);
}

// RVA 0xA0B50; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B50U)));
    return target(self, p0);
}

// RVA 0xA0B60; ?GetNextNormalizedSid@@YAHPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetNextNormalizedSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0B60U)));
    return target(p0, p1);
}

// RVA 0xA0BB0; ?NdrUDTSimpleTypeMarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0BB0U)));
    return target(p0, p1, p2);
}

// RVA 0xA0CD0; ?WS_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0CD0U)));
    return target(p0, p1);
}

// RVA 0xA0D4C; ?GetEntryPoint@DLL@@QEAAPEAXPEAD@Z; PDB internal.
[[nodiscard]] inline void* DLL_GetEntryPoint(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0D4CU)));
    return target(self, p0);
}

// RVA 0xA0D70; ?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0D70U)));
    return target(self, p0, p1);
}

// RVA 0xA0E0C; ?NMP_BuildDefaultDaclForPipe@@YAJPEAXPEAPEAU_ACL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_BuildDefaultDaclForPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA0E0CU)));
    return target(p0, p1);
}

// RVA 0xA12A0; ?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA12A0U)));
    return target(self, p0);
}

// RVA 0xA12C0; ?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA12C0U)));
    return target(self, p0, p1);
}

// RVA 0xA1330; ?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1330U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA13E0; ?SANReceive@SAN_CONNECTION@@QEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA13E0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA1470; ?HandlePipeFault@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeFault(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1470U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA1580; ?AsyncPipeReceive@LRPC_BASE_CCALL@@IEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncPipeReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1580U)));
    return target(self, p0, p1);
}

// RVA 0xA1884; ?KillPipe@LRPC_BASE_CCALL@@QEAAXJH@Z; PDB internal.
inline void LRPC_BASE_CCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1884U)));
    target(self, p0, p1);
}

// RVA 0xA1C4C; ?KillPipe@LRPC_C_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_OUT_PIPE_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1C4CU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA1D80; ?AckAndFreePipeBuffers@LRPC_BASE_CCALL@@IEAAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AckAndFreePipeBuffers(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1D80U)));
    return target(self, p0);
}

// RVA 0xA1F80; ?KillPipe@LRPC_PIPE_ERROR_INFO@@QEAAXJPEAUtagExtendedErrorInfo@@H@Z; PDB internal.
inline void LRPC_PIPE_ERROR_INFO_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1F80U)));
    target(self, p0, p1, p2);
}

// RVA 0xA1FFC; ?KillPipe@LRPC_S_OUT_PIPE@@QEAAXJHPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_S_OUT_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA1FFCU)));
    target(self, p0, p1, p2);
}

// RVA 0xA20E0; ?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA20E0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA22C0; ?ConvertRuntimeTimeoutToWSTimeout@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_ConvertRuntimeTimeoutToWSTimeout(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA22C0U)));
    return target(p0);
}

// RVA 0xA22D4; ?RequestPartialReceiveQuota@BASE_CONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RequestPartialReceiveQuota(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA22D4U)));
    return target(self, p0);
}

// RVA 0xA23EC; ?DestroyContextHandlesForInterface@ASSOCIATION_HANDLE@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void ASSOCIATION_HANDLE_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA23ECU)));
    target(self, p0, p1);
}

// RVA 0xA2410; ?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2410U)));
    return target(self, p0, p1);
}

// RVA 0xA2438; ?GetActualAuthService@OSF_SCALL@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetActualAuthService(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2438U)));
    return target(self, p0);
}

// RVA 0xA2480; ?TCP_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2480U)));
    return target(p0, p1);
}

// RVA 0xA2524; ?AlpcSetPortFlags@@YAXPEAXK@Z; PDB internal.
inline void global_AlpcSetPortFlags(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2524U)));
    target(p0, p1);
}

// RVA 0xA25B8; ?ResolveEndpointWithEpMapper@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveEndpointWithEpMapper(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA25B8U)));
    return target(self, p0);
}

// RVA 0xA2610; ?ValidateAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2610U)));
    return target(p0);
}

// RVA 0xA263C; ?COMMON_ListenForPNPNotifications@@YAXXZ; PDB internal.
inline void global_COMMON_ListenForPNPNotifications() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA263CU)));
    target();
}

// RVA 0xA2884; ?AllocateCCall@OSF_CCONNECTION@@QEAAJPEAPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AllocateCCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2884U)));
    return target(self, p0);
}

// RVA 0xA2990; ?IfgroupIdleChangeNotificationWorkerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z; PDB internal.
inline void global_IfgroupIdleChangeNotificationWorkerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2990U)));
    target(p0, p1, p2);
}

// RVA 0xA29A0; ?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA29A0U)));
    return target(self);
}

// RVA 0xA29F0; ?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA29F0U)));
    return target(self, p0);
}

// RVA 0xA2A10; ?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2A10U)));
    return target(self, p0, p1);
}

// RVA 0xA2A24; ?HandlePnPStateChange@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_HandlePnPStateChange() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2A24U)));
    return target();
}

// RVA 0xA2B0C; ?HandleProtocolChange@TransportProtocol@@QEAAXPEAU_WSAPROTOCOL_INFOW@@HH@Z; PDB internal.
inline void TransportProtocol_HandleProtocolChange(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2B0CU)));
    target(self, p0, p1, p2);
}

// RVA 0xA2DD0; ?WS_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2DD0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xA2E10; ?NMP_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2E10U)));
    return target(p0);
}

// RVA 0xA2E10; ?WS_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_WS_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2E10U)));
    return target(p0);
}

// RVA 0xA2E20; ?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2E20U)));
    return target(self, p0);
}

// RVA 0xA2E40; ?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2E40U)));
    target(self, p0);
}

// RVA 0xA2F60; ?WS_SubmitAccept@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_WS_SubmitAccept(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2F60U)));
    target(p0);
}

// RVA 0xA314C; ?NdrPipesInitialize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAVNDR_PIPE_HELPER@@PEAU_NDR_ALLOCA_CONTEXT@@@Z; PDB internal.
inline void global_NdrPipesInitialize(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA314CU)));
    target(p0, p1, p2);
}

// RVA 0xA3690; ?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3690U)));
    target(self);
}

// RVA 0xA36AC; ?HandleCallbackReplyResponse@LRPC_CCALL@@QEAAHJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackReplyResponse(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA36ACU)));
    return target(self, p0, p1, p2);
}

// RVA 0xA3724; ?GetSelectiveBindingSettings@@YAKPEAW4SB_VER@@PEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSettings(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3724U)));
    return target(p0, p1, p2);
}

// RVA 0xA37CC; ?GetSelectiveBindingBuffer@@YAKPEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingBuffer(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA37CCU)));
    return target(p0, p1);
}

// RVA 0xA3A44; ?ValidateHttpCredentialsCommon@@YAJPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateHttpCredentialsCommon(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3A44U)));
    return target(p0);
}

// RVA 0xA3B20; ?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3B20U)));
    return target(self, p0);
}

// RVA 0xA3B34; ?ThunkSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@PEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ThunkSecurityQOS(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3B34U)));
    return target(p0, p1);
}

// RVA 0xA3EC0; ?FreeObject@OSF_CCALL@@UEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3EC0U)));
    target(self);
}

// RVA 0xA3EE0; ?AsyncPipeSend@LRPC_SCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncPipeSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA3EE0U)));
    return target(self, p0);
}

// RVA 0xA4140; ?FreePipeChunk@LRPC_SCALL@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1K@Z; PDB internal.
inline void LRPC_SCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4140U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA41AC; ?HandlePipeAck@LRPC_BASE_CCALL@@QEAAXPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeAck(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA41ACU)));
    target(self, p0, p1, p2);
}

// RVA 0xA43A8; ?PipeAckReceived@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@PEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@PEA_KPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_PipeAckReceived(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA43A8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA4628; ?ClearPipeMutex@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_ClearPipeMutex(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4628U)));
    target(self);
}

// RVA 0xA4648; ?RequestPipeMutex@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_RequestPipeMutex(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4648U)));
    target(self);
}

// RVA 0xA4668; ?RpcpErrorAddRecord@@YAXKJGPEAG0@Z; PDB internal.
inline void global_RpcpErrorAddRecord_8(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4668U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA47B0; ?NdrTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA47B0U)));
    target(p0, p1, p2);
}

// RVA 0xA4980; ?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void NONOICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4980U)));
    target(self, p0);
}

// RVA 0xA49A0; ?WS_Open@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Open(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA49A0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA4A08; ?CFCallDispatchFailure@LRPC_SASSOCIATION@@QEAAHPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_CFCallDispatchFailure(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4A08U)));
    return target(self, p0);
}

// RVA 0xA4A70; ?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4A70U)));
    target(self);
}

// RVA 0xA4AAC; ?RemoveObjectFromList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_RemoveObjectFromList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4AACU)));
    target(self, p0);
}

// RVA 0xA4B20; ?NdrpPipesInitialize32@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize32(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4B20U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA4BF4; ?NdrpPipesInitialize64@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize64(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4BF4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xA4E7C; ?HandlePipeChunk@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeChunk(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4E7CU)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA518C; ?CleanupFailedCall@OSF_SCALL@@QEAAHJPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CleanupFailedCall(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA518CU)));
    return target(self, p0, p1);
}

// RVA 0xA52C0; ?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA52C0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA52E0; ?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA52E0U)));
    return target(self, p0);
}

// RVA 0xA52F0; ?NdrMarkNextActivePipe@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrMarkNextActivePipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA52F0U)));
    target(p0);
}

// RVA 0xA5490; ?RemoveRecursiveCall@LRPC_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RemoveRecursiveCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5490U)));
    target(self, p0);
}

// RVA 0xA54F0; ?COMMON_ResubmitListenCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_COMMON_ResubmitListenCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA54F0U)));
    target(p0, p1, p2);
}

// RVA 0xA551C; ?SendAlterContextPDU@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendAlterContextPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA551CU)));
    return target(self);
}

// RVA 0xA5650; ?RpcpGetEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5650U)));
    return target();
}

// RVA 0xA56CC; ?ReleaseCausalOrder@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_ReleaseCausalOrder(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA56CCU)));
    target(self);
}

// RVA 0xA5728; ?HandlePipePull@LRPC_BASE_CCALL@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipePull(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5728U)));
    target(self, p0, p1, p2);
}

// RVA 0xA57F4; ?GetSelectiveBindingVersion@@YAKKPEAXPEAW4SB_VER@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingVersion(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA57F4U)));
    return target(p0, p1, p2);
}

// RVA 0xA5854; ?AckAndFreePipeBuffers@LRPC_SCALL@@AEAAXPEAU_LIST_ENTRY@@HJ@Z; PDB internal.
inline void LRPC_SCALL_AckAndFreePipeBuffers(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5854U)));
    target(self, p0, p1, p2);
}

// RVA 0xA5AD8; ?NdrpProcHeaderUnmarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5AD8U)));
    target(p0);
}

// RVA 0xA5BF0; ?CompleteSecurityToken@SECURITY_CONTEXT@@QEAAJPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CompleteSecurityToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5BF0U)));
    return target(self, p0);
}

// RVA 0xA5D70; ?RejectNewConnectionRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_RejectNewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5D70U)));
    target(self, p0, p1);
}

// RVA 0xA5E20; ?InquireProcNum@OSF_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t OSF_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5E20U)));
    return target(self);
}

// RVA 0xA61FC; ?InitializeCellHeap@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeCellHeap() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA61FCU)));
    return target();
}

// RVA 0xA6480; ?OsfBindToServer@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfBindToServer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6480U)));
    target(p0, p1);
}

// RVA 0xA64B0; ?NdrpLogAllocateLeakEvent@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpLogAllocateLeakEvent(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA64B0U)));
    target(p0);
}

// RVA 0xA6584; ?SqmCallRecv@@YAXHKHK@Z; PDB internal.
inline void global_SqmCallRecv(std::int32_t p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6584U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA6694; ?InitializeFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAGKPEAU_SecBufferDesc@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeFirstTime(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6694U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA7510; ?NdrpComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7510U)));
    target(p0, p1, p2);
}

// RVA 0xA7D68; ?NdrPartialSend@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrPartialSend(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7D68U)));
    target(p0, p1);
}

// RVA 0xA7E30; ?NdrMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7E30U)));
    return target(p0, p1, p2);
}

// RVA 0xA8140; ?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8140U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA82F4; ?Ndr64ServerContextNewMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@P6AXPEAX@ZPEBE@Z; PDB internal.
inline void global_Ndr64ServerContextNewMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA82F4U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA83E0; ?Ndr64MarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64MarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA83E0U)));
    target(p0, p1, p2);
}

// RVA 0xA86B0; ?NdrSystemHandleMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA86B0U)));
    return target(p0, p1);
}

// RVA 0xA86FC; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_195a20b003b6b8fb(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA86FCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xA8940; ?SqmCallRecvNdr@@YAXHH@Z; PDB internal.
inline void global_SqmCallRecvNdr(std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8940U)));
    target(p0, p1);
}

// RVA 0xA89B4; ?UpdateDataPoint@@YAXPECKK@Z; PDB internal.
inline void global_UpdateDataPoint(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA89B4U)));
    target(p0, p1);
}

// RVA 0xA89F4; ?ProcessFaultPacket@@YAJPEAUrpcconn_fault@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ProcessFaultPacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA89F4U)));
    return target(p0, p1);
}

// RVA 0xA8BA4; ?ProcessComplexTSend@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTSend(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8BA4U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA8C20; ?IsAsyncPipeCallBeforePull@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePull(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8C20U)));
    return target(self);
}

// RVA 0xA8CAC; ?InqRemoteConnAddress@OSF_SCONNECTION@@QEAAJPEAXPEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_InqRemoteConnAddress(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8CACU)));
    return target(self, p0, p1, p2);
}

// RVA 0xA8D78; ?GetCreateAllocationContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetCreateAllocationContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8D78U)));
    return target();
}

// RVA 0xA8E44; ?GetAllocContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetAllocContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8E44U)));
    return target();
}

// RVA 0xA8ED4; ?RecordCausalFlowOOMDispatchFailure@LRPC_SCAUSAL_FLOW@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordCausalFlowOOMDispatchFailure(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8ED4U)));
    return target(self, p0);
}

// RVA 0xA8FE4; ?MakeSureWeHaveNonPipeArgs@@YAXPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_MakeSureWeHaveNonPipeArgs(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8FE4U)));
    target(p0, p1);
}

// RVA 0xA9070; ?AcquireCredentials@RPC_SERVER@@QEAAJKKPEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AcquireCredentials(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9070U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA9134; ?DeletePContext@OSF_CCONNECTION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CCONNECTION_DeletePContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9134U)));
    target(self, p0);
}

// RVA 0xA91A0; ?NdrOiSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_SCONTEXT@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrOiSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA91A0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA92FC; ?RpcpLookupAccountSid@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA92FCU)));
    return target(p0, p1);
}

// RVA 0xA95B8; ?NdrIsAppDoneWithPipes@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrIsAppDoneWithPipes(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA95B8U)));
    target(p0);
}

// RVA 0xA9610; ?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9610U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xA9730; ?RpcpErrorAddRecord@@YAXKJGKKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_9(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9730U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xA97B8; ?ShouldSkipLogging@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ShouldSkipLogging(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA97B8U)));
    return target(p0);
}

// RVA 0xA9800; ?SendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9800U)));
    target(self, p0, p1);
}

// RVA 0xA9850; ?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9850U)));
    return target(self);
}

// RVA 0xA985C; ?FreeSendContextFromReceive@LRPC_BASE_CCALL@@IEAAXPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeSendContextFromReceive(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA985CU)));
    target(self, p0);
}

// RVA 0xA9898; ?MaybeQueueThisCall@OSF_SCONNECTION@@QEAAHPEAVOSF_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_MaybeQueueThisCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9898U)));
    return target(self, p0);
}

// RVA 0xA9954; ?RpcpErrorAddRecord@@YAXKJGKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_10(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9954U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xA99CC; ?SameSecurityDescriptor@RPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA99CCU)));
    return target(self, p0);
}

// RVA 0xA9A88; ?NdrpGetDisableClientHardeningAndLog@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpGetDisableClientHardeningAndLog() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9A88U)));
    return target();
}

// RVA 0xA9AD4; ?NdrpLogMCCPEvent@@YAXXZ; PDB internal.
inline void global_NdrpLogMCCPEvent() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9AD4U)));
    target();
}

// RVA 0xA9B68; ?GetAnonymousToken@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_GetAnonymousToken() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9B68U)));
    return target();
}

// RVA 0xA9BD8; ?AbortCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_AbortCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9BD8U)));
    target(self);
}

// RVA 0xA9CE0; ?LrpcServerHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9CE0U)));
    target(p0, p1, p2);
}

// RVA 0xA9CF0; ?Ndr64ConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9CF0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA9D94; ?AnsiToUnicodeString@@YAJPEAEPEAU_UNICODE_STRING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AnsiToUnicodeString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9D94U)));
    return target(p0, p1);
}

// RVA 0xA9DEC; ?RemoveInterface@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RemoveInterface(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9DECU)));
    return target(self, p0);
}

// RVA 0xA9E14; ?NotifyAssociationClosePendingForCallback@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_NotifyAssociationClosePendingForCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9E14U)));
    target(self);
}

// RVA 0xA9E7C; ?DoesBindingForInterfaceExist@OSF_CASSOCIATION@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_DoesBindingForInterfaceExist(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9E7CU)));
    return target(self, p0);
}

// RVA 0xA9F74; ?SetExtendedError@@YAXJ@Z; PDB internal.
inline void global_SetExtendedError(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9F74U)));
    target(p0);
}

// RVA 0xA9FAC; ?WaitServerListen@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitServerListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9FACU)));
    return target(self);
}

// RVA 0xAA028; ?FullReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAX@Z0@Z; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitAsync(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA028U)));
    target(self, p0, p1);
}

// RVA 0xAA074; ?TransQueryClientIpAddress@OSF_SCONNECTION@@QEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_SCONNECTION_TransQueryClientIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA074U)));
    target(self, p0);
}

// RVA 0xAA0A4; ?Cleanup@RPCP_ALPC_HANDLE_ATTR@@QEAAXXZ; PDB internal.
inline void RPCP_ALPC_HANDLE_ATTR_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA0A4U)));
    target(self);
}

// RVA 0xAA0E0; ?TransConnectionReallocPacket@@YAJPEAXPEAPEAEII@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransConnectionReallocPacket(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA0E0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xAA0EC; ?NdrpDisableClientHarden@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpDisableClientHarden() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA0ECU)));
    return target();
}

// RVA 0xAA1F0; ?NMP_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_NMP_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA1F0U)));
    target(p0);
}

// RVA 0xAA29C; ?DoWork@BCache2@@QEAAXXZ; PDB internal.
inline void BCache2_DoWork(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA29CU)));
    target(self);
}

// RVA 0xAA2F0; ?InitRpcTLS@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitRpcTLS() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA2F0U)));
    return target();
}

// RVA 0xAA310; ?PrepareMachineAccountSid@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareMachineAccountSid() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA310U)));
    return target();
}

// RVA 0xAA348; ?ImpersonateFromCallbackData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateFromCallbackData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA348U)));
    return target(self);
}

// RVA 0xAA390; ?ThreadHandle@THREAD@@QEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* THREAD_ThreadHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA390U)));
    return target(self);
}

// RVA 0xAA3C8; ?RemoveObjectFromProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA3C8U)));
    target(p0);
}

// RVA 0xAA428; ?NdrpCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrpCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA428U)));
    target(p0, p1, p2);
}

// RVA 0xAA4F0; ?DecryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DecryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA4F0U)));
    return target(p0);
}

// RVA 0xAA518; ?Ndr64pIsStructStringTerminator@@YAHPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pIsStructStringTerminator(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA518U)));
    return target(p0, p1);
}

// RVA 0xAA540; ?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA540U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAA560; ?NdrGetPipeBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@KPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NdrGetPipeBuffer(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA560U)));
    return target(p0, p1, p2);
}

// RVA 0xAA5E4; ?TransSetSendBufferSize@OSF_SCONNECTION@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSetSendBufferSize(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA5E4U)));
    return target(self, p0);
}

// RVA 0xAA608; ?CheckVerificationTrailer@OSF_SCALL@@QEAAHPEAE0PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CheckVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA608U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAA664; ?NdrpUserMemoryValidate@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpUserMemoryValidate(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA664U)));
    target(p0, p1, p2);
}

// RVA 0xAA6B0; ?AcceptThirdLeg@OSF_SCONNECTION@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA6B0U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAA79C; ?DuplicateHttpTransportCredentials@@YAPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_V3_W@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateHttpTransportCredentials(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA79CU)));
    return target(p0);
}

// RVA 0xAA7C0; ?SAN_CONNECTION__SANSend@@YAJPEAVSAN_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANSend(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA7C0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xAA7C0; ?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA7C0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAA7C0; ?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA7C0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAB4B8; ?InitializeRpcVerifier@@YAXXZ; PDB internal.
inline void global_InitializeRpcVerifier() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB4B8U)));
    target();
}

// RVA 0xABD64; ?LoadRpcShim@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadRpcShim() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABD64U)));
    return target();
}

// RVA 0xACA38; ?AgeOldestCachedSContext@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_AgeOldestCachedSContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACA38U)));
    target(self);
}

// RVA 0xACCA0; ?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACCA0U)));
    return target(self, p0, p1);
}

// RVA 0xACE80; ?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACE80U)));
    target(self);
}

// RVA 0xACEB8; ?CleanupSparsePipes@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACEB8U)));
    target(self);
}

// RVA 0xAD09C; ?FaultAlpcPipeAck@LRPC_ADDRESS@@QEAAXPEAU_LRPC_PIPE_ACK@@J@Z; PDB internal.
inline void LRPC_ADDRESS_FaultAlpcPipeAck(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD09CU)));
    target(self, p0, p1);
}

// RVA 0xAD180; ?AbortAsyncCall@CALL@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?AbortAsyncCall@MESSAGE_OBJECT@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?AsyncReceive@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1);
}

// RVA 0xAD180; ?AsyncSend@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?Bind@BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1);
}

// RVA 0xAD180; ?FindOrCreateAuditCacheEntry@SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1);
}

// RVA 0xAD180; ?GetCallStatus@MESSAGE_OBJECT@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self);
}

// RVA 0xAD180; ?GetSystemHandle@CALL@@UEAAJKEKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xAD180; ?ImpersonateClientContainer@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self);
}

// RVA 0xAD180; ?InqClientTransportIdentity@SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?InqSecurityContext@CALL@@UEAAJPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?InqSecurityContextKeyInfo@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?IsServerLocal@BINDING_HANDLE@@UEAAJPEAI@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?MarshalBindingHandleAndInterfaceForNDF@BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAD180; ?ReallocPipeBuffer@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1);
}

// RVA 0xAD180; ?RevertContainerImpersonation@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self);
}

// RVA 0xAD180; ?SetAsyncHandle@MESSAGE_OBJECT@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0);
}

// RVA 0xAD180; ?TurnOnOffKeepAlives@SCALL@@UEAAJHKK@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAD190; ?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD190U)));
    target(self, p0);
}

// RVA 0xAD1D0; ?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD1D0U)));
    return target(self, p0, p1);
}

// RVA 0xAD230; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD230U)));
    return target(self, p0);
}

// RVA 0xAD230; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD230U)));
    return target(self, p0);
}

// RVA 0xAD26C; ?HandleBrokenPipeMessage@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleBrokenPipeMessage(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD26CU)));
    target(self, p0, p1);
}

// RVA 0xAD33C; ?HandlePipeAckOrPull@LRPC_SCALL@@QEAAJPEAPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD33CU)));
    return target(self, p0);
}

// RVA 0xAD448; ?HandleRumpMessage@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD448U)));
    target(self, p0);
}

// RVA 0xAD4D0; ?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD4D0U)));
    return target(self, p0);
}

// RVA 0xAD57C; ?ImpersonateClientContainer@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientContainer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD57CU)));
    return target(self, p0);
}

// RVA 0xAD630; ?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD630U)));
    return target(self);
}

// RVA 0xAD64C; ?InitOutPipeData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InitOutPipeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD64CU)));
    return target(self);
}

// RVA 0xAD860; ?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void LRPC_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD860U)));
    target(self, p0);
}

// RVA 0xAD880; ?LrpcSAssociationIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcSAssociationIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD880U)));
    target(p0, p1);
}

// RVA 0xAD8A0; ?LrpcServerHandleBrokenPipeMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenPipeMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD8A0U)));
    target(p0, p1, p2);
}

// RVA 0xAD950; ?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD950U)));
    target(self, p0);
}

// RVA 0xAD9F0; ?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD9F0U)));
    return target(self, p0, p1);
}

// RVA 0xADBF0; ?Receive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADBF0U)));
    return target(self, p0, p1);
}

// RVA 0xADBF0; ?Send@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADBF0U)));
    return target(self, p0);
}

// RVA 0xADCF4; ?RecordSuccessfulPipeSend@LRPC_SCALL@@AEAAXH@Z; PDB internal.
inline void LRPC_SCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADCF4U)));
    target(self, p0);
}

// RVA 0xADD64; ?ReplyWithPipeFault@LRPC_SCALL@@AEAAJPEAU_LRPC_FAULT_MESSAGE@@HJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithPipeFault(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADD64U)));
    return target(self, p0, p1, p2);
}

// RVA 0xADE30; ?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE30U)));
    return target(self);
}

// RVA 0xADE60; ?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE60U)));
    target(self);
}

// RVA 0xADE7C; ?RpcpSetThreadWorkOnBehalfTicket@@YAJPEAU_RTL_WORK_ON_BEHALF_TICKET@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpSetThreadWorkOnBehalfTicket(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADE7CU)));
    return target(p0);
}

// RVA 0xADED0; ?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADED0U)));
    target(self);
}

// RVA 0xADEF0; ?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADEF0U)));
    target(self);
}

// RVA 0xADF00; ?SparsePipeDetected@LRPC_SASSOCIATION@@AEAAJPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_SparsePipeDetected(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADF00U)));
    return target(self, p0);
}

// RVA 0xAE160; ?I_RpcFixTransferSyntax@@YAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void global_I_RpcFixTransferSyntax(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE160U)));
    target(p0);
}

// RVA 0xAE2C4; ?FwExtCliConnectToBFEIfNecessary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtCliConnectToBFEIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE2C4U)));
    return target();
}

// RVA 0xAE364; ?FwExtGetLogonIdFromCurrentThread@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtGetLogonIdFromCurrentThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE364U)));
    return target(p0);
}

// RVA 0xAE380; ?I_RpcFwThisIsTheManager@@YAXXZ; PE export.
inline void global_I_RpcFwThisIsTheManager() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE380U)));
    target();
}

// RVA 0xAE3AC; ?LoadFirewallExtensionInternal@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionInternal() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE3ACU)));
    return target();
}

// RVA 0xAE400; ?I_RpcInitFwImports@@YAXPEAU_RPC_HELPER_FW_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitFwImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE400U)));
    target(p0);
}

// RVA 0xAE490; ?I_RpcInitImports@@YAXPEAU_RPC_HELPER_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE490U)));
    target(p0);
}

// RVA 0xAE550; ?I_RpcServerTurnOnOffKeepalives@@YAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcServerTurnOnOffKeepalives(void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE550U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xAF670; ?I_RpcVerifierCorruptionExpected@@YAHXZ; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcVerifierCorruptionExpected() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF670U)));
    return target();
}

// RVA 0xAF680; ?IsCurrentUserAdmin@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCurrentUserAdmin() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF680U)));
    return target();
}

// RVA 0xAF764; ?IsInterfaceExempt@@YAHPEAU_GUID@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsInterfaceExempt(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF764U)));
    return target(p0, p1);
}

// RVA 0xAF7B0; ?NDRVerifierGetExtendedRpcMessageBufferLength@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NDRVerifierGetExtendedRpcMessageBufferLength(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF7B0U)));
    return target(p0);
}

// RVA 0xAF7F0; ?PrintCurrentStackTrace@@YAXII@Z; PDB internal.
inline void global_PrintCurrentStackTrace(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF7F0U)));
    target(p0, p1);
}

// RVA 0xAF990; ?RpcCertMatchPrincipalName@@YAJPEBU_CERT_CONTEXT@@PEAG@Z; PE export.
[[nodiscard]] inline std::int32_t global_RpcCertMatchPrincipalName(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF990U)));
    return target(p0, p1);
}

// RVA 0xAFD54; ?ValidateSChannelFullAuthIdentity@@YAJKPEAU_SEC_WINNT_AUTH_IDENTITY_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSChannelFullAuthIdentity(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFD54U)));
    return target(p0, p1);
}

// RVA 0xB01F4; ?AcquireCausalOrder@OSF_CCONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AcquireCausalOrder(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB01F4U)));
    return target(self, p0);
}

// RVA 0xB027C; ?AddRecursiveEntry@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AddRecursiveEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB027CU)));
    return target(self, p0, p1);
}

// RVA 0xB0380; ?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0380U)));
    target(self);
}

// RVA 0xB03E4; ?AddToSequenceForThisThread@OsfCCallSequence@@SAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OsfCCallSequence_AddToSequenceForThisThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB03E4U)));
    return target(p0);
}

// RVA 0xB04A8; ?AllocateCCallAsync@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCallAsync(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB04A8U)));
    return target(self, p0);
}

// RVA 0xB0610; ?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0610U)));
    return target(self, p0);
}

// RVA 0xB0658; ?AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@HPEAVOSF_BINDING_HANDLE@@JPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_AutoRetryCall(void* p0, std::int32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0658U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xB07B0; ?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB07B0U)));
    return target(self);
}

// RVA 0xB08A4; ?CalculateSendLength@OSF_CCALL@@AEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_CalculateSendLength(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB08A4U)));
    return target(self);
}

// RVA 0xB0904; ?CallCancelled@OSF_CCONNECTION@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_CallCancelled(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0904U)));
    return target(self, p0);
}

// RVA 0xB0970; ?Cancel@OSF_CCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0970U)));
    return target(self, p0);
}

// RVA 0xB0990; ?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0990U)));
    return target(self, p0);
}

// RVA 0xB0C48; ?CheckPipeSendForIncompleteBuffer@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckPipeSendForIncompleteBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0C48U)));
    return target(self, p0);
}

// RVA 0xB0CB0; ?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0CB0U)));
    return target(self, p0);
}

// RVA 0xB0D30; ?DealWithAlterContextResp@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAH2@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_DealWithAlterContextResp(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0D30U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB0F84; ?DealWithCallback@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_DealWithCallback(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0F84U)));
    return target(self, p0, p1);
}

// RVA 0xB1128; ?EatAuthInfoFromDroppedPacket@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_EatAuthInfoFromDroppedPacket(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1128U)));
    return target(self, p0, p1);
}

// RVA 0xB1314; ?EpResolve@OSF_CCALL@@QEAAXXZ; PDB internal.
inline void OSF_CCALL_EpResolve(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1314U)));
    target(self);
}

// RVA 0xB1554; ?ForceIdleLeastEfficientConnection@OSF_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ForceIdleLeastEfficientConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1554U)));
    target(self);
}

// RVA 0xB1640; ?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1640U)));
    target(self, p0);
}

// RVA 0xB1670; ?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void CALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1670U)));
    target(self, p0);
}

// RVA 0xB1690; ?AsyncReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?AsyncSend@LRPC_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?BindingCopy@MESSAGE_OBJECT@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?ConstructSPN@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?GetBuffer@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?GetBuffer@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?HandleAsyncSendFailure@LRPC_BASE_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?HandleReinitSecurityAttributes@LRPC_BASE_CCALL@@MEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?HandleSendReceiveFailure@LRPC_BASE_CCALL@@MEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?NegotiateTransferSyntax@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?PrepareBindingHandle@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?Receive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0, p1);
}

// RVA 0xB1690; ?Send@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?SendReceive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB1690; ?SendReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1690U)));
    return target(self, p0);
}

// RVA 0xB16A0; ?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB16A0U)));
    return target(self, p0, p1);
}

// RVA 0xB1B98; ?GetBufferDo@OSF_CCALL@@QEAAJIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferDo(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1B98U)));
    return target(self, p0, p1);
}

// RVA 0xB1C00; ?GetCallStatus@CALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C00U)));
    return target(self);
}

// RVA 0xB1C10; ?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C10U)));
    return target(self, p0);
}

// RVA 0xB1C30; ?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C30U)));
    return target(self, p0);
}

// RVA 0xB1C4C; ?InqSecurityContextKeyInfo@SECURITY_CONTEXT@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C4CU)));
    return target(self, p0);
}

// RVA 0xB1D0C; ?IsAsyncPipeCallBeforePush@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePush(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1D0CU)));
    return target(self);
}

// RVA 0xB1D2C; ?IsBindingReset@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsBindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1D2CU)));
    return target(self);
}

// RVA 0xB1D64; ?IsEndpointResolved@OSF_BINDING_HANDLE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsEndpointResolved(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1D64U)));
    return target(self);
}

// RVA 0xB1DC0; ?IsLoopback@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsLoopback(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1DC0U)));
    return target(self);
}

// RVA 0xB1E14; ?IsRefCountZero@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_IsRefCountZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1E14U)));
    return target(self);
}

// RVA 0xB1E70; ?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1E70U)));
    return target(self, p0);
}

// RVA 0xB1EBC; ?KeepConnectionOnAccessDenied@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_KeepConnectionOnAccessDenied(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1EBCU)));
    return target(self);
}

// RVA 0xB1F30; ?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1F30U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB2450; ?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2450U)));
    return target(self, p0);
}

// RVA 0xB246C; ?NegotiateTransferSyntaxAndGetBuffer@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_NegotiateTransferSyntaxAndGetBuffer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB246CU)));
    return target(p0, p1, p2);
}

// RVA 0xB2560; ?OsfEpResolve@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfEpResolve(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2560U)));
    target(p0, p1);
}

// RVA 0xB2678; ?PacketMissedNotification@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_PacketMissedNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2678U)));
    target(self);
}

// RVA 0xB26A0; ?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB26A0U)));
    return target(self, p0, p1);
}

// RVA 0xB2790; ?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2790U)));
    return target(self, p0, p1);
}

// RVA 0xB2928; ?ReferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ReferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2928U)));
    target(self, p0);
}

// RVA 0xB2988; ?RemoveRecursiveCall@OSF_BINDING_HANDLE@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_BINDING_HANDLE_RemoveRecursiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2988U)));
    target(self, p0);
}

// RVA 0xB2A20; ?ResetCallId@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ResetCallId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2A20U)));
    return target(self, p0);
}

// RVA 0xB2AA0; ?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2AA0U)));
    return target(self, p0);
}

// RVA 0xB2AE8; ?SendCancelPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendCancelPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2AE8U)));
    return target(self);
}

// RVA 0xB2B7C; ?SendFault@OSF_CCALL@@AEAAXJH@Z; PDB internal.
inline void OSF_CCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2B7CU)));
    target(self, p0, p1);
}

// RVA 0xB2C40; ?SendOrphanPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendOrphanPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2C40U)));
    return target(self);
}

// RVA 0xB2CD0; ?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2CD0U)));
    return target(self, p0);
}

// RVA 0xB2DF4; ?SetRdrData@OSF_BINDING_HANDLE@@QEAAJPEBVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SetRdrData(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2DF4U)));
    return target(self, p0);
}

// RVA 0xB2E70; ?SetSystemHandle@CALL@@UEAAJPEAXEKPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E70U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB2E88; ?SupportedPContextLocked@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContextLocked(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E88U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB2F10; ?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ToStringBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2F10U)));
    return target(self, p0, p1);
}

// RVA 0xB2F48; ?TransReallocBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReallocBuffer(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2F48U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB2FBC; ?TransSetSendBufferSize@OSF_CCONNECTION@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSetSendBufferSize(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2FBCU)));
    return target(self, p0);
}

// RVA 0xB2FE4; ?TransferEEInfoToThread@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_TransferEEInfoToThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2FE4U)));
    target(self);
}

// RVA 0xB302C; ?WaitForSend@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_WaitForSend(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB302CU)));
    target(self);
}

// RVA 0xB3BB0; ?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3BB0U)));
    return target(self, p0);
}

// RVA 0xB3C54; ?AbortQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3C54U)));
    target(self);
}

// RVA 0xB3D10; ?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3D10U)));
    return target(self, p0, p1);
}

// RVA 0xB3E70; ?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3E70U)));
    return target(self, p0);
}

// RVA 0xB3F88; ?AuditInboundRpcCall@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3F88U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB4018; ?AuditInboundRpcCall_new@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall_new(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4018U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB42B0; ?AuditInboundRpcCall_old@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall_old(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB42B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB455C; ?AuditRemoteRpcCall@OSF_SCALL@@QEAAXPEAUrpcconn_request@@KI@Z; PDB internal.
inline void OSF_SCALL_AuditRemoteRpcCall(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB455CU)));
    target(self, p0, p1, p2);
}

// RVA 0xB46D8; ?AuditRemoteRpcCallBlocked@OSF_SCALL@@QEAAXJI@Z; PDB internal.
inline void OSF_SCALL_AuditRemoteRpcCallBlocked(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB46D8U)));
    target(self, p0, p1);
}

// RVA 0xB4840; ?Cancel@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4840U)));
    return target(self, p0);
}

// RVA 0xB4860; ?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4860U)));
    target(self);
}

// RVA 0xB48C0; ?CompleteListen@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB48C0U)));
    return target(self);
}

// RVA 0xB4A50; ?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4A50U)));
    target(self);
}

// RVA 0xB4A90; ?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void OSF_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4A90U)));
    target(self, p0, p1);
}

// RVA 0xB4BF4; ?DispatchQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_DispatchQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4BF4U)));
    target(self);
}

// RVA 0xB4CA4; ?DoSecurityCallbackAndAccessCheck@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DoSecurityCallbackAndAccessCheck(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4CA4U)));
    return target(self, p0, p1);
}

// RVA 0xB50B4; ?EatAuthInfoFromPacket@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB50B4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB511C; ?EatAuthInfoFromPacket_new@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket_new(void* self, void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB511CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB5738; ?EatAuthInfoFromPacket_old@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket_old(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5738U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB5D44; ?ExtractIpFromString@@YAHPEAGPEAVRPC_CLIENT_IP_ADDRESS@@PEAU_FwRpcAddr@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ExtractIpFromString(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5D44U)));
    return target(p0, p1, p2);
}

// RVA 0xB5E60; ?FindCall@OSF_SCONNECTION@@QEAAPEAVOSF_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindCall(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5E60U)));
    return target(self, p0);
}

// RVA 0xB5EE0; ?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5EE0U)));
    return target(self, p0, p1);
}

// RVA 0xB5FA0; ?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5FA0U)));
    target(self, p0);
}

// RVA 0xB5FB4; ?FwFilter@OSF_SCALL@@QEAAJPEAU_GUID@@GPEAGPEAHPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FwFilter(void* self, void* p0, std::uint16_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5FB4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB6420; ?GetAssociationID@OSF_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6420U)));
    return target(self);
}

// RVA 0xB6440; ?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6440U)));
    return target(self, p0, p1);
}

// RVA 0xB649C; ?GetBufferDo@OSF_SCALL@@QEAAJPEAPEAXIHIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBufferDo(void* self, void* p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB649CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB6520; ?GetCoalescedBuffer@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetCoalescedBuffer(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6520U)));
    return target(self, p0, p1);
}

// RVA 0xB673C; ?GetProtocolSequence@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB673CU)));
    return target(self);
}

// RVA 0xB6774; ?GetRpcCallAuditParmeters@OSF_SCALL@@QEAAHPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetRpcCallAuditParmeters(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6774U)));
    return target(self, p0);
}

// RVA 0xB6830; ?GetRpcCallConnectionAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
inline void OSF_SCALL_GetRpcCallConnectionAuditParmeters(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6830U)));
    target(self, p0);
}

// RVA 0xB6974; ?GetServerPrincipalName@OSF_SCALL@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetServerPrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6974U)));
    return target(self, p0, p1);
}

// RVA 0xB6A00; ?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6A00U)));
    return target(self, p0);
}

// RVA 0xB6A40; ?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6A40U)));
    return target(self, p0);
}

// RVA 0xB6A60; ?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6A60U)));
    return target(self, p0);
}

// RVA 0xB6A80; ?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6A80U)));
    target(self, p0);
}

// RVA 0xB6AA0; ?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCONNECTION_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6AA0U)));
    target(self, p0);
}

// RVA 0xB6AB0; ?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6AB0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB6BA0; ?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6BA0U)));
    target(self, p0);
}

// RVA 0xB6BC4; ?IsExemptCall@OSF_SCALL@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsExemptCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6BC4U)));
    return target(self, p0);
}

// RVA 0xB6C00; ?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z; PDB internal.
inline void OSF_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6C00U)));
    target(self, p0);
}

// RVA 0xB6C60; ?PnpNotify@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6C60U)));
    target(self);
}

// RVA 0xB6C80; ?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6C80U)));
    return target(self);
}

// RVA 0xB6D30; ?ProcessVerificationTrailer@OSF_SCALL@@QEAAHPEAUrpc_sec_verification_trailer_command@@PEAEPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6D30U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB6EB0; ?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6EB0U)));
    return target(self, p0, p1);
}

// RVA 0xB6F70; ?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6F70U)));
    return target(self, p0, p1);
}

// RVA 0xB7068; ?ReleaseRpcCallAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z; PDB internal.
inline void OSF_SCALL_ReleaseRpcCallAuditParmeters(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7068U)));
    target(self, p0);
}

// RVA 0xB70B0; ?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB70B0U)));
    target(self);
}

// RVA 0xB7110; ?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7110U)));
    return target(self, p0);
}

// RVA 0xB738C; ?SendRequestOrResponse@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@E@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendRequestOrResponse(void* self, void* p0, std::uint8_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB738CU)));
    return target(self, p0, p1);
}

// RVA 0xB75A0; ?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB75A0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB7600; ?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7600U)));
    target(self);
}

// RVA 0xB7640; ?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7640U)));
    target(self);
}

// RVA 0xB7650; ?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7650U)));
    return target(self, p0);
}

// RVA 0xB76F0; ?TestCancel@OSF_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB76F0U)));
    return target(self);
}

// RVA 0xB7700; ?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7700U)));
    return target(self, p0);
}

// RVA 0xB7790; ?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7790U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB7804; ?ValidateUpgradeCriteria@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_ValidateUpgradeCriteria(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7804U)));
    target(self);
}

// RVA 0xB7830; ?WakeUpPipeThreadIfNecessary@OSF_SCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_WakeUpPipeThreadIfNecessary(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7830U)));
    return target(self, p0);
}

// RVA 0xB7F18; ?CancelCall@THREAD@@QEAAJHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_CancelCall(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7F18U)));
    return target(self, p0, p1);
}

// RVA 0xB7FB0; ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_LrpcCancelThread(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7FB0U)));
    return target(p0, p1);
}

// RVA 0xB811C; ?ThreadFreed@OsfCCallSequence@@QEAAXXZ; PDB internal.
inline void OsfCCallSequence_ThreadFreed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB811CU)));
    target(self);
}

// RVA 0xB82E0; ?DoesThisProcessCmdLineStartWithThisString@@YAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesThisProcessCmdLineStartWithThisString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB82E0U)));
    return target(p0, p1);
}

// RVA 0xB8330; ?EpAddError@@YAXKPEAG0PEAU_GUID@@J@Z; PDB internal.
inline void global_EpAddError(std::uint32_t p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8330U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xB83B0; ?GetDefaultSecurityDll@@YAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultSecurityDll(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB83B0U)));
    return target(p0, p1);
}

// RVA 0xB84B0; ?IsThisProcessAnException@@YAJPEAUHKEY__@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsThisProcessAnException(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB84B0U)));
    return target(p0, p1);
}

// RVA 0xB86E4; ?ReadPackageLegInfo@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPackageLegInfo() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB86E4U)));
    return target();
}

// RVA 0xB8DD4; ?CheckAuditCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckAuditCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8DD4U)));
    return target(self, p0, p1);
}

// RVA 0xB8E2C; ?CompleteAsyncSecurityCallback@SCALL@@QEAAXJ@Z; PDB internal.
inline void SCALL_CompleteAsyncSecurityCallback(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8E2CU)));
    target(self, p0);
}

// RVA 0xB8F58; ?CreateOrUpdateAddresses@RPC_SERVER@@QEAAXXZ; PDB internal.
inline void RPC_SERVER_CreateOrUpdateAddresses(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8F58U)));
    target(self);
}

// RVA 0xB9200; ?DelayedDispatch@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_DelayedDispatch(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9200U)));
    target(p0, p1);
}

// RVA 0xB9260; ?DoAuditCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoAuditCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9260U)));
    target(self, p0, p1);
}

// RVA 0xB92A4; ?EpAdd@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAdd(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB92A4U)));
    target(self, p0);
}

// RVA 0xB939C; ?FwEpEndpoint@@YAPEAGPEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* global_FwEpEndpoint(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB939CU)));
    return target(p0);
}

// RVA 0xB93B4; ?FwEpEndpointFlags@@YAKPEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_FwEpEndpointFlags(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB93B4U)));
    return target(p0);
}

// RVA 0xB93C8; ?GetEpAddAddrForEp@RPC_INTERFACE@@QEAAPEAVRPC_ADDRESS@@PEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_GetEpAddAddrForEp(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB93C8U)));
    return target(self, p0);
}

// RVA 0xB94A0; ?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB94A0U)));
    return target(self);
}

// RVA 0xB94B0; ?InquireInterfaceId@RPC_INTERFACE@@QEAAPEAU_RPC_IF_ID@@XZ; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_InquireInterfaceId(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB94B0U)));
    return target(self);
}

// RVA 0xB94FC; ?InquireInterfaceIds@RPC_SERVER@@QEAAJPEAPEAURPC_IF_ID_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireInterfaceIds(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB94FCU)));
    return target(self, p0);
}

// RVA 0xB9600; ?InquireManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InquireManagerEpv(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9600U)));
    return target(self, p0, p1);
}

// RVA 0xB96C4; ?IsAuditCacheEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditCacheEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB96C4U)));
    return target();
}

// RVA 0xB96F8; ?IsEndpointRegistered@RPC_SERVER@@QEAAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_IsEndpointRegistered(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB96F8U)));
    return target(self, p0, p1);
}

// RVA 0xB97F0; ?Link@MTMLinkSymmetric@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLinkSymmetric_Link(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB97F0U)));
    return target(self, p0);
}

// RVA 0xB9844; ?LinkToInterfaceIfNecessary@RPC_ADDRESS@@QEAAHPEAVMTMLinkSymmetric@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_LinkToInterfaceIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9844U)));
    return target(self, p0);
}

// RVA 0xB987C; ?NeedsUnregistration@RPC_INTERFACE@@QEAAHPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_NeedsUnregistration(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB987CU)));
    return target(self, p0);
}

// RVA 0xB9918; ?OutLink@MTMLink@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLink_OutLink(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9918U)));
    return target(self, p0);
}

// RVA 0xB9944; ?PruneForEpRegistration@RPCP_INTERFACE_GROUP@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPCP_INTERFACE_GROUP_PruneForEpRegistration(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9944U)));
    return target(self);
}

// RVA 0xB9B3C; ?ReadAuditPolicySetting@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadAuditPolicySetting() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9B3CU)));
    return target();
}

// RVA 0xB9C1C; ?RestartAddress@RPC_ADDRESS@@QEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_RestartAddress(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9C1CU)));
    return target(self, p0, p1);
}

// RVA 0xB9CFC; ?UnLink@MTMLinkSymmetric@@QEAAXPEAV1@@Z; PDB internal.
inline void MTMLinkSymmetric_UnLink(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9CFCU)));
    target(self, p0);
}

// RVA 0xB9D2C; ?WaitForValue@WAITABLE_INTERLOCKED_INTEGER@@QEAAXJ@Z; PDB internal.
inline void WAITABLE_INTERLOCKED_INTEGER_WaitForValue(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9D2CU)));
    target(self, p0);
}

// RVA 0xB9E50; ?AddComputerNameToChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_AddComputerNameToChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9E50U)));
    target(p0);
}

// RVA 0xB9FB0; ?ConvertPrivateBlobToPublicBlob@@YAJPEAUtagBinaryEEInfo@@HPEAUtagBinaryParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateBlobToPublicBlob(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9FB0U)));
    return target(p0, p1, p2);
}

// RVA 0xBA018; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEAString@@HPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString_2(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA018U)));
    return target(p0, p1, p2);
}

// RVA 0xBA07C; ?ConvertPublicBlobToPrivateBlob@@YAJPEAUtagBinaryParam@@PEAUtagBinaryEEInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicBlobToPrivateBlob(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA07CU)));
    return target(p0, p1);
}

// RVA 0xBA0CC; ?ConvertPublicStringToPrivateString@@YAJPEBDPEAUtagEEAString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString_2(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA0CCU)));
    return target(p0, p1);
}

// RVA 0xBA15C; ?DuplicateBlob@@YAJPEAXFPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicateBlob(void* p0, std::int16_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA15CU)));
    return target(p0, p1, p2);
}

// RVA 0xBA1C0; ?DuplicatePrivateString@@YAJPEAUtagEEAString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString_2(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA1C0U)));
    return target(p0, p1);
}

// RVA 0xBA214; ?FreePublicInfoMemory@@YAXPEAX@Z; PDB internal.
inline void global_FreePublicInfoMemory(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA214U)));
    target(p0);
}

// RVA 0xBA238; ?GetLengthOfPickledEEInfo@@YAJPEAUtagExtendedErrorInfo@@PEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLengthOfPickledEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA238U)));
    return target(p0, p1);
}

// RVA 0xBA384; ?KnockOffLastButOneEEInfoRecord@@YAHPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_KnockOffLastButOneEEInfoRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA384U)));
    return target(p0);
}

// RVA 0xBA58C; ?RpcpErrorAddRecord@@YAXKJGKKPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_11(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA58CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBA64C; ?RpcpErrorAddRecord@@YAXKJGPEAD0G@Z; PDB internal.
inline void global_RpcpErrorAddRecord_12(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint16_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA64CU)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xBA73C; ?RpcpErrorAddRecord@@YAXKJGPEAD@Z; PDB internal.
inline void global_RpcpErrorAddRecord_13(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA73CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xBA798; ?RpcpErrorAddRecord@@YAXKJGPEAG000@Z; PDB internal.
inline void global_RpcpErrorAddRecord_14(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA798U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBA9A4; ?StripComputerNameIfRedundant@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_StripComputerNameIfRedundant(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA9A4U)));
    target(p0);
}

// RVA 0xBB0BC; ?LookupFailedCleanup@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupFailedCleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB0BCU)));
    target(self);
}

// RVA 0xBB0E8; ?SqmPortAllocation@@YAXXZ; PDB internal.
inline void global_SqmPortAllocation() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB0E8U)));
    target();
}

// RVA 0xBC218; ?CommonConstructor@RPC_HTTP_RDR_DATA@@AEAAJPEBU_GUID@@PEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@0H@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_CommonConstructor(void* self, const void* p0, const void* p1, const void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC218U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBC2B0; ?ConvertAuthIdentity@@YAPEAU_SEC_WINNT_AUTH_IDENTITY_W@@PEAU_SEC_WINNT_AUTH_IDENTITY_A@@@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC2B0U)));
    return target(p0);
}

// RVA 0xBC450; ?EncodeAuthIdentityAsStrings@@YAJPEAXPEAPEBG11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncodeAuthIdentityAsStrings(void* p0, const void* p1, const void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC450U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBC510; ?EncryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC510U)));
    return target(p0);
}

// RVA 0xBC540; ?FreeAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_FreeAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC540U)));
    target(p0);
}

// RVA 0xBC564; ?GetDecryptedAuthIdentity@BINDING_HANDLE@@KAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_GetDecryptedAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC564U)));
    return target(p0, p1);
}

// RVA 0xBC5C0; ?InqPrivateOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC5C0U)));
    return target(self, p0, p1);
}

// RVA 0xBC5D0; ?IsEqual@RPC_HTTP_RDR_DATA@@QEAAHPEBV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_IsEqual(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC5D0U)));
    return target(self, p0);
}

// RVA 0xBC69C; ?IsGetMachineAccountErrorFatal@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsGetMachineAccountErrorFatal(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC69CU)));
    return target(p0);
}

// RVA 0xBC6D0; ?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC6D0U)));
    return target(self, p0);
}

// RVA 0xBC6DC; ?SetCookieAuth@RPC_HTTP_RDR_DATA@@QEAAJPEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetCookieAuth(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC6DCU)));
    return target(self, p0);
}

// RVA 0xBC7A0; ?SetResourceTypeUuid@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetResourceTypeUuid(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC7A0U)));
    return target(self, p0);
}

// RVA 0xBC800; ?SetSessionId@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetSessionId(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC800U)));
    return target(self, p0);
}

// RVA 0xBC864; ?TestForEmptyAuthIdentity@@YAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TestForEmptyAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC864U)));
    return target(p0, p1);
}

// RVA 0xBC940; ?WipeAndFreeEncodedString@@YAXPEBG@Z; PDB internal.
inline void global_WipeAndFreeEncodedString(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC940U)));
    target(p0);
}

// RVA 0xBC970; ?WipeOutAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_WipeOutAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC970U)));
    target(p0);
}

// RVA 0xBC994; ?SqmCallMade@@YAXHHHKK@Z; PDB internal.
inline void global_SqmCallMade(std::int32_t p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC994U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xBCAE0; ?UploadAllSqmData@@YAXXZ; PDB internal.
inline void global_UploadAllSqmData() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCAE0U)));
    target();
}

// RVA 0xBCE50; ?ProcessDeferredNotifyThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessDeferredNotifyThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCE50U)));
    target(p0, p1);
}

// RVA 0xBCE80; ?SbFilterProcedure_AeNamespace@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_AeNamespace(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCE80U)));
    return target(p0);
}

// RVA 0xBD070; ?AllocateCellSection@CellHeap@@AEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_AllocateCellSection(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD070U)));
    return target(self, p0);
}

// RVA 0xBD0C0; ?AllocateCellSection@CellSection@@SAPEAV1@PEAJHPEAU_SECURITY_DESCRIPTOR@@PEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline void* CellSection_AllocateCellSection(void* p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD0C0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBD36C; ?CreateSecurityDescriptor@CellHeap@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_CreateSecurityDescriptor(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD36CU)));
    return target(self);
}

// RVA 0xBD458; ?ExtendSection@CellSection@@AEAAJPEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellSection_ExtendSection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD458U)));
    return target(self, p0);
}

// RVA 0xBD500; ?InitializeNewPage@CellSection@@AEAAXPEAX@Z; PDB internal.
inline void CellSection_InitializeNewPage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD500U)));
    target(self, p0);
}

// RVA 0xBD55C; ?InitializeServerSideCellHeap@CellHeap@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_InitializeServerSideCellHeap(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD55CU)));
    return target(self);
}

// RVA 0xBD5D0; ?SectionCreatedNotify@CellHeap@@QEAAJPEAVCellSection@@PEAKPEAUtagDebugFreeCell@@2@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_SectionCreatedNotify(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD5D0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBD880; ?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD880U)));
    return target(self, p0);
}

// RVA 0xBD8B0; ?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD8B0U)));
    return target(self, p0);
}

// RVA 0xBD8E0; ?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD8E0U)));
    return target(self, p0);
}

// RVA 0xBD924; ?KillPipe@LRPC_C_IN_PIPE@@QEAAXJHPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD924U)));
    target(self, p0, p1, p2);
}

// RVA 0xBD9E0; ?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD9E0U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBDA60; ?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDA60U)));
    target(self, p0);
}

// RVA 0xBDA80; ?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDA80U)));
    target(self, p0);
}

// RVA 0xBDAF8; ?PullData@LRPC_PIPE_RECEIVER@@QEAAJKPEAKPEAPEAX0PEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_PullData(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDAF8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBDCE8; ?RequestBufferReceived@LRPC_PIPE_RECEIVER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAXKPEAU_PORT_MESSAGE@@PEAH3@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_RequestBufferReceived(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDCE8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBDF00; ?RequestBufferSend@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KKH1PEA_KPEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_RequestBufferSend(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDF00U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xBE0E8; ?ResetSenderState@LRPC_PIPE_SENDER@@QEAAXXZ; PDB internal.
inline void LRPC_PIPE_SENDER_ResetSenderState(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE0E8U)));
    target(self);
}

// RVA 0xBE15C; ?UpdateSequentialSegment@LRPC_PIPE_RECEIVER@@AEAAXPEAVLRPC_RECV_PIPE_BUFFER_DESCRIPTOR@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_UpdateSequentialSegment(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE15CU)));
    target(self, p0);
}

// RVA 0xBE1B4; ?LogFwRejectEvent@@YAXPEAU_GUID@@0@Z; PDB internal.
inline void global_LogFwRejectEvent(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE1B4U)));
    target(p0, p1);
}

// RVA 0xBE3C0; ?ContinueAlpcConnectAfterSidNormalize@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_ContinueAlpcConnectAfterSidNormalize(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE3C0U)));
    target(self);
}

// RVA 0xBE540; ?LockUnlockAssociation@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociation(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE540U)));
    target(p0, p1);
}

// RVA 0xBE590; ?LockUnlockAssociationConnectParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociationConnectParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE590U)));
    target(p0, p1);
}

// RVA 0xBE5F0; ?LrpcClientHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcClientHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE5F0U)));
    target(p0, p1, p2);
}

// RVA 0xBE610; ?LrpcRetryAlpcConnect@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryAlpcConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE610U)));
    target(p0);
}

// RVA 0xBE650; ?LrpcRetryConnectFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryConnectFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE650U)));
    return target(p0, p1, p2);
}

// RVA 0xBE6CC; ?SignalBrokenPipe@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BROKEN_PIPE_DATA@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenPipe(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE6CCU)));
    target(self, p0);
}

// RVA 0xBE754; ?CallbackSendReceive@LRPC_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallbackSendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE754U)));
    return target(self, p0);
}

// RVA 0xBE980; ?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE980U)));
    return target(self, p0);
}

// RVA 0xBEAC0; ?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEAC0U)));
    return target(self, p0);
}

// RVA 0xBEB00; ?HandleCallbackRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEB00U)));
    target(self, p0, p1, p2);
}

// RVA 0xBEBC0; ?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEBC0U)));
    return target(self);
}

// RVA 0xBEBE0; ?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEBE0U)));
    return target(self, p0);
}

// RVA 0xBED20; ?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBED20U)));
    return target(self, p0);
}

// RVA 0xBED34; ?AddNetworkOption@DCE_BINDING@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_AddNetworkOption(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBED34U)));
    return target(self, p0);
}

// RVA 0xBEDA4; ?MaybeMakePartiallyBound@DCE_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_MaybeMakePartiallyBound(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEDA4U)));
    return target(self, p0, p1);
}

// RVA 0xBEE00; ?ProcessComplexTReceive@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTReceive(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEE00U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBEE9C; ?ProcessNewAddressEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessNewAddressEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEE9CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBF210; ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF210U)));
    return target(self, p0);
}

// RVA 0xBF260; ?AsyncSend@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF260U)));
    return target(self, p0);
}

// RVA 0xBF260; ?SendReceive@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF260U)));
    return target(self, p0);
}

// RVA 0xBF2A0; ?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF2A0U)));
    return target(self, p0);
}

// RVA 0xBF2E8; ?ForceCallFailure@LRPC_FAST_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_FAST_CCALL_ForceCallFailure(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF2E8U)));
    target(self);
}

// RVA 0xBF3F0; ?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF3F0U)));
    target(self, p0);
}

// RVA 0xBF410; ?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF410U)));
    target(self, p0);
}

// RVA 0xBF4E0; ?FreePipeChunk@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF4E0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xBF560; ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF560U)));
    return target(self, p0, p1);
}

// RVA 0xBF560; ?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF560U)));
    return target(self, p0, p1);
}

// RVA 0xBF5C0; ?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF5C0U)));
    return target(self);
}

// RVA 0xBF7F4; ?InitializeInPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeInPipeRequestAndAttributes(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4, std::int32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF7F4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBFA04; ?InitializeOutPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_InitializeOutPipeRequestAndAttributes(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFA04U)));
    target(self, p0, p1);
}

// RVA 0xBFAB0; ?LrpcSyncCancelCallback@@YAXPEAXE@Z; PDB internal.
inline void global_LrpcSyncCancelCallback(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFAB0U)));
    target(p0, p1);
}

// RVA 0xBFB20; ?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB20U)));
    return target(self, p0);
}

// RVA 0xBFB44; ?ProcessDeferredNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_ProcessDeferredNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB44U)));
    target(self);
}

// RVA 0xBFC10; ?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFC10U)));
    return target(self, p0, p1);
}

// RVA 0xBFE20; ?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFE20U)));
    return target(self, p0, p1);
}

// RVA 0xBFEFC; ?RecordSuccessfulPipeSend@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFEFCU)));
    target(self, p0);
}

// RVA 0xBFFB0; ?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFFB0U)));
    return target(self, p0);
}

// RVA 0xC0090; ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0090U)));
    return target(self, p0);
}

// RVA 0xC0090; ?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0090U)));
    return target(self, p0);
}

// RVA 0xC0090; ?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0090U)));
    return target(self, p0);
}

// RVA 0xC00E0; ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC00E0U)));
    return target(self, p0);
}

// RVA 0xC0130; ?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0130U)));
    return target(self, p0);
}

// RVA 0xC03F0; ?FwRtBindToFwMan@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtBindToFwMan(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC03F0U)));
    return target(p0);
}

// RVA 0xC0440; ?FwRtDisableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtDisableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0440U)));
    target(p0);
}

// RVA 0xC06A0; ?FwRtEnableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtEnableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC06A0U)));
    target(p0);
}

// RVA 0xC06C0; ?FwRtEpAdd@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAdd(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC06C0U)));
    target(p0);
}

// RVA 0xC06E0; ?FwRtEpAddOn@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAddOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC06E0U)));
    target(p0);
}

// RVA 0xC0700; ?FwRtEpDelete@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpDelete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0700U)));
    target(p0);
}

// RVA 0xC0720; ?FwRtGetServerMutex@@YAPEAVMUTEX@@XZ; PDB internal.
[[nodiscard]] inline void* global_FwRtGetServerMutex() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0720U)));
    return target();
}

// RVA 0xC0730; ?FwRtRegisterAllInterfaces@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtRegisterAllInterfaces() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0730U)));
    return target();
}

// RVA 0xC0780; ?FwRtSyncEpAddAddresses@@YAXXZ; PDB internal.
inline void global_FwRtSyncEpAddAddresses() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0780U)));
    target();
}

// RVA 0xC07A0; ?FwRtSyncInterfaceFiltering@@YAXXZ; PDB internal.
inline void global_FwRtSyncInterfaceFiltering() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC07A0U)));
    target();
}

// RVA 0xC07C0; ?FwRtUmFilteringForInterfaceOn@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtUmFilteringForInterfaceOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC07C0U)));
    target(p0);
}

// RVA 0xC07E0; ?FwRtUpdateIfDictCopy@@YAXXZ; PDB internal.
inline void global_FwRtUpdateIfDictCopy() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC07E0U)));
    target();
}

// RVA 0xC08AC; ?UnLockIfDictIfNecessary@@YAXXZ; PDB internal.
inline void global_UnLockIfDictIfNecessary() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC08ACU)));
    target();
}

// RVA 0xC08E0; ?UpdateIfDictCopy@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UpdateIfDictCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC08E0U)));
    return target(self, p0);
}

// RVA 0xC09B4; ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ba922ccafa68bdb5(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC09B4U)));
    target(self);
}

// RVA 0xC0AE4; ?AcceptFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0AE4U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xC0E3C; ?AcceptThirdLeg@SECURITY_CONTEXT@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0E3CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC1204; ?GetAccessToken@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetAccessToken(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1204U)));
    return target(self, p0, p1);
}

// RVA 0xC1318; ?GetDceInfo@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetDceInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1318U)));
    return target(self, p0, p1);
}

// RVA 0xC13E0; ?InqMarshalledTargetInfo@SECURITY_CONTEXT@@QEAAJPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqMarshalledTargetInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC13E0U)));
    return target(self, p0, p1);
}

// RVA 0xC1478; ?VerifyCertificate@SECURITY_CONTEXT@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyCertificate(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1478U)));
    return target(self);
}

// RVA 0xC1594; ?Remove@SID_CACHE@@QEAAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Remove(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1594U)));
    return target(self, p0);
}

// RVA 0xC1644; ?FreeHttpTransportCredentials@@YAXPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_V3_W@@@Z; PDB internal.
inline void global_FreeHttpTransportCredentials(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1644U)));
    target(p0);
}

// RVA 0xC165C; ?LoadHttpExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC165CU)));
    return target();
}

// RVA 0xC16C0; ?LoadHttpTransportInterface@@YAJPEAPEBURPC_CONNECTION_TRANSPORT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpTransportInterface(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC16C0U)));
    return target(p0);
}

// RVA 0xC16F0; ?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC16F0U)));
    return target(self);
}

// RVA 0xC1730; ?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void SVR_BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1730U)));
    target(self, p0);
}

// RVA 0xC1770; ?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1770U)));
    return target(self, p0, p1);
}

// RVA 0xC17D0; ?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC17D0U)));
    return target(self, p0);
}

// RVA 0xC1814; ?InsureRealBindingHandle@SVR_BINDING_HANDLE@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InsureRealBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1814U)));
    return target(self);
}

// RVA 0xC1880; ?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1880U)));
    return target(self, p0);
}

// RVA 0xC18D0; ?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC18D0U)));
    return target(self, p0);
}

// RVA 0xC1920; ?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1920U)));
    return target(self, p0);
}

// RVA 0xC1964; ?ToStaticStringBinding@SVR_BINDING_HANDLE@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStaticStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1964U)));
    return target(self, p0);
}

// RVA 0xC1A80; ?EnableAuditPrivilege@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableAuditPrivilege(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1A80U)));
    return target(p0);
}

// RVA 0xC1BA0; ?GetLogonIdFromToken@@YAHPEAXPEA_J@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLogonIdFromToken(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1BA0U)));
    return target(p0, p1);
}

// RVA 0xC1C6C; ?GetSidFromToken@@YAHPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetSidFromToken(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1C6CU)));
    return target(p0, p1);
}

// RVA 0xC1D60; ?IsAuditPrivilegeEnabled@@YAHHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditPrivilegeEnabled(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1D60U)));
    return target(p0, p1);
}

// RVA 0xC1EC4; ?PrepareForAuditEvent@@YAHHPEAW4_AuditEventPrepareActions@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareForAuditEvent(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1EC4U)));
    return target(p0, p1);
}

// RVA 0xC2030; ?RpcpGenerateInboundRpcCallAudit@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXG11H@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, void* p9, void* p10, std::int32_t p11) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2030U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

// RVA 0xC2134; ?RpcpGenerateInboundRpcCallAudit_new@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXG11H@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit_new(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, void* p9, void* p10, std::int32_t p11) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2134U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

// RVA 0xC23D8; ?RpcpGenerateInboundRpcCallAudit_old@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXGH@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit_old(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::uint16_t p8, std::int32_t p9) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint16_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC23D8U)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

// RVA 0xC263C; ?RpcpGenerateIntegrityViolationAudit@@YAXPEAG0JH@Z; PDB internal.
inline void global_RpcpGenerateIntegrityViolationAudit(void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC263CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC2814; ?RpcpGetSidAndLogonIdFromCurrentThread@@YAHPEAPEAXPEA_J@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpGetSidAndLogonIdFromCurrentThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2814U)));
    return target(p0, p1);
}

// RVA 0xC28A4; ?PrepareCaching@BCache2@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BCache2_PrepareCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC28A4U)));
    return target(self);
}

// RVA 0xC2958; ?PurgeBucket@BCache2Cache@@QEAAXI@Z; PDB internal.
inline void BCache2Cache_PurgeBucket(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2958U)));
    target(self, p0);
}

// RVA 0xC299C; ?UpdateStatsIfNecessary@BCache2Stats@@QEAAXXZ; PDB internal.
inline void BCache2Stats_UpdateStatsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC299CU)));
    target(self);
}

// RVA 0xC2BD0; ?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2BD0U)));
    return target(self);
}

// RVA 0xC2C10; ?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2C10U)));
    return target(self);
}

// RVA 0xC2CD0; ?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2CD0U)));
    return target(self);
}

// RVA 0xC2CE0; ?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2CE0U)));
    return target(self, p0, p1);
}

// RVA 0xC2D00; ?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2D00U)));
    return target(self, p0);
}

// RVA 0xC2D10; ?LrpcRetryEpResolve@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryEpResolve(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2D10U)));
    target(p0);
}

// RVA 0xC2D50; ?LrpcRetryEpResolveFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryEpResolveFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2D50U)));
    return target(p0, p1, p2);
}

// RVA 0xC2DC0; ?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2DC0U)));
    target(self, p0);
}

// RVA 0xC2DE0; ?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2DE0U)));
    target(self, p0);
}

// RVA 0xC2E00; ?SafeFreeNormalizedIo@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_SafeFreeNormalizedIo(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2E00U)));
    target(self);
}

// RVA 0xC2F20; ?GetMachineAccountSidWorker@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_GetMachineAccountSidWorker(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2F20U)));
    target(p0);
}

// RVA 0xC2FC0; ?LockUnlockMachineAccountParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockMachineAccountParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2FC0U)));
    target(p0, p1);
}

// RVA 0xC3030; ?LrpcCompleteVerify@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcCompleteVerify(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3030U)));
    target(p0);
}

// RVA 0xC30F0; ?LrpcpMachineAccountProviderInit@@YAKPEAT_RTL_RUN_ONCE@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_LrpcpMachineAccountProviderInit(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC30F0U)));
    return target(p0, p1, p2);
}

// RVA 0xC31A0; ?MachineAccountRetryFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MachineAccountRetryFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC31A0U)));
    return target(p0, p1, p2);
}

// RVA 0xC31F0; ?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC31F0U)));
    target(self, p0);
}

// RVA 0xC3250; ?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_FAST_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3250U)));
    target(self, p0);
}

// RVA 0xC3294; ?NDRSContextEmergencyCleanup@@YAXPEAXPEAU_NDR_SCONTEXT@@P6AX0@Z0H@Z; PDB internal.
inline void global_NDRSContextEmergencyCleanup(void* p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3294U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xC3580; ?NdrFullPointerInsertRefId@@YAXPEAU_FULL_PTR_XLAT_TABLES@@KPEAEPEAX@Z; PE export.
inline void global_NdrFullPointerInsertRefId(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3580U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC3630; ?NdrFullPointerQueryPointer@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAXPEAEEPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryPointer(void* p0, void* p1, void* p2, std::uint8_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3630U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC3800; ?NdrFullPointerQueryRefId@@YAHPEAU_FULL_PTR_XLAT_TABLES@@KEPEAPEAXPEAPEAE@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryRefId(void* p0, std::uint32_t p1, std::uint8_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3800U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC3914; ?NdrpEmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3914U)));
    target(p0, p1, p2);
}

// RVA 0xC39A8; ?NdrpEmbeddedRepeatPointerFree@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC39A8U)));
    return target(p0, p1, p2);
}

// RVA 0xC3AA0; ?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Print(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3AA0U)));
    target(self);
}

// RVA 0xC3D40; ?NdrpSimpleTypeInvalidMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeInvalidMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3D40U)));
    target(p0, p1);
}

// RVA 0xC4220; ?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4220U)));
    target(self, p0);
}

// RVA 0xC423C; ?NdrpEmbeddedRepeatPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC423CU)));
    target(p0, p1, p2);
}

// RVA 0xC4650; ?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4650U)));
    target(self, p0);
}

// RVA 0xC4CD0; ?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4CD0U)));
    target(self, p0);
}

// RVA 0xC4CEC; ?NdrpAreFullPointerFormatsEquivalent@@YAEPEBE0@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_NdrpAreFullPointerFormatsEquivalent(const void* p0, const void* p1) {
    using Fn = std::uint8_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4CECU)));
    return target(p0, p1);
}

// RVA 0xC4D48; ?NdrpUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE1@Z; PDB internal.
inline void global_NdrpUserMarshalUnmarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4D48U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC4E40; ?NdrpXmitOrRepAsPtrUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpXmitOrRepAsPtrUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4E40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xC6644; ?NdrpDataBufferInit@@YAXPEAU_MIDL_ES_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpDataBufferInit(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6644U)));
    target(p0, p1);
}

// RVA 0xC6680; ?NdrpProcHeaderMarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6680U)));
    target(p0);
}

// RVA 0xC6764; ?NdrpProcHeaderMarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6764U)));
    target(p0);
}

// RVA 0xC6858; ?NdrpProcHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6858U)));
    target(p0);
}

// RVA 0xC7450; ?NdrpLogIIDMisMatchEvent@@YAXPEFAU_GUID@@PEAU1@@Z; PDB internal.
inline void global_NdrpLogIIDMisMatchEvent(const void* p0, void* p1) {
    using Fn = void (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7450U)));
    target(p0, p1);
}

// RVA 0xC7574; ?NdrpPrivateAllocate@@YAPEAXPEAU_NDR_ALLOCA_CONTEXT@@I@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpPrivateAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7574U)));
    return target(p0, p1);
}

// RVA 0xC79A0; ?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC79A0U)));
    target(self, p0);
}

// RVA 0xC7C10; ?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7C10U)));
    target(self, p0);
}

// RVA 0xC7CA0; ?NdrUDTSimpleTypeMemsize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrUDTSimpleTypeMemsize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7CA0U)));
    return target(p0, p1);
}

// RVA 0xC7D2C; ?NdrpEmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7D2CU)));
    target(p0, p1);
}

// RVA 0xC7E10; ?NdrpEmbeddedRepeatPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7E10U)));
    target(p0, p1);
}

// RVA 0xC8318; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_04f2c75c2090d51a(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8318U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC8424; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__15686ca7946e9323(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8424U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC8540; ?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_CONVERT_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8540U)));
    target(self, p0);
}

// RVA 0xC8580; ?NdrByteCountPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrByteCountPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8580U)));
    target(p0, p1, p2);
}

// RVA 0xC85C0; ?NdrComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC85C0U)));
    target(p0, p1, p2);
}

// RVA 0xC8660; ?NdrComplexStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8660U)));
    target(p0, p1, p2);
}

// RVA 0xC88D0; ?NdrConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC88D0U)));
    target(p0, p1, p2);
}

// RVA 0xC8940; ?NdrConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8940U)));
    target(p0, p1, p2);
}

// RVA 0xC89B0; ?NdrConformantStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC89B0U)));
    target(p0, p1, p2);
}

// RVA 0xC8B50; ?NdrConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8B50U)));
    target(p0, p1, p2);
}

// RVA 0xC8BC0; ?NdrContextHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrContextHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8BC0U)));
    target(p0, p1, p2);
}

// RVA 0xC8C00; ?NdrEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8C00U)));
    target(p0, p1, p2);
}

// RVA 0xC8C20; ?NdrFixedArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrFixedArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8C20U)));
    target(p0, p1, p2);
}

// RVA 0xC8CE0; ?NdrInterfacePointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrInterfacePointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8CE0U)));
    target(p0, p1, p2);
}

// RVA 0xC8DC0; ?NdrNonConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8DC0U)));
    target(p0, p1, p2);
}

// RVA 0xC8FA0; ?NdrNonEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8FA0U)));
    target(p0, p1, p2);
}

// RVA 0xC8FD0; ?NdrPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8FD0U)));
    target(p0, p1, p2);
}

// RVA 0xC9040; ?NdrSimpleStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSimpleStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9040U)));
    target(p0, p1, p2);
}

// RVA 0xC90D0; ?NdrSupplementConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSupplementConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC90D0U)));
    target(p0, p1, p2);
}

// RVA 0xC9120; ?NdrUDTSimpeTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUDTSimpeTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9120U)));
    target(p0, p1, p2);
}

// RVA 0xC9170; ?NdrUserMarshalConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUserMarshalConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9170U)));
    target(p0, p1, p2);
}

// RVA 0xC9280; ?NdrVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9280U)));
    target(p0, p1, p2);
}

// RVA 0xC9370; ?NdrXmitOrRepAsConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrXmitOrRepAsConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9370U)));
    target(p0, p1, p2);
}

// RVA 0xC93C8; ?NdrpArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEJE@Z; PDB internal.
inline void global_NdrpArrayConvert(void* p0, const void* p1, std::int32_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC93C8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9630; ?NdrpComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9630U)));
    target(p0, p1, p2);
}

// RVA 0xC9890; ?NdrpConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9890U)));
    target(p0, p1, p2);
}

// RVA 0xC9940; ?NdrpConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9940U)));
    target(p0, p1, p2);
}

// RVA 0xC9A24; ?NdrpEmbeddedPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerConvert(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9A24U)));
    target(p0, p1);
}

// RVA 0xC9AD8; ?NdrpEmbeddedRepeatPointerConvert@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerConvert(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9AD8U)));
    return target(p0, p1);
}

// RVA 0xC9BA0; ?NdrpPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvert(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9BA0U)));
    target(p0, p1, p2);
}

// RVA 0xC9BD0; ?NdrpPointerConvertInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvertInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9BD0U)));
    target(p0, p1, p2);
}

// RVA 0xC9CA0; ?NdrpRangeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpRangeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9CA0U)));
    target(p0, p1, p2);
}

// RVA 0xC9CCC; ?NdrpStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE1E@Z; PDB internal.
inline void global_NdrpStructConvert(void* p0, const void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9CCCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9F10; ?NdrpSystemHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpSystemHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9F10U)));
    target(p0, p1, p2);
}

// RVA 0xC9F48; ?NdrpUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEEE@Z; PDB internal.
inline void global_NdrpUnionConvert(void* p0, const void* p1, std::uint8_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9F48U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCA354; ?NdrShallowCopyInterpreterInfo@@YAJKPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrShallowCopyInterpreterInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA354U)));
    return target(p0, p1, p2);
}

// RVA 0xCA804; ?SetAllocContext@@YAXPEAU_ALLOCATION_CONTEXT@@@Z; PDB internal.
inline void global_SetAllocContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA804U)));
    target(p0);
}

// RVA 0xCADF0; ?NdrpArrayElements@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayElements(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCADF0U)));
    return target(p0, p1, p2);
}

// RVA 0xCAED0; ?NdrpSkipPointerLayout@@YAPEBEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpSkipPointerLayout(const void* p0) {
    using Fn = const void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAED0U)));
    return target(p0);
}

// RVA 0xCAF24; ?NdrpStringStructLen@@YAJPEAEJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpStringStructLen(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAF24U)));
    return target(p0, p1);
}

// RVA 0xCAFB0; ?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAFB0U)));
    target(self, p0);
}

// RVA 0xCAFF0; ?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAFF0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCB0D0; ?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB0D0U)));
    target(self, p0, p1);
}

// RVA 0xCB180; ?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB180U)));
    return target(self);
}

// RVA 0xCB1A0; ?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER32_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB1A0U)));
    return target(self);
}

// RVA 0xCB200; ?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER32_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB200U)));
    return target(self);
}

// RVA 0xCB220; ?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB220U)));
    return target(self);
}

// RVA 0xCB220; ?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB220U)));
    return target(self);
}

// RVA 0xCB230; ?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB230U)));
    return target(self);
}

// RVA 0xCB260; ?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB260U)));
    return target(self);
}

// RVA 0xCB270; ?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB270U)));
    return target(self);
}

// RVA 0xCB270; ?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB270U)));
    return target(self);
}

// RVA 0xCB290; ?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB290U)));
    target(self, p0);
}

// RVA 0xCB350; ?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB350U)));
    target(self, p0, p1);
}

// RVA 0xCB3D0; ?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB3D0U)));
    target(self, p0, p1, p2);
}

// RVA 0xCB4A0; ?NdrAsyncPipeAlloc@@YAJPEADKPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB4A0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCB4E0; ?NdrAsyncPipePull@@YAJPEADPEAXKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB4E0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCB550; ?NdrAsyncPipePush@@YAJPEADPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB550U)));
    return target(p0, p1, p2);
}

// RVA 0xCB584; ?NdrPartialReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_NdrPartialReceive(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB584U)));
    target(p0, p1, p2);
}

// RVA 0xCB610; ?NdrPipeAlloc@@YAXPEADKPEAPEAXPEAK@Z; PDB internal.
inline void global_NdrPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB610U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCB6C0; ?NdrPipePull@@YAXPEADPEAXKPEAK@Z; PDB internal.
inline void global_NdrPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB6C0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCB800; ?NdrPipePush@@YAXPEADPEAXK@Z; PDB internal.
inline void global_NdrPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB800U)));
    target(p0, p1, p2);
}

// RVA 0xCBA78; ?NdrPipeSendReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrPipeSendReceive(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBA78U)));
    target(p0, p1);
}

// RVA 0xCBBE4; ?NdrReadPipeElements@@YAHPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrReadPipeElements(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBBE4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCBDB4; ?NdrpAsyncHandlePipeError@@YAXPEAXJ@Z; PDB internal.
inline void global_NdrpAsyncHandlePipeError(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBDB4U)));
    target(p0, p1);
}

// RVA 0xCBE7C; ?NdrpPipeElementBufferSize@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpPipeElementBufferSize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBE7CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xCBF18; ?NdrpPipeElementConvertAndUnmarshal@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpPipeElementConvertAndUnmarshal(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBF18U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCC018; ?NdrpPullPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPullPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC018U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xCC1B0; ?NdrpPushPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPushPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC1B0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCC518; ?NdrpReadPipeElementsFromBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpReadPipeElementsFromBuffer(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC518U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCC940; ?NdrpVerifyPipe@@YAXPEAX@Z; PDB internal.
inline void global_NdrpVerifyPipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC940U)));
    target(p0);
}

// RVA 0xCC9D0; ?ResetToDispatchBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_ResetToDispatchBuffer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC9D0U)));
    target(p0, p1);
}

// RVA 0xCC9F0; ?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC9F0U)));
    return target(self, p0, p1);
}

// RVA 0xCCA90; ?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCA90U)));
    target(self, p0, p1, p2);
}

// RVA 0xCCB60; ?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCB60U)));
    return target(self);
}

// RVA 0xCCB60; ?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCB60U)));
    return target(self, p0, p1);
}

// RVA 0xCCB6C; ?NdrpEmbeddedRepeatPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCB6CU)));
    return target(p0, p1, p2);
}

// RVA 0xCCC70; ?NdrConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCC70U)));
    target(p0, p1, p2);
}

// RVA 0xCCCF0; ?NdrConformantVaryingStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCCF0U)));
    target(p0, p1, p2);
}

// RVA 0xCCDB0; ?NdrSimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCDB0U)));
    target(p0, p1, p2);
}

// RVA 0xCCE14; ?NdrpEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCE14U)));
    target(p0, p1, p2);
}

// RVA 0xCCEAC; ?NdrpEmbeddedPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCEACU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCCFE4; ?NdrpEmbeddedRepeatPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCFE4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCD140; ?cvt_vax_f_to_ieee_single@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_f_to_ieee_single(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD140U)));
    target(p0, p1, p2);
}

// RVA 0xCD39C; ?cvt_ibm_d_to_ieee_double@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_d_to_ieee_double(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD39CU)));
    target(p0);
}

// RVA 0xCD474; ?cvt_ibm_f_to_ieee_single@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_f_to_ieee_single(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD474U)));
    target(p0);
}

// RVA 0xCD500; ?cvt_vax_g_to_ieee_double@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_g_to_ieee_double(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD500U)));
    target(p0, p1, p2);
}

// RVA 0xCD7E0; ?BASE_CONNECTION__Initialize@@YAXPEAVBASE_CONNECTION@@@Z; PDB internal.
inline void global_BASE_CONNECTION__Initialize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD7E0U)));
    target(p0);
}

// RVA 0xCD830; ?BASE_CONNECTION__ProcessRead@@YAJPEAVBASE_CONNECTION@@KPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BASE_CONNECTION__ProcessRead(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD830U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCD840; ?I_RpcInitHttpImports@@YAXPEAU_RUNTIME_IMPORT_TABLE@@@Z; PE export.
inline void global_I_RpcInitHttpImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCD840U)));
    target(p0);
}

// RVA 0xCDDA0; ?InitializeIfNecessaryExp@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeIfNecessaryExp() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDDA0U)));
    return target();
}

// RVA 0xCDDC0; ?RpcpErrorAddRecord_LPWSTR_ULONG@@YAXKKGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_LPWSTR_ULONG(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDDC0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCDDD0; ?RpcpTestThreadHoldsParentLock@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpTestThreadHoldsParentLock() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDDD0U)));
    return target();
}

// RVA 0xCDDF0; ?SAN_CONNECTION__SANReceive@@YAJPEAVSAN_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANReceive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDDF0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xCDE00; ?TransportProtocol__AddObjectToProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE00U)));
    target(p0);
}

// RVA 0xCDE10; ?TransportProtocol__RemoveObjectFromProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE10U)));
    target(p0);
}

// RVA 0xCDE20; ?WS_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE20U)));
    return target(p0);
}

// RVA 0xCDE20; ?WS_CONNECTION__Abort@@YAJPEAVWS_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE20U)));
    return target(p0);
}

// RVA 0xCDE2C; ?FunctionalProtocolDetected@TransportProtocol@@SAXH@Z; PDB internal.
inline void TransportProtocol_FunctionalProtocolDetected(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDE2CU)));
    target(p0);
}

// RVA 0xCDF38; ?HVSOCKET_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_BuildAddressVector(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDF38U)));
    return target(p0);
}

// RVA 0xCE0B0; ?HVSOCKET_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE0B0U)));
    return target(p0, p1);
}

// RVA 0xCE0D0; ?HVSOCKET_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE0D0U)));
    return target(p0, p1);
}

// RVA 0xCE11C; ?HVSOCKET_ResolveServerEndpoint@@YAJPEAGPEATWS_SOCKADDR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveServerEndpoint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE11CU)));
    return target(p0, p1);
}

// RVA 0xCE210; ?HVSOCKET_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE210U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xCE304; ?IP_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@KPEAGPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IP_BuildAddressVector(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE304U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCE57C; ?Lock@KASettings@@QEAAXXZ; PDB internal.
inline void KASettings_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE57CU)));
    target(self);
}

// RVA 0xCE5C0; ?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE5C0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xCE5E0; ?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE5E0U)));
    return target(self, p0, p1);
}

// RVA 0xCE6E0; ?TCP_CompareResolverHint@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_CompareResolverHint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE6E0U)));
    return target(p0, p1);
}

// RVA 0xCE730; ?TCP_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE730U)));
    return target(p0, p1);
}

// RVA 0xCE750; ?TCP_QueryClientIpAddress@@YAJPEAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientIpAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE750U)));
    return target(p0, p1);
}

// RVA 0xCE790; ?TCP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE790U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xCE7D0; ?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE7D0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xCE800; ?WS_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE800U)));
    target(p0);
}

// RVA 0xCE850; ?WS_ConvertClientAddress@@YAJPEBUsockaddr@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ConvertClientAddress(const void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE850U)));
    return target(p0, p1, p2);
}

// RVA 0xCE9A4; ?WS_DeactivateAddress@@YAXPEAUWS_ADDRESS@@@Z; PDB internal.
inline void global_WS_DeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE9A4U)));
    target(p0);
}

// RVA 0xCEB00; ?WS_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_WS_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEB00U)));
    return target(p0);
}

// RVA 0xCEB20; ?WS_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEB20U)));
    return target(p0);
}

// RVA 0xCEC44; ?WS_ReactivateAddress@@YAJPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ReactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEC44U)));
    return target(p0);
}

// RVA 0xCED00; ?WS_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCED00U)));
    target(p0);
}

// RVA 0xCED70; ?WS_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCED70U)));
    target(p0);
}

// RVA 0xCEE60; ?WS_ServerCompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerCompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEE60U)));
    target(p0);
}

// RVA 0xCEFB0; ?CO_RecvInlineCompletion@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_RecvInlineCompletion(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEFB0U)));
    target(p0, p1);
}

// RVA 0xCEFE0; ?ReleasePartialReceiveReserveIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveReserveIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCEFE0U)));
    target(self);
}

// RVA 0xCF070; ?CO_NmpDirectConnectThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_NmpDirectConnectThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF070U)));
    target(p0, p1);
}

// RVA 0xCF0A0; ?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF0A0U)));
    target(self);
}

// RVA 0xCF100; ?NMP_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF100U)));
    target(p0);
}

// RVA 0xCF130; ?NMP_CompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF130U)));
    target(p0);
}

// RVA 0xCF310; ?NMP_ConnectionQueryClientTransportSecId@@YAJPEAXPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientTransportSecId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF310U)));
    return target(p0, p1);
}

// RVA 0xCF340; ?NMP_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF340U)));
    return target(p0);
}

// RVA 0xCF350; ?NMP_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF350U)));
    return target(p0);
}

// RVA 0xCF450; ?NMP_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF450U)));
    target(p0);
}

// RVA 0xCF470; ?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF470U)));
    target(self);
}

// RVA 0xCF550; ?COMMON_ServerCompleteListen@@YAXPEAX@Z; PDB internal.
inline void global_COMMON_ServerCompleteListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF550U)));
    target(p0);
}

// RVA 0xCF580; ?ConvertAndSaveHelper@@YAHPEAUVER_INDICES_SETTINGS@@PEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertAndSaveHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF580U)));
    return target(p0, p1);
}

// RVA 0xCF6B0; ?GetIpAddrTableHelper@@YAKPEAPEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetIpAddrTableHelper(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF6B0U)));
    return target(p0);
}

// RVA 0xCF7BC; ?CancelAddressChangeRequestIfNecessary@TransportProtocol@@AEAAXHH@Z; PDB internal.
inline void TransportProtocol_CancelAddressChangeRequestIfNecessary(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF7BCU)));
    target(self, p0, p1);
}

// RVA 0xCF840; ?DoesAddressSocketHaveAddress@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_DoesAddressSocketHaveAddress(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF840U)));
    return target(self, p0);
}

// RVA 0xCF934; ?FirewallTableNeedsUpdating@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_FirewallTableNeedsUpdating(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF934U)));
    return target(self);
}

// RVA 0xCF954; ?InitNewAddresses@TransportProtocol@@QEAAXH@Z; PDB internal.
inline void TransportProtocol_InitNewAddresses(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF954U)));
    target(self, p0);
}

// RVA 0xCFA60; ?IsAddressChangeFnDefined@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeFnDefined(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFA60U)));
    return target(self);
}

// RVA 0xCFA88; ?IsAddressChangeMonitoringOn@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeMonitoringOn(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFA88U)));
    return target(self, p0);
}

// RVA 0xCFABC; ?MirrorProtocolState@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_MirrorProtocolState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFABCU)));
    target(self, p0);
}

// RVA 0xCFB10; ?MonitorFunctionalProtocolForAddressChange@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_MonitorFunctionalProtocolForAddressChange(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFB10U)));
    return target(self, p0);
}

// RVA 0xCFB78; ?OpenAddressChangeRequestSocket@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_OpenAddressChangeRequestSocket(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFB78U)));
    return target(self, p0);
}

// RVA 0xCFC40; ?RestartProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_RestartProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFC40U)));
    target(self, p0);
}

// RVA 0xCFCA8; ?ResubmitQueriesIfNecessary@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_ResubmitQueriesIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFCA8U)));
    return target();
}

// RVA 0xCFDF8; ?SetStateToLoadedAndMonitorProtocolIfNecessary@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_SetStateToLoadedAndMonitorProtocolIfNecessary(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFDF8U)));
    target(self, p0);
}

// RVA 0xCFE34; ?SubmitAddressChangeQuery@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_SubmitAddressChangeQuery(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFE34U)));
    return target(self);
}

// RVA 0xCFF04; ?UnloadProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_UnloadProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF04U)));
    target(self, p0);
}

// RVA 0xCFFAC; ?VerifyProtocolIsFunctional@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_VerifyProtocolIsFunctional(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFFACU)));
    return target(self, p0);
}

// RVA 0xD0060; ?FixupFloorForMac@@YAJPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixupFloorForMac(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0060U)));
    return target(p0, p1);
}

// RVA 0xD0138; ?GenerateSectionName@@YAXPEAGHKPEAK@Z; PDB internal.
inline void global_GenerateSectionName(void* p0, std::int32_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0138U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD02A0; ?CloseDbgSection@@YAXPEAX0@Z; PDB internal.
inline void global_CloseDbgSection(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD02A0U)));
    target(p0, p1);
}

// RVA 0xD02E0; ?Ndr64MesTypeFree@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeFree(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD02E0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD0E40; ?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0E40U)));
    target(self, p0);
}

// RVA 0xD0E80; ?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0E80U)));
    target(self, p0);
}

// RVA 0xD0EE0; ?Ndr64EmbeddedXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0EE0U)));
    target(p0, p1);
}

// RVA 0xD0EF0; ?Ndr64TopLevelPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0EF0U)));
    target(p0, p1);
}

// RVA 0xD0F60; ?Ndr64TopLevelUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0F60U)));
    target(p0, p1);
}

// RVA 0xD0F70; ?Ndr64TopLevelXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0F70U)));
    target(p0, p1);
}

// RVA 0xD0F80; ?Ndr64XmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0F80U)));
    target(p0, p1, p2);
}

// RVA 0xD1054; ?Ndr64pEnquePointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1054U)));
    target(p0, p1, p2);
}

// RVA 0xD1180; ?Ndr64XmitOrRepAsFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1180U)));
    target(p0, p1, p2);
}

// RVA 0xD11D0; ?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD11D0U)));
    target(self, p0);
}

// RVA 0xD1210; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1210U)));
    target(self, p0);
}

// RVA 0xD1230; ?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1230U)));
    target(self, p0, p1, p2);
}

// RVA 0xD1300; ?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1300U)));
    return target(self);
}

// RVA 0xD1320; ?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER64_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1320U)));
    return target(self);
}

// RVA 0xD1380; ?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER64_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1380U)));
    return target(self);
}

// RVA 0xD1390; ?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1390U)));
    return target(self);
}

// RVA 0xD13C0; ?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD13C0U)));
    target(self, p0);
}

// RVA 0xD1440; ?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1440U)));
    target(self, p0, p1);
}

// RVA 0xD14B0; ?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD14B0U)));
    target(self, p0, p1);
}

// RVA 0xD1530; ?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1530U)));
    target(self, p0, p1, p2);
}

// RVA 0xD15F0; ?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD15F0U)));
    return target(self, p0, p1);
}

// RVA 0xD1650; ?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1650U)));
    target(self, p0, p1, p2);
}

// RVA 0xD1710; ?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1710U)));
    return target(self, p0, p1);
}

// RVA 0xD1790; ?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1790U)));
    target(self, p0);
}

// RVA 0xD17B0; ?Ndr64EmbeddedXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD17B0U)));
    target(p0, p1, p2);
}

// RVA 0xD17C0; ?Ndr64TopLevelXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD17C0U)));
    target(p0, p1, p2);
}

// RVA 0xD17D0; ?Ndr64XmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD17D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD1950; ?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1950U)));
    target(self, p0);
}

// RVA 0xD1970; ?Ndr64EmbeddedXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1970U)));
    target(p0, p1, p2);
}

// RVA 0xD1980; ?Ndr64TopLevelXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1980U)));
    target(p0, p1, p2);
}

// RVA 0xD1990; ?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1990U)));
    target(self, p0);
}

// RVA 0xD19B0; ?Ndr64EmbeddedXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD19B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD19D0; ?Ndr64TopLevelXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD19D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD19EC; ?Ndr64UserMarshallPointeeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_N@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeUnmarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD19ECU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD1AB8; ?Ndr64UserMarshallUnmarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_N@Z; PDB internal.
inline void global_Ndr64UserMarshallUnmarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1AB8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD1BBC; ?Ndr64XmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1BBCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD1E80; ?Ndr64pAreFullPointerFormatsEquivalent@@YAEPEBX0@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_Ndr64pAreFullPointerFormatsEquivalent(const void* p0, const void* p1) {
    using Fn = std::uint8_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1E80U)));
    return target(p0, p1);
}

// RVA 0xD1ED0; ?Ndr64ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1ED0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD1F70; ?Ndr64ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1F70U)));
    return target(p0, p1, p2);
}

// RVA 0xD2164; ?GetSelectiveBindingIndices@@YAKKPEAXPEAKPEAPEAUVER_INDICES_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingIndices(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2164U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD21FC; ?GetSelectiveBindingSubnets@@YAKKPEAXPEAKPEAPEAUVER_SUBNETS_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSubnets(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD21FCU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD226C; ?NextIndex@@YAKPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NextIndex(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD226CU)));
    return target(p0);
}

// RVA 0xD22A0; ?SetSelectiveBindingBuffer@@YAKKPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingBuffer(std::uint32_t p0, void* p1) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD22A0U)));
    return target(p0, p1);
}

// RVA 0xD2354; ?SetSelectiveBindingSubnets@@YAKKPEAKH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingSubnets(std::uint32_t p0, void* p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2354U)));
    return target(p0, p1, p2);
}

// RVA 0xD23E4; ?SqmSelectiveBindingUsage@@YAXXZ; PDB internal.
inline void global_SqmSelectiveBindingUsage() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD23E4U)));
    target();
}

// RVA 0xD2494; ?ConvertProtocolIdToString@@YAPEAGK@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertProtocolIdToString(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2494U)));
    return target(p0);
}

// RVA 0xD24E0; ?DbgPrintUUID@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_DbgPrintUUID(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD24E0U)));
    target(p0);
}

// RVA 0xD25A4; ?DuplicateStringA@@YAPEADPEBD@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateStringA(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD25A4U)));
    return target(p0);
}

// RVA 0xD260C; ?RPC_STATUSFromHRESULT@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_STATUSFromHRESULT(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD260CU)));
    return target(p0);
}

// RVA 0xD2678; ?PutOnFrontOfQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnFrontOfQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2678U)));
    return target(self, p0, p1);
}

// RVA 0xD2724; ?ValidatePContextList@@YAJPEAUp_cont_list_t@@KP6AJPEAXPEBU_RPC_SYNTAX_IDENTIFIER@@@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePContextList(void* p0, std::uint32_t p1, const void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2724U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD29AC; ?CompRpcpErrorAddRecord@@YAXKKGK@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_3(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD29ACU)));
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

// RVA 0xD9C80; ?Ndr64ClientInitialize@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUBLESS_PROXY_INFO@@I@Z; PDB internal.
inline void global_Ndr64ClientInitialize(void* p0, void* p1, const void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9C80U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD9FE0; ?Ndr64ServerInitialize@@YAPEAEPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ServerInitialize(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9FE0U)));
    return target(p0, p1, p2);
}

// RVA 0xDA130; ?Ndr64AsyncServerWorker@@YAXPEAU_RPC_MESSAGE@@K@Z; PDB internal.
inline void global_Ndr64AsyncServerWorker(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA130U)));
    target(p0, p1);
}

// RVA 0xDA6D4; ?Ndr64pCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA6D4U)));
    return target(p0, p1, p2);
}

// RVA 0xDAA74; ?Ndr64pCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAA74U)));
    return target(p0, p1, p2);
}

// RVA 0xDAC20; ?Ndr64pCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_Ndr64pCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAC20U)));
    target(p0, p1, p2);
}

// RVA 0xDACD0; ?Ndr64ClearOutParameters@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAE@Z; PDB internal.
inline void global_Ndr64ClearOutParameters(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDACD0U)));
    target(p0, p1, p2);
}

// RVA 0xDADE4; ?Ndr64pAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDADE4U)));
    return target(p0, p1, p2, p3);
}

} // namespace windissect_calls
