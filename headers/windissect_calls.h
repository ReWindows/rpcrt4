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
if (live_timestamp != 4048768571U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "ce4d148f623b3dfc2b8a42074257e9d8765b67e37338ed4713bd5de20e2ba4f7"; }

// RVA 0x1008; ?NdrpRegisterAsyncHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAX@Z; PDB internal.
inline void global_NdrpRegisterAsyncHandle(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1008U)));
    target(p0, p1);
}

// RVA 0x102C; ?NdrpInitializeAsyncMsg@@YAJPEAXPEAU_NDR_ASYNC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpInitializeAsyncMsg(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x102CU)));
    return target(p0, p1);
}

// RVA 0x1DE0; ?NdrAsyncSend@@YAXPEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
inline void global_NdrAsyncSend(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1DE0U)));
    target(p0, p1);
}

// RVA 0x1E08; ?NdrpCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E08U)));
    return target(p0, p1, p2);
}

// RVA 0x1FFC; ?NdrpFreeAsyncMsg@@YAXPEAU_NDR_ASYNC_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeAsyncMsg(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1FFCU)));
    target(p0);
}

// RVA 0x210C; ?NdrpFreeAsyncHandleAndMessage@@YAXPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
inline void global_NdrpFreeAsyncHandleAndMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x210CU)));
    target(p0);
}

// RVA 0x21A4; ?NdrpValidateAsyncHandle@@YAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateAsyncHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21A4U)));
    return target(p0);
}

// RVA 0x21CC; ?Ndr64pCompleteAsyncCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21CCU)));
    return target(p0, p1, p2);
}

// RVA 0x22E0; ?NdrpCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x22E0U)));
    return target(p0, p1, p2);
}

// RVA 0x245C; ?NdrLastAsyncReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrLastAsyncReceive(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x245CU)));
    target(p0);
}

// RVA 0x29C8; ?NdrValidateBoth@@YAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrValidateBoth(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29C8U)));
    return target(p0);
}

// RVA 0x3324; ?NdrpAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3324U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x3430; ?Ndr64ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3430U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x3540; ?Find@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Find(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3540U)));
    return target(self, p0);
}

// RVA 0x356C; ?Delete@SIMPLE_DICT2@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Delete(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x356CU)));
    return target(self, p0);
}

// RVA 0x35A8; ?Insert@SIMPLE_DICT2@@QEAAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SIMPLE_DICT2_Insert(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35A8U)));
    return target(self, p0, p1);
}

// RVA 0x3620; ?I_RpcAPCRoutine@@YAXPEAX00@Z; PDB internal.
inline void global_I_RpcAPCRoutine(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3620U)));
    target(p0, p1, p2);
}

// RVA 0x38CC; ?NdrpProcHeaderMarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38CCU)));
    target(p0);
}

// RVA 0x3AB0; ?ThreadHandle@THREAD@@QEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* THREAD_ThreadHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AB0U)));
    return target(self);
}

// RVA 0x3AE0; ?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AE0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x3B60; ?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B60U)));
    return target(self, p0);
}

// RVA 0x3B80; ?ProcessCausalFlowGapThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessCausalFlowGapThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B80U)));
    target(p0, p1);
}

// RVA 0x3BD0; ?ProcessCausalFlowGapSingle@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOW_ELEMENT@@HPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapSingle(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BD0U)));
    target(self, p0, p1, p2);
}

// RVA 0x3C74; ?RecordGapInFlow@LRPC_SCAUSAL_FLOW@@QEAAJKPEAVLRPC_SASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordGapInFlow(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C74U)));
    return target(self, p0, p1);
}

// RVA 0x3D80; ?LrpcClientHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcClientHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D80U)));
    target(p0, p1, p2);
}

// RVA 0x3D98; ?AckCallsWithPendingBrokenFlowAck@LRPC_CASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@PEAH@Z; PDB internal.
inline void LRPC_CASSOCIATION_AckCallsWithPendingBrokenFlowAck(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D98U)));
    target(self, p0, p1);
}

// RVA 0x3F10; ?I_RpcOpenClientThread@@YAJPEAXKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcOpenClientThread(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F10U)));
    return target(p0, p1, p2);
}

// RVA 0x3FF0; ?NdrpPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpPointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3FF0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x45D0; ?LrpcServerHandleBrokenFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45D0U)));
    target(p0, p1, p2);
}

// RVA 0x45E0; ?ProcessCausalFlowGapBatch@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_ProcessCausalFlowGapBatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45E0U)));
    target(self, p0);
}

// RVA 0x4750; ?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4750U)));
    target(self, p0);
}

// RVA 0x4784; ?SignalBrokenFlow@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4784U)));
    target(self, p0);
}

// RVA 0x4880; ?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4880U)));
    target(self, p0);
}

// RVA 0x48A0; ?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_BROKEN_FLOW_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48A0U)));
    target(self);
}

// RVA 0x48A0; ?FreeObject@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48A0U)));
    target(self);
}

// RVA 0x48D0; ?LrpcEpResolveCompleteRoutine@@YAXPEAVEP_LOOKUP@@@Z; PDB internal.
inline void global_LrpcEpResolveCompleteRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48D0U)));
    target(p0);
}

// RVA 0x48E8; ?ResolveEndpointComplete@LRPC_BASE_BINDING_HANDLE@@QEAAXJ@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_ResolveEndpointComplete(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48E8U)));
    target(self, p0);
}

// RVA 0x49B0; ?CompletionListNeedsActivating@LRPC_ADDRESS@@QEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompletionListNeedsActivating(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49B0U)));
    target(self);
}

// RVA 0x4B84; ?AddAddressToLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_AddAddressToLrpcAddressList(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B84U)));
    target(self);
}

// RVA 0x4C00; ?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C00U)));
    return target(self);
}

// RVA 0x4C7C; ?GetSelectiveBindingSettings@@YAKPEAW4SB_VER@@PEAKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSettings(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C7CU)));
    return target(p0, p1, p2);
}

// RVA 0x4D34; ?FreeCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_FreeCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D34U)));
    target(self);
}

// RVA 0x4DE8; ?RemoveCredentialsFromCache@@YAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RemoveCredentialsFromCache(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DE8U)));
    return target(p0);
}

// RVA 0x4E70; ?FreeOldSid@LPC_NORMALIZED_SID@@AEAAXXZ; PDB internal.
inline void LPC_NORMALIZED_SID_FreeOldSid(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E70U)));
    target(self);
}

// RVA 0x4E98; ?NormalizeServerSid@LRPC_BASE_BINDING_HANDLE@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_NormalizeServerSid(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E98U)));
    return target(self, p0);
}

// RVA 0x50B0; ?LrpcPrepareMachineAccountSid@@YAJHPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcPrepareMachineAccountSid(std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50B0U)));
    return target(p0, p1, p2);
}

// RVA 0x521C; ?PrepareMachineAccountSid@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareMachineAccountSid() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x521CU)));
    return target();
}

// RVA 0x5244; ?GetMachineAccountSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetMachineAccountSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5244U)));
    return target(p0);
}

// RVA 0x5308; ?FullReinitSync@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitSync(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5308U)));
    target(self);
}

// RVA 0x5550; ?Add@SID_CACHE@@QEAAJPEBGPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Add(void* self, const void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5550U)));
    return target(self, p0, p1, p2);
}

// RVA 0x5704; ?DuplicateSID@@YAPEAXQEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateSID(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5704U)));
    return target(p0);
}

// RVA 0x5770; ?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5770U)));
    return target(self, p0);
}

// RVA 0x5B1C; ?OsfCreateRpcAddress@@YAPEAVRPC_ADDRESS@@PEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline void* global_OsfCreateRpcAddress(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B1CU)));
    return target(p0);
}

// RVA 0x5CB8; ?LoadableTransportInfo@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadableTransportInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CB8U)));
    return target(p0, p1);
}

// RVA 0x5D58; ?MapProtocol@LOADABLE_TRANSPORT@@QEAAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LOADABLE_TRANSPORT_MapProtocol(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D58U)));
    return target(self, p0, p1);
}

// RVA 0x5E50; ?NMP_ConnectionQueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E50U)));
    return target(p0, p1);
}

// RVA 0x60C8; ?MapProtseq@@YAHPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MapProtseq(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60C8U)));
    return target(p0);
}

// RVA 0x6130; ?InitTransportProtocols@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitTransportProtocols() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6130U)));
    return target();
}

// RVA 0x6224; ?InquireDefaultPrincName@SECURITY_CREDENTIALS@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_InquireDefaultPrincName(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6224U)));
    return target(self, p0);
}

// RVA 0x62CC; ?DereferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_DereferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62CCU)));
    target(self);
}

// RVA 0x63F4; ?ReferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ; PDB internal.
inline void SECURITY_CREDENTIALS_ReferenceCredentials(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63F4U)));
    target(self);
}

// RVA 0x6444; ?FindServerCredentials@@YAJP6AXPEAXPEAGKPEAPEAXPEAJ@Z0KK1PEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindServerCredentials(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6444U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6684; ?AutoRegisterAuthSvc@RPC_SERVER@@QEAAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AutoRegisterAuthSvc(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6684U)));
    return target(self, p0, p1);
}

// RVA 0x672C; ?RpcGetSecurityProviderInfo@@YAJKPEAPEAGPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcGetSecurityProviderInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x672CU)));
    return target(p0, p1, p2);
}

// RVA 0x68FC; ?RpcpGetDefaultSecurityProviderInfo@@YAXXZ; PDB internal.
inline void global_RpcpGetDefaultSecurityProviderInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68FCU)));
    target();
}

// RVA 0x6930; ?GetDefaultLevel@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultLevel() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6930U)));
    return target();
}

// RVA 0x6A64; ?RegisterAuthInformation@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInformation(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A64U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6AD8; ?RegisterAuthInfoHelper@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterAuthInfoHelper(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6CA4; ?FindSecurityPackage@@YAJKKPEAI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FindSecurityPackage(std::uint32_t p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CA4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7084; ?InsureSecuritySupportLoaded@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InsureSecuritySupportLoaded() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7084U)));
    return target();
}

// RVA 0x7124; ?InitSecurityFunctionTable@@YAXPEAU_SECURITY_FUNCTION_TABLE_W@@0PEAVDLL@@@Z; PDB internal.
inline void global_InitSecurityFunctionTable(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7124U)));
    target(p0, p1, p2);
}

// RVA 0x7400; ?Attach@CHeapUnicode@@QEAAJPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapUnicode_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7400U)));
    return target(self, p0);
}

// RVA 0x7970; ?GenerateRandomNumber@@YAJPEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GenerateRandomNumber(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7970U)));
    return target(p0, p1);
}

// RVA 0x7C14; ?UseRpcProtocolSequence@RPC_SERVER@@QEAAJPEAG0I0PEAXKKPEAPEAGHPEAVMTMLinkSymmetric@@PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UseRpcProtocolSequence(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7C14U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x8130; ?LrpcCreateRpcAddress@@YAPEAVRPC_ADDRESS@@XZ; PDB internal.
[[nodiscard]] inline void* global_LrpcCreateRpcAddress() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8130U)));
    return target();
}

// RVA 0x83D8; ?AddAddress@RPC_SERVER@@QEAAHPEAVRPC_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AddAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x83D8U)));
    return target(self, p0);
}

// RVA 0x8428; ?SetEndpointAndStuff@RPC_ADDRESS@@QEAAJPEAG00IIPEAXKKPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SetEndpointAndStuff(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6, std::uint32_t p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8428U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x84BC; ?SameEndpointAndProtocolSequence@RPC_ADDRESS@@QEAAHPEAG00@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameEndpointAndProtocolSequence(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84BCU)));
    return target(self, p0, p1, p2);
}

// RVA 0x8540; ?EquaivalentDynamicEndpoint@RPC_ADDRESS@@QEAAJPEAG0PEAU_SECURITY_DESCRIPTOR@@KPEAVRPCP_INTERFACE_GROUP@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_EquaivalentDynamicEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8540U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x8654; ?OsfDeleteIdleConnections@OSF_CCONNECTION@@SAXXZ; PDB internal.
inline void OSF_CCONNECTION_OsfDeleteIdleConnections() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8654U)));
    target();
}

// RVA 0x86CC; ?FatalLookupErrorEncountered@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_FatalLookupErrorEncountered(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x86CCU)));
    return target(self);
}

// RVA 0x8770; ?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_TransSecondary(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8770U)));
    return target(self, p0, p1);
}

// RVA 0x87D0; ?UnicodeToAnsiString@@YAPEAEPEBGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* global_UnicodeToAnsiString(const void* p0, void* p1) {
    using Fn = void* (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87D0U)));
    return target(p0, p1);
}

// RVA 0x8870; ?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8870U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x89E8; ?EnforceInterfaceSecurityDescriptor@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_EnforceInterfaceSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x89E8U)));
    return target(self, p0);
}

// RVA 0x8D60; ?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D60U)));
    return target(self, p0);
}

// RVA 0x8D94; ?DuplicateDceBinding@DCE_BINDING@@QEAAPEAV1@XZ; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_DuplicateDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x8D94U)));
    return target(self);
}

// RVA 0x9020; ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_ConvertFromString(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9020U)));
    return target(self, p0);
}

// RVA 0x9670; ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_UUID_ConvertToString(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9670U)));
    return target(self, p0);
}

// RVA 0x98C4; ?ActuallySetupAddress@LRPC_ADDRESS@@AEAAJPEAGPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ActuallySetupAddress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x98C4U)));
    return target(self, p0, p1);
}

// RVA 0x9D6C; ?Convert@CNlDelUnicodeAnsi@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CNlDelUnicodeAnsi_Convert(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9D6CU)));
    return target(self);
}

// RVA 0x9DB4; ?W2AAttachHelper@@YAJPEBGPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_W2AAttachHelper(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9DB4U)));
    return target(p0, p1);
}

// RVA 0x9E8C; ?RpcpErrorAddRecord@@YAXKJGPEAG0KK@Z; PDB internal.
inline void global_RpcpErrorAddRecord(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9E8CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x9F9C; ?GetBasicSystemInfo@@YAHPEAUtagBasicSystemInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetBasicSystemInfo(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9F9CU)));
    return target(p0);
}

// RVA 0xA060; ?InitializeRpcAllocator@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcAllocator() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA060U)));
    return target();
}

// RVA 0xA25C; ?RpcpApplyIFEOConfigurations@@YAXXZ; PDB internal.
inline void global_RpcpApplyIFEOConfigurations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA25CU)));
    target();
}

// RVA 0xA2B0; ?NdrpPerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2B0U)));
    return target();
}

// RVA 0xA2C0; ?PerformRpcInitialization@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_PerformRpcInitialization() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA2C0U)));
    return target();
}

// RVA 0xA6C0; ?GetRpcIdleTimerWindow@@YAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetRpcIdleTimerWindow() {
    using Fn = std::uint32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6C0U)));
    return target();
}

// RVA 0xA72C; ?ReadPolicySettings@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPolicySettings() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA72CU)));
    return target();
}

// RVA 0xA8BC; ?GetMaxRpcSize@@YAXXZ; PDB internal.
inline void global_GetMaxRpcSize() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8BCU)));
    target();
}

// RVA 0xA968; ?InitializeRpcProtocolOfsClient@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolOfsClient() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA968U)));
    return target();
}

// RVA 0xAA04; ?InitializeObjectDictionary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeObjectDictionary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA04U)));
    return target();
}

// RVA 0xAA6C; ?InitializeRpcProtocolLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcProtocolLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAA6CU)));
    return target();
}

// RVA 0xAB4C; ?IntLogBase2@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_IntLogBase2(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB4CU)));
    return target(p0);
}

// RVA 0xACC0; ?PerformGarbageCollection@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_PerformGarbageCollection(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACC0U)));
    target(p0, p1, p2);
}

// RVA 0xAE8C; ?Flush@BCACHE@@QEAAXXZ; PDB internal.
inline void BCACHE_Flush(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE8CU)));
    target(self);
}

// RVA 0xAF24; ?OsfDeleteLingeringAssociations@OSF_CASSOCIATION@@SAXXZ; PDB internal.
inline void OSF_CASSOCIATION_OsfDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF24U)));
    target();
}

// RVA 0xB270; ?ExpandToSize@SIMPLE_DICT@@QEAAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_ExpandToSize(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB270U)));
    return target(self, p0);
}

// RVA 0xB330; ?InitializeRpcServer@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeRpcServer() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB330U)));
    return target();
}

// RVA 0xB9D0; ?InitializeDefaultSecurityDescriptor@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeDefaultSecurityDescriptor() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9D0U)));
    return target();
}

// RVA 0xBB18; ?ConvertPublicStringToPrivateString@@YAJPEAGPEAUtagEEUString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB18U)));
    return target(p0, p1);
}

// RVA 0xBBC4; ?RpcpErrorAddRecord@@YAXKJGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_2(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBC4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xBC48; ?BindingAndIfToTower@@YAJPEAX0PEAPEAU_twr_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BindingAndIfToTower(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC48U)));
    return target(p0, p1, p2);
}

// RVA 0xBF58; ?WaitForCalls@RPC_INTERFACE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void RPC_INTERFACE_WaitForCalls(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF58U)));
    target(self, p0);
}

// RVA 0xBFF4; ?UnregisterIf@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@IPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UnregisterIf(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFF4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xC128; ?UnregisterManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UnregisterManagerEpv(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC128U)));
    return target(self, p0, p1);
}

// RVA 0xC230; ?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC230U)));
    return target(self, p0);
}

// RVA 0xC2F0; ?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2F0U)));
    return target(self, p0);
}

// RVA 0xC340; ?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC340U)));
    return target(self, p0);
}

// RVA 0xC8B0; ?StringBindingCompose@DCE_BINDING@@QEAAPEAGPEAVRPC_UUID@@H@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_StringBindingCompose(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8B0U)));
    return target(self, p0, p1);
}

// RVA 0xCC40; ?StringCopyEscapeCharacters@@YAPEAGPEAG0@Z; PDB internal.
[[nodiscard]] inline void* global_StringCopyEscapeCharacters(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC40U)));
    return target(p0, p1);
}

// RVA 0xCCB0; ?StringLengthWithEscape@@YAHPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StringLengthWithEscape(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCCB0U)));
    return target(p0);
}

// RVA 0xCE90; ?NdrpCheckMIDLRobust@@YAKPEBU_MIDL_SERVER_INFO_@@KH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpCheckMIDLRobust(const void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(const void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE90U)));
    return target(p0, p1, p2);
}

// RVA 0xD000; ?RegisterInterface@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAXIIIP6AJ22@Z2PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RegisterInterface(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD000U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xD26C; ?RegisterTypeManager@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_RegisterTypeManager(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD26CU)));
    return target(self, p0, p1);
}

// RVA 0xD388; ?FindOrCreateInterfaceInternal@RPC_SERVER@@AEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAJPEAHPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterfaceInternal(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6, void* p7, void* p8) {
    using Fn = void* (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD388U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xD4FC; ?CheckForRobust@@YAJPEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckForRobust(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4FCU)));
    return target(p0);
}

// RVA 0xD568; ?FindInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindInterface(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD568U)));
    return target(self, p0);
}

// RVA 0xD610; ?LoadFirewallExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD610U)));
    return target();
}

// RVA 0xD86C; ?UpdateRpcInterfaceInformation@RPC_INTERFACE@@QEAAJPEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_UpdateRpcInterfaceInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD86CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xDAB4; ?AlpcConnect@LRPC_CASSOCIATION@@AEAAJHKHPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcConnect(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAB4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xDEA4; ?ResolveEndpoint@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAVLRPC_CLIENT_IO@@PEAU_RPC_CLIENT_INTERFACE@@HK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_ResolveEndpoint(void* self, void* p0, void* p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEA4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xE120; ?Register@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Register(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE120U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xE274; ?SubmitResolveEndpointRequest@LRPC_BASE_BINDING_HANDLE@@QEAAJHPEAUCLIENT_AUTH_INFO@@PEAVRPC_UUID@@PEAU_RPC_CLIENT_INTERFACE@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SubmitResolveEndpointRequest(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE274U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xE3D4; ?ResolveEndpoint@EP_LOOKUP_DATA@@QEAAJPEAG00IKKPEAVRPC_HTTP_RDR_DATA@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ResolveEndpoint(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE3D4U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xE664; ?LookupNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_LookupNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE664U)));
    return target(self);
}

// RVA 0xE914; ?ProcessNextChunk@EP_LOOKUP_DATA@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ProcessNextChunk(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE914U)));
    return target(self);
}

// RVA 0xEA60; ?GetProtseqAndEndpointFromFloor3@@YAJPEFAU_FLOOR_234@@PEAEKPEAPEAD22@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetProtseqAndEndpointFromFloor3(const void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(const void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEA60U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xEC50; ?LrpcTowerExplode@@YAJPEFAU_FLOOR_234@@PEAEKPEAPEAD22@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcTowerExplode(const void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(const void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEC50U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xEDD4; ?Floor0or1ToId@@YAJPEFAU_FLOOR_0OR1@@PEFAU_GENERIC_ID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Floor0or1ToId(const void* p0, const void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xEDD4U)));
    return target(p0, p1);
}

// RVA 0xF238; ?RpcpNormalizeSecurityDescriptor@@YAJPEAXKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNormalizeSecurityDescriptor(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF238U)));
    return target(p0, p1, p2);
}

// RVA 0xF4C4; ?TransformLrpcEndpointToAlpcPortName@@YAJPEAGPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransformLrpcEndpointToAlpcPortName(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF4C4U)));
    return target(p0, p1);
}

// RVA 0xF590; ?DuplicateString3@@YAPEAGPEBG00@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString3(const void* p0, const void* p1, const void* p2) {
    using Fn = void* (*)(const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF590U)));
    return target(p0, p1, p2);
}

// RVA 0xF768; ?RpcpCopySecurityDescriptor@@YAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopySecurityDescriptor(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF768U)));
    return target(p0, p1);
}

// RVA 0xF868; ?LrpcTowerConstruct@@YAJPEADPEFAGPEFAKPEFAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcTowerConstruct(void* p0, const void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF868U)));
    return target(p0, p1, p2);
}

// RVA 0xF944; ?Attach@CHeapAnsi@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t CHeapAnsi_Attach(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xF944U)));
    return target(self, p0);
}

// RVA 0xFCA4; ?ResetLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_ResetLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFCA4U)));
    target(self);
}

// RVA 0xFCE0; ?CommonInit@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_CommonInit(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFCE0U)));
    target(self);
}

// RVA 0xFD90; ?NdrFullPointerQueryPointer@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAXEPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryPointer(void* p0, void* p1, std::uint8_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFD90U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xFF80; ?NdrFullPointerInsertRefId@@YAXPEAU_FULL_PTR_XLAT_TABLES@@KPEAX@Z; PE export.
inline void global_NdrFullPointerInsertRefId(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFF80U)));
    target(p0, p1, p2);
}

// RVA 0x101C4; ?Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__REFID_TO_FULLPTR_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x101C4U)));
    return target(self);
}

// RVA 0x10240; ?Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__FULL_PTR_TO_REFID_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10240U)));
    return target(self);
}

// RVA 0x10350; ?NdrFullPointerQueryRefId@@YAHPEAU_FULL_PTR_XLAT_TABLES@@KEPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerQueryRefId(void* p0, std::uint32_t p1, std::uint8_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10350U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x1046C; ?Ndr64OutInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAPEAE@Z; PDB internal.
inline void global_Ndr64OutInit(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1046CU)));
    target(p0, p1, p2);
}

// RVA 0x10580; ?Ndr64ConformantArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10580U)));
    target(p0, p1);
}

// RVA 0x10690; ?Ndr64pPointerLayoutUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutUnmarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10690U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x118C0; ?Ndr64ConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x118C0U)));
    target(p0, p1);
}

// RVA 0x11A20; ?Ndr64VaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64VaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11A20U)));
    target(p0, p1, p2, p3);
}

// RVA 0x11BB0; ?NdrSupplementUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11BB0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x11C10; ?Ndr64pGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11C10U)));
    return target(p0, p1);
}

// RVA 0x11D40; ?Ndr64ConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11D40U)));
    target(p0, p1, p2, p3);
}

// RVA 0x12940; ?Ndr64ConformantStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12940U)));
    target(p0, p1, p2, p3);
}

// RVA 0x12B40; ?Ndr64ConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12B40U)));
    target(p0, p1, p2, p3);
}

// RVA 0x12ED0; ?NdrpConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantStringUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12ED0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x13370; ?Ndr64ConformantStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13370U)));
    target(p0, p1);
}

// RVA 0x13470; ?Ndr64ConformantVaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13470U)));
    target(p0, p1);
}

// RVA 0x135A0; ?Ndr64pRangeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pRangeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x135A0U)));
    target(p0, p1);
}

// RVA 0x135B0; ?Ndr64EmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x135B0U)));
    target(p0, p1);
}

// RVA 0x13660; ?Ndr64pPointerMemorySizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13660U)));
    target(p0, p1, p2);
}

// RVA 0x13800; ?Ndr64SimpleStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13800U)));
    target(p0, p1);
}

// RVA 0x139A0; ?Ndr64UDTSimpleTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x139A0U)));
    target(p0, p1);
}

// RVA 0x13A40; ?Ndr64UnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnionUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13A40U)));
    target(p0, p1, p2, p3);
}

// RVA 0x13D00; ?Ndr64FixedArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64FixedArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13D00U)));
    target(p0, p1, p2, p3);
}

// RVA 0x13FE0; ?Ndr64ComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexArrayUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13FE0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x146F0; ?Ndr64UDTSimpleTypeUnmarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x146F0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x14880; ?Ndr64FixedArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14880U)));
    target(p0, p1);
}

// RVA 0x14910; ?Ndr64UnionMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64UnionMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14910U)));
    target(p0, p1);
}

// RVA 0x14AF0; ?Ndr64ComplexArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14AF0U)));
    target(p0, p1);
}

// RVA 0x14F3C; ?Ndr64pFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14F3CU)));
    target(p0, p1, p2);
}

// RVA 0x150A0; ?Ndr64ComplexStructMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x150A0U)));
    target(p0, p1);
}

// RVA 0x155E0; ?Ndr64ConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x155E0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x156E0; ?Ndr64pCommonStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBUNDR64_STRING_HEADER_FORMAT@@_NI@Z; PDB internal.
inline void global_Ndr64pCommonStringUnmarshall(void* p0, void* p1, const void* p2, bool p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, bool, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x156E0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x15980; ?Ndr64TopLevelPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x15980U)));
    target(p0, p1, p2, p3);
}

// RVA 0x16540; ?Ndr64ComplexStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64ComplexStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x16540U)));
    target(p0, p1, p2, p3);
}

// RVA 0x17920; ?Ndr64EmbeddedPointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x17920U)));
    target(p0, p1, p2, p3);
}

// RVA 0x18920; ?Ndr64ComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18920U)));
    target(p0, p1, p2);
}

// RVA 0x18D10; ?Ndr64UDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18D10U)));
    target(p0, p1, p2);
}

// RVA 0x18D50; ?Ndr64ComplexStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x18D50U)));
    target(p0, p1, p2);
}

// RVA 0x19560; ?Ndr64pMemoryIncrement@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXH@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64pMemoryIncrement(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19560U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x198F0; ?Ndr64FixedArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x198F0U)));
    target(p0, p1, p2);
}

// RVA 0x19930; ?Ndr64UnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19930U)));
    target(p0, p1, p2);
}

// RVA 0x19C20; ?Ndr64SimpleStructUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SimpleStructUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x19C20U)));
    target(p0, p1, p2, p3);
}

// RVA 0x1A800; ?Ndr64ComplexStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1A800U)));
    target(p0, p1, p2);
}

// RVA 0x1B010; ?NdrpSimpleTypeLongMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeLongMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B010U)));
    target(p0, p1);
}

// RVA 0x1B040; ?NdrpSimpleTypeShortMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeShortMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B040U)));
    target(p0, p1);
}

// RVA 0x1B450; ?NdrpSimpleTypeHyperMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeHyperMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B450U)));
    target(p0, p1);
}

// RVA 0x1B4C0; ?Ndr64TopLevelPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B4C0U)));
    target(p0, p1, p2);
}

// RVA 0x1B600; ?Ndr64UDTSimpleTypeMarshall1@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B600U)));
    target(p0, p1, p2);
}

// RVA 0x1B660; ?Ndr64ComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1B660U)));
    target(p0, p1, p2);
}

// RVA 0x1BBF0; ?Ndr64ComplexStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1BBF0U)));
    target(p0, p1, p2);
}

// RVA 0x1E7C0; ?Ndr64ComplexArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ComplexArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1E7C0U)));
    target(p0, p1, p2);
}

// RVA 0x1EA00; ?Ndr64UnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EA00U)));
    target(p0, p1, p2);
}

// RVA 0x1EB90; ?Ndr64FixedArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1EB90U)));
    target(p0, p1, p2);
}

// RVA 0x1F090; ?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1F090U)));
    target(self, p0);
}

// RVA 0x206F0; ?NdrpComplexArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x206F0U)));
    target(p0, p1, p2);
}

// RVA 0x21230; ?NdrpValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_NdrpValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x21230U)));
    target(p0);
}

// RVA 0x213D0; ?NdrpComplexArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComplexArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x213D0U)));
    target(p0, p1, p2);
}

// RVA 0x23AA0; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__197cd76b05addfb4(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x23AA0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x255A0; ?NdrpConformantArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x255A0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x25BF0; ?NdrpComplexArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpComplexArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x25BF0U)));
    return target(p0, p1);
}

// RVA 0x260C0; ?NdrpComplexArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpComplexArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x260C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x27F90; ?NdrConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x27F90U)));
    target(p0, p1, p2);
}

// RVA 0x28810; ?NdrpRangeMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x28810U)));
    return target(p0, p1, p2);
}

// RVA 0x290E0; ?NdrMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x290E0U)));
    return target(p0, p1, p2);
}

// RVA 0x29300; ?Ndr64MarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64MarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29300U)));
    target(p0, p1, p2);
}

// RVA 0x297D0; ?ExplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ExplicitBindHandleMgr(const void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void* (*)(const void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x297D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x299B0; ?FinishUsingContextHandle@@YAXPEAVSCALL@@PEAVServerContextHandle@@H@Z; PDB internal.
inline void global_FinishUsingContextHandle(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x299B0U)));
    target(p0, p1, p2);
}

// RVA 0x29D74; ?NdrpUnionUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE2@Z; PDB internal.
inline void global_NdrpUnionUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, const void* p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x29D74U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x2A640; ?NdrPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A640U)));
    target(p0, p1, p2);
}

// RVA 0x2A6F0; ?NdrUnmarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUnmarshallHandle(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2A6F0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x2AB40; ?Ndr64UnmarshallHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UnmarshallHandle(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2AB40U)));
    target(p0, p1, p2, p3);
}

// RVA 0x2B534; ?GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B534U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x2B62C; ?Ndr64ContextHandleInitialize@@YAPEAU<unnamed-type-NDR_SCONTEXT>@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ContextHandleInitialize(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B62CU)));
    return target(p0, p1);
}

// RVA 0x2B7F8; ?NdrpUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEPEAK@Z; PDB internal.
inline void global_NdrpUserMarshalMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2B7F8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x2BA00; ?NdrSupplementMarshal@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSupplementMarshal(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BA00U)));
    return target(p0, p1, p2);
}

// RVA 0x2BAA0; ?NdrpConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BAA0U)));
    target(p0, p1, p2);
}

// RVA 0x2BBD0; ?Ndr64SupplementMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BBD0U)));
    target(p0, p1, p2);
}

// RVA 0x2BC30; ?Ndr64SupplementUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SupplementUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BC30U)));
    target(p0, p1, p2, p3);
}

// RVA 0x2BD70; ?FreeObject@LRPC_SCALL@@UEAAXXZ; PDB internal.
inline void LRPC_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BD70U)));
    target(self);
}

// RVA 0x2BF9C; ?DoPostDispatchProcessing@SCALL@@QEAAXXZ; PDB internal.
inline void SCALL_DoPostDispatchProcessing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2BF9CU)));
    target(self);
}

// RVA 0x2C164; ?AsyncCliCallStartVerify@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStartVerify(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C164U)));
    return target(p0);
}

// RVA 0x2C19C; ?NdrpSetTracingActivityIDIfEnabled@@YAHAEAU_GUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpSetTracingActivityIDIfEnabled(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C19CU)));
    return target(p0, p1);
}

// RVA 0x2C5BC; ?NdrpCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C5BCU)));
    target(p0);
}

// RVA 0x2C640; ?NdrSupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2C640U)));
    target(p0, p1, p2);
}

// RVA 0x2CE7C; ?DestroyContextHandlesForGuard@@YAXPEAXH0@Z; PDB internal.
inline void global_DestroyContextHandlesForGuard(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2CE7CU)));
    target(p0, p1, p2);
}

// RVA 0x2D02C; ?NDRSRundownContextHandle@@YAXPEAVServerContextHandle@@@Z; PDB internal.
inline void global_NDRSRundownContextHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D02CU)));
    target(p0);
}

// RVA 0x2D0C0; ?ListFind@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAPEAVServerContextHandle@@AEAVWIRE_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_e4d5218205e4a015(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D0C0U)));
    return target(self, p0);
}

// RVA 0x2D2FC; ?RemoveFromAddressDictionary@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_RemoveFromAddressDictionary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D2FCU)));
    target(self);
}

// RVA 0x2D3A0; ?HandleConnectionClose@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleConnectionClose(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D3A0U)));
    target(self, p0);
}

// RVA 0x2D3FC; ?MessageReceivedWithClosePending@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D3FCU)));
    target(self);
}

// RVA 0x2D494; ?NotifyAllActiveCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_NotifyAllActiveCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D494U)));
    target(self);
}

// RVA 0x2D534; ?NotifyAssociationClosePending@LRPC_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NotifyAssociationClosePending(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D534U)));
    return target(self);
}

// RVA 0x2D5B8; ?FreeCachedCalls@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D5B8U)));
    target(self);
}

// RVA 0x2D63C; ?FreeAllCausalFlows@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_FreeAllCausalFlows(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D63CU)));
    target(self);
}

// RVA 0x2D6B0; ?Next@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAPEAVLRPC_SCAUSAL_FLOW@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_5a4bad54a8d72d75(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D6B0U)));
    return target(self, p0);
}

// RVA 0x2D718; ?BlockForcedRundownOnContextCollection@@YAXPEAX@Z; PDB internal.
inline void global_BlockForcedRundownOnContextCollection(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D718U)));
    target(p0);
}

// RVA 0x2D7C0; ?DeleteCausalFlowEntry@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@H@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteCausalFlowEntry(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D7C0U)));
    target(self, p0, p1);
}

// RVA 0x2D850; ?Remove@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAEAEA_K@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_048e1720361c878c(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D850U)));
    return target(self, p0);
}

// RVA 0x2D930; ?MaybeQueueCall@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAHPEAPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D930U)));
    return target(self, p0, p1, p2);
}

// RVA 0x2D9D8; ?MaybeQueueCall@LRPC_SCAUSAL_FLOW@@QEAAJPEAVLRPC_SCALL@@PEAH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_MaybeQueueCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2D9D8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x2DC48; ?ListFind@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAPEAVLRPC_SCAUSAL_FLOW@@AEA_K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_de407500ecdc7117(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DC48U)));
    return target(self, p0);
}

// RVA 0x2DC74; ?Insert@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@@Z; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_301f53b4f91f7039(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DC74U)));
    target(self, p0);
}

// RVA 0x2DD74; ?FailQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXJH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_FailQueuedCalls(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DD74U)));
    target(self, p0, p1);
}

// RVA 0x2DE58; ?SingleThreadedAddMultipleReferences@REFERENCED_OBJECT@@QEAAXJ@Z; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddMultipleReferences(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2DE58U)));
    target(self, p0);
}

// RVA 0x2E190; ?SwitchToTree@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_76ca0977688f4ef9(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E190U)));
    target(self);
}

// RVA 0x2E2A0; ?NdrSystemHandleMarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E2A0U)));
    return target(p0, p1, p2);
}

// RVA 0x2E2D0; ?Ndr64SystemHandleMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E2D0U)));
    target(p0, p1, p2);
}

// RVA 0x2E2E8; ?NdrpSystemHandleMarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EKPEAE@Z; PDB internal.
inline void global_NdrpSystemHandleMarshallCommon(void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E2E8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x2E430; ?DecrementPeriodicGarbageCollectItems@@YAXXZ; PDB internal.
inline void global_DecrementPeriodicGarbageCollectItems() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E430U)));
    target();
}

// RVA 0x2E460; ?PostDispatchCleanup@LRPC_SCALL@@AEAAXJH@Z; PDB internal.
inline void LRPC_SCALL_PostDispatchCleanup(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E460U)));
    target(self, p0, p1);
}

// RVA 0x2E4D0; ?SetFaultPacket@@YAXPEAU_LRPC_FAULT_MESSAGE@@JHH@Z; PDB internal.
inline void global_SetFaultPacket(void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E4D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x2E570; ?IsEEInfoEtwEnabled@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsEEInfoEtwEnabled() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E570U)));
    return target();
}

// RVA 0x2E5A8; ?DispatchQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXHKPEAH@Z; PDB internal.
inline void LRPC_SCAUSAL_FLOW_DispatchQueuedCalls(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E5A8U)));
    target(self, p0, p1, p2);
}

// RVA 0x2E740; ?DeleteFlowsFromRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_DELETE_FLOW_INFO@@K@Z; PDB internal.
inline void LRPC_SASSOCIATION_DeleteFlowsFromRequest(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E740U)));
    target(self, p0, p1);
}

// RVA 0x2E83C; ?CleanupIdleSContexts@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E83CU)));
    target(self);
}

// RVA 0x2E92C; ?DeleteItemByBruteForce@SIMPLE_DICT@@QEAAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_DeleteItemByBruteForce(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2E92CU)));
    return target(self, p0);
}

// RVA 0x2EA10; ?EndActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_EndActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EA10U)));
    target(self);
}

// RVA 0x2EA90; ?DeleteAddressIfNecessary@RPC_SERVER@@QEAAXPEAVRPC_ADDRESS@@@Z; PDB internal.
inline void RPC_SERVER_DeleteAddressIfNecessary(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EA90U)));
    target(self, p0);
}

// RVA 0x2EAD8; ?RestartIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_RestartIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EAD8U)));
    target(self);
}

// RVA 0x2EB14; ?HandleFailureNoAssociation@LRPC_ADDRESS@@QEAAXJPEAU_PORT_MESSAGE@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleFailureNoAssociation(void* self, std::int32_t p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EB14U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x2EB90; ?ShutdownAddress@LRPC_ADDRESS@@AEAAXH@Z; PDB internal.
inline void LRPC_ADDRESS_ShutdownAddress(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2EB90U)));
    target(self, p0);
}

// RVA 0x2ED48; ?DisconnectAlpcPort@LRPC_ADDRESS@@AEAAXPEAXPEAK@Z; PDB internal.
inline void LRPC_ADDRESS_DisconnectAlpcPort(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2ED48U)));
    target(self, p0, p1);
}

// RVA 0x2F030; ?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F030U)));
    target(self);
}

// RVA 0x2F040; ?NdrUDTSimpleTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrUDTSimpleTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F040U)));
    target(p0, p1, p2);
}

// RVA 0x2F080; ?NdrUDTSimpleTypeMarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeMarshall1(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F080U)));
    return target(p0, p1, p2);
}

// RVA 0x2F0EC; ?CloseInterfaceGroup@RPC_SERVER@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CloseInterfaceGroup(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F0ECU)));
    return target(self, p0);
}

// RVA 0x2F24C; ?CancelIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_CancelIdleTimer(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F24CU)));
    target(self);
}

// RVA 0x2F314; ?DeactivateInterfaceGroupEndpoints@RPC_SERVER@@AEAAJPEAVRPCP_INTERFACE_GROUP@@HH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroupEndpoints(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F314U)));
    return target(self, p0, p1, p2);
}

// RVA 0x2F4E4; ?DeactivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXHHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_DeactivateInterfaceGroup(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F4E4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x2F8F4; ?GetCurrentUserSid@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetCurrentUserSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2F8F4U)));
    return target(p0);
}

// RVA 0x2FA8C; ?InquireBindings@RPC_SERVER@@QEAAJPEAPEAU_RPC_BINDING_VECTOR@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireBindings(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FA8CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x2FC78; ?GetListNetworkAddress@RPC_ADDRESS@@QEAAPEAGI@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_GetListNetworkAddress(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FC78U)));
    return target(self, p0);
}

// RVA 0x2FCE4; ?IdlePeriodInSeconds@RPCP_INTERFACE_GROUP@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t RPCP_INTERFACE_GROUP_IdlePeriodInSeconds(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FCE4U)));
    return target(self);
}

// RVA 0x2FD2C; ?ActivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ActivateInterfaceGroup(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FD2CU)));
    return target(self, p0, p1);
}

// RVA 0x2FF9C; ?TransAbortConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransAbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FF9CU)));
    target(self);
}

// RVA 0x2FFB0; ?IsAccessDeniedError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAccessDeniedError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FFB0U)));
    return target(p0);
}

// RVA 0x2FFF0; ?RpcpPurgeAndSetEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpPurgeAndSetEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x2FFF0U)));
    target(p0);
}

// RVA 0x3002C; ?Server2003NegotiateDisable@@YAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Server2003NegotiateDisable(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3002CU)));
    return target(p0);
}

// RVA 0x30380; ?Unlock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Unlock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30380U)));
    target(self);
}

// RVA 0x306D0; ?FindOrCreateInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* RPC_SERVER_FindOrCreateInterface(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x306D0U)));
    return target(self, p0, p1);
}

// RVA 0x3075C; ?InterfaceExported@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InterfaceExported(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3075CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x307B4; ?InterfaceExported@RPC_INTERFACE@@QEAAJPEAU_UUID_VECTOR@@PEAEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InterfaceExported(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x307B4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x30CF0; ?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30CF0U)));
    target(self);
}

// RVA 0x30D70; ?UnBind@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_UnBind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30D70U)));
    target(self);
}

// RVA 0x30F6C; ?ShutdownRequested@OSF_CASSOCIATION@@QEAAXJPEAVOSF_CCONNECTION@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ShutdownRequested(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x30F6CU)));
    target(self, p0, p1);
}

// RVA 0x3108C; ?DereferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DereferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3108CU)));
    target(self, p0);
}

// RVA 0x31124; ?CleanupConnectionList@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_CleanupConnectionList(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31124U)));
    target(self, p0);
}

// RVA 0x311E0; ?DeleteConnection@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_DeleteConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x311E0U)));
    target(self);
}

// RVA 0x3120C; ?AbortConnection@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3120CU)));
    target(self);
}

// RVA 0x31284; ?Delete@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_Delete(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31284U)));
    target(self);
}

// RVA 0x31300; ?ResetAssociation@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ResetAssociation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31300U)));
    target(self);
}

// RVA 0x31348; ?ReplaceToken@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ReplaceToken(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31348U)));
    return target(p0);
}

// RVA 0x31388; ?NotifyConnectionClosed@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionClosed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31388U)));
    target(self);
}

// RVA 0x31430; ?IsBindTimeFeatureNegotiationDisabled@@YAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsBindTimeFeatureNegotiationDisabled(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31430U)));
    return target(p0);
}

// RVA 0x31490; ?PopulateFeatureInfo@@YAXPEAUp_cont_list_t@@HPEAU_RPC_SYNTAX_IDENTIFIER@@@Z; PDB internal.
inline void global_PopulateFeatureInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31490U)));
    target(p0, p1, p2);
}

// RVA 0x31534; ?NotifyConnectionBindCompleted@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_NotifyConnectionBindCompleted(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31534U)));
    target(self);
}

// RVA 0x315F8; ?FinishSecurityContextSetup@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAIPEAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_FinishSecurityContextSetup(void* self, void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x315F8U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x31674; ?TransferDefaultSecurityContextToCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransferDefaultSecurityContextToCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31674U)));
    target(self, p0);
}

// RVA 0x316B4; ?IsAuthenticationOn@@YAHPEAUCLIENT_AUTH_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuthenticationOn(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x316B4U)));
    return target(p0);
}

// RVA 0x316D0; ?ActuallyDoBinding@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@HKPEAPEAVOSF_BINDING@@PEAHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ActuallyDoBinding(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x316D0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x31A18; ?AddPContext@OSF_CCONNECTION@@QEAAHPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddPContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31A18U)));
    return target(self, p0);
}

// RVA 0x31AA0; ?TransGetBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31AA0U)));
    return target(self, p0, p1);
}

// RVA 0x31AA0; ?TransGetBuffer@OSF_SCALL@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31AA0U)));
    return target(self, p0, p1);
}

// RVA 0x31AA0; ?TransGetBuffer@OSF_SCONNECTION@@QEAAJPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransGetBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31AA0U)));
    return target(self, p0, p1);
}

// RVA 0x31AD0; ?ConstructPContextList@@YAXPEAUp_cont_list_t@@PEAVOSF_BINDING@@H@Z; PDB internal.
inline void global_ConstructPContextList(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31AD0U)));
    target(p0, p1, p2);
}

// RVA 0x31B88; ?SendBindPacket@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@HPEAVOSF_CCALL@@EKPEAW4AssocGroupIdLockMode@@HPEAPEAUrpcconn_common@@PEAIPEAU5@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendBindPacket(void* self, void* p0, std::int32_t p1, void* p2, std::uint8_t p3, std::uint32_t p4, void* p5, std::int32_t p6, void* p7, void* p8, void* p9, std::uint32_t p10) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, std::uint8_t, std::uint32_t, void*, std::int32_t, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31B88U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0x31F40; ?ValidateHeader@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ValidateHeader(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31F40U)));
    return target(self, p0, p1);
}

// RVA 0x31FA4; ?ProcessBindAckOrNak@OSF_CASSOCIATION@@AEAAJPEAUrpcconn_common@@IPEAVOSF_CCONNECTION@@PEAVOSF_CCALL@@PEAPEAVOSF_BINDING@@PEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ProcessBindAckOrNak(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x31FA4U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x321A4; ?BindCompleteNotify@OSF_CCALL@@QEAAJPEAUp_result_t@@HPEAPEAVOSF_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindCompleteNotify(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x321A4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x322C0; ?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x322C0U)));
    target(self, p0);
}

// RVA 0x32338; ?FreeCCall@OSF_CCALL@@QEAAXJ@Z; PDB internal.
inline void OSF_CCALL_FreeCCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32338U)));
    target(self, p0);
}

// RVA 0x324C4; ?FreeCCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@JK@Z; PDB internal.
inline void OSF_CCONNECTION_FreeCCall(void* self, void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x324C4U)));
    target(self, p0, p1, p2);
}

// RVA 0x32680; ?FreeAsyncEpResolutionDataIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeAsyncEpResolutionDataIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32680U)));
    target(self);
}

// RVA 0x326B0; ?TakeOffQueue@QUEUE@@QEAAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline void* QUEUE_TakeOffQueue(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x326B0U)));
    return target(self, p0);
}

// RVA 0x326CC; ?ReleaseBindingListWithException@@YAXPEAVOSF_BINDING@@0@Z; PDB internal.
inline void global_ReleaseBindingListWithException(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x326CCU)));
    target(p0, p1);
}

// RVA 0x3270C; ?FreeAllBindings@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_FreeAllBindings(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3270CU)));
    target(self);
}

// RVA 0x32778; ?DestroyBinding@OSF_CASSOCIATION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CASSOCIATION_DestroyBinding(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32778U)));
    target(self, p0);
}

// RVA 0x327E4; ?RemoveReference@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_RemoveReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x327E4U)));
    return target(self);
}

// RVA 0x329B8; ?TransClose@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_TransClose(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x329B8U)));
    target(self);
}

// RVA 0x329F8; ?ConnectionAborted@OSF_CASSOCIATION@@QEAAHPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ConnectionAborted(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x329F8U)));
    return target(self, p0);
}

// RVA 0x32CF8; ?DeleteSecurityContext@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_DeleteSecurityContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32CF8U)));
    target(self);
}

// RVA 0x32D80; ?RpcpCreateThreadIfThreadPoolIsRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateThreadIfThreadPoolIsRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32D80U)));
    return target();
}

// RVA 0x32F60; ?BindToServer@OSF_CCALL@@QEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_BindToServer(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x32F60U)));
    return target(self, p0);
}

// RVA 0x330CC; ?OpenConnectionAndBind@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@KHPEAW4FAILURE_COUNT_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_OpenConnectionAndBind(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x330CCU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x334C0; ?CreateConnection@OSF_CASSOCIATION@@AEAAJPEAVOSF_BINDING_HANDLE@@HHHPEAPEAVOSF_CCALL@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_CreateConnection(void* self, void* p0, std::int32_t p1, std::int32_t p2, std::int32_t p3, void* p4, void* p5, std::int32_t p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t, std::int32_t, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x334C0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x33690; ?Lock@CSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void CSECURITY_CONTEXT_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33690U)));
    target(self);
}

// RVA 0x33AD0; ?SwapToken@OSF_BINDING_HANDLE@@QEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SwapToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33AD0U)));
    return target(self, p0);
}

// RVA 0x33B08; ?SwapTokenOnThread@@YAHPEAVRPC_TOKEN@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenOnThread(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33B08U)));
    return target(p0, p1);
}

// RVA 0x33B88; ?TransOpen@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAG111PEAXHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransOpen(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33B88U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x33CB0; ?NMP_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33CB0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x33D24; ?GetEffectiveTimeoutForBind@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetEffectiveTimeoutForBind(void* self, void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33D24U)));
    return target(self, p0, p1);
}

// RVA 0x33D80; ?ThreadSelfHelper@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_ThreadSelfHelper() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33D80U)));
    return target();
}

// RVA 0x33EB0; ?CommonConstructor@THREAD@@QEAAXXZ; PDB internal.
inline void THREAD_CommonConstructor(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33EB0U)));
    target(self);
}

// RVA 0x33FB0; ?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33FB0U)));
    return target(self, p0);
}

// RVA 0x33FC8; ?AddVerificationTrailer@OSF_CCALL@@AEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_AddVerificationTrailer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x33FC8U)));
    target(self, p0);
}

// RVA 0x3405C; ?GetAuthenticationService@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationService(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3405CU)));
    return target(self);
}

// RVA 0x340A4; ?GetAuthenticationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetAuthenticationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x340A4U)));
    return target(self);
}

// RVA 0x340E8; ?SendReceive@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_SendReceive(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x340E8U)));
    return target(p0, p1);
}

// RVA 0x34174; ?FreeBufferDo@OSF_CCALL@@QEAAXPEAX@Z; PDB internal.
inline void OSF_CCALL_FreeBufferDo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34174U)));
    target(self, p0);
}

// RVA 0x34198; ?UnregisterForCancels@THREAD@@QEAAXXZ; PDB internal.
inline void THREAD_UnregisterForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34198U)));
    target(self);
}

// RVA 0x341B8; ?SendReceiveHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendReceiveHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x341B8U)));
    return target(self, p0, p1);
}

// RVA 0x34294; ?SetSendBufferSizeIfNecessary@OSF_CCALL@@AEAAXXZ; PDB internal.
inline void OSF_CCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34294U)));
    target(self);
}

// RVA 0x342C4; ?TransCheckForShutdown@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransCheckForShutdown(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x342C4U)));
    return target(self);
}

// RVA 0x3430C; ?FastSendReceive@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_FastSendReceive(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3430CU)));
    return target(self, p0, p1);
}

// RVA 0x34698; ?ActuallyProcessPDU@OSF_CCALL@@AEAAJPEAUrpcconn_common@@IPEAU_RPC_MESSAGE@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ActuallyProcessPDU(void* self, void* p0, std::uint32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34698U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x34768; ?SendNextFragment@OSF_CCALL@@AEAAJEHPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendNextFragment(void* self, std::uint8_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint8_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34768U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x34A48; ?SendFragment@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@PEAVOSF_CCALL@@IIIIIPEAEHPEAXKPEAPEAXPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SendFragment(void* self, void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8, void* p9, std::uint32_t p10, void* p11, void* p12) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34A48U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

// RVA 0x34B8C; ?TransSendReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIPEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSendReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34B8CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x34DA8; ?RestoreTokenIfNecessary@@YAXHPEAX@Z; PDB internal.
inline void global_RestoreTokenIfNecessary(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34DA8U)));
    target(p0, p1);
}

// RVA 0x34DE0; ?SwapTokenIfNecessary@@YAHPEAVOSF_BINDING_HANDLE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SwapTokenIfNecessary(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34DE0U)));
    return target(p0, p1);
}

// RVA 0x34E10; ?EatAuthInfoFromPacket@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34E10U)));
    return target(self, p0, p1);
}

// RVA 0x34EB0; ?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34EB0U)));
    return target(self, p0, p1);
}

// RVA 0x34F74; ?GetBufferWithoutCleanup@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferWithoutCleanup(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x34F74U)));
    return target(self, p0, p1);
}

// RVA 0x35034; ?ReserveSpaceForSecurityIfNecessary@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReserveSpaceForSecurityIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35034U)));
    return target(self);
}

// RVA 0x3507C; ?UpdateMaxFragLength@OSF_CCALL@@AEAAXK@Z; PDB internal.
inline void OSF_CCALL_UpdateMaxFragLength(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3507CU)));
    target(self, p0);
}

// RVA 0x3513C; ?SizeVerificationTrailer@OSF_CCALL@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SizeVerificationTrailer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3513CU)));
    return target(self);
}

// RVA 0x35184; ?GetCallSecurityContext@OSF_CCALL@@QEAAPEAVCSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetCallSecurityContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35184U)));
    return target(self);
}

// RVA 0x351B4; ?ProcessRequestOrResponse@OSF_CCALL@@AEAAJPEAUrpcconn_request@@IHPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessRequestOrResponse(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x351B4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x35300; ?NMP_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35300U)));
    return target(p0, p1);
}

// RVA 0x359B0; ?SetLastSecurityContext@OSF_SCONNECTION@@AEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCONNECTION_SetLastSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x359B0U)));
    target(self, p0);
}

// RVA 0x35ECC; ?SetSecurityContext@OSF_SCALL@@QEAAXPEAVSSECURITY_CONTEXT@@@Z; PDB internal.
inline void OSF_SCALL_SetSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35ECCU)));
    target(self, p0);
}

// RVA 0x35F70; ?NMP_SubmitConnect@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_NMP_SubmitConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x35F70U)));
    target(p0);
}

// RVA 0x36014; ?NMP_ConnectNamedPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectNamedPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36014U)));
    return target(p0);
}

// RVA 0x360C0; ?Abort@NMP_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x360C0U)));
    return target(self);
}

// RVA 0x360C0; ?NMP_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x360C0U)));
    return target(p0);
}

// RVA 0x360D0; ?NMP_CreatePipeInstance@@YAJPEAUNMP_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreatePipeInstance(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x360D0U)));
    return target(p0, p1);
}

// RVA 0x36254; ?NMP_FreePipeInstance@@YAXPEAUNMP_ADDRESS@@PEAVNMP_PIPE_INSTANCE@@H@Z; PDB internal.
inline void global_NMP_FreePipeInstance(void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36254U)));
    target(p0, p1, p2);
}

// RVA 0x36300; ?NMP_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36300U)));
    return target(p0, p1);
}

// RVA 0x36340; ?CleanupPartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_CleanupPartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36340U)));
    target(self);
}

// RVA 0x36364; ?NMP_AbortHelper@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_AbortHelper(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36364U)));
    return target(p0, p1);
}

// RVA 0x364D4; ?Lock@CSpinLock@@QEAAXXZ; PDB internal.
inline void CSpinLock_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x364D4U)));
    target(self);
}

// RVA 0x3653C; ?IsIoStarting@BASE_CONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_IsIoStarting(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3653CU)));
    return target(self);
}

// RVA 0x36578; ?IsHttpTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsHttpTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36578U)));
    return target(self);
}

// RVA 0x365A8; ?FindOrCreateAssociation@OSF_BINDING_HANDLE@@QEAAPEAVOSF_CASSOCIATION@@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_FindOrCreateAssociation(void* self, void* p0, void* p1, void* p2) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x365A8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x367F8; ?GetBindingHandleTimeout@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_GetBindingHandleTimeout(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x367F8U)));
    return target(self, p0);
}

// RVA 0x36830; ?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36830U)));
    return target(self, p0, p1);
}

// RVA 0x36850; ?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36850U)));
    return target(self, p0, p1);
}

// RVA 0x36870; ?AcquireTokenForTransport@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireTokenForTransport(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36870U)));
    return target(self, p0);
}

// RVA 0x368E8; ?AcquireCredentialsForTokenIfNecessary@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AcquireCredentialsForTokenIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x368E8U)));
    return target(self, p0);
}

// RVA 0x369D0; ?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x369D0U)));
    return target(self, p0);
}

// RVA 0x36ACC; ?InitCCallWithAssociation@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@HPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InitCCallWithAssociation(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36ACCU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x36BB8; ?AllocateOrInitCCall@OSF_CASSOCIATION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_AllocateOrInitCCall(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x36BB8U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x37000; ?AddReference@OSF_BINDING@@QEAAXXZ; PDB internal.
inline void OSF_BINDING_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37000U)));
    target(self);
}

// RVA 0x371FC; ?ActivateCallWithoutConnection@OSF_CCALL@@QEAAXPEAVOSF_BINDING_HANDLE@@H@Z; PDB internal.
inline void OSF_CCALL_ActivateCallWithoutConnection(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x371FCU)));
    target(self, p0, p1);
}

// RVA 0x375A8; ?IsCertBasedAuthnService@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCertBasedAuthnService(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x375A8U)));
    return target(p0);
}

// RVA 0x375D0; ?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x375D0U)));
    return target(self, p0, p1);
}

// RVA 0x37670; ?IsNamedPipeTransport@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNamedPipeTransport(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37670U)));
    return target(self);
}

// RVA 0x376A0; ?AllocateCCall@OSF_BINDING_HANDLE@@QEAAJPEAPEAVOSF_CCALL@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCall(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x376A0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x37974; ?IsNullEndpoint@DCE_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_IsNullEndpoint(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37974U)));
    return target(self);
}

// RVA 0x37B60; ?AddAssociation@OSF_ADDRESS@@QEAAHPEAVOSF_ASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_AddAssociation(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37B60U)));
    return target(self, p0);
}

// RVA 0x37C04; ?IsClientLocal@OSF_SCONNECTION@@QEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37C04U)));
    return target(self, p0);
}

// RVA 0x37CB0; ?TransQueryClientProcess@OSF_SCONNECTION@@QEAAHPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransQueryClientProcess(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37CB0U)));
    return target(self, p0);
}

// RVA 0x37CF0; ?AssociationRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AssociationRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x37CF0U)));
    return target(self, p0, p1);
}

// RVA 0x38558; ?ProcessPContextList@OSF_SCONNECTION@@AEAAJPEAVOSF_ADDRESS@@PEAUp_cont_list_t@@PEAIHPEAUp_result_list_t@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ProcessPContextList(void* self, void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38558U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x38950; ?GetClientFeaturesDescriptionFromTransferSyntax@@YAHPEBUp_syntax_id_t@@PEAUp_result_t@@PEAPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetClientFeaturesDescriptionFromTransferSyntax(const void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38950U)));
    return target(p0, p1, p2);
}

// RVA 0x389BC; ?DispatchRPCCall@OSF_SCALL@@QEAAHE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DispatchRPCCall(void* self, std::uint8_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x389BCU)));
    return target(self, p0);
}

// RVA 0x38A80; ?DispatchToStub@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStub(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38A80U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x38CD0; ?DispatchToStubWithObject@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@PEAVRPC_UUID@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWithObject(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x38CD0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x39080; ?DispatchToStubWorker@RPC_INTERFACE@@AEAAJPEAU_RPC_MESSAGE@@IHPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DispatchToStubWorker(void* self, void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39080U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x395BC; ?DispatchHelper@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DispatchHelper(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x395BCU)));
    target(self);
}

// RVA 0x39768; ?SetSendBufferSizeIfNecessary@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_SetSendBufferSizeIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39768U)));
    target(self);
}

// RVA 0x39790; ?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39790U)));
    return target(self, p0);
}

// RVA 0x39928; ?CleanupCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39928U)));
    target(self);
}

// RVA 0x39A34; ?DeactivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_DeactivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39A34U)));
    target(self);
}

// RVA 0x39A5C; ?CleanupPac@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_CleanupPac(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39A5CU)));
    target(self);
}

// RVA 0x39A90; ?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39A90U)));
    return target(self, p0, p1);
}

// RVA 0x39B08; ?SendNextFragment@OSF_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendNextFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39B08U)));
    return target(self);
}

// RVA 0x39D7C; ?SendFragment@OSF_SCONNECTION@@QEAAJPEAUrpcconn_common@@IIIPEAEHPEAXPEAVOSF_SCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendFragment(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3, void* p4, std::int32_t p5, void* p6, void* p7, std::int32_t p8) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39D7CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0x39EC8; ?IsSecureSendFragment@OSF_SCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSecureSendFragment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39EC8U)));
    return target(self);
}

// RVA 0x39EFC; ?GetAuthLevel@OSF_SCALL@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAuthLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39EFCU)));
    return target(self);
}

// RVA 0x39F1C; ?IsSecure@RPC_INTERFACE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecure(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39F1CU)));
    return target(self);
}

// RVA 0x39F3C; ?IsSecurityCallbackReqd@RPC_INTERFACE@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_IsSecurityCallbackReqd(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39F3CU)));
    return target(self, p0);
}

// RVA 0x39F7C; ?BeginRpcCall@OSF_SCALL@@QEAAHPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_BeginRpcCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x39F7CU)));
    return target(self, p0, p1);
}

// RVA 0x3A09C; ?ProcessReceivedPDU@OSF_SCALL@@QEAAHPEAUrpcconn_common@@IH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessReceivedPDU(void* self, void* p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A09CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x3A268; ?EatAuthInfoFromPacket@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_EatAuthInfoFromPacket(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A268U)));
    return target(self, p0, p1, p2);
}

// RVA 0x3A4A8; ?DoSecurityCallbackAndAccessCheck@OSF_SCALL@@QEAAJPEAUrpcconn_request@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_DoSecurityCallbackAndAccessCheck(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A4A8U)));
    return target(self, p0);
}

// RVA 0x3A5F0; ?LookupBinding@OSF_SCONNECTION@@QEAAPEAVOSF_SBINDING@@G@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_LookupBinding(void* self, std::uint16_t p0) {
    using Fn = void* (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A5F0U)));
    return target(self, p0);
}

// RVA 0x3A624; ?ValidatePacket@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A624U)));
    return target(p0, p1);
}

// RVA 0x3A644; ?ValidatePacketBasic@@YAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePacketBasic(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A644U)));
    return target(p0, p1);
}

// RVA 0x3A684; ?MinPacketLength@@YAIPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MinPacketLength(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A684U)));
    return target(p0);
}

// RVA 0x3A6E0; ?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A6E0U)));
    return target(self, p0);
}

// RVA 0x3A810; ?InqRemoteConnAddress@@YAJPEAVSCALL@@PEAXPEAK2@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InqRemoteConnAddress(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3A810U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x3AB40; ?RpcpBindingHandleToSCall@@YAJPEAXPEAPEAVSCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpBindingHandleToSCall(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AB40U)));
    return target(p0, p1);
}

// RVA 0x3AD1C; ?InvalidHandle@GENERIC_OBJECT@@QEAAIH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t GENERIC_OBJECT_InvalidHandle(void* self, std::int32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AD1CU)));
    return target(self, p0);
}

// RVA 0x3AD40; ?NewConnectionRequest@LRPC_ADDRESS@@AEAAJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_NewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3AD40U)));
    return target(self, p0, p1);
}

// RVA 0x3B11C; ?InquireBinding@RPC_ADDRESS@@QEAAPEAVBINDING_HANDLE@@PEAG@Z; PDB internal.
[[nodiscard]] inline void* RPC_ADDRESS_InquireBinding(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B11CU)));
    return target(self, p0);
}

// RVA 0x3B550; ?CompleteOnePart@LRPC_CASSOCIATION@@QEAAXJJPEAVLRPC_CLIENT_IO@@HH@Z; PDB internal.
inline void LRPC_CASSOCIATION_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B550U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0x3B6CC; ?CompleteOnePart@LRPC_BASE_BINDING_HANDLE@@QEAAXJJPEAVLRPC_CLIENT_IO@@HHPEAG@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_CompleteOnePart(void* self, std::int32_t p0, std::int32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B6CCU)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x3B7F4; ?SignalAllIos@CLIENT_IO_PROVIDER@@QEAAXJPEAVMUTEX@@H@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_SignalAllIos(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3B7F4U)));
    target(self, p0, p1, p2);
}

// RVA 0x3BB80; ?ReturnLookupValues@EP_LOOKUP_DATA@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t EP_LOOKUP_DATA_ReturnLookupValues(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3BB80U)));
    return target(self, p0);
}

// RVA 0x3C430; ?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C430U)));
    return target(self, p0, p1);
}

// RVA 0x3C540; ?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C540U)));
    return target(self, p0);
}

// RVA 0x3C57C; ?ProcessReceiveComplete@OSF_SCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_SCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3C57CU)));
    target(self, p0, p1, p2);
}

// RVA 0x3CA00; ?RemoveReference@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CA00U)));
    target(self);
}

// RVA 0x3CA38; ?LrpcTrimCachedViews@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcTrimCachedViews() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CA38U)));
    target();
}

// RVA 0x3CA94; ?FindOrCreateBinding@MTSyntaxBinding@@SAJPEAU_RPC_CLIENT_INTERFACE@@PEAVSIMPLE_DICT@@P6APEAV1@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@ZP6AHPEAV1@PEAX@Z6PEAHQEAPEAV1@QEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTSyntaxBinding_FindOrCreateBinding(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, const void* p6, const void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CA94U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x3CD14; ?LrpcDeleteLingeringAssociations@LRPC_CASSOCIATION@@SAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_LrpcDeleteLingeringAssociations() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CD14U)));
    target();
}

// RVA 0x3CE50; ?Next@SIMPLE_DICT@@QEAAPEAXAEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Next(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CE50U)));
    return target(self, p0);
}

// RVA 0x3CE8C; ?TrimCachedViews@LRPC_CASSOCIATION@@AEAAXH@Z; PDB internal.
inline void LRPC_CASSOCIATION_TrimCachedViews(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3CE8CU)));
    target(self, p0);
}

// RVA 0x3D050; ?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D050U)));
    target(self);
}

// RVA 0x3D0A8; ?TrimCachedSections@LRPC_SASSOCIATION@@QEAAXH@Z; PDB internal.
inline void LRPC_SASSOCIATION_TrimCachedSections(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D0A8U)));
    target(self, p0);
}

// RVA 0x3D120; ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_FetchViewsForFreeing(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D120U)));
    target(self, p0, p1);
}

// RVA 0x3D3C0; ?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D3C0U)));
    return target(self);
}

// RVA 0x3D4F0; ?DuplicateString@@YAPEAGPEBG@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D4F0U)));
    return target(p0);
}

// RVA 0x3D5C0; ?ActivateCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_ActivateCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D5C0U)));
    target(self);
}

// RVA 0x3D6E8; ?HandleBindRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleBindRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D6E8U)));
    target(self, p0, p1, p2);
}

// RVA 0x3D7B0; ?MessageReceived@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D7B0U)));
    target(self);
}

// RVA 0x3D810; ?CopyAssociationDictionary@LRPC_ADDRESS@@AEAAJPEAVLRPC_SASSOCIATION_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CopyAssociationDictionary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D810U)));
    return target(self, p0);
}

// RVA 0x3D8D0; ?Insert@SIMPLE_DICT@@QEAAIPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t SIMPLE_DICT_Insert(void* self, void* p0) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D8D0U)));
    return target(self, p0);
}

// RVA 0x3D93C; ?AddReferenceIfNotZero@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReferenceIfNotZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D93CU)));
    return target(self);
}

// RVA 0x3D98C; ?SendCausalFlowListForCleanup@LRPC_CASSOCIATION@@QEAAXPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SendCausalFlowListForCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3D98CU)));
    target(self, p0);
}

// RVA 0x3DA8C; ?LrpcCreateFastBindingHandle@@YAJPEAU_RPC_BINDING_HANDLE_TEMPLATE_V1_W@@PEAU_RPC_BINDING_HANDLE_SECURITY_V1_W@@PEAU_RPC_BINDING_HANDLE_OPTIONS_V1@@PEAPEAVBINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcCreateFastBindingHandle(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DA8CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x3DF10; ?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3DF10U)));
    return target(self, p0, p1);
}

// RVA 0x3E2DC; ?SetActivityIDFromThread@CALL@@QEAAXXZ; PDB internal.
inline void CALL_SetActivityIDFromThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E2DCU)));
    target(self);
}

// RVA 0x3E300; ?AllocateCall@LRPC_FAST_BINDING_HANDLE@@QEAAJHKPEAU_RPC_CLIENT_INTERFACE@@PEAPEAVLRPC_FAST_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_AllocateCall(void* self, std::int32_t p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E300U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x3E3E0; ?AddReference@REFERENCED_OBJECT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t REFERENCED_OBJECT_AddReference(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E3E0U)));
    return target(self);
}

// RVA 0x3E4B0; ?ReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ; PDB internal.
inline void LRPC_CLIENT_IO_ReinitCommon(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E4B0U)));
    target(self);
}

// RVA 0x3E4E8; ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_FAST_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@PEAPEAVLRPC_FAST_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E4E8U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x3E720; ?CloseCapturedToken@@YAXPEAX@Z; PDB internal.
inline void global_CloseCapturedToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E720U)));
    target(p0);
}

// RVA 0x3E7A0; ?AddBinding@LRPC_SASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3E7A0U)));
    return target(self, p0);
}

// RVA 0x3EA40; ?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EA40U)));
    target(self, p0);
}

// RVA 0x3EA90; ?ResetBindState@LRPC_FAST_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_ResetBindState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EA90U)));
    target(self, p0);
}

// RVA 0x3EB58; ?BaseUnbind@LRPC_BASE_BINDING_HANDLE@@QEAAXHPEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BaseUnbind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EB58U)));
    target(self, p0, p1);
}

// RVA 0x3ECF4; ?FreeCachedCalls@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeCachedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3ECF4U)));
    target(self);
}

// RVA 0x3EF90; ?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3EF90U)));
    return target(self, p0, p1);
}

// RVA 0x3F1B0; ?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F1B0U)));
    return target(self, p0, p1);
}

// RVA 0x3F240; ?BaseBindingCopy@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BaseBindingCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F240U)));
    return target(self, p0);
}

// RVA 0x3F648; ?BaseClone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_BaseClone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x3F648U)));
    return target(self, p0);
}

// RVA 0x40C40; ?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40C40U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x40E30; ?SetAuthInformation@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x40E30U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x41528; ?Query@SID_CACHE@@QEAAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Query(void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41528U)));
    return target(self, p0, p1);
}

// RVA 0x41680; ?ParseAndCopyEndpointField@@YAJPEAPEAGPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseAndCopyEndpointField(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41680U)));
    return target(p0, p1);
}

// RVA 0x417C4; ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_BINDING_HANDLE@@PEAVLRPC_CAUSAL_FLOW@@PEAPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AllocateCall_2(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x417C4U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x41C70; ?GarbageCollectionNeeded@@YAHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GarbageCollectionNeeded(std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41C70U)));
    return target(p0, p1);
}

// RVA 0x41F2C; ?RestoreOldThreadToken@@YAXPEAX@Z; PDB internal.
inline void global_RestoreOldThreadToken(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41F2CU)));
    target(p0);
}

// RVA 0x41FA0; ?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x41FA0U)));
    target(self, p0);
}

// RVA 0x424B0; ?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x424B0U)));
    target(self);
}

// RVA 0x426D0; ?DriveStateForward@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForward(void* self, std::int32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x426D0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x42E6C; ?Connect@LRPC_CASSOCIATION@@QEAAJPEAVLRPC_CLIENT_IO@@HKPEAVLPC_NORMALIZED_SID@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_Connect(void* self, void* p0, std::int32_t p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x42E6CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x431C0; ?PickAssociation@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PickAssociation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x431C0U)));
    return target(self);
}

// RVA 0x43D00; ?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x43D00U)));
    return target(self, p0);
}

// RVA 0x44040; ?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44040U)));
    return target(self, p0);
}

// RVA 0x441C0; ?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x441C0U)));
    return target(self, p0);
}

// RVA 0x44F30; ?LrpcServerIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcServerIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44F30U)));
    target(p0, p1);
}

// RVA 0x44F50; ?ProcessIO@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_ProcessIO(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x44F50U)));
    target(self, p0);
}

// RVA 0x45A40; ?HandleRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@0H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRequest(void* self, void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x45A40U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x46E30; ?DoSendReceive@LRPC_BASE_CCALL@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoSendReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46E30U)));
    return target(self);
}

// RVA 0x47070; ?DispatchRequest@LRPC_SCALL@@QEAAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_DispatchRequest(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47070U)));
    return target(self, p0);
}

// RVA 0x47560; ?InitializeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeRequestAndAttributes(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47560U)));
    return target(self, p0);
}

// RVA 0x47890; ?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47890U)));
    target(self, p0);
}

// RVA 0x47C90; ?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47C90U)));
    return target(self, p0);
}

// RVA 0x47CB0; ?UnpackResponse@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_UnpackResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47CB0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x47F30; ?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47F30U)));
    return target(self, p0);
}

// RVA 0x47F50; ?CleanupSystemHandles@LRPC_SYSTEM_HANDLE_DATA@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x47F50U)));
    return target(self, p0);
}

// RVA 0x48090; ?DoSecurityCallbackHelper@RPC_INTERFACE@@QEAAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSecurityCallbackHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48090U)));
    return target(self, p0, p1);
}

// RVA 0x48240; ?Free@BCACHE@@QEAAXPEAX@Z; PDB internal.
inline void BCACHE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48240U)));
    target(self, p0);
}

// RVA 0x48340; ?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48340U)));
    return target(self, p0);
}

// RVA 0x48590; ?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48590U)));
    target(self, p0);
}

// RVA 0x48840; ?SendReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48840U)));
    target(self);
}

// RVA 0x48A4C; ?IoCompleted@LRPC_CASSOCIATION@@QEAAXPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_IoCompleted(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48A4CU)));
    target(self, p0);
}

// RVA 0x48CC0; ?AlpcSend@LRPC_BASE_CCALL@@QEAAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcSend(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48CC0U)));
    return target(self, p0, p1);
}

// RVA 0x48E78; ?ReceiveMessage@@YAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAU_PORT_MESSAGE@@PEAHPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ReceiveMessage(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x48E78U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x491B0; ?RpcpConvertToLongRunning@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpConvertToLongRunning() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x491B0U)));
    return target();
}

// RVA 0x491E8; ?AttemptConvertToLongRunning@THREAD@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_AttemptConvertToLongRunning(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x491E8U)));
    return target(self);
}

// RVA 0x49330; ?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49330U)));
    return target(self);
}

// RVA 0x49AC4; ?NDRCContextUnmarshallInternal@@YAXPEAPEAXPEAX11K@Z; PDB internal.
inline void global_NDRCContextUnmarshallInternal(void* p0, void* p1, void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49AC4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x49CB0; ?LrpcIoComplete@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_ALPC@@1@Z; PDB internal.
inline void global_LrpcIoComplete(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49CB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x49E20; ?RpcpGetThreadPointer@@YAPEAVTHREAD@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetThreadPointer() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49E20U)));
    return target();
}

// RVA 0x49F1C; ?SetThreadPoolCallbackInstance@THREAD@@QEAAXPEAU_TP_CALLBACK_INSTANCE@@@Z; PDB internal.
inline void THREAD_SetThreadPoolCallbackInstance(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49F1CU)));
    target(self, p0);
}

// RVA 0x49F98; ?SetDropMsgAttributes@@YAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@K@Z; PDB internal.
inline void global_SetDropMsgAttributes(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49F98U)));
    target(p0, p1);
}

// RVA 0x4A2A0; ?RpcpAlpcpGetHeaderSize@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RpcpAlpcpGetHeaderSize(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A2A0U)));
    return target(p0);
}

// RVA 0x4A310; ?IsPortWithSharedSection@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsPortWithSharedSection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A310U)));
    return target(p0);
}

// RVA 0x4A36C; ?MessageReceived@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceived(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A36CU)));
    target(self);
}

// RVA 0x4A3C4; ?DoAsyncSend@LRPC_BASE_CCALL@@IEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAsyncSend(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A3C4U)));
    return target(self, p0);
}

// RVA 0x4A6A0; ?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A6A0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x4A790; ?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A790U)));
    return target(self, p0);
}

// RVA 0x4A894; ?RpcpPurgeEEInfo@@YAXXZ; PDB internal.
inline void global_RpcpPurgeEEInfo() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A894U)));
    target();
}

// RVA 0x4A8D0; ?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A8D0U)));
    return target(self, p0);
}

// RVA 0x4A97C; ?ReplyWithLargeData@LRPC_SCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithLargeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4A97CU)));
    return target(self);
}

// RVA 0x4AC70; ?RpcpGetAndClearEEInfoFromThread@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetAndClearEEInfoFromThread() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AC70U)));
    return target();
}

// RVA 0x4ACA0; ?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4ACA0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x4AD10; ?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AD10U)));
    return target(self, p0, p1, p2);
}

// RVA 0x4ADF0; ?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4ADF0U)));
    return target(self, p0, p1);
}

// RVA 0x4AFC4; ?AsyncCliCallStateInCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateInCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4AFC4U)));
    return target(p0);
}

// RVA 0x4B010; ?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B010U)));
    return target(self, p0);
}

// RVA 0x4B144; ?AllocateExtendedErrorInfoRecord@@YAPEAUtagExtendedErrorInfo@@K@Z; PDB internal.
[[nodiscard]] inline void* global_AllocateExtendedErrorInfoRecord(std::uint32_t p0) {
    using Fn = void* (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B144U)));
    return target(p0);
}

// RVA 0x4B46C; ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_IncreaseNumberOfItemsInCache(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B46CU)));
    target(self);
}

// RVA 0x4B524; ?ClearThreadSecurityContext@@YAPEAVSECURITY_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_ClearThreadSecurityContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B524U)));
    return target();
}

// RVA 0x4B560; ?RevertToSelf@OSF_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B560U)));
    return target(self);
}

// RVA 0x4B5C0; ?ImpersonateClient@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B5C0U)));
    return target(self, p0);
}

// RVA 0x4B660; ?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B660U)));
    target(self);
}

// RVA 0x4B898; ?RpcpSetEEInfoUnsafe@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpSetEEInfoUnsafe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B898U)));
    target(p0);
}

// RVA 0x4B8C0; ?RpcFreeLrpcAddressBuffer@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_RpcFreeLrpcAddressBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B8C0U)));
    target(self, p0);
}

// RVA 0x4B928; ?IsBufferInCompletionList@LRPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_IsBufferInCompletionList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B928U)));
    return target(self, p0);
}

// RVA 0x4B960; ?NMP_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4B960U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x4BA54; ?SetThreadSecurityContext@@YAJPEAVSECURITY_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetThreadSecurityContext(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BA54U)));
    return target(p0);
}

// RVA 0x4BA80; ?ImpersonateClient@OSF_SCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BA80U)));
    return target(self);
}

// RVA 0x4BAD4; ?AddPrivateRecord@@YAJPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AddPrivateRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BAD4U)));
    return target(p0);
}

// RVA 0x4BB04; ?RpcpErrorAddRecord@@YAXKJGHPEAUtagParam@@@Z; PDB internal.
inline void global_RpcpErrorAddRecord_3(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BB04U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x4BBE4; ?InitializePrivateEEInfo@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_InitializePrivateEEInfo(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BBE4U)));
    target(p0);
}

// RVA 0x4BC34; ?RpcpCloneCurrentEEInfoChain@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpCloneCurrentEEInfoChain() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BC34U)));
    return target();
}

// RVA 0x4BD10; ?DispatchIOHelper@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_DispatchIOHelper(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BD10U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x4BE20; ?RpcpSetThreadpoolCallbackInstance@@YAXPEAU_TP_CALLBACK_INSTANCE@@@Z; PDB internal.
inline void global_RpcpSetThreadpoolCallbackInstance(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BE20U)));
    target(p0);
}

// RVA 0x4BE80; ?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z; PDB internal.
inline void OSF_SCONNECTION_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BE80U)));
    target(self, p0);
}

// RVA 0x4BE9C; ?NdrSend@@YAJPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrSend(void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BE9CU)));
    return target(p0, p1, p2);
}

// RVA 0x4BF4C; ?DropMsgAttributes@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@K@Z; PDB internal.
inline void LRPC_CASSOCIATION_DropMsgAttributes(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4BF4CU)));
    target(self, p0, p1);
}

// RVA 0x4C398; ?RpcpPurgeEEInfoFromThreadIfNecessary@@YAXPEAVTHREAD@@@Z; PDB internal.
inline void global_RpcpPurgeEEInfoFromThreadIfNecessary(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C398U)));
    target(p0);
}

// RVA 0x4C714; ?ValidateSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@HPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSecurityQOS(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C714U)));
    return target(p0, p1, p2);
}

// RVA 0x4C960; ?Complete@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_Complete(void* self, void* p0, void* p1, std::int32_t p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4C960U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x4CB80; ?RpcpAddEEInfoToChain@@YAXPEAPEAUtagExtendedErrorInfo@@PEAU1@@Z; PDB internal.
inline void global_RpcpAddEEInfoToChain(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CB80U)));
    target(p0, p1);
}

// RVA 0x4CBB4; ?CompleteOnePart@CLIENT_IO_PROVIDER@@QEAAXXZ; PDB internal.
inline void CLIENT_IO_PROVIDER_CompleteOnePart(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CBB4U)));
    target(self);
}

// RVA 0x4CBF0; ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z; PDB internal.
inline void LRPC_VIEW_CACHE_BASE_InsertView(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CBF0U)));
    target(self, p0, p1);
}

// RVA 0x4CCB8; ?FreeAlpcSectionAndView@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeAlpcSectionAndView(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CCB8U)));
    target(self, p0);
}

// RVA 0x4CD70; ?FreeObject@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CD70U)));
    target(self);
}

// RVA 0x4CF40; ?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4CF40U)));
    return target(self, p0, p1);
}

// RVA 0x4D3A8; ?PrepareSectionForUse@LRPC_SECTION_CACHE@@AEAAHPEAVLRPC_CACHED_SECTION@@PEAVSectionReadyForUseInfo@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SECTION_CACHE_PrepareSectionForUse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D3A8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x4D400; ?DoSyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoSyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D400U)));
    return target(self, p0);
}

// RVA 0x4D4C0; ?NdrpRecordCustomUnmarshal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEBEE@Z; PDB internal.
inline void global_NdrpRecordCustomUnmarshal(void* p0, void* p1, void* p2, const void* p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D4C0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x4D674; ?NMP_GetClientProcessBuffer@@YAJPEAXPEAU_FILE_PIPE_CLIENT_PROCESS_BUFFER_V2@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_GetClientProcessBuffer(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D674U)));
    return target(p0, p1);
}

// RVA 0x4D720; ?NMP_ConnectionQueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D720U)));
    return target(p0, p1);
}

// RVA 0x4D7D0; ?CO_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D7D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x4D8B4; ?CO_SubmitSyncRead@@YAJPEAVBASE_CONNECTION@@PEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitSyncRead(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D8B4U)));
    return target(p0, p1, p2);
}

// RVA 0x4D998; ?UTIL_GetOverlappedResultEx@@YAJPEAXPEAU_OVERLAPPED@@PEAKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_GetOverlappedResultEx(void* p0, void* p1, void* p2, std::int32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4D998U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x4DA18; ?UTIL_WaitForSyncIO@@YAKPEAU_OVERLAPPED@@HK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_UTIL_WaitForSyncIO(void* p0, std::int32_t p1, std::uint32_t p2) {
    using Fn = std::uint32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DA18U)));
    return target(p0, p1, p2);
}

// RVA 0x4DC44; ?CloneEEInfoRecord@@YAJPEAUtagExtendedErrorInfo@@PEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoRecord(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DC44U)));
    return target(p0, p1);
}

// RVA 0x4DD4C; ?CloneEEInfoChain@@YAJPEAUtagExtendedErrorInfo@@KPEAPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CloneEEInfoChain(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DD4CU)));
    return target(p0, p1, p2);
}

// RVA 0x4DDE0; ?Ndr64GenericHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GenericHandleMgr(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void* (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DDE0U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x4DEB0; ?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DEB0U)));
    target(self, p0);
}

// RVA 0x4DF60; ?Ndr64VaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4DF60U)));
    target(p0, p1, p2);
}

// RVA 0x4E090; ?Ndr64ConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E090U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4E140; ?Ndr64EmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E140U)));
    target(p0, p1, p2);
}

// RVA 0x4E270; ?Ndr64ConformantArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E270U)));
    target(p0, p1, p2, p3);
}

// RVA 0x4E390; ?Ndr64VaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E390U)));
    target(p0, p1, p2);
}

// RVA 0x4E440; ?Ndr64SimpleStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E440U)));
    target(p0, p1, p2);
}

// RVA 0x4E730; ?Ndr64ConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4E730U)));
    target(p0, p1, p2);
}

// RVA 0x4EC8C; ?Ndr64CorrelationPass@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64CorrelationPass(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4EC8CU)));
    target(p0);
}

// RVA 0x4EE30; ?Ndr64ConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4EE30U)));
    target(p0, p1, p2);
}

// RVA 0x4EF40; ?Ndr64ConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4EF40U)));
    target(p0, p1, p2);
}

// RVA 0x4F220; ?Ndr64UnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UnionMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4F220U)));
    target(p0, p1, p2);
}

// RVA 0x4FCF0; ?Ndr64TopLevelPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4FCF0U)));
    target(p0, p1, p2);
}

// RVA 0x4FE00; ?Ndr64SimpleStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x4FE00U)));
    target(p0, p1, p2);
}

// RVA 0x50020; ?Ndr64ConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50020U)));
    target(p0, p1, p2);
}

// RVA 0x50480; ?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50480U)));
    target(self, p0);
}

// RVA 0x50580; ?Ndr64ConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50580U)));
    target(p0, p1, p2);
}

// RVA 0x50860; ?Ndr64ConformantStructBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50860U)));
    target(p0, p1, p2);
}

// RVA 0x509E0; ?Ndr64ConformantStructMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x509E0U)));
    target(p0, p1, p2);
}

// RVA 0x50C10; ?Ndr64RangeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64RangeUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50C10U)));
    target(p0, p1, p2, p3);
}

// RVA 0x50CD0; ?Ndr64SimpleTypeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEE@Z; PDB internal.
inline void global_Ndr64SimpleTypeUnmarshall(void* p0, void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50CD0U)));
    target(p0, p1, p2);
}

// RVA 0x50D50; ?Ndr64SimpleStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SimpleStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50D50U)));
    target(p0, p1, p2);
}

// RVA 0x50F30; ?Ndr64ConformantArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x50F30U)));
    target(p0, p1, p2);
}

// RVA 0x512E0; ?Ndr64ConformantStructFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStructFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x512E0U)));
    target(p0, p1, p2);
}

// RVA 0x51690; ?Ndr64TopLevelPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51690U)));
    target(p0, p1, p2);
}

// RVA 0x51840; ?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51840U)));
    target(self, p0);
}

// RVA 0x51940; ?Ndr64ConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51940U)));
    target(p0, p1, p2);
}

// RVA 0x51AF0; ?Ndr64pEnquePointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51AF0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x51CF0; ?Ndr64pEnquePointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51CF0U)));
    target(p0, p1, p2);
}

// RVA 0x51EE0; ?Ndr64EmbeddedPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x51EE0U)));
    target(p0, p1, p2);
}

// RVA 0x52010; ?Ndr64TopLevelUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52010U)));
    target(p0, p1, p2);
}

// RVA 0x52050; ?Ndr64UserMarshallPointeeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52050U)));
    target(p0, p1, p2);
}

// RVA 0x52180; ?NdrFullPointerFree@@YAHPEAU_FULL_PTR_XLAT_TABLES@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t global_NdrFullPointerFree(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52180U)));
    return target(p0, p1);
}

// RVA 0x52210; ?Ndr64EnquePointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EnquePointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52210U)));
    target(p0, p1, p2);
}

// RVA 0x523F0; ?Ndr64ConformantVaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ConformantVaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x523F0U)));
    target(p0, p1, p2);
}

// RVA 0x52650; ?Ndr64pPointerLayoutBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutBufferSize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52650U)));
    target(p0, p1, p2, p3);
}

// RVA 0x52990; ?Ndr64pPointerLayoutMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE2@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMarshall(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52990U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x52DF0; ?Dispatch@NDR_POINTER_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_POINTER_QUEUE_Dispatch(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52DF0U)));
    target(self);
}

// RVA 0x52EC0; ?Ndr64EmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52EC0U)));
    target(p0, p1, p2);
}

// RVA 0x52FD0; ?Ndr64ComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x52FD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x530A0; ?Ndr64EmbeddedUserMarshallBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshallBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x530A0U)));
    target(p0, p1, p2);
}

// RVA 0x530B0; ?Ndr64UserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x530B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x53100; ?Ndr64EmbeddedUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53100U)));
    target(p0, p1, p2);
}

// RVA 0x53110; ?Ndr64UserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53110U)));
    target(p0, p1, p2, p3);
}

// RVA 0x53190; ?Ndr64TopLevelUserMarshalMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53190U)));
    target(p0, p1, p2);
}

// RVA 0x53204; ?Ndr64UserMarshallPointeeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMarshall(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53204U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5328C; ?Ndr64UserMarshallMarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBXPEA_J@Z; PDB internal.
inline void global_Ndr64UserMarshallMarshallInternal(void* p0, void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5328CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x533D0; ?Ndr64pDcomClientExceptionHandling@@YAXPEAU_MIDL_STUB_MESSAGE@@KJPEAT_CLIENT_CALL_RETURN@@@Z; PDB internal.
inline void global_Ndr64pDcomClientExceptionHandling(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x533D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x53470; ?Ndr64pRangeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53470U)));
    target(p0, p1, p2);
}

// RVA 0x534B0; ?Ndr64ConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x534B0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x53570; ?Ndr64UserMarshalFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshalFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53570U)));
    target(p0, p1, p2);
}

// RVA 0x53A64; ?I_NdrMesMessageInit@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_I_NdrMesMessageInit(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53A64U)));
    target(p0);
}

// RVA 0x53E80; ?NdrpValidateMesHandleReturnStatus@@YAJPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpValidateMesHandleReturnStatus(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53E80U)));
    return target(p0);
}

// RVA 0x53ECC; ?NdrpHandleAllocate@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpHandleAllocate(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x53ECCU)));
    return target(p0);
}

// RVA 0x540E0; ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_ce6d86b7f9ff7052(void* self, std::uint8_t p0) {
    using Fn = void* (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x540E0U)));
    return target(self, p0);
}

// RVA 0x5414C; ?RemoveReference@HashedSecurityCacheEntry@@QEAAXXZ; PDB internal.
inline void HashedSecurityCacheEntry_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5414CU)));
    target(self);
}

// RVA 0x541AC; ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9333db21cba5a947(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x541ACU)));
    return target(self, p0);
}

// RVA 0x54230; ?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54230U)));
    return target(self, p0, p1);
}

// RVA 0x5453C; ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_c934374ccab1d2ba(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5453CU)));
    return target(self);
}

// RVA 0x54564; ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_9f39c8e540f1d4ca(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54564U)));
    target(self, p0);
}

// RVA 0x545D0; ?InitializeProcCount@SecurityCacheEntry@@QEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SecurityCacheEntry_InitializeProcCount(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x545D0U)));
    return target(self, p0);
}

// RVA 0x54678; ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_5e43a2661d3569aa(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54678U)));
    target(self);
}

// RVA 0x5477C; ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f3101102c9e23700(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5477CU)));
    return target(self, p0);
}

// RVA 0x547D0; ?CompareLuid@HashedSecurityCacheEntry@@CAHAEBU_LUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t HashedSecurityCacheEntry_CompareLuid(const void* p0, const void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x547D0U)));
    return target(p0, p1);
}

// RVA 0x54830; ?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* OICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54830U)));
    return target(self);
}

// RVA 0x54AB0; ?RevertToSelf@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54AB0U)));
    return target(self);
}

// RVA 0x54BE0; ?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54BE0U)));
    return target(self, p0);
}

// RVA 0x54D24; ?ImpersonateClientEx@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientEx(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54D24U)));
    return target(self, p0);
}

// RVA 0x54F60; ?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x54F60U)));
    return target(self, p0, p1);
}

// RVA 0x554D0; ?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x554D0U)));
    return target(self, p0, p1);
}

// RVA 0x55500; ?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55500U)));
    return target(self, p0, p1);
}

// RVA 0x55660; ?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55660U)));
    return target(self);
}

// RVA 0x557C4; ?RemoveFromCausalFlowNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_RemoveFromCausalFlowNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x557C4U)));
    target(self);
}

// RVA 0x55824; ?RemoveFromFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_RemoveFromFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55824U)));
    target(self, p0);
}

// RVA 0x558A0; ?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CAUSAL_FLOW_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x558A0U)));
    return target(self, p0, p1);
}

// RVA 0x55AC4; ?AlpcNonPipeSend@LRPC_BASE_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AlpcNonPipeSend(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55AC4U)));
    return target(self);
}

// RVA 0x55B2C; ?GetShutdownError@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_GetShutdownError(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55B2CU)));
    return target(self);
}

// RVA 0x55B80; ?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55B80U)));
    return target(self);
}

// RVA 0x55BB0; ?LrpcBHDriveStateForwardRoutine@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBHDriveStateForwardRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55BB0U)));
    target(p0);
}

// RVA 0x55C28; ?DriveStateForwardAsyncCallback@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@JH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_DriveStateForwardAsyncCallback(void* self, std::int32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55C28U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x55D60; ?RpcpCloneAndAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpCloneAndAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55D60U)));
    target(p0);
}

// RVA 0x55D90; ?RpcpAddEEInfoChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_RpcpAddEEInfoChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55D90U)));
    target(p0);
}

// RVA 0x55EE0; ?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x55EE0U)));
    return target(self, p0);
}

// RVA 0x56050; ?FreeWrapper@@YAXPEAX@Z; PDB internal.
inline void global_FreeWrapper(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56050U)));
    target(p0);
}

// RVA 0x563B0; ?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x563B0U)));
    return target(self, p0);
}

// RVA 0x56444; ?AsyncSendFailure@LRPC_SCALL@@QEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_AsyncSendFailure(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56444U)));
    target(self, p0);
}

// RVA 0x56518; ?PrepareViewDataForFreeing@LRPC_SCALL@@AEAAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareViewDataForFreeing(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56518U)));
    return target(self, p0);
}

// RVA 0x56540; ?RpcpErrorAddRecord@@YAXKJGKFK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_4(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56540U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x565C0; ?AsyncCliCallStateTransitionCompletion@@YAHPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AsyncCliCallStateTransitionCompletion(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x565C0U)));
    return target(p0);
}

// RVA 0x565E8; ?NdrReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@KH@Z; PDB internal.
inline void global_NdrReceive(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x565E8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x566C8; ?NdrpRaisePipeException@@YAXPEAU_NDR_PIPE_DESC@@J@Z; PDB internal.
inline void global_NdrpRaisePipeException(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x566C8U)));
    target(p0, p1);
}

// RVA 0x5675C; ?NukeStaleEEInfoIfNecessary@@YAXJ@Z; PDB internal.
inline void global_NukeStaleEEInfoIfNecessary(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5675CU)));
    target(p0);
}

// RVA 0x56858; ?SanitizeErrorCodeFromServer@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SanitizeErrorCodeFromServer(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56858U)));
    return target(p0);
}

// RVA 0x56880; ?RpcpIsFatalError@@YAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsFatalError(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56880U)));
    return target(p0);
}

// RVA 0x56940; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56940U)));
    return target(self, p0);
}

// RVA 0x56950; ?RpcpStrictAlpcToRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpStrictAlpcToRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56950U)));
    return target(p0);
}

// RVA 0x569E0; ?CheckLrpcBinding@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBinding(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x569E0U)));
    return target(p0, p1);
}

// RVA 0x569F0; ?I_RpcBindingInqCurrentModifiedId@@YAJPEAXPEAU_LUID@@@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcBindingInqCurrentModifiedId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x569F0U)));
    return target(p0, p1);
}

// RVA 0x56A50; ?FindInterfaceTransfer@RPC_SERVER@@QEAAJPEAU_RPC_SYNTAX_IDENTIFIER@@0I0PEAPEAVRPC_INTERFACE@@PEAH22@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_FindInterfaceTransfer(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56A50U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x56C18; ?SelectTransferSyntax@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@I0PEAH11@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RPC_INTERFACE_SelectTransferSyntax(void* self, void* p0, std::uint32_t p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::uint32_t (*)(void*, void*, std::uint32_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56C18U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x56D6C; ?MatchSyntaxIdentifiers@@YAIPEAU_RPC_SYNTAX_IDENTIFIER@@0@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_MatchSyntaxIdentifiers(void* p0, void* p1) {
    using Fn = std::uint32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56D6CU)));
    return target(p0, p1);
}

// RVA 0x56DE0; ?Ndr64pCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64pCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56DE0U)));
    target(p0, p1, p2);
}

// RVA 0x56E50; ?NdrConformantStringComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStringComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x56E50U)));
    target(p0, p1, p2);
}

// RVA 0x575C4; ?NdrpUnionMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpUnionMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = std::uint32_t (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x575C4U)));
    return target(p0, p1, p2);
}

// RVA 0x57938; ?NdrpGetAllocateAllNodesContext@@YAPEAUNDR_ALLOC_ALL_NODES_CONTEXT@@PEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpGetAllocateAllNodesContext(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57938U)));
    return target(p0, p1);
}

// RVA 0x57A10; ?NdrSupplementMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSupplementMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57A10U)));
    return target(p0, p1);
}

// RVA 0x57AC0; ?NdrpConformantStringMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57AC0U)));
    return target(p0, p1);
}

// RVA 0x57CA0; ?NdrConformantVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57CA0U)));
    target(p0, p1, p2);
}

// RVA 0x57E30; ?NdrpConformantArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57E30U)));
    return target(p0, p1);
}

// RVA 0x57F40; ?NdrpConformantVaryingArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x57F40U)));
    target(p0, p1, p2);
}

// RVA 0x58080; ?NdrpConformantVaryingArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58080U)));
    target(p0, p1, p2);
}

// RVA 0x58140; ?NdrpConformantVaryingArrayUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58140U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x58494; ?NdrpComputeVariance@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpComputeVariance(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58494U)));
    target(p0, p1, p2);
}

// RVA 0x58628; ?GetVarianceDescriptor@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_GetVarianceDescriptor(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58628U)));
    return target(p0, p1);
}

// RVA 0x58700; ?NdrpCheckBound@@YAXKI@Z; PDB internal.
inline void global_NdrpCheckBound(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58700U)));
    target(p0, p1);
}

// RVA 0x58730; ?NdrComplexArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58730U)));
    target(p0, p1, p2);
}

// RVA 0x588F8; ?DeQue@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVNDR_MINICOMPUTE_QUEUE_ELEMENT@@H@Z; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_DeQue(void* self, std::int32_t p0) {
    using Fn = void* (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x588F8U)));
    return target(self, p0);
}

// RVA 0x58938; ?EndContextIfNecessary@NDR_MINICOMPUTE_QUEUE@@QEAAXXZ; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_EndContextIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58938U)));
    target(self);
}

// RVA 0x58AA0; ?NdrpArrayDimensions@@YAJPEAU_MIDL_STUB_MESSAGE@@PEBEH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayDimensions(void* p0, const void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58AA0U)));
    return target(p0, p1, p2);
}

// RVA 0x58B10; ?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58B10U)));
    target(self, p0);
}

// RVA 0x58C70; ?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58C70U)));
    return target(self);
}

// RVA 0x58E10; ?CreateLrpcBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateLrpcBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58E10U)));
    return target(p0, p1, p2);
}

// RVA 0x58EE0; ?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x58EE0U)));
    target(self);
}

// RVA 0x59090; ?NdrpUnionMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionMarshall(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59090U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x59280; ?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59280U)));
    target(self, p0);
}

// RVA 0x59B10; ?Ndr64FixedArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64FixedArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59B10U)));
    target(p0, p1, p2);
}

// RVA 0x59C28; ?NdrCleanupAllSystemHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrCleanupAllSystemHandles(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59C28U)));
    target(p0);
}

// RVA 0x59C90; ?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PDB internal.
inline void LRPC_SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59C90U)));
    target(self, p0);
}

// RVA 0x59D40; ?NdrComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59D40U)));
    target(p0, p1, p2);
}

// RVA 0x59FB0; ?Ndr64EmbeddedUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59FB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x59FD0; ?Ndr64TopLevelUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59FD0U)));
    target(p0, p1, p2, p3);
}

// RVA 0x59FEC; ?Ndr64UserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64UserMarshalUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x59FECU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5A16C; ?Ndr64UserMarshallPointeeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeUnmarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A16CU)));
    target(p0, p1, p2);
}

// RVA 0x5A1F4; ?Ndr64UserMarshallUnmarshallInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallUnmarshallInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A1F4U)));
    target(p0, p1, p2);
}

// RVA 0x5A2F0; ?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A2F0U)));
    return target(self);
}

// RVA 0x5A62C; ?NdrpLoadNdrOleExtension@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpLoadNdrOleExtension() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A62CU)));
    return target();
}

// RVA 0x5A824; ?NdrSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU<unnamed-type-NDR_SCONTEXT>@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A824U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5A9F8; ?Ndr64SaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU<unnamed-type-NDR_SCONTEXT>@@PEAPEAEPEBE@Z; PDB internal.
inline void global_Ndr64SaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5A9F8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5AB44; ?Init@?$NDRHash@U_CONTEXT_HANDLE_ELEMENT@@@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t NDRHash_struct__CONTEXT_HANDLE_ELEMENT__Init(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5AB44U)));
    return target(self);
}

// RVA 0x5AC30; ?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5AC30U)));
    return target(self, p0);
}

// RVA 0x5AC8C; ?NDRSContextInitializeCollection@@YAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NDRSContextInitializeCollection(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5AC8CU)));
    return target(p0);
}

// RVA 0x5AD90; ?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5AD90U)));
    target(self, p0);
}

// RVA 0x5B270; ?ULongAdd@@YAJKKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ULongAdd(std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B270U)));
    return target(p0, p1, p2);
}

// RVA 0x5B700; ?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B700U)));
    return target(self, p0);
}

// RVA 0x5B780; ?NdrCheckAsyncPipeStatus@@YAJPEAXPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrCheckAsyncPipeStatus(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5B780U)));
    return target(p0, p1);
}

// RVA 0x5BBA0; ?NdrpFreeOlePointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpFreeOlePointer(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BBA0U)));
    target(p0, p1, p2);
}

// RVA 0x5BD50; ?NdrSupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BD50U)));
    target(p0, p1, p2);
}

// RVA 0x5BD9C; ?NdrFreeTypeMemory@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrFreeTypeMemory(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BD9CU)));
    target(p0, p1);
}

// RVA 0x5BE34; ?NdrpUnionFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJ@Z; PDB internal.
inline void global_NdrpUnionFree(void* p0, void* p1, const void* p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5BE34U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5C090; ?Ndr64PointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64PointerComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C090U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5C240; ?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C240U)));
    target(self);
}

// RVA 0x5C280; ?CaptureModifiedIdEx@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedIdEx(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C280U)));
    return target(p0);
}

// RVA 0x5C354; ?CaptureThreadToken@@YAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureThreadToken(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C354U)));
    return target(p0, p1);
}

// RVA 0x5C450; ?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C450U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5C470; ?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C470U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5C490; ?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C490U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5C4B0; ?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C4B0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5C4C4; ?GetSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJKEKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C4C4U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5C604; ?AddSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXEKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_AddSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C604U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5C840; ?Ndr64SimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64SimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C840U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5C8C4; ?Ndr64pEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_Ndr64pEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C8C4U)));
    target(p0, p1, p2);
}

// RVA 0x5C9C0; ?Ndr64pRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64pRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5C9C0U)));
    target(p0, p1, p2);
}

// RVA 0x5CE00; ?Ndr64MesTypeDecode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeDecode(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5CE00U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x5D130; ?Ndr64pCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D130U)));
    target(p0);
}

// RVA 0x5D224; ?NdrpReadPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpReadPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D224U)));
    target(p0, p1);
}

// RVA 0x5D344; ?Ndr64pValidateMesHandle@@YAXPEAU_MIDL_ES_MESSAGE_EX@@@Z; PDB internal.
inline void global_Ndr64pValidateMesHandle(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D344U)));
    target(p0);
}

// RVA 0x5D38C; ?Ndr64pMesTypeInit@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PROC_CONTEXT@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64pMesTypeInit(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D38CU)));
    target(p0, p1, p2);
}

// RVA 0x5D534; ?CompleteBind@LRPC_CASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@PEAUtagLRPC_BIND_DATA@@PEAPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_CompleteBind(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D534U)));
    return target(self, p0, p1, p2);
}

// RVA 0x5D644; ?CleanupBindingsUsedForBind@LRPC_CASSOCIATION@@AEAAXHPEAPEAVLRPC_BINDING@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CleanupBindingsUsedForBind(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D644U)));
    target(self, p0, p1);
}

// RVA 0x5D6F0; ?NdrpSimpleTypeCharMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeCharMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D6F0U)));
    target(p0, p1);
}

// RVA 0x5D720; ?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D720U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x5D74C; ?UTIL_ReadFile@@YAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_ReadFile(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D74CU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x5D8C0; ?CO_Recv@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Recv(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D8C0U)));
    return target(p0);
}

// RVA 0x5D8E0; ?CO_SubmitRead@@YAJPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_SubmitRead(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D8E0U)));
    return target(p0);
}

// RVA 0x5D9AC; ?StringCopyWithEscape@@YAXPEAG0@Z; PDB internal.
inline void global_StringCopyWithEscape(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5D9ACU)));
    target(p0, p1);
}

// RVA 0x5DA20; ?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DA20U)));
    return target(self, p0, p1, p2);
}

// RVA 0x5DB10; ?ReleasePartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveQuotaIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DB10U)));
    target(self);
}

// RVA 0x5DB30; ?RequestPartialReceiveQuota@BASE_CONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RequestPartialReceiveQuota(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5DB30U)));
    return target(self, p0);
}

// RVA 0x5E064; ?EndAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_EndAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E064U)));
    target(self, p0);
}

// RVA 0x5E0E0; ?Ndr64VaryingArrayMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E0E0U)));
    target(p0, p1);
}

// RVA 0x5E1C0; ?LookupNotifyRoutine@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupNotifyRoutine(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E1C0U)));
    target(self);
}

// RVA 0x5E39C; ?FreeOldLookupData@EP_LOOKUP_DATA@@AEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_FreeOldLookupData(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E39CU)));
    target(self);
}

// RVA 0x5E468; ?UTIL_WriteFile@@YAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UTIL_WriteFile(void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E468U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x5E500; ?A2WAttachHelper@@YAJPEADPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_A2WAttachHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E500U)));
    return target(p0, p1);
}

// RVA 0x5E598; ?Delete@SIMPLE_DICT@@QEAAPEAXI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_Delete(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E598U)));
    return target(self, p0);
}

// RVA 0x5E5C0; ?FixWireRepForDComVerGTE54@@YAHPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixWireRepForDComVerGTE54(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E5C0U)));
    return target(p0);
}

// RVA 0x5E60C; ?StringCharSearchWithEscape@@YAPEAGPEAGI@Z; PDB internal.
[[nodiscard]] inline void* global_StringCharSearchWithEscape(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E60CU)));
    return target(p0, p1);
}

// RVA 0x5E660; ?NdrpSimpleTypeEnum16Marshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeEnum16Marshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E660U)));
    target(p0, p1);
}

// RVA 0x5E6B0; ?FreeObject@OSF_SCONNECTION@@UEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E6B0U)));
    target(self);
}

// RVA 0x5E704; ?RemoveConnection@OSF_ASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_ASSOCIATION_RemoveConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E704U)));
    target(self);
}

// RVA 0x5E7B4; ?RemoveAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@HPEAV2@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_RemoveAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E7B4U)));
    return target(self, p0, p1);
}

// RVA 0x5E7E0; ?PrepareSectionForUse@@YAHPEAVLRPC_CACHED_SECTION@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareSectionForUse(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E7E0U)));
    return target(p0, p1, p2);
}

// RVA 0x5E820; ?Next@SIMPLE_DICT2@@QEAAPEAXAEAIH@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT2_Next(void* self, void* p0, std::int32_t p1) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E820U)));
    return target(self, p0, p1);
}

// RVA 0x5E860; ?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E860U)));
    target(self, p0);
}

// RVA 0x5E9C0; ?NdrSystemHandleUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrSystemHandleUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5E9C0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x5EA20; ?Ndr64SystemHandleUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64SystemHandleUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EA20U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5EA74; ?NdrpSystemHandleUnmarshallCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEEK@Z; PDB internal.
inline void global_NdrpSystemHandleUnmarshallCommon(void* p0, void* p1, std::uint8_t p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EA74U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5EB80; ?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransSend(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EB80U)));
    return target(self, p0, p1);
}

// RVA 0x5EC64; ?GetClientSid@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetClientSid(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5EC64U)));
    return target(self, p0, p1);
}

// RVA 0x5ED80; ?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5ED80U)));
    target(self);
}

// RVA 0x5F050; ?CreateOsfBinding@@YAPEAVMTSyntaxBinding@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@Z; PDB internal.
[[nodiscard]] inline void* global_CreateOsfBinding(void* p0, void* p1, std::int32_t p2) {
    using Fn = void* (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F050U)));
    return target(p0, p1, p2);
}

// RVA 0x5F0F0; ?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F0F0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0x5F1C0; ?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F1C0U)));
    return target(self, p0);
}

// RVA 0x5F350; ?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F350U)));
    target(self);
}

// RVA 0x5F3F4; ?RemoveActiveCall@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_RemoveActiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F3F4U)));
    target(self, p0);
}

// RVA 0x5F48C; ?FromAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SYSTEM_HANDLE_DATA_FromAlpcHandleAttribute(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F48CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x5F5E8; ?Ndr64pPointerLayoutMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXIPEAE@Z; PDB internal.
inline void global_Ndr64pPointerLayoutMemorySize(void* p0, const void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F5E8U)));
    target(p0, p1, p2, p3);
}

// RVA 0x5F758; ?NewContext@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVMINICOMPUTE_QUEUE_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_NewContext(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F758U)));
    return target(self);
}

// RVA 0x5F99C; ?FindOrCreateToken@OSF_CASSOCIATION@@QEAAJPEAXPEAU_LUID@@PEAPEAVRPC_TOKEN@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_FindOrCreateToken(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5F99CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x5FA80; ?ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FA80U)));
    return target(p0, p1, p2);
}

// RVA 0x5FAB8; ?NextWithKey@SIMPLE_DICT@@QEAAPEAXAEAIPEAI@Z; PDB internal.
[[nodiscard]] inline void* SIMPLE_DICT_NextWithKey(void* self, void* p0, void* p1) {
    using Fn = void* (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FAB8U)));
    return target(self, p0, p1);
}

// RVA 0x5FB10; ?NMP_ConnectionImpersonateClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionImpersonateClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FB10U)));
    return target(p0);
}

// RVA 0x5FB8C; ?NdrpAllocPicklingBuffer@@YAXPEAU_MIDL_ES_MESSAGE@@I@Z; PDB internal.
inline void global_NdrpAllocPicklingBuffer(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FB8CU)));
    target(p0, p1);
}

// RVA 0x5FCB0; ?Ndr64NonConformantStringMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FCB0U)));
    target(p0, p1, p2);
}

// RVA 0x5FD60; ?Ndr64NonConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FD60U)));
    target(p0, p1, p2);
}

// RVA 0x5FDC8; ?Ndr64pCommonStringSize@@YAIPEAU_MIDL_STUB_MESSAGE@@PEAEPEBUNDR64_STRING_HEADER_FORMAT@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_Ndr64pCommonStringSize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FDC8U)));
    return target(p0, p1, p2);
}

// RVA 0x5FE40; ?NdrSystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FE40U)));
    target(p0, p1, p2);
}

// RVA 0x5FE90; ?Ndr64SystemHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FE90U)));
    target(p0, p1, p2);
}

// RVA 0x5FED0; ?NdrFreeSystemHandleCommon@@YAXPEAU_MIDL_STUB_MESSAGE@@EPEAX@Z; PDB internal.
inline void global_NdrFreeSystemHandleCommon(void* p0, std::uint8_t p1, void* p2) {
    using Fn = void (*)(void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FED0U)));
    target(p0, p1, p2);
}

// RVA 0x5FF30; ?FreeObject@OSF_SCALL@@UEAAXXZ; PDB internal.
inline void OSF_SCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FF30U)));
    target(self);
}

// RVA 0x5FFB4; ?Free@BCache2@@QEAAXPEAX@Z; PDB internal.
inline void BCache2_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x5FFB4U)));
    target(self, p0);
}

// RVA 0x60098; ?Remove@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAEAEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::uint8_t GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_f3478632e4fc2128(void* self, void* p0) {
    using Fn = std::uint8_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60098U)));
    return target(self, p0);
}

// RVA 0x6013C; ?ObjectSetType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectSetType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6013CU)));
    return target(p0, p1);
}

// RVA 0x602B0; ?ObjectUuidCompose@DCE_BINDING@@QEAAPEAGPEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_ObjectUuidCompose(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x602B0U)));
    return target(self, p0);
}

// RVA 0x60304; ?AllocateEmptyString@@YAPEAGXZ; PDB internal.
[[nodiscard]] inline void* global_AllocateEmptyString() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60304U)));
    return target();
}

// RVA 0x60384; ?SetObjectUuid@BINDING_HANDLE@@QEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void BINDING_HANDLE_SetObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60384U)));
    target(self, p0);
}

// RVA 0x603EC; ?IsNullUuid@RPC_UUID@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_UUID_IsNullUuid(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x603ECU)));
    return target(self);
}

// RVA 0x60410; ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_b92637d6c3bf3f1b(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60410U)));
    return target(self, p0);
}

// RVA 0x60440; ?ListFind@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_8e29ca01721fcfa3(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60440U)));
    return target(self, p0);
}

// RVA 0x60470; ?Insert@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAXPEAVOBJECT_ENTRY@@@Z; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_d55cf0c8aa626525(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60470U)));
    target(self, p0);
}

// RVA 0x604C8; ?FindOrCreateCausalFlow@LRPC_BINDING_HANDLE@@AEAAJPEAPEAVLRPC_CAUSAL_FLOW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_FindOrCreateCausalFlow(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x604C8U)));
    return target(self, p0);
}

// RVA 0x60630; ?CleanupOrphanedCasaulFlowEntries@LRPC_BINDING_HANDLE@@AEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_CleanupOrphanedCasaulFlowEntries(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60630U)));
    target(self);
}

// RVA 0x60800; ?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60800U)));
    return target(self);
}

// RVA 0x608B0; ?RpcpShouldFreeHandle@@YAHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpShouldFreeHandle(std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x608B0U)));
    return target(p0, p1);
}

// RVA 0x608D0; ?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x608D0U)));
    return target(self);
}

// RVA 0x60930; ?RemoveAssociationDictionaryReference@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_RemoveAssociationDictionaryReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60930U)));
    target(self);
}

// RVA 0x6098C; ?TriggerCloseClientPort@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_TriggerCloseClientPort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6098CU)));
    target(self);
}

// RVA 0x60A38; ?HandleConnectionClose@LRPC_CASSOCIATION@@AEAAXKH@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleConnectionClose(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60A38U)));
    target(self, p0, p1);
}

// RVA 0x60AC0; ?MessageReceivedWithClosePending@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_MessageReceivedWithClosePending(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60AC0U)));
    target(self);
}

// RVA 0x60B6C; ?ToAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAXPEAVRPCP_ALPC_HANDLE_ATTR@@@Z; PDB internal.
inline void LRPC_SYSTEM_HANDLE_DATA_ToAlpcHandleAttribute(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60B6CU)));
    target(self, p0);
}

// RVA 0x60BB0; ?DuplicatePrivateString@@YAJPEAUtagEEUString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60BB0U)));
    return target(p0, p1);
}

// RVA 0x60C18; ?HandleReservedMessageReply@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleReservedMessageReply(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60C18U)));
    target(self, p0);
}

// RVA 0x60CC8; ?AskForReservedMessage@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AskForReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60CC8U)));
    return target(self);
}

// RVA 0x60E08; ?SetReservedMessageAvailable@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SetReservedMessageAvailable(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60E08U)));
    target(self);
}

// RVA 0x60E34; ?AlpcCreateReservedMessage@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcCreateReservedMessage(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60E34U)));
    return target(self);
}

// RVA 0x60EAC; ?ParseReservedMessage@@YAHPEAXPEAU_PORT_MESSAGE@@PEBU_LRPC_PARSE_RESERVED_MSG_CALLBACK_IF@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ParseReservedMessage(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60EACU)));
    return target(p0, p1, p2);
}

// RVA 0x60FB8; ?SendReservedMessage@LRPC_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_SendReservedMessage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x60FB8U)));
    target(self);
}

// RVA 0x613F0; ?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x613F0U)));
    return target(self);
}

// RVA 0x61418; ?GetDceBinding@OSF_BINDING_HANDLE@@AEAAPEAVDCE_BINDING@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetDceBinding(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61418U)));
    return target(self);
}

// RVA 0x61440; ?NMP_ConnectionRevertToSelf@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionRevertToSelf(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61440U)));
    return target(p0);
}

// RVA 0x61470; ?Ndr64VaryingArrayFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64VaryingArrayFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61470U)));
    target(p0, p1, p2);
}

// RVA 0x61540; ?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61540U)));
    return target(self, p0, p1);
}

// RVA 0x61570; ?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61570U)));
    return target(self, p0, p1);
}

// RVA 0x615F4; ?BasePrepareForRetry@LRPC_BASE_BINDING_HANDLE@@QEAAJJPEAVLRPC_BIND_CCALL@@PEAPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BasePrepareForRetry(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x615F4U)));
    return target(self, p0, p1, p2);
}

// RVA 0x617B4; ?SetAssociation@LRPC_BASE_CCALL@@QEAAXPEAVLRPC_CASSOCIATION@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_SetAssociation(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x617B4U)));
    target(self, p0);
}

// RVA 0x618FC; ?AddToFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_AddToFlow(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x618FCU)));
    target(self, p0);
}

// RVA 0x61980; ?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61980U)));
    target(self, p0);
}

// RVA 0x61AD4; ?AttemptRetry@LRPC_BIND_CCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AttemptRetry(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61AD4U)));
    return target(self, p0);
}

// RVA 0x61B70; ?RpcpErrorAddRecord@@YAXKJGKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_5(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61B70U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x61BC0; ?CheckOsfBindingForDestruction@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckOsfBindingForDestruction(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61BC0U)));
    return target(p0, p1);
}

// RVA 0x61BF0; ?Ndr64pPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61BF0U)));
    target(p0, p1, p2);
}

// RVA 0x61C40; ?Ndr64NonConformantStringMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64NonConformantStringMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61C40U)));
    target(p0, p1);
}

// RVA 0x61E44; ?UuidGetValues@@YAJPEAU_UUID_CACHED_VALUES_STRUCT@@PECE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_UuidGetValues(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61E44U)));
    return target(p0, p1);
}

// RVA 0x61FF0; ?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void SVR_BINDING_HANDLE_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x61FF0U)));
    target(self);
}

// RVA 0x6202C; ?AlpcFreeSection@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6202CU)));
    target(self, p0);
}

// RVA 0x620EC; ?SwitchToTree@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_86cde7e7414cb9af(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x620ECU)));
    target(self);
}

// RVA 0x621F0; ?SafeAllocFreeProc@@YAXPEAX@Z; PE export.
inline void global_SafeAllocFreeProc(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x621F0U)));
    target(p0);
}

// RVA 0x62200; ?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62200U)));
    return target(self, p0);
}

// RVA 0x62300; ?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62300U)));
    target(self);
}

// RVA 0x62378; ?UnregisterLrpcCallForCancels@THREAD@@QEAAXPEAVCCALL@@0@Z; PDB internal.
inline void THREAD_UnregisterLrpcCallForCancels(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62378U)));
    target(self, p0, p1);
}

// RVA 0x623DC; ?_LockSpin@CSpinLock@@AEAAXXZ; PDB internal.
inline void CSpinLock__LockSpin(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x623DCU)));
    target(self);
}

// RVA 0x624FC; ?SleepTime@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SleepTime(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x624FCU)));
    return target(p0);
}

// RVA 0x6251C; ?SwitchOrSleep@@YAXK@Z; PDB internal.
inline void global_SwitchOrSleep(std::uint32_t p0) {
    using Fn = void (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6251CU)));
    target(p0);
}

// RVA 0x62630; ?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62630U)));
    target(self);
}

// RVA 0x62644; ?MakePartiallyBound@DCE_BINDING@@QEAAXXZ; PDB internal.
inline void DCE_BINDING_MakePartiallyBound(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62644U)));
    target(self);
}

// RVA 0x626C4; ?CreateAndSetActivityId@CALL@@QEAAXXZ; PDB internal.
inline void CALL_CreateAndSetActivityId(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x626C4U)));
    target(self);
}

// RVA 0x62740; ?NdrpRangeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpRangeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62740U)));
    return target(p0, p1);
}

// RVA 0x627E0; ?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x627E0U)));
    target(self, p0, p1);
}

// RVA 0x62840; ?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62840U)));
    target(self, p0, p1);
}

// RVA 0x628E0; ?AbortAssociation@LRPC_CASSOCIATION@@QEAAXJ@Z; PDB internal.
inline void LRPC_CASSOCIATION_AbortAssociation(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x628E0U)));
    target(self, p0);
}

// RVA 0x62960; ?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62960U)));
    return target(self, p0, p1);
}

// RVA 0x629C0; ?RpcFreeBuffer@@YAXPEAX@Z; PE export.
inline void global_RpcFreeBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x629C0U)));
    target(p0);
}

// RVA 0x629E0; ?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x629E0U)));
    target(self, p0);
}

// RVA 0x629F4; ?AddEndpoint@DCE_BINDING@@QEAAXPEAG@Z; PDB internal.
inline void DCE_BINDING_AddEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x629F4U)));
    target(self, p0);
}

// RVA 0x62A28; ?SingleThreadedAddReference@REFERENCED_OBJECT@@QEAAXXZ; PDB internal.
inline void REFERENCED_OBJECT_SingleThreadedAddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62A28U)));
    target(self);
}

// RVA 0x62A60; ?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_ADDRESS_TransSecondarySize(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62A60U)));
    return target(self);
}

// RVA 0x62A80; ?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62A80U)));
    target(self);
}

// RVA 0x62BA8; ?GetCallBatchesPerUnitOfTime@LRPC_ADDRESS@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_ADDRESS_GetCallBatchesPerUnitOfTime(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62BA8U)));
    return target(self);
}

// RVA 0x62BF0; ?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62BF0U)));
    target(self);
}

// RVA 0x62C98; ?NDRSConvertUserContextToContextHandle@@YAPEAVServerContextHandle@@PEAVSCALL@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NDRSConvertUserContextToContextHandle(void* p0, void* p1) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62C98U)));
    return target(p0, p1);
}

// RVA 0x62D04; ?InitializeAsyncLrpc@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeAsyncLrpc() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62D04U)));
    return target();
}

// RVA 0x62DC0; ?AlpcFreeView@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62DC0U)));
    target(self, p0);
}

// RVA 0x62E10; ?AlpcFreeSection@LRPC_CASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcFreeSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62E10U)));
    target(self, p0);
}

// RVA 0x62E60; ?NdrpRangeBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpRangeBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62E60U)));
    target(p0, p1, p2);
}

// RVA 0x62EA0; ?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62EA0U)));
    target(self, p0);
}

// RVA 0x62EF0; ?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62EF0U)));
    return target(self, p0);
}

// RVA 0x62FE4; ?RpcpAsyncSetRuntimeInfo@@YAXPEAU_RPC_ASYNC_STATE@@PEAX@Z; PDB internal.
inline void global_RpcpAsyncSetRuntimeInfo(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x62FE4U)));
    target(p0, p1);
}

// RVA 0x63040; ?AbortCall@LRPC_CCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_CCALL_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63040U)));
    target(self, p0);
}

// RVA 0x630F8; ?DoAbortStateTransitions@LRPC_BASE_CCALL@@IEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_DoAbortStateTransitions(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x630F8U)));
    return target(self, p0);
}

// RVA 0x631D0; ?Ndr64EmbeddedUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x631D0U)));
    target(p0, p1);
}

// RVA 0x631E0; ?Ndr64UserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64UserMarshalMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x631E0U)));
    target(p0, p1, p2);
}

// RVA 0x6323C; ?Ndr64UserMarshallPointeeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXE@Z; PDB internal.
inline void global_Ndr64UserMarshallPointeeMemorySize(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6323CU)));
    target(p0, p1, p2);
}

// RVA 0x63298; ?IsStdCredsSecurityProvider@CLIENT_AUTH_INFO@@SAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsStdCredsSecurityProvider(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63298U)));
    return target(p0);
}

// RVA 0x632F0; ?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x632F0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x63480; ?CallBound@LRPC_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63480U)));
    return target(self, p0);
}

// RVA 0x63500; ?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63500U)));
    return target(self, p0);
}

// RVA 0x63660; ?CleanupCachedSections@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupCachedSections(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63660U)));
    target(self);
}

// RVA 0x636E8; ?UpdateTargetResource@@YAGPECJG@Z; PDB internal.
[[nodiscard]] inline std::uint16_t global_UpdateTargetResource(void* p0, std::uint16_t p1) {
    using Fn = std::uint16_t (*)(void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x636E8U)));
    return target(p0, p1);
}

// RVA 0x63758; ?RpcpErrorAddRecord@@YAXKJGKFKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_6(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::int16_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::int16_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63758U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x637E8; ?RpcpLookupAccountNameDirect@@YAJPEBGPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountNameDirect(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x637E8U)));
    return target(p0, p1);
}

// RVA 0x63A08; ?NdrMesTypeFree@@YAXPEAXPEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_NdrMesTypeFree(void* p0, const void* p1, const void* p2, void* p3) {
    using Fn = void (*)(void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63A08U)));
    target(p0, p1, p2, p3);
}

// RVA 0x63B20; ?NdrpConformantArrayBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63B20U)));
    target(p0, p1, p2);
}

// RVA 0x63BA0; ?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63BA0U)));
    return target(self, p0);
}

// RVA 0x63DC0; ?NdrpConformantArrayMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantArrayMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63DC0U)));
    target(p0, p1, p2);
}

// RVA 0x63EA0; ?ThreadPoolInvokeCallback@LRPC_CLIENT_IO@@SAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void LRPC_CLIENT_IO_ThreadPoolInvokeCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63EA0U)));
    target(p0, p1);
}

// RVA 0x63F40; ?LrpcBaseProviderComplete@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcBaseProviderComplete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x63F40U)));
    target(p0);
}

// RVA 0x640F8; ?EnableGCOnCounter@@YAJKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableGCOnCounter(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x640F8U)));
    return target(p0, p1);
}

// RVA 0x64124; ?AlpcFreeView@LRPC_ADDRESS@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_ADDRESS_AlpcFreeView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64124U)));
    target(self, p0);
}

// RVA 0x64174; ?EndCall@RPC_INTERFACE@@QEAAXIH@Z; PDB internal.
inline void RPC_INTERFACE_EndCall(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64174U)));
    target(self, p0, p1);
}

// RVA 0x642A4; ?RememberCall@SecurityCacheEntry@@QEAAXKK@Z; PDB internal.
inline void SecurityCacheEntry_RememberCall(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x642A4U)));
    target(self, p0, p1);
}

// RVA 0x64390; ?LrpcCAssociationConnectIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcCAssociationConnectIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64390U)));
    target(p0, p1);
}

// RVA 0x643B0; ?CheckLrpcBindingAndUseNDR20@@YAHPEAVMTSyntaxBinding@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CheckLrpcBindingAndUseNDR20(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x643B0U)));
    return target(p0, p1);
}

// RVA 0x643DC; ?SignalAsync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalAsync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x643DCU)));
    target(self, p0);
}

// RVA 0x64418; ?UnpickleEEInfoFromFault@LRPC_CASSOCIATION@@QEAAPEAUtagExtendedErrorInfo@@PEAU_LRPC_FAULT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_UnpickleEEInfoFromFault(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64418U)));
    return target(self, p0);
}

// RVA 0x644F4; ?ConvertPrivateEEInfoToPublicEEInfo@@YAJPEAUtagExtendedErrorInfo@@HPEAUtagRPC_EXTENDED_ERROR_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateEEInfoToPublicEEInfo(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x644F4U)));
    return target(p0, p1, p2);
}

// RVA 0x64618; ?ConvertPrivateParamToPublicParam@@YAJPEAUtagParam@@HPEAUtagRPC_EE_INFO_PARAM@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateParamToPublicParam(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64618U)));
    return target(p0, p1, p2);
}

// RVA 0x64668; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEUString@@HPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64668U)));
    return target(p0, p1, p2);
}

// RVA 0x646F4; ?LrpcMapRpcStatus@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcMapRpcStatus(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x646F4U)));
    return target(p0);
}

// RVA 0x64850; ?NMP_SyncSendRecv@@YAJPEAXIPEAEPEAIPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SyncSendRecv(void* p0, std::uint32_t p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64850U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x64AC0; ?IsRetryErrorCode@LRPC_BASE_RETRY_THUNK@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_RETRY_THUNK_IsRetryErrorCode(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64AC0U)));
    return target(self, p0);
}

// RVA 0x64B58; ?FreeEmergencyOrNormalMessageWithCompletionList@@YAXPEAVLRPC_ADDRESS@@PEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessageWithCompletionList(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64B58U)));
    target(p0, p1);
}

// RVA 0x64B80; ?FreeEmergencyOrNormalMessage@@YAXPEAX@Z; PDB internal.
inline void global_FreeEmergencyOrNormalMessage(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64B80U)));
    target(p0);
}

// RVA 0x64BB0; ?GlobalMutexClear@@YAXXZ; PDB internal.
inline void global_GlobalMutexClear() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64BB0U)));
    target();
}

// RVA 0x64C30; ?ServerListen@RPC_SERVER@@QEAAJIII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_ServerListen(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64C30U)));
    return target(self, p0, p1, p2);
}

// RVA 0x64D6C; ?WaitForStopServerListening@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitForStopServerListening(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64D6CU)));
    return target(self);
}

// RVA 0x64E6C; ?SyncWait@CLIENT_IO_PROVIDER@@QEAAJKPEAVLRPC_CLIENT_IO@@PEAVMUTEX@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_SyncWait(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64E6CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x64EDC; ?Wait@EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64EDCU)));
    return target(self, p0);
}

// RVA 0x64F08; ?CompareWithoutSecurityOptions@DCE_BINDING@@QEAAHPEAV1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_CompareWithoutSecurityOptions(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x64F08U)));
    return target(self, p0, p1);
}

// RVA 0x65138; ?CloseSecurityContext@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_C_SECURITY_CONTEXT@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_CloseSecurityContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65138U)));
    target(self, p0);
}

// RVA 0x651A0; ?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x651A0U)));
    return target(self);
}

// RVA 0x651F0; ?I_RpcInitNdrImports@@YAXPEAPEBU_NDR_CALLBACK_ROUTINES_TABLE@@@Z; PE export.
inline void global_I_RpcInitNdrImports(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x651F0U)));
    target(p0);
}

// RVA 0x65240; ?NdrUDTSimpleTypeUnmarshall1@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrUDTSimpleTypeUnmarshall1(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65240U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x65290; ?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65290U)));
    target(self);
}

// RVA 0x65390; ?Ndr64NonConformantStringUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64NonConformantStringUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65390U)));
    target(p0, p1, p2, p3);
}

// RVA 0x653B0; ?FindInterfaceManager@RPC_INTERFACE@@QEAAPEAVRPC_INTERFACE_MANAGER@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_FindInterfaceManager(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x653B0U)));
    return target(self, p0);
}

// RVA 0x65460; ?GlobalMutexRequest@@YAXXZ; PDB internal.
inline void global_GlobalMutexRequest() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65460U)));
    target();
}

// RVA 0x656D8; ?SupportedPContext@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContext(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x656D8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x65770; ?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65770U)));
    return target(self, p0);
}

// RVA 0x657C0; ?CompleteListen@LRPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x657C0U)));
    return target(self);
}

// RVA 0x65878; ?BeginAutoListenCall@RPC_INTERFACE@@QEAAXH@Z; PDB internal.
inline void RPC_INTERFACE_BeginAutoListenCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65878U)));
    target(self, p0);
}

// RVA 0x658DC; ?Increment@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Increment(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x658DCU)));
    return target(self);
}

// RVA 0x65910; ?I_RpcMgmtQueryDedicatedThreadPool@@YAEXZ; PE export.
[[nodiscard]] inline std::uint8_t global_I_RpcMgmtQueryDedicatedThreadPool() {
    using Fn = std::uint8_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65910U)));
    return target();
}

// RVA 0x65A00; ?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65A00U)));
    return target(self, p0);
}

// RVA 0x65A38; ?BeginActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_BeginActivity(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65A38U)));
    target(self);
}

// RVA 0x65AE0; ?RpcpInterfaceGroupIdleTimerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_RpcpInterfaceGroupIdleTimerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65AE0U)));
    target(p0, p1, p2);
}

// RVA 0x65B2C; ?PostIdleChangeNotification@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PostIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65B2CU)));
    target(self);
}

// RVA 0x65C38; ?EndNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_EndNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65C38U)));
    target(self);
}

// RVA 0x65C80; ?Decrement@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WAITABLE_INTERLOCKED_INTEGER_Decrement(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65C80U)));
    return target(self);
}

// RVA 0x65E08; ?IncrementCount@OSF_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_IncrementCount(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65E08U)));
    target(self);
}

// RVA 0x65E40; ?IfgroupIdleChangeNotificationWorkerCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z; PDB internal.
inline void global_IfgroupIdleChangeNotificationWorkerCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65E40U)));
    target(p0, p1, p2);
}

// RVA 0x65E50; ?PerformIdleChangeNotification@RPCP_INTERFACE_GROUP@@QEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_PerformIdleChangeNotification(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x65E50U)));
    target(self);
}

// RVA 0x66070; ?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66070U)));
    return target(self, p0);
}

// RVA 0x6614C; ?AlpcSendCancelMessage@LRPC_CASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_CASSOCIATION_AlpcSendCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6614CU)));
    target(self, p0);
}

// RVA 0x66208; ?CancelCall@LRPC_BASE_CCALL@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_CancelCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66208U)));
    target(self);
}

// RVA 0x66334; ?RpcpIsWellKnownSid@@YAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpIsWellKnownSid(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66334U)));
    return target(p0);
}

// RVA 0x663AC; ?SignalSync@LRPC_CLIENT_IO@@QEAAXJ@Z; PDB internal.
inline void LRPC_CLIENT_IO_SignalSync(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x663ACU)));
    target(self, p0);
}

// RVA 0x66400; ?Ndr64ContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66400U)));
    target(p0, p1, p2);
}

// RVA 0x66684; ?CancelCallIfThere@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_CancelCallIfThere(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66684U)));
    target(self, p0);
}

// RVA 0x66814; ?HandleCancelMessage@LRPC_SASSOCIATION@@QEAAXK@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCancelMessage(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66814U)));
    target(self, p0);
}

// RVA 0x66A30; ?LrpcpMachineAccountProviderInit@@YAKPEAT_RTL_RUN_ONCE@@PEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_LrpcpMachineAccountProviderInit(void* p0, void* p1, void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66A30U)));
    return target(p0, p1, p2);
}

// RVA 0x66B30; ?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void LRPC_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66B30U)));
    target(self, p0, p1);
}

// RVA 0x66BE4; ?NdrpUnionBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEJE@Z; PDB internal.
inline void global_NdrpUnionBufferSize(void* p0, void* p1, const void* p2, std::int32_t p3, std::uint8_t p4) {
    using Fn = void (*)(void*, void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66BE4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x66DAC; ?AlpcVerifyServerSid@LRPC_CASSOCIATION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcVerifyServerSid(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66DACU)));
    return target(self, p0);
}

// RVA 0x66E30; ?ShiftRecordBy@LRPC_SCROLLING_RECORD@@IEAAHKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCROLLING_RECORD_ShiftRecordBy(void* self, std::uint32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66E30U)));
    return target(self, p0, p1);
}

// RVA 0x66EC4; ?FindAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@KPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_FindAssociation(void* self, std::uint32_t p0, void* p1) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x66EC4U)));
    return target(self, p0, p1);
}

// RVA 0x67048; ?GenericHandleUnbind@@YAXPEBU_MIDL_STUB_DESC@@PEAEPEBEIPEAPEAX@Z; PDB internal.
inline void global_GenericHandleUnbind(const void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4) {
    using Fn = void (*)(const void*, void*, const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67048U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x67120; ?RpcpSignalEventRundownRoutine@@YAXPEAX@Z; PDB internal.
inline void global_RpcpSignalEventRundownRoutine(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67120U)));
    target(p0);
}

// RVA 0x67150; ?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67150U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x671B0; ?HandleReservedMessageRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReservedMessageRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x671B0U)));
    target(self, p0, p1);
}

// RVA 0x67230; ?CompleteListen@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67230U)));
    return target(self);
}

// RVA 0x673D0; ?GetAnonymousToken@@YAPEAXXZ; PDB internal.
[[nodiscard]] inline void* global_GetAnonymousToken() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x673D0U)));
    return target();
}

// RVA 0x67440; ?Ndr64SystemHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67440U)));
    target(p0, p1);
}

// RVA 0x67470; ?COMMON_ResubmitListenCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z; PDB internal.
inline void global_COMMON_ResubmitListenCallback(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67470U)));
    target(p0, p1, p2);
}

// RVA 0x67550; ?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67550U)));
    target(self, p0);
}

// RVA 0x67650; ?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67650U)));
    return target(self, p0);
}

// RVA 0x676B0; ?NdrpFreeMemoryList@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpFreeMemoryList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x676B0U)));
    target(p0);
}

// RVA 0x6783C; ?Cleanup@RPCP_ALPC_HANDLE_ATTR@@QEAAXXZ; PDB internal.
inline void RPCP_ALPC_HANDLE_ATTR_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6783CU)));
    target(self);
}

// RVA 0x67860; ?NdrpCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67860U)));
    target(p0, p1, p2);
}

// RVA 0x67A28; ?HandleRumpMessage@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67A28U)));
    target(self, p0);
}

// RVA 0x67A90; ?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67A90U)));
    return target(self, p0);
}

// RVA 0x67B00; ?I_RpcInitFwImports@@YAXPEAU_RPC_HELPER_FW_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitFwImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67B00U)));
    target(p0);
}

// RVA 0x67CD8; ?SetFlagInterlockedOnce@CompositeFlags@@QEAAHI@Z; PDB internal.
[[nodiscard]] inline std::int32_t CompositeFlags_SetFlagInterlockedOnce(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67CD8U)));
    return target(self, p0);
}

// RVA 0x67D00; ?LrpcServerHandleDeleteFlowsMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_DELETE_FLOWS_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleDeleteFlowsMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67D00U)));
    target(p0, p1, p2);
}

// RVA 0x67D20; ?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67D20U)));
    target(self);
}

// RVA 0x67D90; ?I_RpcInitImports@@YAXPEAU_RPC_HELPER_FUNCTION_TABLE@@@Z; PE export.
inline void global_I_RpcInitImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67D90U)));
    target(p0);
}

// RVA 0x67DEC; ?IsRpcProtocolSequenceSupported@@YAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsRpcProtocolSequenceSupported(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67DECU)));
    return target(p0);
}

// RVA 0x67F90; ?COMMON_ServerCompleteListen@@YAXPEAX@Z; PDB internal.
inline void global_COMMON_ServerCompleteListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67F90U)));
    target(p0);
}

// RVA 0x67FC0; ?COMMON_ResubmitListen@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_COMMON_ResubmitListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x67FC0U)));
    target(p0);
}

// RVA 0x6801C; ?COMMON_ListenForPNPNotifications@@YAXXZ; PDB internal.
inline void global_COMMON_ListenForPNPNotifications() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6801CU)));
    target();
}

// RVA 0x68190; ?NMP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68190U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x684F0; ?NMP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x684F0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0x6891C; ?NMP_CreateFile@@YAJPEAGKPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateFile(void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6891CU)));
    return target(p0, p1, p2);
}

// RVA 0x68ADC; ?NMP_IsLocalAlias@@YAHQEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_IsLocalAlias(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68ADCU)));
    return target(p0);
}

// RVA 0x68B4C; ?NMP_CreateDisconnectPipe@@YAJPEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CreateDisconnectPipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68B4CU)));
    return target(p0);
}

// RVA 0x68CB0; ?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68CB0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x68D28; ?GetClientName@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetClientName(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68D28U)));
    return target(self, p0, p1, p2);
}

// RVA 0x68FC0; ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_GetUserNameW(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x68FC0U)));
    return target(self, p0, p1);
}

// RVA 0x69044; ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCONTEXT_LookupUser(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69044U)));
    return target(p0, p1);
}

// RVA 0x692E0; ?RpcConfigInquireProtocolSequences@@YAJPEAPEAU_RPC_PROTSEQ_VECTORW@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcConfigInquireProtocolSequences(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x692E0U)));
    return target(p0);
}

// RVA 0x69430; ?NMP_SetSecurity@@YAJPEAUNMP_ADDRESS@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_SetSecurity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69430U)));
    return target(p0, p1);
}

// RVA 0x6958C; ?DuplicateString2@@YAPEAGPEBG0@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateString2(const void* p0, const void* p1) {
    using Fn = void* (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6958CU)));
    return target(p0, p1);
}

// RVA 0x6977C; ?CreateInterfaceGroup@RPC_SERVER@@QEAAJPEAURPC_INTERFACE_TEMPLATEW@@KPEAURPC_ENDPOINT_TEMPLATEW@@KKP6AXPEAX2K@Z2PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_CreateInterfaceGroup(void* self, void* p0, std::uint32_t p1, void* p2, std::uint32_t p3, std::uint32_t p4, void* p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6977CU)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x69C48; ?RpcpCopyInterfaceTemplate@@YAJPEAURPC_INTERFACE_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyInterfaceTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69C48U)));
    return target(p0, p1);
}

// RVA 0x69D04; ?RpcpCopyEndpointTemplate@@YAJPEAURPC_ENDPOINT_TEMPLATEW@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyEndpointTemplate(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69D04U)));
    return target(p0, p1);
}

// RVA 0x69DA0; ?Cleanup@RPCP_INTERFACE_GROUP@@AEAAXXZ; PDB internal.
inline void RPCP_INTERFACE_GROUP_Cleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69DA0U)));
    target(self);
}

// RVA 0x69F24; ?EnableAsyncIfNecessary@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_EnableAsyncIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69F24U)));
    return target(self);
}

// RVA 0x69FC0; ?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x69FC0U)));
    return target(self, p0, p1);
}

// RVA 0x6A030; ?TrySubmitWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_TrySubmitWork(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A030U)));
    return target(p0, p1);
}

// RVA 0x6A080; ?EnableAsync@LRPC_CASSOCIATION@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_EnableAsync(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A080U)));
    return target(self);
}

// RVA 0x6A180; ?CreateTimer@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z1PEAPEAVRPC_THREAD_POOL_TIMER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateTimer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A180U)));
    return target(p0, p1, p2);
}

// RVA 0x6A200; ?CreateAlpc@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@0PEAU_TP_ALPC@@0@Z0PEAPEAVRPC_THREAD_POOL_ALPC@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateAlpc(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A200U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6A2C0; ?CreateIoEx@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@00K_KPEAU_TP_IO@@@Z0HPEAPEAVRPC_THREAD_POOL_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_CreateIoEx(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A2C0U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0x6A384; ?InitializeCallbackEnvironmentIfNecessary@RPC_THREAD_POOL@@CAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_THREAD_POOL_InitializeCallbackEnvironmentIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A384U)));
    return target();
}

// RVA 0x6A4E0; ?RpcpCopyUuidVector@@YAJPEAPEAU_UUID_VECTOR@@PEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCopyUuidVector(void* p0, const void* p1) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A4E0U)));
    return target(p0, p1);
}

// RVA 0x6A650; ?BindingHandleIsDestroyed@CCALL@@UEAAXXZ; PE export.
inline void CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PE export.
inline void NDR_PIPE_HELPER32_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?CheckCompletionListUsage@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?CleanupCachedSections@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupCachedSections(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?CleanupIdleSContexts@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?CleanupSparsePipes@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?CompleteConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER64_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0, p1);
}

// RVA 0x6A650; ?CopyBindingHandleWithoutFailurePath@LRPC_BASE_BINDING_HANDLE@@UEAAXPEAV1@@Z; PE export.
inline void LRPC_BASE_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?DoNothing@BASE_ASYNC_OBJECT@@UEAAXXZ; PE export.
inline void BASE_ASYNC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?DoNothing@GENERIC_OBJECT@@UEAAXXZ; PE export.
inline void GENERIC_OBJECT_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?EncourageCallCleanup@RPC_ADDRESS@@UEAAXPEAVRPC_INTERFACE@@@Z; PE export.
inline void RPC_ADDRESS_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_499222f9cfd4d9a1(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1);
}

// RVA 0x6A650; ?Free@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_6d32c59b5c8552f2(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1);
}

// RVA 0x6A650; ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ce4de7d63e742dee(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1);
}

// RVA 0x6A650; ?Free@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z; PE export.
inline void GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_62b0d623fce98144(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1);
}

// RVA 0x6A650; ?FreeAPCInfo@CALL@@UEAAXPEAURPC_APC_INFO@@@Z; PE export.
inline void CALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?FreeBuffer@BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_FAST_BIND_CCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void LRPC_SCALL_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?FreePipeBuffer@MESSAGE_OBJECT@@UEAAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void MESSAGE_OBJECT_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?GlobalMutexVerifyOwned@@YAXXZ; PE export.
inline void global_GlobalMutexVerifyOwned() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target();
}

// RVA 0x6A650; ?LockUnlockMachineAccountProvider@@YAXHPEAX@Z; PE export.
inline void global_LockUnlockMachineAccountProvider(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1);
}

// RVA 0x6A650; ?MarshallChunkTailCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PE export.
inline void NDR_PIPE_HELPER32_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0, p1);
}

// RVA 0x6A650; ?Ndr64NoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64NoopComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6A650; ?Ndr64VaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PE export.
inline void global_Ndr64VaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2, p3);
}

// RVA 0x6A650; ?Ndr64pNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2);
}

// RVA 0x6A650; ?Ndr64pRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PE export.
inline void global_Ndr64pRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2);
}

// RVA 0x6A650; ?NdrNoopComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrNoopComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2);
}

// RVA 0x6A650; ?NdrVaryingArrayComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrVaryingArrayComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2);
}

// RVA 0x6A650; ?NdrpNoopFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpNoopFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2);
}

// RVA 0x6A650; ?NdrpRangeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PE export.
inline void global_NdrpRangeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1, p2);
}

// RVA 0x6A650; ?NdrpSimpleTypeIgnoreMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PE export.
inline void global_NdrpSimpleTypeIgnoreMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0, p1);
}

// RVA 0x6A650; ?NullAddressChangeFn@@YAXPEAX@Z; PE export.
inline void global_NullAddressChangeFn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0);
}

// RVA 0x6A650; ?PnpNotify@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?PostDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?PreDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PE export.
inline void LRPC_CALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?PrepareConnectionRelocation@BASE_CONNECTION@@UEAAXXZ; PE export.
inline void BASE_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?ProcessEvent@CALL@@UEAAXXZ; PE export.
inline void CALL_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?ProcessResponse@CALL@@UEAAXH@Z; PE export.
inline void CALL_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?ProcessSendComplete@REFERENCED_OBJECT@@UEAAXJPEAE@Z; PE export.
inline void REFERENCED_OBJECT_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0, p1);
}

// RVA 0x6A650; ?ReleaseAuditCacheEntry@SCALL@@UEAAXPEAVAuditCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?ReleaseCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z; PE export.
inline void SCALL_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self, p0);
}

// RVA 0x6A650; ?TransportProtocol__AssertProtocolListIntegrity@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PE export.
inline void global_TransportProtocol__AssertProtocolListIntegrity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(p0);
}

// RVA 0x6A650; ?Unbind@BINDING_HANDLE@@UEAAXXZ; PE export.
inline void BINDING_HANDLE_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?UnregisterCallForCancels@LRPC_BASE_CCALL@@UEAAXXZ; PE export.
inline void LRPC_BASE_CCALL_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A650; ?WaitForCalls@RPC_ADDRESS@@UEAAXXZ; PE export.
inline void RPC_ADDRESS_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A650U)));
    target(self);
}

// RVA 0x6A660; ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCach_f6a27e623d3d3b40(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A660U)));
    return target(p0, p1);
}

// RVA 0x6A660; ?Allocate@?$GenericTable@VLRPC_SCAUSAL_FLOW@@$03$1?CompareFlowId@1@CAHAEB_K0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_LRPC_SCAUSAL_FLOW__4__int____cdecl_LRPC_SCAUSAL_FLOW__Compar_4e3a749fbfcb3e9b(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A660U)));
    return target(p0, p1);
}

// RVA 0x6A660; ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_0ed4a4229381f5c7(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A660U)));
    return target(p0, p1);
}

// RVA 0x6A660; ?Allocate@?$GenericTable@VServerContextHandle@@$03$1??$DefaultCompareKeys@VWIRE_CONTEXT@@@@YAHAEBVWIRE_CONTEXT@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z; PDB internal.
[[nodiscard]] inline void* GenericTable_class_ServerContextHandle__4__int____cdecl_DefaultCompareKeys_clas_f070c8eeea27e795(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A660U)));
    return target(p0, p1);
}

// RVA 0x6A680; ?Cancel@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0);
}

// RVA 0x6A680; ?CancelAsyncCall@CALL@@UEAAJH@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0);
}

// RVA 0x6A680; ?CleanupSystemHandles@CALL@@UEAAHK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0);
}

// RVA 0x6A680; ?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetBindingOptions@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetBindingOptions@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetCallStatus@LRPC_SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SCALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetDefaultEffectiveOnly@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetEndpointUnsafe@SVR_BINDING_HANDLE@@UEAAPEAGXZ; PE export.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetNetworkAddress@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* LRPC_BASE_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetNetworkAddress@SVR_BINDING_HANDLE@@UEAAQEAGXZ; PE export.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?GetProtSeq@SVR_BINDING_HANDLE@@UEAAKXZ; PE export.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?HandleCallbackSequence@LRPC_BASE_CCALL@@MEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0);
}

// RVA 0x6A680; ?HandlePipeAckBuffer@LRPC_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0);
}

// RVA 0x6A680; ?IsCallbackDataPresent@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?IsClientReceiver@LRPC_PIPE_RECEIVER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?IsClientSender@LRPC_SERVER_PIPE_SENDER@@EEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?IsFastBindingHandle@LRPC_BINDING_HANDLE@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?IsSystemHandleSet@CALL@@UEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t CALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?PrepareBindingHandle@SVR_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PE export.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0, p1);
}

// RVA 0x6A680; ?PrepareCallForCaching@LRPC_BASE_CCALL@@MEAAHXZ; PE export.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?RestoreKeepAlivesIfNecessary@BASE_CONNECTION@@UEAAJPEAXH@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0, p1);
}

// RVA 0x6A680; ?TestCancel@CALL@@UEAAIXZ; PE export.
[[nodiscard]] inline std::uint32_t CALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self);
}

// RVA 0x6A680; ?TurnOnKeepAlivesTemp@BASE_CONNECTION@@UEAAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t BASE_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A680U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6A690; ?AbortAsyncCall@CALL@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?AbortAsyncCall@MESSAGE_OBJECT@@UEAAJK@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?AsyncReceive@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1);
}

// RVA 0x6A690; ?AsyncSend@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?Bind@BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1);
}

// RVA 0x6A690; ?FindOrCreateAuditCacheEntry@SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVAuditCacheEntry@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1);
}

// RVA 0x6A690; ?GetCallStatus@MESSAGE_OBJECT@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self);
}

// RVA 0x6A690; ?GetSystemHandle@CALL@@UEAAJKEKPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6A690; ?ImpersonateClientContainer@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self);
}

// RVA 0x6A690; ?InqClientTransportIdentity@SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?InqSecurityContext@CALL@@UEAAJPEAPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?InqSecurityContextKeyInfo@CALL@@UEAAJPEAX@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?IsServerLocal@BINDING_HANDLE@@UEAAJPEAI@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?MarshalBindingHandleAndInterfaceForNDF@BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PE export.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6A690; ?ReallocPipeBuffer@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1);
}

// RVA 0x6A690; ?RevertContainerImpersonation@SCALL@@UEAAJXZ; PE export.
[[nodiscard]] inline std::int32_t SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self);
}

// RVA 0x6A690; ?SetAsyncHandle@MESSAGE_OBJECT@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PE export.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PE export.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0);
}

// RVA 0x6A690; ?TurnOnOffKeepAlives@SCALL@@UEAAJHKK@Z; PE export.
[[nodiscard]] inline std::int32_t SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A690U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6A6A0; ?GetAssociationID@LRPC_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6A0U)));
    return target(self);
}

// RVA 0x6A6C0; ?GetCurrentInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6C0U)));
    return target(self);
}

// RVA 0x6A6C0; ?GetCurrentInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6C0U)));
    return target(self);
}

// RVA 0x6A6C0; ?GetInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6C0U)));
    return target(self);
}

// RVA 0x6A6C0; ?GetInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6C0U)));
    return target(self);
}

// RVA 0x6A6E0; ?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* LRPC_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6E0U)));
    return target(self);
}

// RVA 0x6A6F0; ?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A6F0U)));
    return target(self);
}

// RVA 0x6A710; ?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void LRPC_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A710U)));
    target(self, p0);
}

// RVA 0x6A720; ?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A720U)));
    target(self, p0);
}

// RVA 0x6A720; ?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A720U)));
    target(self, p0);
}

// RVA 0x6A740; ?InquireProcNum@LRPC_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A740U)));
    return target(self);
}

// RVA 0x6A750; ?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void LRPC_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A750U)));
    target(self, p0);
}

// RVA 0x6A770; ?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A770U)));
    return target(self, p0);
}

// RVA 0x6A770; ?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A770U)));
    return target(self, p0);
}

// RVA 0x6A770; ?IsServerLocal@LRPC_BASE_BINDING_HANDLE@@MEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A770U)));
    return target(self, p0);
}

// RVA 0x6A780; ?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A780U)));
    target(self);
}

// RVA 0x6A790; ?TestCancel@LRPC_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A790U)));
    return target(self);
}

// RVA 0x6A7B0; ?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BASE_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A7B0U)));
    return target(self);
}

// RVA 0x6A7E0; ?Cancel@OSF_CCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A7E0U)));
    return target(self, p0);
}

// RVA 0x6A800; ?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void CALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A800U)));
    target(self, p0);
}

// RVA 0x6A820; ?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_CCALL_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A820U)));
    return target(self);
}

// RVA 0x6A830; ?AsyncReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?AsyncSend@LRPC_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BIND_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?BindingCopy@MESSAGE_OBJECT@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?ConstructSPN@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?GetBuffer@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?GetBuffer@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?HandleAsyncSendFailure@LRPC_BASE_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?HandleReinitSecurityAttributes@LRPC_BASE_CCALL@@MEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?HandleSendReceiveFailure@LRPC_BASE_CCALL@@MEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?NegotiateTransferSyntax@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?PrepareBindingHandle@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?Receive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0, p1);
}

// RVA 0x6A830; ?Send@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?SendReceive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A830; ?SendReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A830U)));
    return target(self, p0);
}

// RVA 0x6A840; ?GetCallStatus@CALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CALL_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A840U)));
    return target(self);
}

// RVA 0x6A850; ?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ; PDB internal.
[[nodiscard]] inline void* BINDING_HANDLE_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A850U)));
    return target(self);
}

// RVA 0x6A860; ?GetDefaultEffectiveOnly@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A860U)));
    return target(self);
}

// RVA 0x6A860; ?IsClientReceiver@LRPC_CLIENT_PIPE_RECEIVER@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CLIENT_PIPE_RECEIVER_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A860U)));
    return target(self);
}

// RVA 0x6A860; ?IsClientSender@LRPC_PIPE_SENDER@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A860U)));
    return target(self);
}

// RVA 0x6A860; ?IsFastBindingHandle@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A860U)));
    return target(self);
}

// RVA 0x6A860; ?IsSyncCall@MESSAGE_OBJECT@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t MESSAGE_OBJECT_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A860U)));
    return target(self);
}

// RVA 0x6A870; ?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A870U)));
    return target(self, p0);
}

// RVA 0x6A8B0; ?Cancel@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8B0U)));
    return target(self, p0);
}

// RVA 0x6A8D0; ?GetAssociationID@OSF_SCALL@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8D0U)));
    return target(self);
}

// RVA 0x6A8F0; ?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ; PDB internal.
[[nodiscard]] inline void* OSF_SCALL_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A8F0U)));
    return target(self);
}

// RVA 0x6A910; ?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A910U)));
    return target(self, p0);
}

// RVA 0x6A930; ?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCONNECTION_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A930U)));
    target(self, p0);
}

// RVA 0x6A940; ?InquireProcNum@OSF_SCALL@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t OSF_SCALL_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A940U)));
    return target(self);
}

// RVA 0x6A950; ?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z; PDB internal.
inline void OSF_SCALL_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A950U)));
    target(self, p0);
}

// RVA 0x6A970; ?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A970U)));
    return target(self, p0, p1);
}

// RVA 0x6A990; ?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A990U)));
    target(self);
}

// RVA 0x6A9A0; ?TestCancel@OSF_SCALL@@UEAAIXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_SCALL_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9A0U)));
    return target(self);
}

// RVA 0x6A9B0; ?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9B0U)));
    return target(self);
}

// RVA 0x6A9C0; ?InqPrivateOption@BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9C0U)));
    return target(self, p0, p1);
}

// RVA 0x6A9D0; ?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9D0U)));
    return target(self, p0);
}

// RVA 0x6A9E0; ?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9E0U)));
    return target(self, p0);
}

// RVA 0x6A9F0; ?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6A9F0U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6AA10; ?SbFilterProcedure_AeNamespace@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_AeNamespace(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA10U)));
    return target(p0);
}

// RVA 0x6AA20; ?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA20U)));
    target(self, p0);
}

// RVA 0x6AA40; ?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AA40U)));
    target(self, p0);
}

// RVA 0x6AAA0; ?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAA0U)));
    target(self);
}

// RVA 0x6AAC0; ?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAC0U)));
    return target(self);
}

// RVA 0x6AAD0; ?GetPresentationContext@LRPC_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAD0U)));
    return target(self);
}

// RVA 0x6AAF0; ?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AAF0U)));
    return target(self);
}

// RVA 0x6AB10; ?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB10U)));
    return target(self, p0);
}

// RVA 0x6AB40; ?FwRtGetServerMutex@@YAPEAVMUTEX@@XZ; PDB internal.
[[nodiscard]] inline void* global_FwRtGetServerMutex() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB40U)));
    return target();
}

// RVA 0x6AB80; ?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AB80U)));
    target(self);
}

// RVA 0x6ABB0; ?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABB0U)));
    target(self, p0, p1);
}

// RVA 0x6ABC0; ?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABC0U)));
    target(self, p0, p1);
}

// RVA 0x6ABD0; ?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABD0U)));
    target(self, p0);
}

// RVA 0x6ABF0; ?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ABF0U)));
    return target(self);
}

// RVA 0x6AC00; ?GetEndpoint@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC00U)));
    return target(self);
}

// RVA 0x6AC00; ?GetEndpointUnsafe@LRPC_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC00U)));
    return target(self);
}

// RVA 0x6AC20; ?GetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC20U)));
    return target(self);
}

// RVA 0x6AC20; ?GetEndpointUnsafe@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC20U)));
    return target(self);
}

// RVA 0x6AC30; ?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t LRPC_BASE_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC30U)));
    return target(self);
}

// RVA 0x6AC40; ?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC40U)));
    return target(self, p0);
}

// RVA 0x6AC50; ?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC50U)));
    target(self, p0);
}

// RVA 0x6AC60; ?Ndr64SystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC60U)));
    target(p0, p1, p2);
}

// RVA 0x6AC60; ?NdrSystemHandleBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSystemHandleBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC60U)));
    target(p0, p1, p2);
}

// RVA 0x6AC80; ?NdrSystemHandleMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrSystemHandleMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AC80U)));
    return target(p0, p1);
}

// RVA 0x6ACB0; ?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ACB0U)));
    target(self, p0);
}

// RVA 0x6ACD0; ?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ACD0U)));
    return target(self);
}

// RVA 0x6ACF0; ?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER32_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ACF0U)));
    return target(self);
}

// RVA 0x6AD10; ?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD10U)));
    return target(self);
}

// RVA 0x6AD10; ?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD10U)));
    return target(self);
}

// RVA 0x6AD20; ?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD20U)));
    return target(self);
}

// RVA 0x6AD30; ?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD30U)));
    return target(self);
}

// RVA 0x6AD30; ?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD30U)));
    return target(self, p0, p1);
}

// RVA 0x6AD40; ?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void NONOICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD40U)));
    target(self, p0);
}

// RVA 0x6AD60; ?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z; PDB internal.
inline void OICF_POINTER_QUEUE_STATE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD60U)));
    target(self, p0);
}

// RVA 0x6AD90; ?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z; PDB internal.
inline void NDR_MINICOMPUTE_QUEUE_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AD90U)));
    target(self, p0);
}

// RVA 0x6ADC0; ?ConvertRuntimeTimeoutToWSTimeout@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_ConvertRuntimeTimeoutToWSTimeout(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADC0U)));
    return target(p0);
}

// RVA 0x6ADE0; ?GetRpcVerifierSettings@@YAPEAU_tRpcVerifierSettings@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetRpcVerifierSettings() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADE0U)));
    return target();
}

// RVA 0x6ADF0; ?HVSOCKET_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADF0U)));
    return target(p0, p1);
}

// RVA 0x6AE40; ?NMP_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE40U)));
    return target(p0);
}

// RVA 0x6AE40; ?WS_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_WS_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE40U)));
    return target(p0);
}

// RVA 0x6AE50; ?NMP_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_NMP_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE50U)));
    return target(p0);
}

// RVA 0x6AE90; ?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AE90U)));
    target(self, p0);
}

// RVA 0x6AEB0; ?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ; PDB internal.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEB0U)));
    return target(self);
}

// RVA 0x6AED0; ?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ; PDB internal.
[[nodiscard]] inline const void* NDR_PIPE_HELPER64_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AED0U)));
    return target(self);
}

// RVA 0x6AEE0; ?Ndr64ContextHandleSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AEE0U)));
    target(p0, p1, p2);
}

// RVA 0x6AF08; ?DoWork@BCache2@@QEAAXXZ; PDB internal.
inline void BCache2_DoWork(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF08U)));
    target(self);
}

// RVA 0x6AF54; ?UpdateStatsIfNecessary@BCache2Stats@@QEAAXXZ; PDB internal.
inline void BCache2Stats_UpdateStatsIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6AF54U)));
    target(self);
}

// RVA 0x6B184; ?PurgeBucket@BCache2Cache@@QEAAXI@Z; PDB internal.
inline void BCache2Cache_PurgeBucket(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B184U)));
    target(self, p0);
}

// RVA 0x6B1CC; ?PrepareCaching@BCache2@@IEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t BCache2_PrepareCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B1CCU)));
    return target(self);
}

// RVA 0x6B2B0; ?Ndr64MesTypeEncode@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBEPEBX@Z; PDB internal.
inline void global_Ndr64MesTypeEncode(void* p0, const void* p1, const void* p2, const void* p3, const void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B2B0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x6B5D0; ?Ndr64pCommonTypeHeaderSize@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pCommonTypeHeaderSize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B5D0U)));
    target(p0);
}

// RVA 0x6B6C0; ?AdvanceRecord@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z; PDB internal.
inline void LRPC_CANCEL_HISTORY_INFORMATION_AdvanceRecord(void* self, std::uint32_t p0, void* p1) {
    using Fn = void (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6B6C0U)));
    target(self, p0, p1);
}

// RVA 0x6BB40; ?NMP_FlushPipe@@YAJPEAVNMP_PIPE_INSTANCE@@PEAUNMP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_FlushPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BB40U)));
    return target(p0, p1);
}

// RVA 0x6BC08; ?AllocateCell@CellHeap@@QEAAPEAUtagDebugFreeCell@@PEAH@Z; PDB internal.
[[nodiscard]] inline void* CellHeap_AllocateCell(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BC08U)));
    return target(self, p0);
}

// RVA 0x6BCD8; ?FreeCell@CellHeap@@QEAAXPEAXPEAH@Z; PDB internal.
inline void CellHeap_FreeCell(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BCD8U)));
    target(self, p0, p1);
}

// RVA 0x6BE00; ?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_SCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BE00U)));
    target(self, p0, p1);
}

// RVA 0x6BF20; ?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_TransAsyncSend(void* self, void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6BF20U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6C000; ?CO_Send@@YAJPEAXIPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CO_Send(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C000U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6C0C0; ?SetDebugClientCallInformation@CCALL@@IEAAJPEAPEAUtagDebugClientCallInfo@@PEAHPEAPEAUtagDebugCallTargetInfo@@1PEAU_RPC_MESSAGE@@PEAUtagDebugThreadInfo@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CCALL_SetDebugClientCallInformation(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C0C0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6C1C8; ?InitializeServerSideCellHeapIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeServerSideCellHeapIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C1C8U)));
    return target();
}

// RVA 0x6C1EC; ?InitializeServerSideCellHeap@CellHeap@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_InitializeServerSideCellHeap(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C1ECU)));
    return target(self);
}

// RVA 0x6C274; ?AllocateCellSection@CellHeap@@AEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_AllocateCellSection(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C274U)));
    return target(self, p0);
}

// RVA 0x6C2C0; ?AllocateCellSection@CellSection@@SAPEAV1@PEAJHPEAU_SECURITY_DESCRIPTOR@@PEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline void* CellSection_AllocateCellSection(void* p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C2C0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6C530; ?SectionCreatedNotify@CellHeap@@QEAAJPEAVCellSection@@PEAKPEAUtagDebugFreeCell@@2@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_SectionCreatedNotify(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C530U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x6C61C; ?InitializeNewPage@CellSection@@AEAAXPEAX@Z; PDB internal.
inline void CellSection_InitializeNewPage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C61CU)));
    target(self, p0);
}

// RVA 0x6C67C; ?GenerateSectionName@@YAXPEAGHKPEAK@Z; PDB internal.
inline void global_GenerateSectionName(void* p0, std::int32_t p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C67CU)));
    target(p0, p1, p2, p3);
}

// RVA 0x6C770; ?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C770U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6C770; ?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C770U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0x6C770; ?WS_CONNECTION__Send@@YAJPEAVWS_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Send(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C770U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6C79C; ?AcceptFirstTime@OSF_SCONNECTION@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C79CU)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6C868; ?AcceptFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptFirstTime(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6C868U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0x6CA84; ?AcceptThirdLeg@OSF_SCONNECTION@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CA84U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6CB24; ?AcceptThirdLeg@SECURITY_CONTEXT@@QEAAJKPEAU_SecBufferDesc@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_AcceptThirdLeg(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CB24U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6CD68; ?SetMaximumLengths@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SetMaximumLengths(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CD68U)));
    return target(self);
}

// RVA 0x6CDDC; ?RpcpErrorAddRecord@@YAXKJGKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_7(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CDDCU)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6CE54; ?TransQueryClientIpAddress@OSF_SCONNECTION@@QEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_SCONNECTION_TransQueryClientIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CE54U)));
    target(self, p0);
}

// RVA 0x6CE80; ?GetAssociationContextCollection@ASSOCIATION_HANDLE@@QEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t ASSOCIATION_HANDLE_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CE80U)));
    return target(self, p0);
}

// RVA 0x6CEC4; ?InitializeCellHeap@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeCellHeap() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CEC4U)));
    return target();
}

// RVA 0x6CFFC; ?CreateSecurityDescriptor@CellHeap@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t CellHeap_CreateSecurityDescriptor(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6CFFCU)));
    return target(self);
}

// RVA 0x6D0D8; ?RemoveReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D0D8U)));
    target(self);
}

// RVA 0x6D168; ?CleanupCallAndSendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_CleanupCallAndSendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D168U)));
    target(self, p0, p1);
}

// RVA 0x6D1F0; ?SendFault@OSF_SCONNECTION@@QEAAXJHKG@Z; PDB internal.
inline void OSF_SCONNECTION_SendFault(void* self, std::int32_t p0, std::int32_t p1, std::uint32_t p2, std::uint16_t p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D1F0U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0x6D330; ?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D330U)));
    return target(self, p0);
}

// RVA 0x6D348; ?SaveHeader@@YAHPEAPEAXPEAKPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SaveHeader(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D348U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6D3D4; ?AddReference@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D3D4U)));
    target(self);
}

// RVA 0x6D458; ?AcquireCredentials@RPC_SERVER@@QEAAJKKPEAPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_AcquireCredentials(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D458U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6D558; ?CheckForFailedThirdLeg@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CheckForFailedThirdLeg(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D558U)));
    return target(self);
}

// RVA 0x6D5A8; ?FindSecurityContext@OSF_SCONNECTION@@QEAAPEAVSSECURITY_CONTEXT@@KKK@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindSecurityContext(void* self, std::uint32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void* (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D5A8U)));
    return target(self, p0, p1, p2);
}

// RVA 0x6D5FC; ?UpdateAdditionalSpaceForSecurity@SECURITY_CONTEXT@@QEAAXH@Z; PDB internal.
inline void SECURITY_CONTEXT_UpdateAdditionalSpaceForSecurity(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D5FCU)));
    target(self, p0);
}

// RVA 0x6D640; ?ValidateUpgradeCriteria@SSECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SSECURITY_CONTEXT_ValidateUpgradeCriteria(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D640U)));
    target(self);
}

// RVA 0x6D660; ?CO_NmpDirectConnectThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_NmpDirectConnectThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D660U)));
    target(p0, p1);
}

// RVA 0x6D690; ?COMMON_TowerConstruct@@YAJPEAD00PEAGPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerConstruct(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6D690U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6DAE0; ?COMMON_TowerExplode@@YAJPEAE0KPEAPEAD11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_COMMON_TowerExplode(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DAE0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x6DCF4; ?NMP_BuildDefaultDaclForPipe@@YAJPEAXPEAPEAU_ACL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_BuildDefaultDaclForPipe(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6DCF4U)));
    return target(p0, p1);
}

// RVA 0x6E170; ?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_ADDRESS_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E170U)));
    return target(self);
}

// RVA 0x6E350; ?GetLoadedClientTransportInfoFromId@@YAPEAVTRANS_INFO@@G@Z; PDB internal.
[[nodiscard]] inline void* global_GetLoadedClientTransportInfoFromId(std::uint16_t p0) {
    using Fn = void* (*)(std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E350U)));
    return target(p0);
}

// RVA 0x6E520; ?HVSOCKET_ResolveServerEndpoint@@YAJPEAGPEATWS_SOCKADDR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveServerEndpoint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E520U)));
    return target(p0, p1);
}

// RVA 0x6E588; ?HVSOCKET_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_BuildAddressVector(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E588U)));
    return target(p0);
}

// RVA 0x6E5F4; ?HVSOCKET_GetLocalNetworkAddress@@YAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_GetLocalNetworkAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E5F4U)));
    return target(p0);
}

// RVA 0x6E690; ?HVSOCKET_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E690U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6E784; ?VerifyProtocolIsFunctional@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_VerifyProtocolIsFunctional(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E784U)));
    return target(self, p0);
}

// RVA 0x6E7C4; ?SubmitAddressChangeQuery@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_SubmitAddressChangeQuery(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E7C4U)));
    return target(self);
}

// RVA 0x6E878; ?ResubmitQueriesIfNecessary@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_ResubmitQueriesIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E878U)));
    return target();
}

// RVA 0x6E92C; ?EndpointToPortNumber@@YAJPEAGAEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EndpointToPortNumber(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E92CU)));
    return target(p0, p1);
}

// RVA 0x6E97C; ?MonitorFunctionalProtocolForAddressChange@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_MonitorFunctionalProtocolForAddressChange(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E97CU)));
    return target(self, p0);
}

// RVA 0x6E9E4; ?OpenAddressChangeRequestSocket@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_OpenAddressChangeRequestSocket(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6E9E4U)));
    return target(self, p0);
}

// RVA 0x6EAA0; ?TCP_ServerListen@@YAJPEAXPEAGPEAPEAGI0KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListen(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EAA0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x6EAD8; ?HandlePnPStateChange@TransportProtocol@@SAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_HandlePnPStateChange() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EAD8U)));
    return target();
}

// RVA 0x6EBD0; ?WS_SubmitAccept@@YAXPEAUBASE_ADDRESS@@@Z; PDB internal.
inline void global_WS_SubmitAccept(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6EBD0U)));
    target(p0);
}

// RVA 0x6ED60; ?TCP_ServerListenEx@@YAJPEAXPEAGPEAPEAGI0KKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_ServerListenEx(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::int32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ED60U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0x6F2B4; ?NextAddress@IP_ADDRESS_RESOLVER@@QEAAJPEAUsockaddr_storage@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t IP_ADDRESS_RESOLVER_NextAddress(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F2B4U)));
    return target(self, p0);
}

// RVA 0x6F39C; ?WS_ServerListenCommon@@YAJPEAUWS_ADDRESS@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ServerListenCommon(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F39CU)));
    return target(p0, p1);
}

// RVA 0x6F69C; ?HandleProtocolChange@TransportProtocol@@QEAAXPEAU_WSAPROTOCOL_INFOW@@HH@Z; PDB internal.
inline void TransportProtocol_HandleProtocolChange(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6F69CU)));
    target(self, p0, p1, p2);
}

// RVA 0x6FA30; ?FunctionalProtocolDetected@TransportProtocol@@SAXH@Z; PDB internal.
inline void TransportProtocol_FunctionalProtocolDetected(std::int32_t p0) {
    using Fn = void (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FA30U)));
    target(p0);
}

// RVA 0x6FAC4; ?IsAddressChangeMonitoringOn@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeMonitoringOn(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FAC4U)));
    return target(self, p0);
}

// RVA 0x6FAFC; ?AddObjectToProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void TransportProtocol_AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FAFCU)));
    target(p0);
}

// RVA 0x6FC0C; ?MirrorProtocolState@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_MirrorProtocolState(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FC0CU)));
    target(self, p0);
}

// RVA 0x6FC5C; ?CancelAddressChangeRequestIfNecessary@TransportProtocol@@AEAAXHH@Z; PDB internal.
inline void TransportProtocol_CancelAddressChangeRequestIfNecessary(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FC5CU)));
    target(self, p0, p1);
}

// RVA 0x6FCA4; ?IsHTTPv1Protocol@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsHTTPv1Protocol(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FCA4U)));
    return target(p0);
}

// RVA 0x6FCC0; ?IsAddressChangeFnDefined@TransportProtocol@@AEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_IsAddressChangeFnDefined(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FCC0U)));
    return target(self);
}

// RVA 0x6FCEC; ?IP_BuildAddressVector@@YAJPEAPEAUNETWORK_ADDRESS_VECTOR@@KPEAGPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IP_BuildAddressVector(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FCECU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x6FFF8; ?SameSecurityDescriptor@RPC_ADDRESS@@QEAAHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_SameSecurityDescriptor(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6FFF8U)));
    return target(self, p0);
}

// RVA 0x702B4; ?InquirePrincipalName@RPC_SERVER@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquirePrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x702B4U)));
    return target(self, p0, p1);
}

// RVA 0x706D4; ?AnsiToUnicodeString@@YAJPEAEPEAU_UNICODE_STRING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_AnsiToUnicodeString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x706D4U)));
    return target(p0, p1);
}

// RVA 0x70724; ?PruneForEpRegistration@RPCP_INTERFACE_GROUP@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPCP_INTERFACE_GROUP_PruneForEpRegistration(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70724U)));
    return target(self);
}

// RVA 0x7095C; ?WS_TransportLoad@@YAPEBURPC_CONNECTION_TRANSPORT@@H@Z; PDB internal.
[[nodiscard]] inline const void* global_WS_TransportLoad(std::int32_t p0) {
    using Fn = const void* (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7095CU)));
    return target(p0);
}

// RVA 0x709E4; ?RPC_WSAStartup@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_WSAStartup() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x709E4U)));
    return target();
}

// RVA 0x70A40; ?OsfMapRpcProtocolSequence@@YAJPEAGPEAPEAVTRANS_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_OsfMapRpcProtocolSequence(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70A40U)));
    return target(p0, p1);
}

// RVA 0x70A98; ?RpcpCreateResourceManager@@YAJPEAPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpCreateResourceManager(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70A98U)));
    return target(p0);
}

// RVA 0x70C08; ?LookupFailedCleanup@EP_LOOKUP_DATA@@QEAAXXZ; PDB internal.
inline void EP_LOOKUP_DATA_LookupFailedCleanup(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70C08U)));
    target(self);
}

// RVA 0x70C60; ?RpcpErrorAddRecord@@YAXKJGPEAG0@Z; PDB internal.
inline void global_RpcpErrorAddRecord_8(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70C60U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x70D6C; ?ProcessNewAddressEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessNewAddressEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x70D6CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x71010; ?NMP_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_NMP_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71010U)));
    target(p0);
}

// RVA 0x71110; ?PnpNotify@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71110U)));
    target(self);
}

// RVA 0x71E50; ?<lambda_invoker_cdecl>@<lambda_152aa9d2a3a0648fa2fa7fcef514b376>@@CAXPEAX@Z; PDB internal.
inline void lambda_152aa9d2a3a0648fa2fa7fcef514b376___lambda_invoker_cdecl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71E50U)));
    target(p0);
}

// RVA 0x71E80; ?<lambda_invoker_cdecl>@<lambda_1ad7ecfab602a777ecf020873216a663>@@CAXPEAX@Z; PDB internal.
inline void lambda_1ad7ecfab602a777ecf020873216a663___lambda_invoker_cdecl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71E80U)));
    target(p0);
}

// RVA 0x71F10; ?<lambda_invoker_cdecl>@<lambda_aa194dc0bf891154933407eb98fb868a>@@CAXPEAX@Z; PDB internal.
inline void lambda_aa194dc0bf891154933407eb98fb868a___lambda_invoker_cdecl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71F10U)));
    target(p0);
}

// RVA 0x71F90; ?<lambda_invoker_cdecl>@<lambda_fee8cea507d2413a58be13acfb66740a>@@CAXPEAX@Z; PDB internal.
inline void lambda_fee8cea507d2413a58be13acfb66740a___lambda_invoker_cdecl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x71F90U)));
    target(p0);
}

// RVA 0x76D14; ?wil_RtlStagingConfig_QueryFeatureState@@YAHPEAUwil_FeatureState@@IHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_RtlStagingConfig_QueryFeatureState(void* p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76D14U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x76E34; ?wil_RtlStagingConfig_RecordFeatureUsage@@YAJIIH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_RtlStagingConfig_RecordFeatureUsage(std::uint32_t p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76E34U)));
    return target(p0, p1, p2);
}

// RVA 0x76F58; ?wil_StagingConfig_RecordFeatureUsage@@YAJIIH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_StagingConfig_RecordFeatureUsage(std::uint32_t p0, std::uint32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76F58U)));
    return target(p0, p1, p2);
}

// RVA 0x76FE8; ?wil_details_GetNtDllModuleHandle@@YAPEAUHINSTANCE__@@XZ; PDB internal.
[[nodiscard]] inline void* global_wil_details_GetNtDllModuleHandle() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x76FE8U)));
    return target();
}

// RVA 0x77020; ?wil_details_NtQueryWnfStateData@@YAJPEBU__WIL__WNF_STATE_NAME@@PEBU__WIL__WNF_TYPE_ID@@PEBXPEAKPEAX3@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_NtQueryWnfStateData(const void* p0, const void* p1, const void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(const void*, const void*, const void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77020U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0x770A8; ?wil_details_NtUpdateWnfStateData@@YAJPEBU__WIL__WNF_STATE_NAME@@PEBXKPEBU__WIL__WNF_TYPE_ID@@1KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_NtUpdateWnfStateData(const void* p0, const void* p1, std::uint32_t p2, const void* p3, const void* p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = std::int32_t (*)(const void*, const void*, std::uint32_t, const void*, const void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x770A8U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0x77144; ?wil_details_RtlRegisterFeatureConfigurationChangeNotification@@YAJP6AXPEAX@Z0PEA_KPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_RtlRegisterFeatureConfigurationChangeNotification(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77144U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x7726C; ?wil_details_StagingConfigFeature_HasUniqueState@@YAHPEBUwil_details_StagingConfigFeature@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_StagingConfigFeature_HasUniqueState(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7726CU)));
    return target(p0);
}

// RVA 0x772A8; ?wil_details_StagingConfig_AreAnyFeaturesConfigured@@YAHPEAUwil_details_StagingConfig@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_StagingConfig_AreAnyFeaturesConfigured(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x772A8U)));
    return target(p0);
}

// RVA 0x77334; ?wil_details_StagingConfig_FireNotification@@YAJPEAUwil_details_StagingConfig@@IGH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_StagingConfig_FireNotification(void* p0, std::uint32_t p1, std::uint16_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint16_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77334U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x774E0; ?wil_details_StagingConfig_Free@@YAXPEAUwil_details_StagingConfig@@@Z; PDB internal.
inline void global_wil_details_StagingConfig_Free(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x774E0U)));
    target(p0);
}

// RVA 0x7783C; ?wil_details_StagingConfig_QueryFeatureState@@YAHPEAUwil_details_StagingConfig@@PEAUwil_FeatureState@@IH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_wil_details_StagingConfig_QueryFeatureState(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7783CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x77C10; ?CallFailed@OSF_CCALL@@AEAAXJHH@Z; PDB internal.
inline void OSF_CCALL_CallFailed(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x77C10U)));
    target(self, p0, p1, p2);
}

// RVA 0x78570; ?SetSystemHandle@CALL@@UEAAJPEAXEKPEAK@Z; PE export.
[[nodiscard]] inline std::int32_t CALL_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78570U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0x78610; ?NdrTypeMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrTypeMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78610U)));
    return target(p0, p1);
}

// RVA 0x78630; ?NdrTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78630U)));
    target(p0, p1, p2);
}

// RVA 0x78650; ?Ndr64TopLevelTypeMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78650U)));
    target(p0, p1);
}

// RVA 0x7866C; ?Ndr64EmbeddedTypeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedTypeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7866CU)));
    target(p0, p1, p2);
}

// RVA 0x78688; ?Ndr64PointeeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64PointeeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78688U)));
    target(p0, p1, p2);
}

// RVA 0x786E4; ?Ndr64ToplevelTypeFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64ToplevelTypeFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x786E4U)));
    target(p0, p1, p2);
}

// RVA 0x78700; ?Ndr64EmbeddedTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78700U)));
    target(p0, p1, p2);
}

// RVA 0x7871C; ?Ndr64TopLevelTypeSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7871CU)));
    target(p0, p1, p2);
}

// RVA 0x78738; ?Ndr64TopLevelTypeMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelTypeMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78738U)));
    target(p0, p1, p2);
}

// RVA 0x78754; ?Ndr64TopLevelTypeUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelTypeUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x78754U)));
    target(p0, p1, p2, p3);
}

// RVA 0xA5150; ?InitializeRpcVerifier@@YAXXZ; PDB internal.
inline void global_InitializeRpcVerifier() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5150U)));
    target();
}

// RVA 0xA59D4; ?LoadRpcShim@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadRpcShim() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA59D4U)));
    return target();
}

// RVA 0xA5D60; ?AckAndFreePipeBuffers@LRPC_SCALL@@AEAAXPEAU_LIST_ENTRY@@HJ@Z; PDB internal.
inline void LRPC_SCALL_AckAndFreePipeBuffers(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5D60U)));
    target(self, p0, p1, p2);
}

// RVA 0xA5EDC; ?AddActiveCall@LRPC_SASSOCIATION@@QEAAHPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AddActiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5EDCU)));
    return target(self, p0);
}

// RVA 0xA5F9C; ?AgeOldestCachedSContext@LRPC_SASSOCIATION@@AEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_AgeOldestCachedSContext(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA5F9CU)));
    target(self);
}

// RVA 0xA6014; ?AllocateCall@LRPC_SASSOCIATION@@AEAAJPEAPEAVLRPC_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AllocateCall(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6014U)));
    return target(self, p0, p1);
}

// RVA 0xA621C; ?AlpcDeferredSend@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AlpcDeferredSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA621CU)));
    return target(self, p0);
}

// RVA 0xA6588; ?AsyncPipeSend@LRPC_SCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncPipeSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6588U)));
    return target(self, p0);
}

// RVA 0xA6850; ?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6850U)));
    return target(self, p0, p1);
}

// RVA 0xA6AE4; ?BeginNullManagerCall@RPC_INTERFACE@@QEAAXXZ; PDB internal.
inline void RPC_INTERFACE_BeginNullManagerCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6AE4U)));
    target(self);
}

// RVA 0xA6B64; ?CFCallDispatchFailure@LRPC_SASSOCIATION@@QEAAHPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_CFCallDispatchFailure(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6B64U)));
    return target(self, p0);
}

// RVA 0xA6BD0; ?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6BD0U)));
    target(self);
}

// RVA 0xA6C38; ?CleanupSparsePipes@LRPC_SASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_SASSOCIATION_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6C38U)));
    target(self);
}

// RVA 0xA6E1C; ?FaultAlpcPipeAck@LRPC_ADDRESS@@QEAAXPEAU_LRPC_PIPE_ACK@@J@Z; PDB internal.
inline void LRPC_ADDRESS_FaultAlpcPipeAck(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6E1CU)));
    target(self, p0, p1);
}

// RVA 0xA6F30; ?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6F30U)));
    target(self, p0);
}

// RVA 0xA6F74; ?FreePipeChunk@LRPC_SCALL@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1K@Z; PDB internal.
inline void LRPC_SCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA6F74U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xA7000; ?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_SCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7000U)));
    target(self, p0);
}

// RVA 0xA7090; ?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7090U)));
    return target(self, p0, p1);
}

// RVA 0xA70EC; ?GetCurrentModifiedId@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetCurrentModifiedId(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA70ECU)));
    return target(self, p0, p1);
}

// RVA 0xA7230; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7230U)));
    return target(self, p0);
}

// RVA 0xA7230; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7230U)));
    return target(self, p0);
}

// RVA 0xA7240; ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7240U)));
    return target(self, p0);
}

// RVA 0xA7240; ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7240U)));
    return target(self, p0);
}

// RVA 0xA727C; ?HandleBrokenPipeMessage@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleBrokenPipeMessage(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA727CU)));
    target(self, p0, p1);
}

// RVA 0xA734C; ?HandleCommonFailure@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@HHH@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCommonFailure(void* self, std::int32_t p0, void* p1, void* p2, std::int32_t p3, std::int32_t p4, std::int32_t p5) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA734CU)));
    target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xA73B8; ?HandlePipeAck@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandlePipeAck(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA73B8U)));
    target(self, p0, p1, p2);
}

// RVA 0xA7454; ?HandlePipeAckOrPull@LRPC_SASSOCIATION@@QEAAJPEAPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7454U)));
    return target(self, p0);
}

// RVA 0xA7574; ?HandlePipeAckOrPull@LRPC_SCALL@@QEAAJPEAPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_HandlePipeAckOrPull(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7574U)));
    return target(self, p0);
}

// RVA 0xA7AE4; ?HandleRumpMessage@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleRumpMessage(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7AE4U)));
    target(self, p0);
}

// RVA 0xA7B68; ?ImpersonateClient@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClient(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7B68U)));
    return target(self, p0);
}

// RVA 0xA7C30; ?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7C30U)));
    return target(self, p0);
}

// RVA 0xA7CE0; ?ImpersonateClientContainer@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_ImpersonateClientContainer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7CE0U)));
    return target(self, p0);
}

// RVA 0xA7D90; ?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7D90U)));
    return target(self);
}

// RVA 0xA7DAC; ?InitOutPipeData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_InitOutPipeData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7DACU)));
    return target(self);
}

// RVA 0xA7FB0; ?IsSyncCall@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7FB0U)));
    return target(self);
}

// RVA 0xA7FB0; ?IsSyncCall@OSF_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7FB0U)));
    return target(self);
}

// RVA 0xA7FD0; ?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7FD0U)));
    return target(self);
}

// RVA 0xA7FE4; ?KillPipe@LRPC_SCALL@@QEAAXJHH@Z; PDB internal.
inline void LRPC_SCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA7FE4U)));
    target(self, p0, p1, p2);
}

// RVA 0xA8418; ?KillPipe@LRPC_S_OUT_PIPE@@QEAAXJHPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_S_OUT_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8418U)));
    target(self, p0, p1, p2);
}

// RVA 0xA8598; ?LookupBinding@LRPC_SASSOCIATION@@QEAAPEAVLRPC_SBINDING@@K@Z; PDB internal.
[[nodiscard]] inline void* LRPC_SASSOCIATION_LookupBinding(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8598U)));
    return target(self, p0);
}

// RVA 0xA8610; ?LrpcSAssociationIoHandler@@YAXPEAUtagLRPC_IO_TARGET@@PEAX@Z; PDB internal.
inline void global_LrpcSAssociationIoHandler(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8610U)));
    target(p0, p1);
}

// RVA 0xA8630; ?LrpcServerHandleBrokenPipeMessage@@YAXPEAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z; PDB internal.
inline void global_LrpcServerHandleBrokenPipeMessage(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8630U)));
    target(p0, p1, p2);
}

// RVA 0xA8640; ?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8640U)));
    return target(self, p0);
}

// RVA 0xA8640; ?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8640U)));
    return target(self, p0);
}

// RVA 0xA8710; ?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z; PDB internal.
inline void LRPC_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8710U)));
    target(self, p0);
}

// RVA 0xA87A4; ?QueueOrDispatchCall@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_QueueOrDispatchCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA87A4U)));
    target(self);
}

// RVA 0xA8980; ?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8980U)));
    return target(self, p0, p1);
}

// RVA 0xA8BE0; ?Receive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8BE0U)));
    return target(self, p0, p1);
}

// RVA 0xA8BE0; ?Send@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8BE0U)));
    return target(self, p0);
}

// RVA 0xA8C84; ?RecordCausalFlowOOMDispatchFailure@LRPC_SCAUSAL_FLOW@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCAUSAL_FLOW_RecordCausalFlowOOMDispatchFailure(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8C84U)));
    return target(self, p0);
}

// RVA 0xA8CDC; ?RecordSuccessfulPipeSend@LRPC_SCALL@@AEAAXH@Z; PDB internal.
inline void LRPC_SCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8CDCU)));
    target(self, p0);
}

// RVA 0xA8D80; ?RejectNewConnectionRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_RejectNewConnectionRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8D80U)));
    target(self, p0, p1);
}

// RVA 0xA8E48; ?ReplyWithPipeFault@LRPC_SCALL@@AEAAJPEAU_LRPC_FAULT_MESSAGE@@HJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ReplyWithPipeFault(void* self, void* p0, std::int32_t p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8E48U)));
    return target(self, p0, p1, p2);
}

// RVA 0xA8F20; ?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8F20U)));
    return target(self);
}

// RVA 0xA8F50; ?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8F50U)));
    target(self);
}

// RVA 0xA8F68; ?SaveClientToken@LRPC_SCALL@@QEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SaveClientToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA8F68U)));
    return target(self, p0);
}

// RVA 0xA9088; ?SendDeferredReply@LRPC_SCALL@@QEAAXXZ; PDB internal.
inline void LRPC_SCALL_SendDeferredReply(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9088U)));
    target(self);
}

// RVA 0xA9160; ?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9160U)));
    target(self);
}

// RVA 0xA9178; ?SparsePipeDetected@LRPC_SASSOCIATION@@AEAAJPEAVLRPC_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_SparsePipeDetected(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9178U)));
    return target(self, p0);
}

// RVA 0xA92D8; ?UnlockCompletionListZone@LRPC_ADDRESS@@AEAAXXZ; PDB internal.
inline void LRPC_ADDRESS_UnlockCompletionListZone(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA92D8U)));
    target(self);
}

// RVA 0xA9930; ?I_RpcFixTransferSyntax@@YAXPEAU_RPC_MESSAGE@@@Z; PE export.
inline void global_I_RpcFixTransferSyntax(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9930U)));
    target(p0);
}

// RVA 0xA9AF4; ?FwExtCliConnectToBFEIfNecessary@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwExtCliConnectToBFEIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9AF4U)));
    return target();
}

// RVA 0xA9B30; ?I_RpcFwThisIsTheManager@@YAXXZ; PE export.
inline void global_I_RpcFwThisIsTheManager() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9B30U)));
    target();
}

// RVA 0xA9B5C; ?LoadFirewallExtensionInternal@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadFirewallExtensionInternal() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9B5CU)));
    return target();
}

// RVA 0xA9D50; ?I_RpcServerTurnOnOffKeepalives@@YAJPEAXHKK@Z; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcServerTurnOnOffKeepalives(void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA9D50U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xAADA0; ?I_RpcVerifierCorruptionExpected@@YAHXZ; PE export.
[[nodiscard]] inline std::int32_t global_I_RpcVerifierCorruptionExpected() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAADA0U)));
    return target();
}

// RVA 0xAADB0; ?IsCurrentUserAdmin@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_IsCurrentUserAdmin() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAADB0U)));
    return target();
}

// RVA 0xAAE94; ?IsInterfaceExempt@@YAHPEAU_GUID@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsInterfaceExempt(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAE94U)));
    return target(p0, p1);
}

// RVA 0xAAEE4; ?NDRVerifierGetExtendedRpcMessageBufferLength@@YAII@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NDRVerifierGetExtendedRpcMessageBufferLength(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAEE4U)));
    return target(p0);
}

// RVA 0xAAF20; ?PrintCurrentStackTrace@@YAXII@Z; PDB internal.
inline void global_PrintCurrentStackTrace(std::uint32_t p0, std::uint32_t p1) {
    using Fn = void (*)(std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAAF20U)));
    target(p0, p1);
}

// RVA 0xAB0C0; ?RpcCertMatchPrincipalName@@YAJPEBU_CERT_CONTEXT@@PEAG@Z; PE export.
[[nodiscard]] inline std::int32_t global_RpcCertMatchPrincipalName(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB0C0U)));
    return target(p0, p1);
}

// RVA 0xAB51C; ?ValidateHttpCredentialsCommon@@YAJPEAU_RPC_HTTP_TRANSPORT_CREDENTIALS_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateHttpCredentialsCommon(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB51CU)));
    return target(p0);
}

// RVA 0xAB60C; ?ValidateSChannelFullAuthIdentity@@YAJKPEAU_SEC_WINNT_AUTH_IDENTITY_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateSChannelFullAuthIdentity(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAB60CU)));
    return target(p0, p1);
}

// RVA 0xABE90; ?AcquireCausalOrder@OSF_CCONNECTION@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AcquireCausalOrder(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABE90U)));
    return target(self, p0);
}

// RVA 0xABF58; ?AddActiveCall@OSF_CCONNECTION@@QEAAJKPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddActiveCall(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABF58U)));
    return target(self, p0, p1);
}

// RVA 0xAC000; ?AddCall@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AddCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC000U)));
    return target(self, p0);
}

// RVA 0xAC0E4; ?AddRecursiveEntry@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@PEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AddRecursiveEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC0E4U)));
    return target(self, p0, p1);
}

// RVA 0xAC220; ?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ; PDB internal.
inline void OSF_BINDING_HANDLE_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC220U)));
    target(self);
}

// RVA 0xAC2B4; ?AddToSequenceForThisThread@OsfCCallSequence@@SAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OsfCCallSequence_AddToSequenceForThisThread(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC2B4U)));
    return target(p0);
}

// RVA 0xAC380; ?AdvanceToNextCall@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_AdvanceToNextCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC380U)));
    target(self);
}

// RVA 0xAC500; ?AllocateCCall@OSF_CCONNECTION@@QEAAJPEAPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_AllocateCCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC500U)));
    return target(self, p0);
}

// RVA 0xAC638; ?AllocateCCallAsync@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_AllocateCCallAsync(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC638U)));
    return target(self, p0);
}

// RVA 0xAC7B0; ?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC7B0U)));
    return target(self, p0, p1);
}

// RVA 0xAC910; ?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC910U)));
    return target(self, p0);
}

// RVA 0xAC930; ?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC930U)));
    return target(self, p0);
}

// RVA 0xAC984; ?AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@HPEAVOSF_BINDING_HANDLE@@JPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_AutoRetryCall(void* p0, std::int32_t p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC984U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xACAC0; ?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACAC0U)));
    return target(self, p0, p1);
}

// RVA 0xACC90; ?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACC90U)));
    return target(self);
}

// RVA 0xACD9C; ?CalculateSendLength@OSF_CCALL@@AEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_CCALL_CalculateSendLength(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACD9CU)));
    return target(self);
}

// RVA 0xACDF8; ?CallCancelled@OSF_CCONNECTION@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_CallCancelled(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACDF8U)));
    return target(self, p0);
}

// RVA 0xACE50; ?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACE50U)));
    return target(self, p0);
}

// RVA 0xAD180; ?CheckAsyncEpResolutionProgress@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckAsyncEpResolutionProgress(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD180U)));
    return target(self, p0, p1);
}

// RVA 0xAD344; ?CheckPipeSendForIncompleteBuffer@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_CheckPipeSendForIncompleteBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD344U)));
    return target(self, p0);
}

// RVA 0xAD3AC; ?ConnectionAborted@OSF_CCONNECTION@@QEAAXJH@Z; PDB internal.
inline void OSF_CCONNECTION_ConnectionAborted(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD3ACU)));
    target(self, p0, p1);
}

// RVA 0xAD590; ?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD590U)));
    return target(self, p0);
}

// RVA 0xAD610; ?DealWithAlterContextResp@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAH2@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_DealWithAlterContextResp(void* self, void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD610U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xAD8C0; ?DealWithCallback@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_DealWithCallback(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAD8C0U)));
    return target(self, p0, p1);
}

// RVA 0xADA54; ?DeletePContext@OSF_CCONNECTION@@QEAAXPEAVOSF_BINDING@@@Z; PDB internal.
inline void OSF_CCONNECTION_DeletePContext(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADA54U)));
    target(self, p0);
}

// RVA 0xADAF4; ?DoesAsyncCallHavePipe@@YAHPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesAsyncCallHavePipe(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADAF4U)));
    return target(p0);
}

// RVA 0xADB1C; ?DoesBindingForInterfaceExist@OSF_CASSOCIATION@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_DoesBindingForInterfaceExist(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADB1CU)));
    return target(self, p0);
}

// RVA 0xADBBC; ?EatAuthInfoFromDroppedPacket@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_EatAuthInfoFromDroppedPacket(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADBBCU)));
    return target(self, p0, p1);
}

// RVA 0xADDCC; ?EpResolve@OSF_CCALL@@QEAAXXZ; PDB internal.
inline void OSF_CCALL_EpResolve(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xADDCCU)));
    target(self);
}

// RVA 0xAE010; ?FindIdleConnection@OSF_CASSOCIATION@@QEAAPEAVOSF_CCONNECTION@@XZ; PDB internal.
[[nodiscard]] inline void* OSF_CASSOCIATION_FindIdleConnection(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE010U)));
    return target(self);
}

// RVA 0xAE260; ?ForceIdleLeastEfficientConnection@OSF_CASSOCIATION@@AEAAXXZ; PDB internal.
inline void OSF_CASSOCIATION_ForceIdleLeastEfficientConnection(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE260U)));
    target(self);
}

// RVA 0xAE330; ?FreeObject@OSF_CCALL@@UEAAXXZ; PDB internal.
inline void OSF_CCALL_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE330U)));
    target(self);
}

// RVA 0xAE350; ?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE350U)));
    target(self, p0);
}

// RVA 0xAE390; ?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ; PDB internal.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE390U)));
    return target(self);
}

// RVA 0xAE3C0; ?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE3C0U)));
    return target(self, p0, p1);
}

// RVA 0xAE8A4; ?GetBufferDo@OSF_CCALL@@QEAAJIPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetBufferDo(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE8A4U)));
    return target(self, p0, p1);
}

// RVA 0xAE8FC; ?GetCoalescedBuffer@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_GetCoalescedBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAE8FCU)));
    return target(self, p0);
}

// RVA 0xAEAC0; ?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ; PDB internal.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEAC0U)));
    return target(self);
}

// RVA 0xAEAF0; ?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEAF0U)));
    return target(self);
}

// RVA 0xAEAFC; ?GetProtocolSequence@OSF_BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_GetProtocolSequence(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEAFCU)));
    return target(self);
}

// RVA 0xAEB30; ?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB30U)));
    return target(self, p0);
}

// RVA 0xAEB50; ?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB50U)));
    return target(self, p0);
}

// RVA 0xAEB6C; ?InqSecurityContextKeyInfo@SECURITY_CONTEXT@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEB6CU)));
    return target(self, p0);
}

// RVA 0xAEC10; ?IsAsyncPipeCallBeforePull@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePull(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEC10U)));
    return target(self);
}

// RVA 0xAEC3C; ?IsAsyncPipeCallBeforePush@OSF_CCALL@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_IsAsyncPipeCallBeforePush(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEC3CU)));
    return target(self);
}

// RVA 0xAEC5C; ?IsEndpointResolved@OSF_BINDING_HANDLE@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsEndpointResolved(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEC5CU)));
    return target(self);
}

// RVA 0xAECB8; ?IsLoopback@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsLoopback(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAECB8U)));
    return target(self);
}

// RVA 0xAED08; ?IsRefCountZero@OSF_BINDING@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_IsRefCountZero(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAED08U)));
    return target(self);
}

// RVA 0xAED70; ?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAED70U)));
    return target(self, p0);
}

// RVA 0xAEE7C; ?KeepConnectionOnAccessDenied@OSF_CCONNECTION@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_KeepConnectionOnAccessDenied(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEE7CU)));
    return target(self);
}

// RVA 0xAEEE0; ?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEEE0U)));
    return target(self, p0);
}

// RVA 0xAEF00; ?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAEF00U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xAF574; ?NegotiateTransferSyntaxAndGetBuffer@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_NegotiateTransferSyntaxAndGetBuffer(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF574U)));
    return target(p0, p1, p2);
}

// RVA 0xAF660; ?OsfBindToServer@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfBindToServer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF660U)));
    target(p0, p1);
}

// RVA 0xAF690; ?OsfEpResolve@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_OsfEpResolve(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF690U)));
    target(p0, p1);
}

// RVA 0xAF7A8; ?ProcessFaultPacket@@YAJPEAUrpcconn_fault@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ProcessFaultPacket(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF7A8U)));
    return target(p0, p1);
}

// RVA 0xAF874; ?ProcessReceiveComplete@OSF_CCONNECTION@@QEAAXJPEAEI@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessReceiveComplete(void* self, std::int32_t p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAF874U)));
    target(self, p0, p1, p2);
}

// RVA 0xAFB18; ?ProcessReceivedPDU@OSF_CCALL@@AEAAHPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessReceivedPDU(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFB18U)));
    return target(self, p0, p1);
}

// RVA 0xAFC00; ?ProcessResponse@OSF_CCALL@@AEAAJPEAUrpcconn_response@@PEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ProcessResponse(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFC00U)));
    return target(self, p0, p1, p2);
}

// RVA 0xAFF00; ?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCALL_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFF00U)));
    target(self, p0, p1);
}

// RVA 0xAFFE0; ?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z; PDB internal.
inline void OSF_CCONNECTION_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAFFE0U)));
    target(self, p0, p1);
}

// RVA 0xB0190; ?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0190U)));
    return target(self, p0, p1);
}

// RVA 0xB02A0; ?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB02A0U)));
    return target(self, p0, p1);
}

// RVA 0xB0444; ?ReceiveReply@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_ReceiveReply(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0444U)));
    return target(self, p0, p1);
}

// RVA 0xB0708; ?ReferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z; PDB internal.
inline void OSF_CASSOCIATION_ReferenceToken(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0708U)));
    target(self, p0);
}

// RVA 0xB0798; ?ReleaseCausalOrder@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_ReleaseCausalOrder(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0798U)));
    target(self);
}

// RVA 0xB0844; ?RemoveRecursiveCall@OSF_BINDING_HANDLE@@QEAAXPEAVOSF_CCALL@@@Z; PDB internal.
inline void OSF_BINDING_HANDLE_RemoveRecursiveCall(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0844U)));
    target(self, p0);
}

// RVA 0xB090C; ?ResetCallId@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_ResetCallId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB090CU)));
    return target(self, p0);
}

// RVA 0xB0990; ?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0990U)));
    return target(self, p0);
}

// RVA 0xB0A6C; ?ResolveBindingWorker@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@KK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveBindingWorker(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0A6CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xB0BCC; ?ResolveEndpointWithEpMapper@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_ResolveEndpointWithEpMapper(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0BCCU)));
    return target(self, p0);
}

// RVA 0xB0C40; ?RpcpGetEEInfo@@YAPEAUtagExtendedErrorInfo@@XZ; PDB internal.
[[nodiscard]] inline void* global_RpcpGetEEInfo() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0C40U)));
    return target();
}

// RVA 0xB0C60; ?SaveAsyncEpResolutionData@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SaveAsyncEpResolutionData(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0C60U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB0EA0; ?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0EA0U)));
    return target(self, p0);
}

// RVA 0xB0EC0; ?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0EC0U)));
    return target(self, p0);
}

// RVA 0xB0F0C; ?Send@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_ASYNC_STATE@@PEAVOSF_BINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CLIENT_MESSAGE_SENDER_Send(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB0F0CU)));
    return target(p0, p1, p2);
}

// RVA 0xB1098; ?SendAlterContextPDU@OSF_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendAlterContextPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1098U)));
    return target(self);
}

// RVA 0xB11E4; ?SendCancelPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendCancelPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB11E4U)));
    return target(self);
}

// RVA 0xB1294; ?SendData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1294U)));
    return target(self, p0);
}

// RVA 0xB1500; ?SendFault@OSF_CCALL@@AEAAXJH@Z; PDB internal.
inline void OSF_CCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1500U)));
    target(self, p0, p1);
}

// RVA 0xB15E0; ?SendHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendHelper(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB15E0U)));
    return target(self, p0, p1);
}

// RVA 0xB1C08; ?SendMoreData@OSF_CCALL@@QEAAJPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendMoreData(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1C08U)));
    return target(self, p0);
}

// RVA 0xB1E84; ?SendOrphanPDU@OSF_CCALL@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SendOrphanPDU(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1E84U)));
    return target(self);
}

// RVA 0xB1F30; ?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1F30U)));
    return target(self, p0);
}

// RVA 0xB1F7C; ?SetAsyncHandle@CALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB1F7CU)));
    return target(self, p0);
}

// RVA 0xB2010; ?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2010U)));
    return target(self, p0);
}

// RVA 0xB20A0; ?SetAuthInformation@@YAJPEAXPEAGPEAUCLIENT_AUTH_INFO@@KPEAVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SetAuthInformation(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB20A0U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xB2404; ?SetRdrData@OSF_BINDING_HANDLE@@QEAAJPEBVRPC_HTTP_RDR_DATA@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_SetRdrData(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2404U)));
    return target(self, p0);
}

// RVA 0xB2614; ?SupportedPContextLocked@OSF_CCONNECTION@@QEAAHPEAHH0@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_SupportedPContextLocked(void* self, void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2614U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB26A0; ?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_ToStringBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB26A0U)));
    return target(self, p0, p1);
}

// RVA 0xB26D8; ?TransAsyncReceive@OSF_CCONNECTION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB26D8U)));
    return target(self);
}

// RVA 0xB2780; ?TransAsyncSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXI1@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransAsyncSend(void* self, void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2780U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB28B0; ?TransPostEvent@OSF_CCONNECTION@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransPostEvent(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB28B0U)));
    return target(self, p0);
}

// RVA 0xB2918; ?TransQueryServerIpAddress@OSF_CCONNECTION@@AEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
inline void OSF_CCONNECTION_TransQueryServerIpAddress(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2918U)));
    target(self, p0);
}

// RVA 0xB29D8; ?TransReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAPEAXPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransReceive(void* self, void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB29D8U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB2A94; ?TransSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TransSend(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2A94U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB2BE4; ?TransferActivityId@CALL@@QEAAHAEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CALL_TransferActivityId(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2BE4U)));
    return target(self, p0);
}

// RVA 0xB2C68; ?TransferEEInfoToThread@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_TransferEEInfoToThread(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2C68U)));
    target(self);
}

// RVA 0xB2CB8; ?TurnOnOffKeepAlives@OSF_CCONNECTION@@QEAAJHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCONNECTION_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2CB8U)));
    return target(self, p0, p1);
}

// RVA 0xB2D0C; ?UpdateBufferSize@OSF_CCALL@@AEAAJPEAPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_CCALL_UpdateBufferSize(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2D0CU)));
    return target(self, p0, p1);
}

// RVA 0xB2DD4; ?VerifyValidCall@OSF_CCALL@@IEAAXXZ; PDB internal.
inline void OSF_CCALL_VerifyValidCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2DD4U)));
    target(self);
}

// RVA 0xB2E00; ?WaitForSend@OSF_CCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_CCONNECTION_WaitForSend(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2E00U)));
    target(self);
}

// RVA 0xB2FF0; ?TransConnectionAllocatePacket@@YAPEAEPEAXI@Z; PE export.
[[nodiscard]] inline void* global_TransConnectionAllocatePacket(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB2FF0U)));
    return target(p0, p1);
}

// RVA 0xB3000; ?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z; PE export.
inline void OSF_SCALL_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3000U)));
    target(self, p0);
}

// RVA 0xB32D0; ?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB32D0U)));
    return target(self, p0);
}

// RVA 0xB3374; ?AbortCall@OSF_SCALL@@QEAAXXZ; PDB internal.
inline void OSF_SCALL_AbortCall(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3374U)));
    target(self);
}

// RVA 0xB3478; ?AbortQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_AbortQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3478U)));
    target(self);
}

// RVA 0xB351C; ?AlterContextRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_AlterContextRequested(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB351CU)));
    return target(self, p0, p1);
}

// RVA 0xB3DA0; ?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3DA0U)));
    return target(self, p0, p1);
}

// RVA 0xB3F10; ?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB3F10U)));
    return target(self, p0);
}

// RVA 0xB402C; ?AuditInboundRpcCall@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AuditInboundRpcCall(void* self, void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB402CU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB4318; ?CleanupFailedCall@OSF_SCALL@@QEAAHJPEAUrpcconn_common@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_CleanupFailedCall(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4318U)));
    return target(self, p0, p1);
}

// RVA 0xB4420; ?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4420U)));
    target(self);
}

// RVA 0xB4480; ?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4480U)));
    target(self);
}

// RVA 0xB44C0; ?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z; PDB internal.
inline void OSF_ADDRESS_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB44C0U)));
    target(self, p0, p1);
}

// RVA 0xB4634; ?DispatchQueuedCalls@OSF_SCONNECTION@@QEAAXXZ; PDB internal.
inline void OSF_SCONNECTION_DispatchQueuedCalls(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4634U)));
    target(self);
}

// RVA 0xB46D0; ?FindCall@OSF_SCONNECTION@@QEAAPEAVOSF_SCALL@@K@Z; PDB internal.
[[nodiscard]] inline void* OSF_SCONNECTION_FindCall(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB46D0U)));
    return target(self, p0);
}

// RVA 0xB4750; ?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVAuditCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4750U)));
    return target(self, p0, p1);
}

// RVA 0xB4800; ?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void OSF_SCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4800U)));
    target(self, p0);
}

// RVA 0xB4820; ?FwFilter@OSF_SCALL@@QEAAJPEAU_GUID@@GPEAGPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_FwFilter(void* self, void* p0, std::uint16_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4820U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xB4B78; ?GetActualAuthService@OSF_SCALL@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetActualAuthService(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4B78U)));
    return target(self, p0);
}

// RVA 0xB4D20; ?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4D20U)));
    return target(self, p0, p1);
}

// RVA 0xB4D7C; ?GetBufferDo@OSF_SCALL@@QEAAJPEAPEAXIHIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetBufferDo(void* self, void* p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4D7CU)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xB4DFC; ?GetCoalescedBuffer@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetCoalescedBuffer(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4DFCU)));
    return target(self, p0, p1);
}

// RVA 0xB4FD4; ?GetServerPrincipalName@OSF_SCALL@@QEAAJKPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_GetServerPrincipalName(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB4FD4U)));
    return target(self, p0, p1);
}

// RVA 0xB5060; ?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5060U)));
    return target(self, p0);
}

// RVA 0xB50A0; ?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB50A0U)));
    return target(self, p0);
}

// RVA 0xB50C0; ?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z; PDB internal.
inline void OSF_SCALL_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB50C0U)));
    target(self, p0);
}

// RVA 0xB50E0; ?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB50E0U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xB51C0; ?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z; PDB internal.
inline void OSF_SCALL_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB51C0U)));
    target(self, p0);
}

// RVA 0xB51E4; ?IsExemptCall@OSF_SCALL@@QEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_IsExemptCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB51E4U)));
    return target(self, p0);
}

// RVA 0xB5224; ?IsServerNullSession@SECURITY_CONTEXT@@QEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_IsServerNullSession(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5224U)));
    return target(self);
}

// RVA 0xB525C; ?MaybeQueueThisCall@OSF_SCONNECTION@@QEAAHPEAVOSF_SCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_MaybeQueueThisCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB525CU)));
    return target(self, p0);
}

// RVA 0xB5320; ?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z; PDB internal.
inline void OSF_SCALL_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5320U)));
    target(self, p0);
}

// RVA 0xB5460; ?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5460U)));
    return target(self);
}

// RVA 0xB5510; ?ProcessVerificationTrailer@OSF_SCALL@@QEAAHPEAUrpc_sec_verification_trailer_command@@PEAEPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ProcessVerificationTrailer(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5510U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB56A0; ?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB56A0U)));
    return target(self, p0, p1);
}

// RVA 0xB5780; ?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5780U)));
    return target(self, p0, p1);
}

// RVA 0xB5880; ?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5880U)));
    target(self);
}

// RVA 0xB58E0; ?SendBindNak@OSF_SCONNECTION@@QEAAHGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_SendBindNak(void* self, std::uint16_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB58E0U)));
    return target(self, p0, p1);
}

// RVA 0xB5A14; ?SendFault@OSF_SCALL@@QEAAXJH@Z; PDB internal.
inline void OSF_SCALL_SendFault(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5A14U)));
    target(self, p0, p1);
}

// RVA 0xB5A70; ?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5A70U)));
    return target(self, p0);
}

// RVA 0xB5CB0; ?SendRequestOrResponse@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@E@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SendRequestOrResponse(void* self, void* p0, std::uint8_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5CB0U)));
    return target(self, p0, p1);
}

// RVA 0xB5EC0; ?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ; PDB internal.
inline void OSF_ADDRESS_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5EC0U)));
    target(self);
}

// RVA 0xB5F00; ?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5F00U)));
    return target(self, p0);
}

// RVA 0xB5FA0; ?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB5FA0U)));
    return target(self, p0);
}

// RVA 0xB6040; ?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6040U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB60B4; ?WakeUpPipeThreadIfNecessary@OSF_SCALL@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t OSF_SCALL_WakeUpPipeThreadIfNecessary(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB60B4U)));
    return target(self, p0);
}

// RVA 0xB6380; ?GetImpersonationLevel@BINDING_HANDLE@@QEAAKXZ; PDB internal.
[[nodiscard]] inline std::uint32_t BINDING_HANDLE_GetImpersonationLevel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6380U)));
    return target(self);
}

// RVA 0xB643C; ?RpcpNamedPipeHandleDisableImpersonation@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpNamedPipeHandleDisableImpersonation(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB643CU)));
    return target(p0);
}

// RVA 0xB6604; ?CancelCall@THREAD@@QEAAJHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_CancelCall(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6604U)));
    return target(self, p0, p1);
}

// RVA 0xB669C; ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t THREAD_LrpcCancelThread(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB669CU)));
    return target(p0, p1);
}

// RVA 0xB6810; ?RegisterForCancels@@YAJPEAVCCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RegisterForCancels(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6810U)));
    return target(p0);
}

// RVA 0xB6858; ?ThreadFreed@OsfCCallSequence@@QEAAXXZ; PDB internal.
inline void OsfCCallSequence_ThreadFreed(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6858U)));
    target(self);
}

// RVA 0xB6A60; ?DoesThisProcessCmdLineStartWithThisString@@YAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DoesThisProcessCmdLineStartWithThisString(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6A60U)));
    return target(p0, p1);
}

// RVA 0xB6AB0; ?EpAddError@@YAXKPEAG0PEAU_GUID@@J@Z; PDB internal.
inline void global_EpAddError(std::uint32_t p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(std::uint32_t, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6AB0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xB6B30; ?GetDefaultSecurityDll@@YAJPEAGK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetDefaultSecurityDll(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6B30U)));
    return target(p0, p1);
}

// RVA 0xB6C2C; ?IsThisProcessAnException@@YAJPEAUHKEY__@@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsThisProcessAnException(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6C2CU)));
    return target(p0, p1);
}

// RVA 0xB6E98; ?ReadPackageLegInfo@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadPackageLegInfo() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB6E98U)));
    return target();
}

// RVA 0xB71C0; ?ShouldSkipLogging@@YAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ShouldSkipLogging(std::uint32_t p0) {
    using Fn = std::int32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB71C0U)));
    return target(p0);
}

// RVA 0xB7340; ?CheckForCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_CheckForCachedSuccess(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7340U)));
    return target(self, p0, p1);
}

// RVA 0xB73B4; ?CompleteAsyncSecurityCallback@SCALL@@QEAAXJ@Z; PDB internal.
inline void SCALL_CompleteAsyncSecurityCallback(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB73B4U)));
    target(self, p0);
}

// RVA 0xB7504; ?CreateOrUpdateAddresses@RPC_SERVER@@QEAAXXZ; PDB internal.
inline void RPC_SERVER_CreateOrUpdateAddresses(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7504U)));
    target(self);
}

// RVA 0xB77C0; ?DelayedDispatch@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_DelayedDispatch(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB77C0U)));
    target(p0, p1);
}

// RVA 0xB7824; ?DoAsyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_DoAsyncSecurityCallback(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7824U)));
    return target(self, p0);
}

// RVA 0xB7940; ?DoCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z; PDB internal.
inline void RPC_INTERFACE_DoCacheSuccess(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7940U)));
    target(self, p0, p1);
}

// RVA 0xB799C; ?EpAdd@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAdd(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB799CU)));
    target(self, p0);
}

// RVA 0xB7AB4; ?EpAddOn@RPC_INTERFACE@@QEAAXPEAU_FwEps@@@Z; PDB internal.
inline void RPC_INTERFACE_EpAddOn(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7AB4U)));
    target(self, p0);
}

// RVA 0xB7B38; ?EpDelete@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z; PDB internal.
inline void RPC_INTERFACE_EpDelete(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7B38U)));
    target(self, p0);
}

// RVA 0xB7BA0; ?GetEpAddAddrForEp@RPC_INTERFACE@@QEAAPEAVRPC_ADDRESS@@PEAU_FwEp@@@Z; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_GetEpAddAddrForEp(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7BA0U)));
    return target(self, p0);
}

// RVA 0xB7C58; ?GetSelectedTransferSyntaxAndDispatchTable@RPC_INTERFACE@@QEAAXHPEAPEAU_RPC_SYNTAX_IDENTIFIER@@PEAPEAURPC_DISPATCH_TABLE@@@Z; PDB internal.
inline void RPC_INTERFACE_GetSelectedTransferSyntaxAndDispatchTable(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7C58U)));
    target(self, p0, p1, p2);
}

// RVA 0xB7CA0; ?InquireInterfaceId@RPC_INTERFACE@@QEAAPEAU_RPC_IF_ID@@XZ; PDB internal.
[[nodiscard]] inline void* RPC_INTERFACE_InquireInterfaceId(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7CA0U)));
    return target(self);
}

// RVA 0xB7CEC; ?InquireInterfaceIds@RPC_SERVER@@QEAAJPEAPEAURPC_IF_ID_VECTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireInterfaceIds(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7CECU)));
    return target(self, p0);
}

// RVA 0xB7DF4; ?InquireManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_InquireManagerEpv(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7DF4U)));
    return target(self, p0, p1);
}

// RVA 0xB7EB8; ?InquireManagerEpv@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_InquireManagerEpv(void* self, void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7EB8U)));
    return target(self, p0, p1, p2);
}

// RVA 0xB7F40; ?IsEndpointRegistered@RPC_SERVER@@QEAAHPEAG0@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_IsEndpointRegistered(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7F40U)));
    return target(self, p0, p1);
}

// RVA 0xB7FD8; ?IsSecureClient@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsSecureClient(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB7FD8U)));
    return target(p0);
}

// RVA 0xB80E0; ?Link@MTMLinkSymmetric@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLinkSymmetric_Link(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB80E0U)));
    return target(self, p0);
}

// RVA 0xB8134; ?LinkToInterfaceIfNecessary@RPC_ADDRESS@@QEAAHPEAVMTMLinkSymmetric@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_LinkToInterfaceIfNecessary(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8134U)));
    return target(self, p0);
}

// RVA 0xB8178; ?NeedsUnregistration@RPC_INTERFACE@@QEAAHPEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_INTERFACE_NeedsUnregistration(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8178U)));
    return target(self, p0);
}

// RVA 0xB8214; ?OutLink@MTMLink@@QEAAHPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t MTMLink_OutLink(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8214U)));
    return target(self, p0);
}

// RVA 0xB8240; ?ReadAuditPolicySetting@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_ReadAuditPolicySetting() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8240U)));
    return target();
}

// RVA 0xB831C; ?RemoveInterface@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_RemoveInterface(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB831CU)));
    return target(self, p0);
}

// RVA 0xB8344; ?RestartAddress@RPC_ADDRESS@@QEAAJII@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_ADDRESS_RestartAddress(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8344U)));
    return target(self, p0, p1);
}

// RVA 0xB8428; ?UnLink@MTMLinkSymmetric@@QEAAXPEAV1@@Z; PDB internal.
inline void MTMLinkSymmetric_UnLink(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8428U)));
    target(self, p0);
}

// RVA 0xB845C; ?WaitForValue@WAITABLE_INTERLOCKED_INTEGER@@QEAAXJ@Z; PDB internal.
inline void WAITABLE_INTERLOCKED_INTEGER_WaitForValue(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB845CU)));
    target(self, p0);
}

// RVA 0xB84A8; ?WaitServerListen@RPC_SERVER@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_WaitServerListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB84A8U)));
    return target(self);
}

// RVA 0xB8700; ?AddComputerNameToChain@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_AddComputerNameToChain(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8700U)));
    target(p0);
}

// RVA 0xB8750; ?ConvertPrivateBlobToPublicBlob@@YAJPEAUtagBinaryEEInfo@@HPEAUtagBinaryParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateBlobToPublicBlob(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8750U)));
    return target(p0, p1, p2);
}

// RVA 0xB87D0; ?ConvertPrivateStringToPublicString@@YAJPEAUtagEEAString@@HPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPrivateStringToPublicString_2(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB87D0U)));
    return target(p0, p1, p2);
}

// RVA 0xB8848; ?ConvertPublicBlobToPrivateBlob@@YAJPEAUtagBinaryParam@@PEAUtagBinaryEEInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicBlobToPrivateBlob(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8848U)));
    return target(p0, p1);
}

// RVA 0xB8898; ?ConvertPublicEEInfoToPrivateEEInfo@@YAJPEAUtagRPC_EXTENDED_ERROR_INFO@@PEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicEEInfoToPrivateEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8898U)));
    return target(p0, p1);
}

// RVA 0xB8990; ?ConvertPublicParamToPrivateParam@@YAJPEAUtagRPC_EE_INFO_PARAM@@PEAUtagParam@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicParamToPrivateParam(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8990U)));
    return target(p0, p1);
}

// RVA 0xB8A28; ?ConvertPublicStringToPrivateString@@YAJPEBDPEAUtagEEAString@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertPublicStringToPrivateString_2(const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8A28U)));
    return target(p0, p1);
}

// RVA 0xB8AB8; ?DuplicateBlob@@YAJPEAXFPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicateBlob(void* p0, std::int16_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8AB8U)));
    return target(p0, p1, p2);
}

// RVA 0xB8B1C; ?DuplicatePrivateString@@YAJPEAUtagEEAString@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DuplicatePrivateString_2(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8B1CU)));
    return target(p0, p1);
}

// RVA 0xB8B70; ?GetLengthOfPickledEEInfo@@YAJPEAUtagExtendedErrorInfo@@PEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetLengthOfPickledEEInfo(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8B70U)));
    return target(p0, p1);
}

// RVA 0xB8CE4; ?KnockOffLastButOneEEInfoRecord@@YAHPEAUtagExtendedErrorInfo@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_KnockOffLastButOneEEInfoRecord(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8CE4U)));
    return target(p0);
}

// RVA 0xB8F28; ?RpcpErrorAddRecord@@YAXKJGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_9(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8F28U)));
    target(p0, p1, p2, p3);
}

// RVA 0xB8F5C; ?RpcpErrorAddRecord@@YAXKJGKKKK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_10(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB8F5CU)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB9074; ?RpcpErrorAddRecord@@YAXKJGKKPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_11(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, void* p5, std::uint32_t p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, std::uint32_t, std::uint32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9074U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB91B8; ?RpcpErrorAddRecord@@YAXKJGPEAD0G@Z; PDB internal.
inline void global_RpcpErrorAddRecord_12(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, std::uint16_t p5) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB91B8U)));
    target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xB92A8; ?RpcpErrorAddRecord@@YAXKJGPEAD@Z; PDB internal.
inline void global_RpcpErrorAddRecord_13(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB92A8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xB9304; ?RpcpErrorAddRecord@@YAXKJGPEAG000@Z; PDB internal.
inline void global_RpcpErrorAddRecord_14(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9304U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xB93FC; ?RpcpErrorAddRecord@@YAXKJGPEAG@Z; PDB internal.
inline void global_RpcpErrorAddRecord_15(std::uint32_t p0, std::int32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::int32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB93FCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xB9624; ?StripComputerNameIfRedundant@@YAXPEAUtagExtendedErrorInfo@@@Z; PDB internal.
inline void global_StripComputerNameIfRedundant(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9624U)));
    target(p0);
}

// RVA 0xB9F78; ?SqmPortAllocation@@YAXXZ; PDB internal.
inline void global_SqmPortAllocation() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9F78U)));
    target();
}

// RVA 0xB9FAC; ?FreeSecurityQOSThunk@@YAXPEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
inline void global_FreeSecurityQOSThunk(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9FACU)));
    target(p0);
}

// RVA 0xBA020; ?ThunkSecurityQOS@@YAJPEAU_RPC_SECURITY_QOS@@PEAU_RPC_SECURITY_QOS_V5_W@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ThunkSecurityQOS(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBA020U)));
    return target(p0, p1);
}

// RVA 0xBB884; ?CaptureModifiedId@@YAJPEAU_LUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CaptureModifiedId(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB884U)));
    return target(p0);
}

// RVA 0xBB8D0; ?Clone@BINDING_HANDLE@@QEAAJPEAV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_Clone(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB8D0U)));
    return target(self, p0);
}

// RVA 0xBB9E0; ?CommonConstructor@RPC_HTTP_RDR_DATA@@AEAAJPEBU_GUID@@PEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@0H@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_CommonConstructor(void* self, const void* p0, const void* p1, const void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBB9E0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xBBA80; ?CompareAuthIdentity@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_CompareAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBA80U)));
    return target(p0, p1);
}

// RVA 0xBBBB0; ?CompareSPNAndSID@CLIENT_AUTH_INFO@@QEBAJPEBU1@PEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CompareSPNAndSID(const void* self, const void* p0, void* p1) {
    using Fn = std::int32_t (*)(const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBBB0U)));
    return target(self, p0, p1);
}

// RVA 0xBBCE0; ?ConvertAuthIdentity@@YAPEAU_SEC_WINNT_AUTH_IDENTITY_W@@PEAU_SEC_WINNT_AUTH_IDENTITY_A@@@Z; PDB internal.
[[nodiscard]] inline void* global_ConvertAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBCE0U)));
    return target(p0);
}

// RVA 0xBBE94; ?CredentialsMatch@CLIENT_AUTH_INFO@@QEBAHPEAVSECURITY_CREDENTIALS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_CredentialsMatch(const void* self, void* p0) {
    using Fn = std::int32_t (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBE94U)));
    return target(self, p0);
}

// RVA 0xBBEC0; ?DecryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DecryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBEC0U)));
    return target(p0);
}

// RVA 0xBBEE8; ?DispatchCallback@@YAJPEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_DispatchCallback(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBBEE8U)));
    return target(p0, p1, p2);
}

// RVA 0xBC030; ?DuplicateAuthIdentity@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateAuthIdentity(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC030U)));
    return target(p0);
}

// RVA 0xBC070; ?EncodeAuthIdentityAsStrings@@YAJPEAXPEAPEBG11@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncodeAuthIdentityAsStrings(void* p0, const void* p1, const void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, const void*, const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC070U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xBC140; ?EncryptAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EncryptAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC140U)));
    return target(p0);
}

// RVA 0xBC170; ?FreeAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_FreeAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC170U)));
    target(p0);
}

// RVA 0xBC194; ?GetDecryptedAuthIdentity@BINDING_HANDLE@@KAJPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_GetDecryptedAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC194U)));
    return target(p0, p1);
}

// RVA 0xBC1F8; ?GetNextNormalizedSid@@YAHPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetNextNormalizedSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC1F8U)));
    return target(p0, p1);
}

// RVA 0xBC244; ?GetTokenStats@@YAJPEAU_TOKEN_STATISTICS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_GetTokenStats(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC244U)));
    return target(p0);
}

// RVA 0xBC2E4; ?IsEqual@RPC_HTTP_RDR_DATA@@QEAAHPEBV1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_IsEqual(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC2E4U)));
    return target(self, p0);
}

// RVA 0xBC3A0; ?IsSupportedHttpTransAuthInfo@CLIENT_AUTH_INFO@@QEBAHPEBU1@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_AUTH_INFO_IsSupportedHttpTransAuthInfo(const void* self, const void* p0) {
    using Fn = std::int32_t (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC3A0U)));
    return target(self, p0);
}

// RVA 0xBC404; ?NormalizeAccountSid@@YAJPEAXPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NormalizeAccountSid(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC404U)));
    return target(p0, p1, p2);
}

// RVA 0xBC540; ?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC540U)));
    return target(self);
}

// RVA 0xBC6F0; ?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z; PDB internal.
[[nodiscard]] inline std::int32_t BINDING_HANDLE_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBC6F0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// RVA 0xBCE04; ?SetCookieAuth@RPC_HTTP_RDR_DATA@@QEAAJPEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetCookieAuth(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCE04U)));
    return target(self, p0);
}

// RVA 0xBCEE0; ?SetResourceTypeUuid@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetResourceTypeUuid(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCEE0U)));
    return target(self, p0);
}

// RVA 0xBCF48; ?SetSessionId@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_HTTP_RDR_DATA_SetSessionId(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBCF48U)));
    return target(self, p0);
}

// RVA 0xBD070; ?TestForEmptyAuthIdentity@@YAJPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TestForEmptyAuthIdentity(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD070U)));
    return target(p0, p1);
}

// RVA 0xBD148; ?ValidateAuthIdentity@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateAuthIdentity(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD148U)));
    return target(p0);
}

// RVA 0xBD180; ?WipeAndFreeEncodedString@@YAXPEBG@Z; PDB internal.
inline void global_WipeAndFreeEncodedString(const void* p0) {
    using Fn = void (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD180U)));
    target(p0);
}

// RVA 0xBD1B0; ?WipeOutAuthIdentity@@YAXPEAX@Z; PDB internal.
inline void global_WipeOutAuthIdentity(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD1B0U)));
    target(p0);
}

// RVA 0xBD1D4; ?SqmCallMade@@YAXHHHKK@Z; PDB internal.
inline void global_SqmCallMade(std::int32_t p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD1D4U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xBD320; ?SqmCallRecv@@YAXHKHK@Z; PDB internal.
inline void global_SqmCallRecv(std::int32_t p0, std::uint32_t p1, std::int32_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD320U)));
    target(p0, p1, p2, p3);
}

// RVA 0xBD430; ?SqmCallRecvNdr@@YAXHH@Z; PDB internal.
inline void global_SqmCallRecvNdr(std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD430U)));
    target(p0, p1);
}

// RVA 0xBD4A4; ?UpdateDataPoint@@YAXPECKK@Z; PDB internal.
inline void global_UpdateDataPoint(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD4A4U)));
    target(p0, p1);
}

// RVA 0xBD4E4; ?UploadAllSqmData@@YAXXZ; PDB internal.
inline void global_UploadAllSqmData() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD4E4U)));
    target();
}

// RVA 0xBD844; ?AlpcSetPortFlags@@YAXPEAXK@Z; PDB internal.
inline void global_AlpcSetPortFlags(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD844U)));
    target(p0, p1);
}

// RVA 0xBD8F0; ?LrpcCreateBindingHandle@@YAJPEAPEAVBINDING_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcCreateBindingHandle(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD8F0U)));
    return target(p0);
}

// RVA 0xBD970; ?ProcessDeferredNotifyThreadPoolCallback@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_ProcessDeferredNotifyThreadPoolCallback(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBD970U)));
    target(p0, p1);
}

// RVA 0xBDAD0; ?ExtendSection@CellSection@@AEAAJPEAVCellHeap@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CellSection_ExtendSection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDAD0U)));
    return target(self, p0);
}

// RVA 0xBDCF8; ?AlpcSendWaitReceivePort@LRPC_CASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDCF8U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xBDEF0; ?ContinueAlpcConnectAfterSidNormalize@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_ContinueAlpcConnectAfterSidNormalize(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBDEF0U)));
    target(self);
}

// RVA 0xBE0A0; ?EnableCallbacksIfNecessary@LRPC_CASSOCIATION@@QEAAXXZ; PDB internal.
inline void LRPC_CASSOCIATION_EnableCallbacksIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE0A0U)));
    target(self);
}

// RVA 0xBE11C; ?FullReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAX@Z0@Z; PDB internal.
inline void LRPC_CLIENT_IO_FullReinitAsync(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE11CU)));
    target(self, p0, p1);
}

// RVA 0xBE170; ?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE170U)));
    target(self, p0);
}

// RVA 0xBE200; ?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z; PDB internal.
inline void LRPC_FAST_CCALL_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE200U)));
    target(self, p0);
}

// RVA 0xBE290; ?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE290U)));
    return target(self);
}

// RVA 0xBE2B0; ?LockUnlockAssociation@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociation(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE2B0U)));
    target(p0, p1);
}

// RVA 0xBE330; ?LockUnlockAssociationConnectParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockAssociationConnectParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE330U)));
    target(p0, p1);
}

// RVA 0xBE3C0; ?LrpcRetryAlpcConnect@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryAlpcConnect(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE3C0U)));
    target(p0);
}

// RVA 0xBE430; ?LrpcRetryConnectFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryConnectFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE430U)));
    return target(p0, p1, p2);
}

// RVA 0xBE4E4; ?SafeReferenceFromDictionary@LRPC_CASSOCIATION@@CAPEAV1@PEAVHANDLE_TABLE_VERIFIER@@@Z; PDB internal.
[[nodiscard]] inline void* LRPC_CASSOCIATION_SafeReferenceFromDictionary(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE4E4U)));
    return target(p0);
}

// RVA 0xBE51C; ?SignalBrokenPipe@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BROKEN_PIPE_DATA@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_SignalBrokenPipe(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE51CU)));
    target(self, p0);
}

// RVA 0xBE720; ?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE720U)));
    return target(self, p0);
}

// RVA 0xBE750; ?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE750U)));
    return target(self, p0);
}

// RVA 0xBE780; ?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SERVER_PIPE_SENDER_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE780U)));
    return target(self, p0);
}

// RVA 0xBE7C4; ?KillPipe@LRPC_C_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_OUT_PIPE_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE7C4U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBE8F4; ?KillPipe@LRPC_C_IN_PIPE@@QEAAXJHPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z; PDB internal.
inline void LRPC_C_IN_PIPE_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE8F4U)));
    target(self, p0, p1, p2);
}

// RVA 0xBE9A4; ?KillPipe@LRPC_PIPE_ERROR_INFO@@QEAAXJPEAUtagExtendedErrorInfo@@H@Z; PDB internal.
inline void LRPC_PIPE_ERROR_INFO_KillPipe(void* self, std::int32_t p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, std::int32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBE9A4U)));
    target(self, p0, p1, p2);
}

// RVA 0xBEA20; ?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEA20U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xBEAA0; ?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEAA0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xBEBE0; ?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEBE0U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xBEC28; ?PipeAckReceived@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@PEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@PEA_KPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_PipeAckReceived(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEC28U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBEED0; ?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z; PDB internal.
inline void LRPC_SERVER_PIPE_SENDER_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEED0U)));
    target(self, p0);
}

// RVA 0xBEF48; ?PullData@LRPC_PIPE_RECEIVER@@QEAAJKPEAKPEAPEAX0PEAHPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_PullData(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBEF48U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBF148; ?RequestBufferReceived@LRPC_PIPE_RECEIVER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAXKPEAU_PORT_MESSAGE@@PEAH3@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_RECEIVER_RequestBufferReceived(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF148U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xBF370; ?RequestBufferSend@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KKH1PEA_KPEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_PIPE_SENDER_RequestBufferSend(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7, void* p8) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF370U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xBF56C; ?ResetSenderState@LRPC_PIPE_SENDER@@QEAAXXZ; PDB internal.
inline void LRPC_PIPE_SENDER_ResetSenderState(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF56CU)));
    target(self);
}

// RVA 0xBF5E4; ?UpdateSequentialSegment@LRPC_PIPE_RECEIVER@@AEAAXPEAVLRPC_RECV_PIPE_BUFFER_DESCRIPTOR@@@Z; PDB internal.
inline void LRPC_PIPE_RECEIVER_UpdateSequentialSegment(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF5E4U)));
    target(self, p0);
}

// RVA 0xBF6E0; ?LogEEInfoRecordToEtw@@YAJPEAUtagRPC_ERROR_ENUM_HANDLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LogEEInfoRecordToEtw(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF6E0U)));
    return target(p0);
}

// RVA 0xBF9E0; ?LogEEInfoToEtw@@YAXXZ; PDB internal.
inline void global_LogEEInfoToEtw() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF9E0U)));
    target();
}

// RVA 0xBFA48; ?LogFwRejectEvent@@YAXPEAU_GUID@@0@Z; PDB internal.
inline void global_LogFwRejectEvent(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFA48U)));
    target(p0, p1);
}

// RVA 0xBFB10; ?RpcpLogCorrelation@@YAXAEBU_GUID@@0@Z; PDB internal.
inline void global_RpcpLogCorrelation(const void* p0, const void* p1) {
    using Fn = void (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFB10U)));
    target(p0, p1);
}

// RVA 0xBFF18; ?AddRecursiveCall@LRPC_BINDING_HANDLE@@QEAAHPEAVLRPC_CCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_AddRecursiveCall(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFF18U)));
    return target(self, p0);
}

// RVA 0xBFF7C; ?AlpcFreeCallbackSection@LRPC_SASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_SASSOCIATION_AlpcFreeCallbackSection(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFF7CU)));
    target(self, p0);
}

// RVA 0xBFFFC; ?AlpcFreeCallbackView@LRPC_SASSOCIATION@@QEAAXPEAX@Z; PDB internal.
inline void LRPC_SASSOCIATION_AlpcFreeCallbackView(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBFFFCU)));
    target(self, p0);
}

// RVA 0xC01A0; ?AlpcSendWaitReceivePort@LRPC_SASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AlpcSendWaitReceivePort(void* self, std::uint32_t p0, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC01A0U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC026C; ?CallbackSendReceive@LRPC_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_CallbackSendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC026CU)));
    return target(self, p0);
}

// RVA 0xC04A0; ?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC04A0U)));
    return target(self, p0);
}

// RVA 0xC05E0; ?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC05E0U)));
    return target(self, p0);
}

// RVA 0xC0620; ?FreePeerResponseIfNecessary@LRPC_CALLBACK@@QEAAXXZ; PDB internal.
inline void LRPC_CALLBACK_FreePeerResponseIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0620U)));
    target(self);
}

// RVA 0xC0664; ?HandleAckOrNackCallback@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleAckOrNackCallback(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0664U)));
    target(self, p0, p1);
}

// RVA 0xC06C4; ?HandleAckOrNackCallback@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC06C4U)));
    target(self, p0);
}

// RVA 0xC0764; ?HandleAckOrNackCallback@LRPC_SCALL@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z; PDB internal.
inline void LRPC_SCALL_HandleAckOrNackCallback(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0764U)));
    target(self, p0);
}

// RVA 0xC07F4; ?HandleCallbackReply@LRPC_CALLBACK@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC07F4U)));
    target(self, p0, p1, p2);
}

// RVA 0xC08C0; ?HandleCallbackReply@LRPC_SCALL@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SCALL_HandleCallbackReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC08C0U)));
    target(self, p0, p1, p2);
}

// RVA 0xC091C; ?HandleCallbackReplyResponse@LRPC_CCALL@@QEAAHJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackReplyResponse(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC091CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC0994; ?HandleCallbackRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z; PDB internal.
inline void LRPC_ADDRESS_HandleCallbackRequest(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0994U)));
    target(self, p0, p1, p2);
}

// RVA 0xC0A1C; ?HandleCallbackRequest@LRPC_CALLBACK@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CALLBACK_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0A1CU)));
    target(self, p0, p1, p2);
}

// RVA 0xC0A90; ?HandleCallbackRequest@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_CASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0A90U)));
    target(self, p0, p1);
}

// RVA 0xC0BAC; ?HandleCallbackRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_SASSOCIATION_HandleCallbackRequest(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0BACU)));
    target(self, p0, p1, p2);
}

// RVA 0xC0C70; ?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0C70U)));
    return target(self, p0);
}

// RVA 0xC0FD0; ?HandleReply@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
inline void LRPC_ADDRESS_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = void (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC0FD0U)));
    target(self, p0, p1, p2);
}

// RVA 0xC105C; ?HandleReply@LRPC_CASSOCIATION@@QEAAHJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC105CU)));
    return target(self, p0, p1, p2);
}

// RVA 0xC10E0; ?ImpersonateFromCallbackData@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_ImpersonateFromCallbackData(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC10E0U)));
    return target(self);
}

// RVA 0xC1130; ?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1130U)));
    return target(self);
}

// RVA 0xC114C; ?NotifyAssociationClosePendingForCallback@LRPC_SCALL@@AEAAXXZ; PDB internal.
inline void LRPC_SCALL_NotifyAssociationClosePendingForCallback(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC114CU)));
    target(self);
}

// RVA 0xC11F0; ?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z; PDB internal.
inline void LRPC_CCALLBACK_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC11F0U)));
    target(self, p0);
}

// RVA 0xC1264; ?PrepareForCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1264U)));
    return target(self);
}

// RVA 0xC1308; ?PrepareForCallbackIfNecessary@LRPC_CASSOCIATION@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CASSOCIATION_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1308U)));
    return target(self);
}

// RVA 0xC13A8; ?PrepareForCallbackIfNecessary@LRPC_CCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC13A8U)));
    return target(self);
}

// RVA 0xC144C; ?PrepareForCallbackIfNecessary@LRPC_SCALL@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_PrepareForCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC144CU)));
    return target(self);
}

// RVA 0xC150C; ?RemoveRecursiveCall@LRPC_BINDING_HANDLE@@QEAAXH@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RemoveRecursiveCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC150CU)));
    target(self, p0);
}

// RVA 0xC1570; ?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1570U)));
    return target(self, p0);
}

// RVA 0xC1660; ?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1660U)));
    return target(self, p0);
}

// RVA 0xC1680; ?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1680U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC1740; ?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1740U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC17F0; ?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_SCALL_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC17F0U)));
    return target(self, p0);
}

// RVA 0xC1D58; ?SendReceiveLoop@LRPC_CALLBACK@@QEAAJHPEAU_RPC_SYNTAX_IDENTIFIER@@PEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@KHPEAVRPC_UUID@@PEAVLRPC_SBINDING@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CALLBACK_SendReceiveLoop(void* self, std::int32_t p0, void* p1, void* p2, void* p3, std::uint32_t p4, std::int32_t p5, void* p6, void* p7) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*, std::uint32_t, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC1D58U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xC2378; ?ValidateCallbackReply@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@PEAPEAVCALL@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackReply(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2378U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xC2514; ?ValidateCallbackRequest@@YAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_ADDRESS@@HPEAPEAU_LRPC_RESPONSE_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidateCallbackRequest(void* p0, void* p1, void* p2, void* p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2514U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xC2630; ?AddNetworkOption@DCE_BINDING@@QEAAJPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_AddNetworkOption(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2630U)));
    return target(self, p0);
}

// RVA 0xC26A0; ?CreateBindingHandle@DCE_BINDING@@QEAAPEAVBINDING_HANDLE@@PEAJ@Z; PDB internal.
[[nodiscard]] inline void* DCE_BINDING_CreateBindingHandle(void* self, void* p0) {
    using Fn = void* (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC26A0U)));
    return target(self, p0);
}

// RVA 0xC27EC; ?MaybeMakePartiallyBound@DCE_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@PEAVRPC_UUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t DCE_BINDING_MaybeMakePartiallyBound(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC27ECU)));
    return target(self, p0, p1);
}

// RVA 0xC2848; ?ProcessComplexTReceive@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTReceive(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2848U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC28E4; ?ProcessComplexTSend@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessComplexTSend(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC28E4U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC2960; ?ProcessConnectionClientReceiveEvent@@YAXPEAVLOADABLE_TRANSPORT@@IJPEAXIPEAE1@Z; PDB internal.
inline void global_ProcessConnectionClientReceiveEvent(void* p0, std::uint32_t p1, std::int32_t p2, void* p3, std::uint32_t p4, void* p5, void* p6) {
    using Fn = void (*)(void*, std::uint32_t, std::int32_t, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2960U)));
    target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC29B4; ?RpcpLookupAccountName@@YAJPEBGPEAHPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountName(const void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC29B4U)));
    return target(p0, p1, p2);
}

// RVA 0xC2A54; ?RpcpLookupAccountSid@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpLookupAccountSid(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2A54U)));
    return target(p0, p1);
}

// RVA 0xC2E30; ?AckAndFreePipeBuffers@LRPC_BASE_CCALL@@IEAAJPEAU_LIST_ENTRY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AckAndFreePipeBuffers(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC2E30U)));
    return target(self, p0);
}

// RVA 0xC3224; ?AsyncPipeReceive@LRPC_BASE_CCALL@@IEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_AsyncPipeReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3224U)));
    return target(self, p0, p1);
}

// RVA 0xC3610; ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3610U)));
    return target(self, p0);
}

// RVA 0xC3660; ?AsyncSend@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3660U)));
    return target(self, p0);
}

// RVA 0xC3660; ?SendReceive@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3660U)));
    return target(self, p0);
}

// RVA 0xC36A0; ?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC36A0U)));
    return target(self, p0);
}

// RVA 0xC36E8; ?ForceCallFailure@LRPC_FAST_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_FAST_CCALL_ForceCallFailure(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC36E8U)));
    target(self);
}

// RVA 0xC3820; ?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z; PDB internal.
inline void LRPC_FAST_BIND_CCALL_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3820U)));
    target(self, p0);
}

// RVA 0xC3840; ?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3840U)));
    target(self, p0);
}

// RVA 0xC3984; ?FreePipeChunk@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KH@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreePipeChunk(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3984U)));
    target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC39F8; ?FreeSendContextFromReceive@LRPC_BASE_CCALL@@IEAAXPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_FreeSendContextFromReceive(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC39F8U)));
    target(self, p0);
}

// RVA 0xC3A40; ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3A40U)));
    return target(self, p0, p1);
}

// RVA 0xC3A40; ?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3A40U)));
    return target(self, p0, p1);
}

// RVA 0xC3AA0; ?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3AA0U)));
    return target(self, p0, p1);
}

// RVA 0xC3B10; ?HandlePipeAck@LRPC_BASE_CCALL@@QEAAXPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeAck(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3B10U)));
    target(self, p0, p1, p2);
}

// RVA 0xC3D74; ?HandlePipeChunk@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeChunk(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC3D74U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xC4064; ?HandlePipeFault@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipeFault(void* self, std::int32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4064U)));
    target(self, p0, p1, p2, p3);
}

// RVA 0xC4174; ?HandlePipePull@LRPC_BASE_CCALL@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_HandlePipePull(void* self, void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4174U)));
    target(self, p0, p1, p2);
}

// RVA 0xC4488; ?InitializeInPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_InitializeInPipeRequestAndAttributes(void* self, void* p0, void* p1, void* p2, std::uint32_t p3, std::int32_t p4, std::int32_t p5, void* p6) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, std::uint32_t, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4488U)));
    return target(self, p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xC46A0; ?InitializeOutPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z; PDB internal.
inline void LRPC_BASE_CCALL_InitializeOutPipeRequestAndAttributes(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC46A0U)));
    target(self, p0, p1);
}

// RVA 0xC4748; ?IsInterfaceNegotiated@LRPC_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_IsInterfaceNegotiated(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4748U)));
    return target(self, p0);
}

// RVA 0xC481C; ?KillPipe@LRPC_BASE_CCALL@@QEAAXJH@Z; PDB internal.
inline void LRPC_BASE_CCALL_KillPipe(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC481CU)));
    target(self, p0, p1);
}

// RVA 0xC4C30; ?LrpcSyncCancelCallback@@YAXPEAXE@Z; PDB internal.
inline void global_LrpcSyncCancelCallback(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4C30U)));
    target(p0, p1);
}

// RVA 0xC4CAC; ?ProcessDeferredNotify@LRPC_BASE_CCALL@@QEAAXXZ; PDB internal.
inline void LRPC_BASE_CCALL_ProcessDeferredNotify(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4CACU)));
    target(self);
}

// RVA 0xC4DA0; ?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4DA0U)));
    return target(self, p0, p1);
}

// RVA 0xC4FC0; ?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC4FC0U)));
    return target(self, p0, p1);
}

// RVA 0xC50A4; ?RecordSuccessfulPipeSend@LRPC_BASE_CCALL@@IEAAXH@Z; PDB internal.
inline void LRPC_BASE_CCALL_RecordSuccessfulPipeSend(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC50A4U)));
    target(self, p0);
}

// RVA 0xC51A0; ?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_CCALL_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC51A0U)));
    return target(self, p0);
}

// RVA 0xC5290; ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5290U)));
    return target(self, p0);
}

// RVA 0xC5290; ?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5290U)));
    return target(self, p0);
}

// RVA 0xC5290; ?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5290U)));
    return target(self, p0);
}

// RVA 0xC52E0; ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC52E0U)));
    return target(self, p0);
}

// RVA 0xC5330; ?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5330U)));
    return target(self, p0);
}

// RVA 0xC5740; ?FwRtBindToFwMan@@YAJPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtBindToFwMan(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5740U)));
    return target(p0);
}

// RVA 0xC5790; ?FwRtDisableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtDisableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5790U)));
    target(p0);
}

// RVA 0xC5940; ?FwRtEnableUmFilteringForInterface@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtEnableUmFilteringForInterface(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5940U)));
    target(p0);
}

// RVA 0xC5960; ?FwRtEpAdd@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAdd(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5960U)));
    target(p0);
}

// RVA 0xC5980; ?FwRtEpAddOn@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpAddOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5980U)));
    target(p0);
}

// RVA 0xC59A0; ?FwRtEpDelete@@YAXPEAT_FwCommandData@@@Z; PDB internal.
inline void global_FwRtEpDelete(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC59A0U)));
    target(p0);
}

// RVA 0xC59C0; ?FwRtRegisterAllInterfaces@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_FwRtRegisterAllInterfaces() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC59C0U)));
    return target();
}

// RVA 0xC5A10; ?FwRtSyncEpAddAddresses@@YAXXZ; PDB internal.
inline void global_FwRtSyncEpAddAddresses() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5A10U)));
    target();
}

// RVA 0xC5A30; ?FwRtSyncInterfaceFiltering@@YAXXZ; PDB internal.
inline void global_FwRtSyncInterfaceFiltering() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5A30U)));
    target();
}

// RVA 0xC5A50; ?FwRtUmFilteringForInterfaceOn@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_FwRtUmFilteringForInterfaceOn(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5A50U)));
    target(p0);
}

// RVA 0xC5A70; ?FwRtUpdateIfDictCopy@@YAXXZ; PDB internal.
inline void global_FwRtUpdateIfDictCopy() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5A70U)));
    target();
}

// RVA 0xC5B38; ?UnLockIfDictIfNecessary@@YAXXZ; PDB internal.
inline void global_UnLockIfDictIfNecessary() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5B38U)));
    target();
}

// RVA 0xC5B6C; ?UpdateIfDictCopy@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE_DICT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t RPC_SERVER_UpdateIfDictCopy(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5B6CU)));
    return target(self, p0);
}

// RVA 0xC5C08; ?ObjectInqType@@YAJPEAVRPC_UUID@@0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ObjectInqType(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5C08U)));
    return target(p0, p1);
}

// RVA 0xC5CCC; ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ; PDB internal.
inline void GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_U_ba922ccafa68bdb5(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5CCCU)));
    target(self);
}

// RVA 0xC5E08; ?AcquireCredentialsForClient@SECURITY_CREDENTIALS@@QEAAJPEAXKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CREDENTIALS_AcquireCredentialsForClient(void* self, void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5E08U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC5FFC; ?CompleteSecurityToken@SECURITY_CONTEXT@@QEAAJPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_CompleteSecurityToken(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC5FFCU)));
    return target(self, p0);
}

// RVA 0xC6190; ?DeletePac@SECURITY_CONTEXT@@QEAAXPEAX@Z; PDB internal.
inline void SECURITY_CONTEXT_DeletePac(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6190U)));
    target(self, p0);
}

// RVA 0xC61E4; ?GetAccessToken@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetAccessToken(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC61E4U)));
    return target(self, p0, p1);
}

// RVA 0xC62F8; ?GetDceInfo@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetDceInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC62F8U)));
    return target(self, p0, p1);
}

// RVA 0xC6488; ?GetWireIdForSnego@SECURITY_CONTEXT@@QEAAJPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_GetWireIdForSnego(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6488U)));
    return target(self, p0);
}

// RVA 0xC65CC; ?ImpersonateClient@SECURITY_CONTEXT@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_ImpersonateClient(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC65CCU)));
    return target(self);
}

// RVA 0xC6690; ?InitializeFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAGKPEAU_SecBufferDesc@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeFirstTime(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::int32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6690U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC6AAC; ?InitializeThirdLeg@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@KPEAU_SecBufferDesc@@1@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InitializeThirdLeg(void* self, void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6AACU)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xC6E8C; ?InqMarshalledTargetInfo@SECURITY_CONTEXT@@QEAAJPEAKPEAPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_InqMarshalledTargetInfo(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6E8CU)));
    return target(self, p0, p1);
}

// RVA 0xC6F30; ?RevertToSelf@SECURITY_CONTEXT@@QEAAXXZ; PDB internal.
inline void SECURITY_CONTEXT_RevertToSelf(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6F30U)));
    target(self);
}

// RVA 0xC6F80; ?SignOrSeal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_SignOrSeal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC6F80U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC70B8; ?VerifyCertificate@SECURITY_CONTEXT@@IEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyCertificate(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC70B8U)));
    return target(self);
}

// RVA 0xC7188; ?VerifyOrUnseal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@HHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t SECURITY_CONTEXT_VerifyOrUnseal(void* self, std::uint32_t p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, void* p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*, std::int32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7188U)));
    return target(self, p0, p1, p2, p3, p4, p5);
}

// RVA 0xC74F4; ?Remove@SID_CACHE@@QEAAJPEBG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SID_CACHE_Remove(void* self, const void* p0) {
    using Fn = std::int32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC74F4U)));
    return target(self, p0);
}

// RVA 0xC7608; ?LoadHttpExtensionIfNecessary@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpExtensionIfNecessary() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7608U)));
    return target();
}

// RVA 0xC7664; ?LoadHttpTransportInterface@@YAJPEAPEBURPC_CONNECTION_TRANSPORT@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LoadHttpTransportInterface(const void* p0) {
    using Fn = std::int32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7664U)));
    return target(p0);
}

// RVA 0xC76A0; ?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC76A0U)));
    return target(self, p0, p1);
}

// RVA 0xC7740; ?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7740U)));
    return target(self);
}

// RVA 0xC7780; ?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z; PDB internal.
inline void SVR_BINDING_HANDLE_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7780U)));
    target(self, p0);
}

// RVA 0xC77C0; ?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC77C0U)));
    return target(self, p0, p1);
}

// RVA 0xC7820; ?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7820U)));
    return target(self, p0);
}

// RVA 0xC7868; ?InsureRealBindingHandle@SVR_BINDING_HANDLE@@AEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_InsureRealBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7868U)));
    return target(self);
}

// RVA 0xC78D0; ?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC78D0U)));
    return target(self, p0);
}

// RVA 0xC7920; ?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7920U)));
    return target(self, p0);
}

// RVA 0xC7970; ?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7970U)));
    return target(self, p0);
}

// RVA 0xC79B4; ?ToStaticStringBinding@SVR_BINDING_HANDLE@@QEAAJPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_ToStaticStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC79B4U)));
    return target(self, p0);
}

// RVA 0xC7AD0; ?EnableAuditPrivilege@@YAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_EnableAuditPrivilege(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7AD0U)));
    return target(p0);
}

// RVA 0xC7BE0; ?IsAuditPrivilegeEnabled@@YAHHPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_IsAuditPrivilegeEnabled(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7BE0U)));
    return target(p0, p1);
}

// RVA 0xC7D3C; ?PrepareForAuditEvent@@YAHHPEAW4_AuditEventPrepareActions@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_PrepareForAuditEvent(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7D3CU)));
    return target(p0, p1);
}

// RVA 0xC7E9C; ?RpcpGenerateInboundRpcCallAudit@@YAXPEAU_GUID@@PEAGKPEAU_LUID@@1KKPEAXH@Z; PDB internal.
inline void global_RpcpGenerateInboundRpcCallAudit(void* p0, void* p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, void* p7, std::int32_t p8) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*, void*, std::uint32_t, std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC7E9CU)));
    target(p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

// RVA 0xC80DC; ?RpcpGenerateIntegrityViolationAudit@@YAXPEAG0JH@Z; PDB internal.
inline void global_RpcpGenerateIntegrityViolationAudit(void* p0, void* p1, std::int32_t p2, std::int32_t p3) {
    using Fn = void (*)(void*, void*, std::int32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC80DCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC82F0; ?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC82F0U)));
    return target(self);
}

// RVA 0xC8320; ?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8320U)));
    return target(self);
}

// RVA 0xC8524; ?EnableCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_EnableCallbackIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8524U)));
    return target(self);
}

// RVA 0xC8590; ?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LRPC_BASE_BINDING_HANDLE_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8590U)));
    return target(self, p0, p1);
}

// RVA 0xC85B0; ?LrpcRetryEpResolve@@YAXPEAX@Z; PDB internal.
inline void global_LrpcRetryEpResolve(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC85B0U)));
    target(p0);
}

// RVA 0xC8620; ?LrpcRetryEpResolveFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_LrpcRetryEpResolveFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8620U)));
    return target(p0, p1, p2);
}

// RVA 0xC86C0; ?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC86C0U)));
    target(self, p0);
}

// RVA 0xC86E0; ?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z; PDB internal.
inline void LRPC_FAST_BINDING_HANDLE_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC86E0U)));
    target(self, p0);
}

// RVA 0xC8700; ?SafeFreeNormalizedIo@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ; PDB internal.
inline void LRPC_BASE_BINDING_HANDLE_SafeFreeNormalizedIo(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8700U)));
    target(self);
}

// RVA 0xC8948; ?CancelAndWaitToDisappear@CLIENT_IO_PROVIDER@@IEAAXPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void CLIENT_IO_PROVIDER_CancelAndWaitToDisappear(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8948U)));
    target(self, p0, p1);
}

// RVA 0xC89D4; ?IsClientIoInList@CLIENT_IO_PROVIDER@@IEAAHPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_IsClientIoInList(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC89D4U)));
    return target(self, p0);
}

// RVA 0xC8A04; ?UnregisterWithHandleLastIo@CLIENT_IO_PROVIDER@@QEAAHPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@H@Z; PDB internal.
[[nodiscard]] inline std::int32_t CLIENT_IO_PROVIDER_UnregisterWithHandleLastIo(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8A04U)));
    return target(self, p0, p1, p2);
}

// RVA 0xC8BD0; ?GetMachineAccountSidWorker@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_GetMachineAccountSidWorker(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8BD0U)));
    target(p0);
}

// RVA 0xC8C68; ?IterateAndVerify@LPC_NORMALIZED_SID@@QEAAJPEAV1@PEAVLRPC_CASSOCIATION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_IterateAndVerify(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8C68U)));
    return target(self, p0, p1);
}

// RVA 0xC8D30; ?LockUnlockMachineAccountParameters@@YAXHPEAX@Z; PDB internal.
inline void global_LockUnlockMachineAccountParameters(std::int32_t p0, void* p1) {
    using Fn = void (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8D30U)));
    target(p0, p1);
}

// RVA 0xC8DD0; ?LrpcCompleteVerify@@YAXPEAVLRPC_CLIENT_IO@@@Z; PDB internal.
inline void global_LrpcCompleteVerify(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8DD0U)));
    target(p0);
}

// RVA 0xC8EC0; ?MachineAccountRetryFromThunk@@YAJPEAVCLIENT_IO_PROVIDER@@PEAVLRPC_CLIENT_IO@@PEAVLRPC_BASE_RETRY_THUNK@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_MachineAccountRetryFromThunk(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8EC0U)));
    return target(p0, p1, p2);
}

// RVA 0xC8F44; ?PrepareIterationInternal@LPC_NORMALIZED_SID@@AEAAJPEAV1@PEAVLRPC_CASSOCIATION@@HPEAVLRPC_CLIENT_IO@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t LPC_NORMALIZED_SID_PrepareIterationInternal(void* self, void* p0, void* p1, std::int32_t p2, void* p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC8F44U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xC9050; ?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9050U)));
    target(self, p0);
}

// RVA 0xC90B0; ?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z; PDB internal.
inline void LRPC_FAST_CAUSAL_FLOW_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC90B0U)));
    target(self, p0);
}

// RVA 0xC9280; ?FindAndAddRefContextHandle@@YAPEAVServerContextHandle@@PEAVContextCollection@@PEAVWIRE_CONTEXT@@PEAXPEAH@Z; PDB internal.
[[nodiscard]] inline void* global_FindAndAddRefContextHandle(void* p0, void* p1, void* p2, void* p3) {
    using Fn = void* (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9280U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xC93D8; ?GetContextCollection@@YAPEAVContextCollection@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_GetContextCollection(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC93D8U)));
    return target(p0);
}

// RVA 0xC9410; ?NDRSContextEmergencyCleanup@@YAXPEAXPEAU<unnamed-type-NDR_SCONTEXT>@@P6AX0@Z0H@Z; PDB internal.
inline void global_NDRSContextEmergencyCleanup(void* p0, void* p1, void* p2, void* p3, std::int32_t p4) {
    using Fn = void (*)(void*, void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9410U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xC977C; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_195a20b003b6b8fb(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC977CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9914; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_FREE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__b018809f79af3e48(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9914U)));
    target(p0, p1, p2, p3);
}

// RVA 0xC9B70; ?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_FREE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9B70U)));
    target(self, p0);
}

// RVA 0xC9CD0; ?NdrContextHandleFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrContextHandleFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9CD0U)));
    target(p0, p1, p2);
}

// RVA 0xC9DC0; ?NdrpEmbeddedPointerFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9DC0U)));
    target(p0, p1, p2);
}

// RVA 0xC9F6C; ?NdrpEmbeddedRepeatPointerFree@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerFree(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xC9F6CU)));
    return target(p0, p1, p2);
}

// RVA 0xCA180; ?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ; PDB internal.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_Print(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA180U)));
    target(self);
}

// RVA 0xCA384; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MRSHL_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_2147b9b75482b5d1(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA384U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCA530; ?NdrpPointerMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_NdrpPointerMarshall(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA530U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCA730; ?NdrpSimpleTypeInvalidMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE@Z; PDB internal.
inline void global_NdrpSimpleTypeInvalidMarshall(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCA730U)));
    target(p0, p1);
}

// RVA 0xCAD18; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_180cb70d44ae65c5(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAD18U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCAEB0; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__f0ecb8b24690d07c(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCAEB0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCB030; ?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB030U)));
    target(self, p0);
}

// RVA 0xCB170; ?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB170U)));
    target(self, p0);
}

// RVA 0xCB190; ?NdrpConformantStringBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpConformantStringBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB190U)));
    target(p0, p1, p2);
}

// RVA 0xCB2B0; ?NdrpEmbeddedPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB2B0U)));
    target(p0, p1, p2);
}

// RVA 0xCB4E8; ?NdrpEmbeddedRepeatPointerBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB4E8U)));
    target(p0, p1, p2);
}

// RVA 0xCB724; ?NdrpUserMarshalBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCB724U)));
    target(p0, p1, p2);
}

// RVA 0xCBC20; ?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCBC20U)));
    target(self, p0);
}

// RVA 0xCC360; ?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC360U)));
    target(self, p0);
}

// RVA 0xCC37C; ?NdrpEnquePointerUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEAEPEAJPEBE@Z; PDB internal.
inline void global_NdrpEnquePointerUnmarshall(void* p0, void* p1, void* p2, void* p3, const void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC37CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xCC63C; ?NdrpUserMarshalUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpUserMarshalUnmarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC63CU)));
    target(p0, p1, p2);
}

// RVA 0xCC6EC; ?NdrpXmitOrRepAsPtrUnmarshall@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrpXmitOrRepAsPtrUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCC6ECU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xCDF90; ?NdrpCommonTypeHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpCommonTypeHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCDF90U)));
    target(p0);
}

// RVA 0xCE038; ?NdrpDataBufferInit@@YAXPEAU_MIDL_ES_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpDataBufferInit(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE038U)));
    target(p0, p1);
}

// RVA 0xCE074; ?NdrpProcHeaderMarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderMarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE074U)));
    target(p0);
}

// RVA 0xCE160; ?NdrpProcHeaderUnmarshall@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshall(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE160U)));
    target(p0);
}

// RVA 0xCE2D0; ?NdrpProcHeaderUnmarshallAll@@YAXPEAU_MIDL_ES_MESSAGE@@@Z; PDB internal.
inline void global_NdrpProcHeaderUnmarshallAll(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCE2D0U)));
    target(p0);
}

// RVA 0xCF0BC; ?MakeSureWeHaveNonPipeArgs@@YAXPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_MakeSureWeHaveNonPipeArgs(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF0BCU)));
    target(p0, p1);
}

// RVA 0xCF148; ?NdrpCheckPossibleIncorrectWireFormat@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEPEAW4UDTAlignmentWorkaroundAction@@@Z; PDB internal.
inline void global_NdrpCheckPossibleIncorrectWireFormat(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF148U)));
    target(p0, p1, p2);
}

// RVA 0xCF1B0; ?NdrpGetDisableClientHardeningAndLog@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpGetDisableClientHardeningAndLog() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF1B0U)));
    return target();
}

// RVA 0xCF1FC; ?NdrpGetLHBackwardCompatOption@@YAKK@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpGetLHBackwardCompatOption(std::uint32_t p0) {
    using Fn = std::uint32_t (*)(std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF1FCU)));
    return target(p0);
}

// RVA 0xCF2B4; ?NdrpLogAllocateLeakEvent@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpLogAllocateLeakEvent(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF2B4U)));
    target(p0);
}

// RVA 0xCF380; ?NdrpLogIIDMisMatchEvent@@YAXPEFAU_GUID@@PEAU1@@Z; PDB internal.
inline void global_NdrpLogIIDMisMatchEvent(const void* p0, void* p1) {
    using Fn = void (*)(const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF380U)));
    target(p0, p1);
}

// RVA 0xCF49C; ?NdrpLogMCCPEvent@@YAXXZ; PDB internal.
inline void global_NdrpLogMCCPEvent() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCF49CU)));
    target();
}

// RVA 0xCFA38; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_6f0ae0ce6e728599(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFA38U)));
    target(p0, p1, p2, p3);
}

// RVA 0xCFBD0; ?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFBD0U)));
    target(self, p0);
}

// RVA 0xCFE40; ?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFE40U)));
    target(self, p0);
}

// RVA 0xCFE90; ?NdrUDTSimpleTypeMemsize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrUDTSimpleTypeMemsize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFE90U)));
    return target(p0, p1);
}

// RVA 0xCFF10; ?NdrpConformantVaryingArrayMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpConformantVaryingArrayMemorySize(void* p0, const void* p1) {
    using Fn = std::uint32_t (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xCFF10U)));
    return target(p0, p1);
}

// RVA 0xD0078; ?NdrpEmbeddedPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0078U)));
    target(p0, p1);
}

// RVA 0xD0394; ?NdrpEmbeddedRepeatPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedRepeatPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0394U)));
    target(p0, p1);
}

// RVA 0xD06A0; ?NdrpPointerMemorySize@@YAKPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NdrpPointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = std::uint32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD06A0U)));
    return target(p0, p1, p2);
}

// RVA 0xD0F00; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_NONOICF_POINTER_QUEUE_STA_04f2c75c2090d51a(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD0F00U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD1090; ??$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE@@@@VNDR_CONVERT_POINTER_QUEUE_ELEMENT@@@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAE1PEBE@Z; PDB internal.
inline void global_EnQueueElement_class_NDR_POINTER_CONTEXT_class_OICF_POINTER_QUEUE_STATE__15686ca7946e9323(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1090U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD1200; ?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR_CONVERT_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1200U)));
    target(self, p0);
}

// RVA 0xD1240; ?NdrByteCountPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrByteCountPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1240U)));
    target(p0, p1, p2);
}

// RVA 0xD1280; ?NdrComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1280U)));
    target(p0, p1, p2);
}

// RVA 0xD1320; ?NdrComplexStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrComplexStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1320U)));
    target(p0, p1, p2);
}

// RVA 0xD15A0; ?NdrConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD15A0U)));
    target(p0, p1, p2);
}

// RVA 0xD1610; ?NdrConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1610U)));
    target(p0, p1, p2);
}

// RVA 0xD1680; ?NdrConformantStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1680U)));
    target(p0, p1, p2);
}

// RVA 0xD1820; ?NdrConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1820U)));
    target(p0, p1, p2);
}

// RVA 0xD1890; ?NdrContextHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrContextHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1890U)));
    target(p0, p1, p2);
}

// RVA 0xD18D0; ?NdrEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD18D0U)));
    target(p0, p1, p2);
}

// RVA 0xD18F0; ?NdrFixedArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrFixedArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD18F0U)));
    target(p0, p1, p2);
}

// RVA 0xD19B0; ?NdrInterfacePointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrInterfacePointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD19B0U)));
    target(p0, p1, p2);
}

// RVA 0xD1A80; ?NdrNonConformantStringConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonConformantStringConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1A80U)));
    target(p0, p1, p2);
}

// RVA 0xD1C60; ?NdrNonEncapsulatedUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrNonEncapsulatedUnionConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1C60U)));
    target(p0, p1, p2);
}

// RVA 0xD1C90; ?NdrPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrPointerConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1C90U)));
    target(p0, p1, p2);
}

// RVA 0xD1D30; ?NdrSimpleStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSimpleStructConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1D30U)));
    target(p0, p1, p2);
}

// RVA 0xD1DB8; ?NdrSimpleTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@E@Z; PDB internal.
inline void global_NdrSimpleTypeConvert(void* p0, std::uint8_t p1) {
    using Fn = void (*)(void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD1DB8U)));
    target(p0, p1);
}

// RVA 0xD20E0; ?NdrSupplementConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrSupplementConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD20E0U)));
    target(p0, p1, p2);
}

// RVA 0xD2130; ?NdrUDTSimpeTypeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUDTSimpeTypeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2130U)));
    target(p0, p1, p2);
}

// RVA 0xD2180; ?NdrUserMarshalConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrUserMarshalConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2180U)));
    target(p0, p1, p2);
}

// RVA 0xD2290; ?NdrVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2290U)));
    target(p0, p1, p2);
}

// RVA 0xD2380; ?NdrXmitOrRepAsConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrXmitOrRepAsConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2380U)));
    target(p0, p1, p2);
}

// RVA 0xD23D8; ?NdrpArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEJE@Z; PDB internal.
inline void global_NdrpArrayConvert(void* p0, const void* p1, std::int32_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::int32_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD23D8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2660; ?NdrpComplexArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpComplexArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2660U)));
    target(p0, p1, p2);
}

// RVA 0xD28B0; ?NdrpConformantArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD28B0U)));
    target(p0, p1, p2);
}

// RVA 0xD2960; ?NdrpConformantVaryingArrayConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpConformantVaryingArrayConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2960U)));
    target(p0, p1, p2);
}

// RVA 0xD2A44; ?NdrpEmbeddedPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerConvert(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2A44U)));
    target(p0, p1);
}

// RVA 0xD2B2C; ?NdrpEmbeddedRepeatPointerConvert@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerConvert(void* p0, const void* p1) {
    using Fn = const void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2B2CU)));
    return target(p0, p1);
}

// RVA 0xD2C20; ?NdrpPointerConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvert(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2C20U)));
    target(p0, p1, p2);
}

// RVA 0xD2C50; ?NdrpPointerConvertInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpPointerConvertInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2C50U)));
    target(p0, p1, p2);
}

// RVA 0xD2D00; ?NdrpRangeConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpRangeConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2D00U)));
    target(p0, p1, p2);
}

// RVA 0xD2D2C; ?NdrpStructConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE1E@Z; PDB internal.
inline void global_NdrpStructConvert(void* p0, const void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2D2CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD2F70; ?NdrpSystemHandleConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEE@Z; PDB internal.
inline void global_NdrpSystemHandleConvert(void* p0, const void* p1, std::uint8_t p2) {
    using Fn = void (*)(void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2F70U)));
    target(p0, p1, p2);
}

// RVA 0xD2FA8; ?NdrpUnionConvert@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBEEE@Z; PDB internal.
inline void global_NdrpUnionConvert(void* p0, const void* p1, std::uint8_t p2, std::uint8_t p3) {
    using Fn = void (*)(void*, const void*, std::uint8_t, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD2FA8U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD3450; ?NdrpCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBE@Z; PDB internal.
inline void global_NdrpCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3450U)));
    target(p0, p1);
}

// RVA 0xD34F0; ?NdrpCleanupClientOrphaning@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrpCleanupClientOrphaning(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD34F0U)));
    target(p0, p1, p2);
}

// RVA 0xD357C; ?NdrpDisableClientHarden@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpDisableClientHarden() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD357CU)));
    return target();
}

// RVA 0xD3670; ?NdrpUserMemoryValidate@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpUserMemoryValidate(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3670U)));
    target(p0, p1, p2);
}

// RVA 0xD3914; ?NdrShallowCopyInterpreterInfo@@YAJKPEAXPEAPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrShallowCopyInterpreterInfo(std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3914U)));
    return target(p0, p1, p2);
}

// RVA 0xD3CFC; ?GetAllocContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetAllocContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3CFCU)));
    return target();
}

// RVA 0xD3D8C; ?GetCreateAllocationContext@@YAPEAU_ALLOCATION_CONTEXT@@XZ; PDB internal.
[[nodiscard]] inline void* global_GetCreateAllocationContext() {
    using Fn = void* (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD3D8CU)));
    return target();
}

// RVA 0xD4160; ?SetAllocContext@@YAXPEAU_ALLOCATION_CONTEXT@@@Z; PDB internal.
inline void global_SetAllocContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4160U)));
    target(p0);
}

// RVA 0xD47F0; ?NdrpArrayElements@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpArrayElements(void* p0, void* p1, const void* p2) {
    using Fn = std::int32_t (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD47F0U)));
    return target(p0, p1, p2);
}

// RVA 0xD48BC; ?NdrpSkipPointerLayout@@YAPEBEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpSkipPointerLayout(const void* p0) {
    using Fn = const void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD48BCU)));
    return target(p0);
}

// RVA 0xD4910; ?NdrpStringStructLen@@YAJPEAEJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpStringStructLen(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4910U)));
    return target(p0, p1);
}

// RVA 0xD49A0; ?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD49A0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD4A40; ?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4A40U)));
    target(self, p0, p1);
}

// RVA 0xD4AF0; ?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER32_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4AF0U)));
    return target(self);
}

// RVA 0xD4B50; ?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4B50U)));
    return target(self);
}

// RVA 0xD4B80; ?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4B80U)));
    return target(self);
}

// RVA 0xD4B80; ?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4B80U)));
    return target(self);
}

// RVA 0xD4BA0; ?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER32_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4BA0U)));
    target(self, p0);
}

// RVA 0xD4C60; ?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4C60U)));
    target(self, p0, p1);
}

// RVA 0xD4CB0; ?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4CB0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD4D40; ?NdrAsyncPipeAlloc@@YAJPEADKPEAPEAXPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4D40U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD4D90; ?NdrAsyncPipePull@@YAJPEADPEAXKPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4D90U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD4E40; ?NdrAsyncPipePush@@YAJPEADPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrAsyncPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4E40U)));
    return target(p0, p1, p2);
}

// RVA 0xD4EAC; ?NdrGetPartialBuffer@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrGetPartialBuffer(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4EACU)));
    target(p0);
}

// RVA 0xD4F60; ?NdrGetPipeBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@KPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_NdrGetPipeBuffer(void* p0, std::uint32_t p1, void* p2) {
    using Fn = void* (*)(void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4F60U)));
    return target(p0, p1, p2);
}

// RVA 0xD4F80; ?NdrIsAppDoneWithPipes@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrIsAppDoneWithPipes(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4F80U)));
    target(p0);
}

// RVA 0xD4FD8; ?NdrMarkNextActivePipe@@YAXPEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrMarkNextActivePipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD4FD8U)));
    target(p0);
}

// RVA 0xD51A4; ?NdrPartialReceive@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
inline void global_NdrPartialReceive(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD51A4U)));
    target(p0, p1, p2);
}

// RVA 0xD5224; ?NdrPartialSend@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrPartialSend(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5224U)));
    target(p0, p1);
}

// RVA 0xD52D0; ?NdrPipeAlloc@@YAXPEADKPEAPEAXPEAK@Z; PDB internal.
inline void global_NdrPipeAlloc(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD52D0U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD5430; ?NdrPipePull@@YAXPEADPEAXKPEAK@Z; PDB internal.
inline void global_NdrPipePull(void* p0, void* p1, std::uint32_t p2, void* p3) {
    using Fn = void (*)(void*, void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5430U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD5570; ?NdrPipePush@@YAXPEADPEAXK@Z; PDB internal.
inline void global_NdrPipePush(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5570U)));
    target(p0, p1, p2);
}

// RVA 0xD578C; ?NdrPipeSendReceive@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@@Z; PDB internal.
inline void global_NdrPipeSendReceive(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD578CU)));
    target(p0, p1);
}

// RVA 0xD58E0; ?NdrPipesInitialize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAVNDR_PIPE_HELPER@@PEAU_NDR_ALLOCA_CONTEXT@@@Z; PDB internal.
inline void global_NdrPipesInitialize(void* p0, void* p1, void* p2) {
    using Fn = void (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD58E0U)));
    target(p0, p1, p2);
}

// RVA 0xD5D80; ?NdrReadPipeElements@@YAHPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrReadPipeElements(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5D80U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD5FC4; ?NdrpAsyncHandlePipeError@@YAXPEAXJ@Z; PDB internal.
inline void global_NdrpAsyncHandlePipeError(void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD5FC4U)));
    target(p0, p1);
}

// RVA 0xD60CC; ?NdrpPipeElementBufferSize@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_NdrpPipeElementBufferSize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD60CCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xD614C; ?NdrpPipeElementConvertAndUnmarshal@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpPipeElementConvertAndUnmarshal(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD614CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD624C; ?NdrpPipesInitialize32@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize32(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD624CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD6320; ?NdrpPullPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJPEAH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPullPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6320U)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xD64E0; ?NdrpPushPipeForClient@@YAJPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_PIPE_DESC@@HPEAJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NdrpPushPipeForClient(void* p0, void* p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD64E0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD6804; ?NdrpReadPipeElementsFromBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@PEAPEAEJPEAJ@Z; PDB internal.
inline void global_NdrpReadPipeElementsFromBuffer(void* p0, void* p1, void* p2, std::int32_t p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6804U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD6C60; ?NdrpVerifyPipe@@YAXPEAX@Z; PDB internal.
inline void global_NdrpVerifyPipe(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6C60U)));
    target(p0);
}

// RVA 0xD6CF0; ?ResetToDispatchBuffer@@YAXPEAU_NDR_PIPE_DESC@@PEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_ResetToDispatchBuffer(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6CF0U)));
    target(p0, p1);
}

// RVA 0xD6D10; ?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6D10U)));
    return target(self, p0, p1);
}

// RVA 0xD6DB0; ?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER32_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6DB0U)));
    target(self, p0, p1, p2);
}

// RVA 0xD6E38; ?NdrpEmbeddedPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD6E38U)));
    return target(p0, p1, p2);
}

// RVA 0xD70F8; ?NdrpEmbeddedRepeatPointerMarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerMarshall(void* p0, void* p1, const void* p2) {
    using Fn = const void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD70F8U)));
    return target(p0, p1, p2);
}

// RVA 0xD7400; ?NdrOiMarshallHandle@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
[[nodiscard]] inline void* global_NdrOiMarshallHandle(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7400U)));
    return target(p0, p1, p2);
}

// RVA 0xD7458; ?NdrOiSaveContextHandle@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU<unnamed-type-NDR_SCONTEXT>@@PEAPEAEPEBE@Z; PDB internal.
inline void global_NdrOiSaveContextHandle(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = void (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7458U)));
    target(p0, p1, p2, p3);
}

// RVA 0xD74A0; ?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD74A0U)));
    return target(self);
}

// RVA 0xD74D0; ?InternalAllocate@NONOICF_POINTER_QUEUE_STATE@@AEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ; PDB internal.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_InternalAllocate(void* self) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD74D0U)));
    return target(self);
}

// RVA 0xD7540; ?NdrConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7540U)));
    target(p0, p1, p2);
}

// RVA 0xD75C0; ?NdrConformantVaryingStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrConformantVaryingStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD75C0U)));
    target(p0, p1, p2);
}

// RVA 0xD7680; ?NdrSimpleStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSimpleStructComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7680U)));
    target(p0, p1, p2);
}

// RVA 0xD76F0; ?NdrSupplementComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrSupplementComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD76F0U)));
    target(p0, p1, p2);
}

// RVA 0xD773C; ?NdrpEmbeddedPointerComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBE@Z; PDB internal.
inline void global_NdrpEmbeddedPointerComputeConformanceSetup(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD773CU)));
    target(p0, p1, p2);
}

// RVA 0xD77D4; ?NdrpEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_NdrpEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD77D4U)));
    target(p0);
}

// RVA 0xD7804; ?NdrpEmbeddedPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7804U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD7940; ?NdrpEmbeddedRepeatPointerUnmarshall@@YAPEBEPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
[[nodiscard]] inline const void* global_NdrpEmbeddedRepeatPointerUnmarshall(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = const void* (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7940U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD7AA0; ?cvt_vax_f_to_ieee_single@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_f_to_ieee_single(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7AA0U)));
    target(p0, p1, p2);
}

// RVA 0xD7D04; ?cvt_ibm_d_to_ieee_double@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_d_to_ieee_double(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7D04U)));
    target(p0);
}

// RVA 0xD7DDC; ?cvt_ibm_f_to_ieee_single@@YAXPEAK@Z; PDB internal.
inline void global_cvt_ibm_f_to_ieee_single(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7DDCU)));
    target(p0);
}

// RVA 0xD7E6C; ?cvt_vax_g_to_ieee_double@@YAXQEAEJ0@Z; PDB internal.
inline void global_cvt_vax_g_to_ieee_double(const void* p0, std::int32_t p1, const void* p2) {
    using Fn = void (*)(const void*, std::int32_t, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD7E6CU)));
    target(p0, p1, p2);
}

// RVA 0xD8180; ?BASE_CONNECTION__Initialize@@YAXPEAVBASE_CONNECTION@@@Z; PDB internal.
inline void global_BASE_CONNECTION__Initialize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8180U)));
    target(p0);
}

// RVA 0xD81D0; ?BASE_CONNECTION__ProcessRead@@YAJPEAVBASE_CONNECTION@@KPEAPEAEPEAI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_BASE_CONNECTION__ProcessRead(void* p0, std::uint32_t p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD81D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD81E0; ?I_RpcInitHttpImports@@YAXPEAU_RUNTIME_IMPORT_TABLE@@@Z; PE export.
inline void global_I_RpcInitHttpImports(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD81E0U)));
    target(p0);
}

// RVA 0xD8740; ?InitRpcTLS@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitRpcTLS() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8740U)));
    return target();
}

// RVA 0xD8770; ?InitializeIfNecessaryExp@@YAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_InitializeIfNecessaryExp() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8770U)));
    return target();
}

// RVA 0xD87A0; ?NMP_CONNECTION__Abort@@YAJPEAVNMP_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87A0U)));
    return target(p0);
}

// RVA 0xD87B0; ?RpcpClearThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpClearThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87B0U)));
    target();
}

// RVA 0xD87D0; ?RpcpErrorAddRecord_LPWSTR_ULONG@@YAXKKGPEAGK@Z; PDB internal.
inline void global_RpcpErrorAddRecord_LPWSTR_ULONG(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87D0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xD87E0; ?RpcpSetThreadHoldsParentLock@@YAXXZ; PDB internal.
inline void global_RpcpSetThreadHoldsParentLock() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD87E0U)));
    target();
}

// RVA 0xD8800; ?RpcpTestThreadHoldsParentLock@@YAHXZ; PDB internal.
[[nodiscard]] inline std::int32_t global_RpcpTestThreadHoldsParentLock() {
    using Fn = std::int32_t (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8800U)));
    return target();
}

// RVA 0xD8820; ?SAN_CONNECTION__SANReceive@@YAJPEAVSAN_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANReceive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8820U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD8830; ?SAN_CONNECTION__SANSend@@YAJPEAVSAN_CONNECTION@@PEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_SAN_CONNECTION__SANSend(void* p0, void* p1, const void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8830U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD8830; ?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8830U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD8830; ?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8830U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD8840; ?TransConnectionReallocPacket@@YAJPEAXPEAPEAEII@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TransConnectionReallocPacket(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8840U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD8850; ?TransportProtocol__AddObjectToProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__AddObjectToProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8850U)));
    target(p0);
}

// RVA 0xD8860; ?TransportProtocol__RemoveObjectFromProtocolList@@YAXPEAUBASE_ASYNC_OBJECT@@@Z; PDB internal.
inline void global_TransportProtocol__RemoveObjectFromProtocolList(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8860U)));
    target(p0);
}

// RVA 0xD88E0; ?WS_Abort@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD88E0U)));
    return target(p0);
}

// RVA 0xD88E0; ?WS_CONNECTION__Abort@@YAJPEAVWS_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Abort(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD88E0U)));
    return target(p0);
}

// RVA 0xD88F0; ?Receive@WS_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD88F0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD88F0; ?WS_CONNECTION__Receive@@YAJPEAVWS_CONNECTION@@PEAX1KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CONNECTION__Receive(void* p0, void* p1, void* p2, std::uint32_t p3, void* p4, void* p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD88F0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xD8920; ?Abort@WS_CONNECTION@@UEAAJXZ; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8920U)));
    return target(self);
}

// RVA 0xD8A00; ?HVSOCKET_GetNetworkAddressVector@@YAPEAUNETWORK_ADDRESS_VECTOR@@PEAX@Z; PDB internal.
[[nodiscard]] inline void* global_HVSOCKET_GetNetworkAddressVector(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8A00U)));
    return target(p0);
}

// RVA 0xD8A40; ?HVSOCKET_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8A40U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0xD8B90; ?HVSOCKET_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8B90U)));
    return target(p0, p1);
}

// RVA 0xD8BA4; ?HVSOCKET_ResolveVmId@@YAJPEAGPEAU_GUID@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_HVSOCKET_ResolveVmId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8BA4U)));
    return target(p0, p1);
}

// RVA 0xD8D7C; ?Lock@KASettings@@QEAAXXZ; PDB internal.
inline void KASettings_Lock(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8D7CU)));
    target(self);
}

// RVA 0xD8DC0; ?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8DC0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD8DE0; ?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8DE0U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD8E00; ?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8E00U)));
    return target(self, p0, p1);
}

// RVA 0xD8F04; ?SANReceive@SAN_CONNECTION@@QEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANReceive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8F04U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD8F70; ?SANSend@SAN_CONNECTION@@QEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t SAN_CONNECTION_SANSend(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8F70U)));
    return target(self, p0, p1, p2, p3, p4);
}

// RVA 0xD8FE0; ?TCPOrHTTP_Open@@YAJPEAVWS_CONNECTION@@PEAGGIIIPEAVTCPResolverHint@@HKHP6AJ11K@Z@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCPOrHTTP_Open(void* p0, void* p1, std::uint16_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, void* p6, std::int32_t p7, std::uint32_t p8, std::int32_t p9, void* p10) {
    using Fn = std::int32_t (*)(void*, void*, std::uint16_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD8FE0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// RVA 0xD9580; ?TCP_CompareResolverHint@@YAHPEAX0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_CompareResolverHint(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9580U)));
    return target(p0, p1);
}

// RVA 0xD95D0; ?TCP_Open@@YAJPEAXPEAG111III0HKK00@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_Open(void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7, void* p8, std::int32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, void*, std::int32_t, std::uint32_t, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD95D0U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

// RVA 0xD9690; ?TCP_QueryClientAddress@@YAJPEAXPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9690U)));
    return target(p0, p1);
}

// RVA 0xD96B0; ?TCP_QueryClientId@@YAJPEAXPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD96B0U)));
    return target(p0, p1);
}

// RVA 0xD9730; ?TCP_QueryClientIpAddress@@YAJPEAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryClientIpAddress(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9730U)));
    return target(p0, p1);
}

// RVA 0xD9770; ?TCP_QueryLocalAddress@@YAJPEAX0PEAK1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_TCP_QueryLocalAddress(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9770U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xD97E0; ?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t WS_CONNECTION_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD97E0U)));
    return target(self, p0, p1, p2, p3);
}

// RVA 0xD9810; ?WS_CheckForShutdowns@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_CheckForShutdowns(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9810U)));
    return target(p0);
}

// RVA 0xD9CD0; ?WS_Close@@YAJPEAXH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Close(void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9CD0U)));
    return target(p0, p1);
}

// RVA 0xD9DB0; ?WS_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9DB0U)));
    target(p0);
}

// RVA 0xD9E40; ?WS_ConvertClientAddress@@YAJPEBUsockaddr@@KPEAPEAG@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ConvertClientAddress(const void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(const void*, std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9E40U)));
    return target(p0, p1, p2);
}

// RVA 0xD9F98; ?WS_DeactivateAddress@@YAXPEAUWS_ADDRESS@@@Z; PDB internal.
inline void global_WS_DeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xD9F98U)));
    target(p0);
}

// RVA 0xDA0F0; ?WS_Initialize@@YAJPEAXPEAG1H@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize(void* p0, void* p1, void* p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA0F0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDA100; ?WS_Initialize_Internal@@YAJPEAVWS_CLIENT_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Initialize_Internal(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA100U)));
    return target(p0);
}

// RVA 0xDA180; ?WS_ListenAborted@@YAPEAUCO_ADDRESS@@PEAU1@@Z; PDB internal.
[[nodiscard]] inline void* global_WS_ListenAborted(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA180U)));
    return target(p0);
}

// RVA 0xDA1A0; ?WS_NewConnection@@YAJPEAUCO_ADDRESS@@PEAPEAVBASE_CONNECTION@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_NewConnection(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA1A0U)));
    return target(p0, p1);
}

// RVA 0xDA6D0; ?WS_Open@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_Open(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA6D0U)));
    return target(p0, p1, p2, p3, p4, p5, p6);
}

// RVA 0xDA708; ?WS_OpenEx@@YAJPEAVWS_CLIENT_CONNECTION@@PEATWS_SOCKADDR@@IIIKHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_OpenEx(void* p0, void* p1, std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::uint32_t p5, std::int32_t p6, std::uint32_t p7) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDA708U)));
    return target(p0, p1, p2, p3, p4, p5, p6, p7);
}

// RVA 0xDAFF0; ?WS_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDAFF0U)));
    return target(p0);
}

// RVA 0xDB148; ?WS_ReactivateAddress@@YAJPEAUWS_ADDRESS@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_ReactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB148U)));
    return target(p0);
}

// RVA 0xDB210; ?WS_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_WS_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB210U)));
    target(p0);
}

// RVA 0xDB280; ?WS_ServerAbortListen@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerAbortListen(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB280U)));
    target(p0);
}

// RVA 0xDB410; ?WS_ServerCompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_WS_ServerCompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB410U)));
    target(p0);
}

// RVA 0xDB600; ?WS_SetSocketSendBuffersize@@YAJPEAXK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SetSocketSendBuffersize(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB600U)));
    return target(p0, p1);
}

// RVA 0xDB730; ?WS_SyncRecv@@YAJPEAXPEAPEAEPEAIK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncRecv(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB730U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDB9B0; ?WS_SyncSend@@YAJPEAXIPEAEHHK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_SyncSend(void* p0, std::uint32_t p1, void* p2, std::int32_t p3, std::int32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, std::int32_t, std::int32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDB9B0U)));
    return target(p0, p1, p2, p3, p4, p5);
}

// RVA 0xDBD8C; ?WS_TurnOnOffKeepAlivesWorker@@YAJPEAXHHKK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_WS_TurnOnOffKeepAlivesWorker(void* p0, std::int32_t p1, std::int32_t p2, std::uint32_t p3, std::uint32_t p4) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBD8CU)));
    return target(p0, p1, p2, p3, p4);
}

// RVA 0xDBE00; ?CO_RecvInlineCompletion@@YAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z; PDB internal.
inline void global_CO_RecvInlineCompletion(void* p0, void* p1) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBE00U)));
    target(p0, p1);
}

// RVA 0xDBE30; ?ReleasePartialReceiveReserveIfNecessary@BASE_CONNECTION@@QEAAXXZ; PDB internal.
inline void BASE_CONNECTION_ReleasePartialReceiveReserveIfNecessary(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBE30U)));
    target(self);
}

// RVA 0xDBE60; ?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBE60U)));
    target(self);
}

// RVA 0xDBEC0; ?NMP_CommitDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CommitDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBEC0U)));
    target(p0);
}

// RVA 0xDBEF0; ?NMP_CompleteListenAbort@@YAXPEAX@Z; PDB internal.
inline void global_NMP_CompleteListenAbort(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDBEF0U)));
    target(p0);
}

// RVA 0xDC0D0; ?NMP_ConnectionQueryClientTransportSecId@@YAJPEAXPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_ConnectionQueryClientTransportSecId(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC0D0U)));
    return target(p0, p1);
}

// RVA 0xDC100; ?NMP_PrepareDeactivateAddress@@YAJPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_NMP_PrepareDeactivateAddress(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC100U)));
    return target(p0);
}

// RVA 0xDC200; ?NMP_RevertDeactivateAddress@@YAXPEAX@Z; PDB internal.
inline void global_NMP_RevertDeactivateAddress(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC200U)));
    target(p0);
}

// RVA 0xDC220; ?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ; PDB internal.
inline void NMP_CONNECTION_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC220U)));
    target(self);
}

// RVA 0xDC270; ?ConvertAndSaveHelper@@YAHPEAUVER_INDICES_SETTINGS@@PEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ConvertAndSaveHelper(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC270U)));
    return target(p0, p1);
}

// RVA 0xDC39C; ?GetIpAddrTableHelper@@YAKPEAPEAU_MIB_IPADDRTABLE@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetIpAddrTableHelper(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC39CU)));
    return target(p0);
}

// RVA 0xDC4A8; ?DoesAddressSocketHaveAddress@TransportProtocol@@AEAAHH@Z; PDB internal.
[[nodiscard]] inline std::int32_t TransportProtocol_DoesAddressSocketHaveAddress(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC4A8U)));
    return target(self, p0);
}

// RVA 0xDC58C; ?InitNewAddresses@TransportProtocol@@QEAAXH@Z; PDB internal.
inline void TransportProtocol_InitNewAddresses(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC58CU)));
    target(self, p0);
}

// RVA 0xDC6C8; ?RestartProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_RestartProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC6C8U)));
    target(self, p0);
}

// RVA 0xDC764; ?SetStateToLoadedAndMonitorProtocolIfNecessary@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_SetStateToLoadedAndMonitorProtocolIfNecessary(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC764U)));
    target(self, p0);
}

// RVA 0xDC7A0; ?UnloadProtocol@TransportProtocol@@AEAAXH@Z; PDB internal.
inline void TransportProtocol_UnloadProtocol(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC7A0U)));
    target(self, p0);
}

// RVA 0xDC87C; ?FixupFloorForMac@@YAJPEAE0@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_FixupFloorForMac(void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC87CU)));
    return target(p0, p1);
}

// RVA 0xDC9B0; ?Ndr64MesTypeFree@@YAXPEAXPEBU_MIDL_TYPE_PICKLING_INFO@@PEBU_MIDL_STUB_DESC@@PEBE0@Z; PDB internal.
inline void global_Ndr64MesTypeFree(void* p0, const void* p1, const void* p2, const void* p3, void* p4) {
    using Fn = void (*)(void*, const void*, const void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC9B0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xDD130; ?Ndr64pCheckMaybeNULLSizeisPointer@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64pCheckMaybeNULLSizeisPointer(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD130U)));
    target(p0, p1);
}

// RVA 0xDD210; ?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD210U)));
    target(self, p0);
}

// RVA 0xDD250; ?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD250U)));
    target(self, p0);
}

// RVA 0xDD280; ?Ndr64ContextHandleMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64ContextHandleMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD280U)));
    target(p0, p1);
}

// RVA 0xDD2E0; ?Ndr64EmbeddedXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD2E0U)));
    target(p0, p1);
}

// RVA 0xDD2F0; ?Ndr64SupplementMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64SupplementMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD2F0U)));
    target(p0, p1);
}

// RVA 0xDD330; ?Ndr64TopLevelPointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelPointerMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD330U)));
    target(p0, p1);
}

// RVA 0xDD380; ?Ndr64TopLevelUserMarshalMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelUserMarshalMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD380U)));
    target(p0, p1);
}

// RVA 0xDD390; ?Ndr64TopLevelXmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMemorySize(void* p0, const void* p1) {
    using Fn = void (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD390U)));
    target(p0, p1);
}

// RVA 0xDD3A0; ?Ndr64XmitOrRepAsMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMemorySize(void* p0, const void* p1, bool p2) {
    using Fn = void (*)(void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD3A0U)));
    target(p0, p1, p2);
}

// RVA 0xDD404; ?Ndr64pEnquePointerMemorySize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEA_JPEBX@Z; PDB internal.
inline void global_Ndr64pEnquePointerMemorySize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD404U)));
    target(p0, p1, p2);
}

// RVA 0xDD580; ?Ndr64SupplementFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD580U)));
    target(p0, p1, p2);
}

// RVA 0xDD5D0; ?Ndr64XmitOrRepAsFree@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsFree(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD5D0U)));
    target(p0, p1, p2);
}

// RVA 0xDD620; ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD620U)));
    target(self, p0);
}

// RVA 0xDD640; ?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD640U)));
    target(self, p0, p1, p2);
}

// RVA 0xDD6D0; ?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ; PDB internal.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER64_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD6D0U)));
    return target(self);
}

// RVA 0xDD730; ?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD730U)));
    return target(self);
}

// RVA 0xDD760; ?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z; PDB internal.
inline void NDR_PIPE_HELPER64_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD760U)));
    target(self, p0);
}

// RVA 0xDD7E0; ?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD7E0U)));
    target(self, p0, p1);
}

// RVA 0xDD830; ?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD830U)));
    target(self, p0, p1);
}

// RVA 0xDD880; ?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD880U)));
    target(self, p0, p1, p2);
}

// RVA 0xDD8FC; ?NdrpPipesInitialize64@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAU_NDR_ALLOCA_CONTEXT@@PEBEPEADK@Z; PDB internal.
inline void global_NdrpPipesInitialize64(void* p0, void* p1, const void* p2, void* p3, std::uint32_t p4) {
    using Fn = void (*)(void*, void*, const void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD8FCU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xDD9D0; ?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDD9D0U)));
    return target(self, p0, p1);
}

// RVA 0xDDA30; ?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z; PDB internal.
inline void NDR_PIPE_HELPER64_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDA30U)));
    target(self, p0, p1, p2);
}

// RVA 0xDDAB0; ?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDAB0U)));
    return target(self, p0, p1);
}

// RVA 0xDDB2C; ?Ndr64pIsStructStringTerminator@@YAHPEAEI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pIsStructStringTerminator(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDB2CU)));
    return target(p0, p1);
}

// RVA 0xDDB50; ?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDB50U)));
    target(self, p0);
}

// RVA 0xDDB70; ?Ndr64EmbeddedXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDB70U)));
    target(p0, p1, p2);
}

// RVA 0xDDB80; ?Ndr64SupplementBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64SupplementBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDB80U)));
    target(p0, p1, p2);
}

// RVA 0xDDBD0; ?Ndr64TopLevelXmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsBufferSize(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDBD0U)));
    target(p0, p1, p2);
}

// RVA 0xDDBE0; ?Ndr64UserMarshallBufferSizeInternal@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64UserMarshallBufferSizeInternal(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDBE0U)));
    target(p0, p1, p2);
}

// RVA 0xDDC5C; ?Ndr64XmitOrRepAsBufferSize@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsBufferSize(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDC5CU)));
    target(p0, p1, p2, p3);
}

// RVA 0xDDD40; ?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDD40U)));
    target(self, p0);
}

// RVA 0xDDD60; ?Ndr64EmbeddedXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDD60U)));
    target(p0, p1, p2);
}

// RVA 0xDDD70; ?Ndr64TopLevelXmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsMarshall(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDD70U)));
    target(p0, p1, p2);
}

// RVA 0xDDD80; ?Ndr64XmitOrRepAsMarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsMarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDD80U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDDE40; ?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDE40U)));
    target(self, p0);
}

// RVA 0xDDE60; ?Ndr64EmbeddedXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64EmbeddedXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDE60U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDDE80; ?Ndr64TopLevelXmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N@Z; PDB internal.
inline void global_Ndr64TopLevelXmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3) {
    using Fn = void (*)(void*, void*, const void*, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDE80U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDDE9C; ?Ndr64XmitOrRepAsUnmarshall@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAPEAEPEBX_N3@Z; PDB internal.
inline void global_Ndr64XmitOrRepAsUnmarshall(void* p0, void* p1, const void* p2, bool p3, bool p4) {
    using Fn = void (*)(void*, void*, const void*, bool, bool);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDDE9CU)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0xDE7D0; ?Ndr64ImplicitBindHandleMgr@@YAPEAXPEBU_MIDL_STUB_DESC@@EPEAPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ImplicitBindHandleMgr(const void* p0, std::uint8_t p1, void* p2) {
    using Fn = void* (*)(const void*, std::uint8_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDE7D0U)));
    return target(p0, p1, p2);
}

// RVA 0xDE860; ?Ndr64ComplexStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ComplexStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDE860U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDEA80; ?Ndr64ConformantStructComputeConformanceSetup@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEPEBEE@Z; PDB internal.
inline void global_Ndr64ConformantStructComputeConformanceSetup(void* p0, void* p1, const void* p2, std::uint8_t p3) {
    using Fn = void (*)(void*, void*, const void*, std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEA80U)));
    target(p0, p1, p2, p3);
}

// RVA 0xDEB24; ?Ndr64pEndComputeConformanceContext@@YAXPEAU_MIDL_STUB_MESSAGE@@@Z; PDB internal.
inline void global_Ndr64pEndComputeConformanceContext(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEB24U)));
    target(p0);
}

// RVA 0xDECAC; ?GetSelectiveBindingIndices@@YAKKPEAXPEAKPEAPEAUVER_INDICES_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingIndices(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDECACU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDED48; ?GetSelectiveBindingSubnets@@YAKKPEAXPEAKPEAPEAUVER_SUBNETS_SETTINGS@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_GetSelectiveBindingSubnets(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDED48U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDEDB8; ?NextIndex@@YAKPEAPEAD@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_NextIndex(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEDB8U)));
    return target(p0);
}

// RVA 0xDEDEC; ?SetSelectiveBindingBuffer@@YAKKPEAX@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingBuffer(std::uint32_t p0, void* p1) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEDECU)));
    return target(p0, p1);
}

// RVA 0xDEE98; ?SetSelectiveBindingSubnets@@YAKKPEAKH@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_SetSelectiveBindingSubnets(std::uint32_t p0, void* p1, std::int32_t p2) {
    using Fn = std::uint32_t (*)(std::uint32_t, void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEE98U)));
    return target(p0, p1, p2);
}

// RVA 0xDEF28; ?SqmSelectiveBindingUsage@@YAXXZ; PDB internal.
inline void global_SqmSelectiveBindingUsage() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDEF28U)));
    target();
}

// RVA 0xDF000; ?DbgPrintUUID@@YAXPEAU_GUID@@@Z; PDB internal.
inline void global_DbgPrintUUID(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF000U)));
    target(p0);
}

// RVA 0xDF0C4; ?DuplicateStringA@@YAPEADPEBD@Z; PDB internal.
[[nodiscard]] inline void* global_DuplicateStringA(const void* p0) {
    using Fn = void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF0C4U)));
    return target(p0);
}

// RVA 0xDF12C; ?RPC_STATUSFromHRESULT@@YAJJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RPC_STATUSFromHRESULT(std::int32_t p0) {
    using Fn = std::int32_t (*)(std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF12CU)));
    return target(p0);
}

// RVA 0xDF19C; ?PutOnFrontOfQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnFrontOfQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF19CU)));
    return target(self, p0, p1);
}

// RVA 0xDF24C; ?PutOnQueue@QUEUE@@QEAAHPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t QUEUE_PutOnQueue(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF24CU)));
    return target(self, p0, p1);
}

// RVA 0xDF318; ?Wait@SEMAPHORE_EVENT@@QEAAHJ@Z; PDB internal.
[[nodiscard]] inline std::int32_t SEMAPHORE_EVENT_Wait(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF318U)));
    return target(self, p0);
}

// RVA 0xDF348; ?ValidatePContextList@@YAJPEAUp_cont_list_t@@KP6AJPEAXPEBU_RPC_SYNTAX_IDENTIFIER@@@Z1@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_ValidatePContextList(void* p0, std::uint32_t p1, const void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF348U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDF5DC; ?CompRpcpErrorAddRecord@@YAXKKGK@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, std::uint32_t p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF5DCU)));
    target(p0, p1, p2, p3);
}

// RVA 0xDF734; ?CompRpcpErrorAddRecord@@YAXKKGPEAG@Z; PDB internal.
inline void global_CompRpcpErrorAddRecord_2(std::uint32_t p0, std::uint32_t p1, std::uint16_t p2, void* p3) {
    using Fn = void (*)(std::uint32_t, std::uint32_t, std::uint16_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF734U)));
    target(p0, p1, p2, p3);
}

// RVA 0xE0250; ?Ndr64AsyncServerWorker@@YAXPEAU_RPC_MESSAGE@@K@Z; PDB internal.
inline void global_Ndr64AsyncServerWorker(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE0250U)));
    target(p0, p1);
}

// RVA 0xE0860; ?Ndr64ServerInitialize@@YAPEAEPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64ServerInitialize(void* p0, void* p1, const void* p2) {
    using Fn = void* (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE0860U)));
    return target(p0, p1, p2);
}

// RVA 0xE0898; ?Ndr64ServerInitializeCommon@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEBU_MIDL_STUB_DESC@@@Z; PDB internal.
inline void global_Ndr64ServerInitializeCommon(void* p0, void* p1, const void* p2) {
    using Fn = void (*)(void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE0898U)));
    target(p0, p1, p2);
}

// RVA 0xE52F8; ?Ndr64SetupClientContextVtbl@@YAXPEAU_NDR_PROC_CONTEXT@@@Z; PDB internal.
inline void global_Ndr64SetupClientContextVtbl(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE52F8U)));
    target(p0);
}

// RVA 0xE5450; ?Ndr64ClientInitialize@@YAXPEAU_RPC_MESSAGE@@PEAU_MIDL_STUB_MESSAGE@@PEAU_MIDL_STUBLESS_PROXY_INFO@@I@Z; PDB internal.
inline void global_Ndr64ClientInitialize(void* p0, void* p1, void* p2, std::uint32_t p3) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE5450U)));
    target(p0, p1, p2, p3);
}

// RVA 0xE555C; ?Ndr64pCompleteAsyncServerCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncServerCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE555CU)));
    return target(p0, p1, p2);
}

// RVA 0xE5954; ?Ndr64GetBuffer@@YAPEAEPEAU_MIDL_STUB_MESSAGE@@K@Z; PDB internal.
[[nodiscard]] inline void* global_Ndr64GetBuffer(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE5954U)));
    return target(p0, p1);
}

// RVA 0xE5E90; ?Ndr64ClearOutParameters@@YAXPEAU_MIDL_STUB_MESSAGE@@PEBXPEAE@Z; PDB internal.
inline void global_Ndr64ClearOutParameters(void* p0, const void* p1, void* p2) {
    using Fn = void (*)(void*, const void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE5E90U)));
    target(p0, p1, p2);
}

// RVA 0xE5F58; ?Ndr64pCompleteAsyncClientCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@PEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pCompleteAsyncClientCall(void* p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE5F58U)));
    return target(p0, p1, p2);
}

// RVA 0xE60EC; ?Ndr64pCleanupServerContextHandles@@YAXPEAU_MIDL_STUB_MESSAGE@@PEAEK@Z; PDB internal.
inline void global_Ndr64pCleanupServerContextHandles(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE60ECU)));
    target(p0, p1, p2);
}

// RVA 0xE6144; ?Ndr64pAsyncAbortCall@@YAJPEAU_RPC_ASYNC_STATE@@PEAU_NDR_ASYNC_MESSAGE@@KH@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Ndr64pAsyncAbortCall(void* p0, void* p1, std::uint32_t p2, std::int32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::int32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE6144U)));
    return target(p0, p1, p2, p3);
}

} // namespace windissect_calls
