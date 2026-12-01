// Windissect signature-verified virtual-slot helpers. DO NOT EDIT.
#pragma once
#include <cstdint>

#if defined(_M_IX86) || defined(__i386__)
#error "Windissect typed vcalls currently require the Windows x64 ABI"
#endif

namespace windissect_vcalls {

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void REFERENCED_CLIENT_IO_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* REFERENCED_CLIENT_IO_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void REFERENCED_CLIENT_IO_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_ADDRESS_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_vslot_5_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_6_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    function_ptr(self);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_7_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    function_ptr(self);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_8_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_vslot_9_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_10_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    function_ptr(self);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_vslot_11_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0, p1);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_12_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_vslot_13_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_14_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    function_ptr(self);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_15_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_16_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_ADDRESS_vslot_17_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_18_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    function_ptr(self);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_19_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_vslot_20_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    return function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_21_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    function_ptr(self);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_vslot_22_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_vslot_23_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CASSOCIATION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_CASSOCIATION_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CASSOCIATION_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CASSOCIATION_vslot_5_ToStringBinding(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCONNECTION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_CCONNECTION_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCONNECTION_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_CCALL_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_CCALL_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_CCALL_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CASSOCIATION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CASSOCIATION_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CASSOCIATION_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CASSOCIATION_vslot_4_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_BINDING_HANDLE_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_BINDING_HANDLE_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_BINDING_HANDLE_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_BINDING_HANDLE_vslot_20_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_21_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0, p1);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_22_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    return function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_23_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self, p0);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_25_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    return function_ptr(self);
}

// Slot 26; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_vslot_26_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[26]));
    return function_ptr(self);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_27_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_29_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_30_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_31_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self, p0);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_34_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self, p0, p1);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_36_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self, p0, p1);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_37_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self, p0, p1);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_BINDING_HANDLE_vslot_38_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_39_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_BINDING_HANDLE_vslot_40_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_vslot_41_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    return function_ptr(self);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_BINDING_HANDLE_vslot_42_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline const void* OSF_BINDING_HANDLE_vslot_43_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_BINDING_HANDLE_vslot_44_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_BINDING_HANDLE_vslot_45_AddReference(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ASSOCIATION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_ASSOCIATION_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ASSOCIATION_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCALL_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_4_RemoveReference(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_11_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_SCALL_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t OSF_SCALL_vslot_34_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_35_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self, p0);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCALL_vslot_36_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_SCALL_vslot_37_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_38_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_39_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_40_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_41_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    return function_ptr(self, p0);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_42_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_43_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_44_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_45_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_46_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_47_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self, p0);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_48_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 49; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_49_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[49]));
    return function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_50_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_51_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 52; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCALL_vslot_52_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[52]));
    return function_ptr(self);
}

// Slot 53; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_53_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[53]));
    return function_ptr(self, p0, p1);
}

// Slot 54; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_54_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[54]));
    function_ptr(self, p0);
}

// Slot 55; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_55_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[55]));
    return function_ptr(self, p0, p1);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_56_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    function_ptr(self, p0);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_vslot_58_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_60_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self, p0);
}

// Slot 61; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCALL_vslot_61_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[61]));
    return function_ptr(self);
}

// Slot 62; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_vslot_62_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[62]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_11_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_vslot_34_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_35_InquireIfUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self, p0);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_vslot_36_GetInterface(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_vslot_37_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_38_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_39_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_40_InquireCallAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_41_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    return function_ptr(self, p0);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_42_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_43_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_44_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_45_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_46_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_47_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self, p0);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_48_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 49; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_49_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[49]));
    return function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_50_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_51_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 52; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_vslot_52_GetCurrentInterface(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[52]));
    return function_ptr(self);
}

// Slot 53; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_53_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[53]));
    return function_ptr(self, p0, p1);
}

// Slot 54; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_54_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[54]));
    function_ptr(self, p0);
}

// Slot 55; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_55_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[55]));
    return function_ptr(self, p0, p1);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_56_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    function_ptr(self, p0);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_58_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_vslot_60_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self, p0);
}

// Slot 61; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_vslot_61_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[61]));
    return function_ptr(self);
}

// Slot 62; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_vslot_62_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[62]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SASSOCIATION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SASSOCIATION_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SASSOCIATION_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_vslot_5_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BIND_CCALL_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_FAST_BIND_CCALL_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BIND_CCALL_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_36_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_37_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_39_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    function_ptr(self, p0);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_40_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0, p1);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_vslot_41_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_43_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self, p0);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_44_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_45_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_46_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_47_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self);
}

// Slot 49; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_49_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[49]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_50_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    return function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_vslot_51_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_CCALL_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_FAST_CCALL_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_CCALL_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_36_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_37_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_39_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    function_ptr(self, p0);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_40_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0, p1);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_vslot_41_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_43_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self, p0);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_44_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_45_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_46_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_47_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_vslot_48_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_20_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_21_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0, p1);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_22_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self, p0);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_25_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    return function_ptr(self);
}

// Slot 26; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_vslot_26_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[26]));
    return function_ptr(self);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_27_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_FAST_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_29_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_30_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_31_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self, p0);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_34_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self, p0, p1);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_36_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self, p0, p1);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_37_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self, p0, p1);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_38_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_39_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_FAST_BINDING_HANDLE_vslot_40_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_vslot_42_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_44_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_45_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_46_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    function_ptr(self);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BINDING_HANDLE_vslot_47_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_48_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_50_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    return function_ptr(self);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_51_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 52; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_52_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[52]));
    function_ptr(self, p0);
}

// Slot 53; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_53_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[53]));
    function_ptr(self, p0, p1);
}

// Slot 54; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_54_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[54]));
    function_ptr(self, p0);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_56_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    return function_ptr(self, p0, p1);
}

// Slot 57; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_57_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[57]));
    function_ptr(self, p0, p1);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BINDING_HANDLE_vslot_58_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BINDING_HANDLE_vslot_60_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CCALL_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_CCALL_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CCALL_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_36_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_37_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    function_ptr(self, p0);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_38_HandleReply(void* self, std::int32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_39_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    function_ptr(self, p0);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_40_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0, p1);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_vslot_41_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_43_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self, p0);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_44_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_45_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_46_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_47_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_50_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    return function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_vslot_51_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_20_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_21_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0, p1);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_22_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self, p0);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_25_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    return function_ptr(self);
}

// Slot 26; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_vslot_26_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[26]));
    return function_ptr(self);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_27_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_29_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_30_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_31_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self, p0);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_34_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self, p0, p1);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_36_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self, p0, p1);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_37_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self, p0, p1);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_38_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_39_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_BINDING_HANDLE_vslot_40_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_vslot_42_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_44_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_45_Unbind(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_46_FreeEndpoint(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    function_ptr(self);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_BINDING_HANDLE_vslot_47_GetEndpoint(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_48_SetEndpoint(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_50_GetDefaultEffectiveOnly(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    return function_ptr(self);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_51_CopyBindingHandleWithFailurePath(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 52; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_52_RollbackBindingCopy(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[52]));
    function_ptr(self, p0);
}

// Slot 53; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_53_CommitBindingCopy(void* self, void* p0, void* p1) {
    using Fn = void (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[53]));
    function_ptr(self, p0, p1);
}

// Slot 54; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_54_CopyBindingHandleWithoutFailurePath(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[54]));
    function_ptr(self, p0);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_56_PrepareForRetry(void* self, std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    return function_ptr(self, p0, p1);
}

// Slot 57; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_57_AbortAssociation(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[57]));
    function_ptr(self, p0, p1);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_BINDING_HANDLE_vslot_58_IsFastBindingHandle(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_BINDING_HANDLE_vslot_60_AssociationReady(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CAUSAL_FLOW_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_CAUSAL_FLOW_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CAUSAL_FLOW_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CAUSAL_FLOW_vslot_5_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CAUSAL_FLOW_vslot_6_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OICF_POINTER_QUEUE_STATE_vslot_0_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void OICF_POINTER_QUEUE_STATE_vslot_1_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCAUSAL_FLOW_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCAUSAL_FLOW_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCAUSAL_FLOW_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void RPCP_INTERFACE_GROUP_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* RPCP_INTERFACE_GROUP_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void RPCP_INTERFACE_GROUP_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void SVR_BINDING_HANDLE_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void SVR_BINDING_HANDLE_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void SVR_BINDING_HANDLE_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void SVR_BINDING_HANDLE_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void SVR_BINDING_HANDLE_vslot_20_BindingFree(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_21_PrepareBindingHandle(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0, p1);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_22_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    return function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_23_ResolveBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self, p0);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_25_BindingReset(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    return function_ptr(self);
}

// Slot 26; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_vslot_26_InquireAuthInformation(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[26]));
    return function_ptr(self);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_27_SetAuthInformation(void* self, void* p0, std::uint32_t p1, std::uint32_t p2, void* p3, void* p4, std::uint32_t p5, void* p6, std::uint32_t p7, std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11, void* p12, void* p13, std::int32_t p14, std::int32_t p15, void* p16) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, std::uint32_t, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*, std::int32_t, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(void* self, std::uint32_t p0) {
    using Fn = std::uint32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_29_SetTransportAuthentication(void* self, std::uint32_t p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_30_ConstructSPN(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_31_InquireTransportType(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self, p0);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_34_InqTransportOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self, p0, p1);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_36_InqPrivateOption(void* self, std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self, p0, p1);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_37_Bind(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self, p0, p1);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void SVR_BINDING_HANDLE_vslot_38_Unbind(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_39_MarshalBindingHandleAndInterfaceForNDF(void* self, void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t SVR_BINDING_HANDLE_vslot_40_GetProtSeq(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_vslot_41_GetNetworkAddress(void* self) {
    using Fn = const void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    return function_ptr(self);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* SVR_BINDING_HANDLE_vslot_42_GetEndpointUnsafe(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline const void* SVR_BINDING_HANDLE_vslot_43_GetBindingOptions(void* self) {
    using Fn = const void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t SVR_BINDING_HANDLE_vslot_44_IsServerLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CAUSAL_FLOW_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CAUSAL_FLOW_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CAUSAL_FLOW_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CAUSAL_FLOW_vslot_5_SetFlowOutOfSync(void* self, std::uint32_t p0) {
    using Fn = void (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CAUSAL_FLOW_vslot_6_SendNextCalls(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NMP_ADDRESS_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_ADDRESS_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_vslot_5_ServerSetupAddress(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, std::uint32_t p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_6_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    function_ptr(self);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_7_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    function_ptr(self);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_8_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_vslot_9_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_10_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    function_ptr(self);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_vslot_11_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0, p1);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_12_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_vslot_13_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_14_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    function_ptr(self);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_15_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_16_CleanupIdleSContexts(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_ADDRESS_vslot_17_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_18_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    function_ptr(self);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_19_CheckCompletionListUsage(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_vslot_20_PrepareDeactivateAddress(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    return function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_21_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    function_ptr(self);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_ADDRESS_vslot_22_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_ADDRESS_vslot_23_TransSecondarySize(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_ADDRESS_vslot_24_TransSecondary(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_11_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_AVRF_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_AVRF_vslot_34_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_AVRF_vslot_37_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_38_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_39_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_41_ImpersonateClient(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    return function_ptr(self, p0);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_43_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_44_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_45_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_46_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_47_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self, p0);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_48_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 49; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_49_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[49]));
    return function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_50_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_51_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 53; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_53_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[53]));
    return function_ptr(self, p0, p1);
}

// Slot 55; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_55_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[55]));
    return function_ptr(self, p0, p1);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_56_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    function_ptr(self, p0);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_58_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_AVRF_vslot_60_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self, p0);
}

// Slot 61; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_AVRF_vslot_61_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[61]));
    return function_ptr(self);
}

// Slot 62; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_AVRF_vslot_62_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[62]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_S_IN_PIPE_vslot_0_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0, p1, p2, p3);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_S_IN_PIPE_vslot_1_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SASSOCIATION_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SASSOCIATION_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SASSOCIATION_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SASSOCIATION_AVRF_vslot_5_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_ADDRESS_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_6_ServerStopAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    function_ptr(self);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_7_PnpNotify(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    function_ptr(self);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_8_EncourageCallCleanup(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_vslot_9_CompleteListen(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_10_CompleteListenAbort(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    function_ptr(self);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_vslot_11_ServerStartingToListen(void* self, std::uint32_t p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0, p1);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_12_ServerStoppedListening(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_vslot_13_InqNumberOfActiveCalls(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_14_WaitForCalls(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    function_ptr(self);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_15_DestroyContextHandlesForInterface(void* self, void* p0, std::int32_t p1) {
    using Fn = void (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0, p1);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_ADDRESS_AVRF_vslot_17_GetNetworkAddressVector(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_18_CleanupSparsePipes(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_21_CommitDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    function_ptr(self);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_ADDRESS_AVRF_vslot_22_RevertDeactivateAddress(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_ADDRESS_AVRF_vslot_23_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_CCALL_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_CCALL_AVRF_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_CCALL_AVRF_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_CCALL_AVRF_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCONNECTION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCONNECTION_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCONNECTION_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCONNECTION_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_vslot_5_TransSend(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_vslot_6_TransAsyncSend(void* self, void* p0, std::uint32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCONNECTION_vslot_7_TransAsyncReceive(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCONNECTION_vslot_8_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCONNECTION_vslot_9_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCALL_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_11_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_15_FreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_SCALL_AVRF_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t OSF_SCALL_AVRF_vslot_34_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t OSF_SCALL_AVRF_vslot_37_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_38_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self, p0);
}

// Slot 42; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_42_RevertToSelf(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[42]));
    return function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_43_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_44_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_45_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_46_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_47_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self, p0);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_48_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_50_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_51_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 54; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_54_ReleaseCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[54]));
    function_ptr(self, p0);
}

// Slot 55; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_55_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[55]));
    return function_ptr(self, p0, p1);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_56_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    function_ptr(self, p0);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t OSF_SCALL_AVRF_vslot_58_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_60_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self, p0);
}

// Slot 61; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* OSF_SCALL_AVRF_vslot_61_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[61]));
    return function_ptr(self);
}

// Slot 62; identity_ambiguous=false; ABI-equivalent=true.
inline void OSF_SCALL_AVRF_vslot_62_TransFreeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[62]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_S_OUT_SENT_PIPE_BUFFER_INFO_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_S_OUT_SENT_PIPE_BUFFER_INFO_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_S_OUT_SENT_PIPE_BUFFER_INFO_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CASSOCIATION_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CASSOCIATION_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CASSOCIATION_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BIND_CCALL_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_BIND_CCALL_AVRF_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_36_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_37_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_39_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    function_ptr(self, p0);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_40_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0, p1);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_BIND_CCALL_AVRF_vslot_41_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_43_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self, p0);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_44_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_45_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_46_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_47_PrepareCallForCaching(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self);
}

// Slot 49; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_49_Bind(void* self, std::int32_t p0, std::uint32_t p1, std::int32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[49]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_50_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    return function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_BIND_CCALL_AVRF_vslot_51_CopyLargeDataIfNecessary(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* NONOICF_POINTER_QUEUE_STATE_vslot_0_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void NONOICF_POINTER_QUEUE_STATE_vslot_1_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NMP_CONNECTION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void NMP_CONNECTION_vslot_1_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void NMP_CONNECTION_vslot_2_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_vslot_3_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_vslot_4_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_vslot_5_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_vslot_6_Abort(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t NMP_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* NDR_MINICOMPUTE_QUEUE_vslot_0_Allocate(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_MINICOMPUTE_QUEUE_vslot_1_Free(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PFNFREE_POINTER_QUEUE_ELEMENT_vslot_1_Print(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_FREE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_SAN_CONNECTION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_SAN_CONNECTION_vslot_1_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_SAN_CONNECTION_vslot_2_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_vslot_3_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_vslot_4_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_vslot_5_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void CO_ADDRESS_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_BROKEN_FLOW_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_3_FreeObject(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_9_AsyncReceive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    return function_ptr(self, p0, p1);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_10_SetAsyncHandle(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    return function_ptr(self, p0);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_11_AbortAsyncCall(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    return function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_12_GetCallStatus(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_BROKEN_FLOW_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t LRPC_SCALL_BROKEN_FLOW_vslot_34_InquireProcNum(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_SCALL_BROKEN_FLOW_vslot_37_GetAssociationID(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    return function_ptr(self);
}

// Slot 38; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_38_InquireObjectUuid(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[38]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_39_InquireAuthClient(void* self, void* p0, void* p1, void* p2, void* p3, void* p4, std::uint32_t p5) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    return function_ptr(self, p0, p1, p2, p3, p4, p5);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_43_ImpersonateClientContainer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_44_RevertContainerImpersonation(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_45_GetAssociationContextCollection(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self, p0);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_46_ToStringBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 47; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_47_IsClientLocal(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[47]));
    return function_ptr(self, p0);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_48_IsClientDisconnected(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    function_ptr(self, p0);
}

// Slot 49; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_49_ConvertToServerBinding(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[49]));
    return function_ptr(self, p0);
}

// Slot 50; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_50_InqTransportType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[50]));
    function_ptr(self, p0);
}

// Slot 51; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_51_InqClientTransportIdentity(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[51]));
    return function_ptr(self, p0);
}

// Slot 53; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_53_FindOrCreateCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[53]));
    return function_ptr(self, p0, p1);
}

// Slot 55; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_55_FindOrCreateAuditCacheEntry(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[55]));
    return function_ptr(self, p0, p1);
}

// Slot 56; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_56_ReleaseAuditCacheEntry(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[56]));
    function_ptr(self, p0);
}

// Slot 58; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_58_TurnOnOffKeepAlives(void* self, std::int32_t p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[58]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 60; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALL_BROKEN_FLOW_vslot_60_PerformDelayedDispatch(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[60]));
    function_ptr(self, p0);
}

// Slot 61; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_SCALL_BROKEN_FLOW_vslot_61_GetTransportSecurityDescriptor(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[61]));
    return function_ptr(self);
}

// Slot 62; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALL_BROKEN_FLOW_vslot_62_GetRpcpStrictAlpcToRpcStatus(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[62]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_S_OUT_PIPE_vslot_0_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_S_OUT_PIPE_vslot_1_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_S_OUT_PIPE_vslot_2_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_S_OUT_PIPE_vslot_3_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self, p0);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_S_OUT_PIPE_vslot_5_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_PIPE_CHUNK_SEND_CONTEXT_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_CCALL_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_FAST_CCALL_AVRF_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_FAST_CCALL_AVRF_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 36; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_36_IsCallbackDataPresent(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[36]));
    return function_ptr(self);
}

// Slot 37; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_37_AbortCall(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[37]));
    function_ptr(self, p0);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_39_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    function_ptr(self, p0);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_40_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0, p1);
}

// Slot 41; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_FAST_CCALL_AVRF_vslot_41_UnregisterCallForCancels(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[41]));
    function_ptr(self);
}

// Slot 43; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_43_HandleSendReceiveFailure(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[43]));
    return function_ptr(self, p0);
}

// Slot 44; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_44_HandleReinitSecurityAttributes(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[44]));
    return function_ptr(self, p0);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_45_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_46_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 48; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_FAST_CCALL_AVRF_vslot_48_CallBound(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[48]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CCALL_AVRF_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_5_SendReceive(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_6_Send(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    return function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_7_Receive(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_8_AsyncSend(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_13_NegotiateTransferSyntax(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    return function_ptr(self, p0);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_14_GetBuffer(void* self, void* p0, void* p1) {
    using Fn = std::int32_t (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    return function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_16_FreePipeBuffer(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    function_ptr(self, p0);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_17_ReallocPipeBuffer(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self, p0, p1);
}

// Slot 18; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_18_BindingCopy(void* self, void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[18]));
    return function_ptr(self, p0, p1);
}

// Slot 19; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_19_IsSyncCall(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[19]));
    return function_ptr(self);
}

// Slot 20; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_20_ProcessEvent(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[20]));
    function_ptr(self);
}

// Slot 21; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_21_CancelAsyncCall(void* self, std::int32_t p0) {
    using Fn = std::int32_t (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[21]));
    return function_ptr(self, p0);
}

// Slot 22; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_22_ProcessResponse(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[22]));
    function_ptr(self, p0);
}

// Slot 23; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_23_Cancel(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[23]));
    return function_ptr(self, p0);
}

// Slot 24; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint32_t LRPC_CCALL_AVRF_vslot_24_TestCancel(void* self) {
    using Fn = std::uint32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[24]));
    return function_ptr(self);
}

// Slot 25; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_25_FreeAPCInfo(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[25]));
    function_ptr(self, p0);
}

// Slot 27; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_27_InqSecurityContext(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[27]));
    return function_ptr(self, p0);
}

// Slot 28; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[28]));
    return function_ptr(self, p0);
}

// Slot 29; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_29_SetSystemHandle(void* self, void* p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[29]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 30; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_30_GetSystemHandle(void* self, std::uint32_t p0, std::uint8_t p1, std::uint32_t p2, void* p3) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, std::uint8_t, std::uint32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[30]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 31; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_31_IsSystemHandleSet(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[31]));
    return function_ptr(self);
}

// Slot 32; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_32_CleanupSystemHandles(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[32]));
    return function_ptr(self, p0);
}

// Slot 33; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_33_GenerateCorrelationID(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[33]));
    function_ptr(self, p0);
}

// Slot 34; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_CCALL_AVRF_vslot_34_GetBindingHandle(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[34]));
    return function_ptr(self);
}

// Slot 35; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[35]));
    function_ptr(self);
}

// Slot 39; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALL_AVRF_vslot_39_HandleCancelMessage(void* self, std::int32_t p0) {
    using Fn = void (*)(void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[39]));
    function_ptr(self, p0);
}

// Slot 40; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_40_HandleAsyncSendFailure(void* self, std::int32_t p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, std::int32_t, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[40]));
    return function_ptr(self, p0, p1);
}

// Slot 45; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_45_GetPresentationContext(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[45]));
    return function_ptr(self);
}

// Slot 46; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALL_AVRF_vslot_46_HandleCallbackSequence(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[46]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_vslot_0_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_vslot_1_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_vslot_2_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALLBACK_vslot_3_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self, p0);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_SCALLBACK_vslot_4_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    function_ptr(self, p0);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_SCALLBACK_vslot_5_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_vslot_0_IsLargeBufferInGetBuffer(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_vslot_1_ReplyWithLargeData(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_vslot_2_ReplyWithSmallData(void* self, void* p0, void* p1, std::int32_t p2) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALLBACK_vslot_3_PreDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    function_ptr(self, p0);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_CCALLBACK_vslot_4_PostDispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    function_ptr(self, p0);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_CCALLBACK_vslot_5_DealWithLargeResponse(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_OUT_PIPE_vslot_0_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0, p1, p2, p3);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_C_OUT_PIPE_vslot_1_IsClientReceiver(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_IN_PIPE_vslot_0_KillPipe(void* self, std::int32_t p0, std::int32_t p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, std::int32_t, std::int32_t, void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_C_IN_PIPE_vslot_1_CanSendThisBuffer(void* self, std::uint32_t p0) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_IN_PIPE_vslot_2_PreinitRequestAlpcHeaders(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_C_IN_PIPE_vslot_3_HandlePipeAckBuffer(void* self, void* p0) {
    using Fn = std::int32_t (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self, p0);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t LRPC_C_IN_PIPE_vslot_5_IsClientSender(void* self) {
    using Fn = std::int32_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_OUT_SENT_PIPE_BUFFER_INFO_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* LRPC_C_OUT_SENT_PIPE_BUFFER_INFO_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void LRPC_C_OUT_SENT_PIPE_BUFFER_INFO_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NORMALIZATION_SID_IO_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=true; ABI-equivalent=true.
[[nodiscard]] inline void* NORMALIZATION_SID_IO_vslot_1_abi_equivalent(void* self, std::uint32_t p0) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self, p0);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void NORMALIZATION_SID_IO_vslot_2_ProcessSendComplete(void* self, std::int32_t p0, void* p1) {
    using Fn = void (*)(void*, std::int32_t, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_FREE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_CONVERT_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_vslot_0_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_vslot_1_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_vslot_2_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    return function_ptr(self);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER32_vslot_3_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline const void* NDR_PIPE_HELPER32_vslot_4_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    return function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* NDR_PIPE_HELPER32_vslot_5_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_6_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_7_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    function_ptr(self, p0, p1, p2);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_8_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    function_ptr(self, p0, p1, p2);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_9_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    function_ptr(self, p0, p1, p2);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_10_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    function_ptr(self, p0, p1);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_11_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_vslot_12_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self, p0, p1);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_13_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    function_ptr(self, p0, p1);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_14_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    function_ptr(self, p0);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER32_vslot_15_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_vslot_16_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    return function_ptr(self, p0, p1);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER32_vslot_17_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_SAN_CLIENT_CONNECTION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_SAN_CLIENT_CONNECTION_vslot_1_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_SAN_CLIENT_CONNECTION_vslot_2_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_vslot_3_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_vslot_4_Send(void* self, void* p0, const void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, const void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_vslot_5_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_SAN_CLIENT_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_CLIENT_CONNECTION_vslot_0_DoNothing(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_CLIENT_CONNECTION_vslot_1_PrepareConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    function_ptr(self);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
inline void WS_CLIENT_CONNECTION_vslot_2_CompleteConnectionRelocation(void* self) {
    using Fn = void (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    function_ptr(self);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_CLIENT_CONNECTION_vslot_3_Receive(void* self, void* p0, void* p1, std::uint32_t p2, void* p3, void* p4) {
    using Fn = std::int32_t (*)(void*, void*, void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self, p0, p1, p2, p3, p4);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_CLIENT_CONNECTION_vslot_5_ProcessRead(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::uint32_t, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self, p0, p1, p2);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_CLIENT_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(void* self, void* p0, std::int32_t p1, std::uint32_t p2, std::uint32_t p3) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t, std::uint32_t, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    return function_ptr(self, p0, p1, p2, p3);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::int32_t WS_CLIENT_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(void* self, void* p0, std::int32_t p1) {
    using Fn = std::int32_t (*)(void*, void*, std::int32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    return function_ptr(self, p0, p1);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_vslot_0_GetPipeDesc(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    return function_ptr(self);
}

// Slot 1; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_vslot_1_InitParamEnum(void* self) {
    using Fn = bool (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[1]));
    return function_ptr(self);
}

// Slot 2; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_vslot_2_GotoNextParam(void* self) {
    using Fn = bool (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[2]));
    return function_ptr(self);
}

// Slot 3; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline std::uint16_t NDR_PIPE_HELPER64_vslot_3_GetParamPipeFlags(void* self) {
    using Fn = std::uint16_t (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[3]));
    return function_ptr(self);
}

// Slot 4; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline const void* NDR_PIPE_HELPER64_vslot_4_GetParamTypeFormat(void* self) {
    using Fn = const void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[4]));
    return function_ptr(self);
}

// Slot 5; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline void* NDR_PIPE_HELPER64_vslot_5_GetParamArgument(void* self) {
    using Fn = void* (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[5]));
    return function_ptr(self);
}

// Slot 6; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_6_InitPipeStateWithType(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[6]));
    function_ptr(self, p0);
}

// Slot 7; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_7_MarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[7]));
    function_ptr(self, p0, p1, p2);
}

// Slot 8; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_8_UnmarshallType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[8]));
    function_ptr(self, p0, p1, p2);
}

// Slot 9; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_9_BufferSizeType(void* self, void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[9]));
    function_ptr(self, p0, p1, p2);
}

// Slot 10; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_10_ConvertType(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[10]));
    function_ptr(self, p0, p1);
}

// Slot 11; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_11_BufferSizeChunkCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[11]));
    function_ptr(self, p0);
}

// Slot 12; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_vslot_12_UnmarshallChunkCounter(void* self, void* p0, void* p1) {
    using Fn = bool (*)(void*, void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[12]));
    return function_ptr(self, p0, p1);
}

// Slot 13; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_13_MarshallChunkCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[13]));
    function_ptr(self, p0, p1);
}

// Slot 14; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_14_BufferSizeChunkTailCounter(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[14]));
    function_ptr(self, p0);
}

// Slot 15; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR_PIPE_HELPER64_vslot_15_MarshallChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[15]));
    function_ptr(self, p0, p1);
}

// Slot 16; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_vslot_16_VerifyChunkTailCounter(void* self, void* p0, std::uint32_t p1) {
    using Fn = bool (*)(void*, void*, std::uint32_t);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[16]));
    return function_ptr(self, p0, p1);
}

// Slot 17; identity_ambiguous=false; ABI-equivalent=true.
[[nodiscard]] inline bool NDR_PIPE_HELPER64_vslot_17_HasChunkTailCounter(void* self) {
    using Fn = bool (*)(void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[17]));
    return function_ptr(self);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

// Slot 0; identity_ambiguous=false; ABI-equivalent=true.
inline void NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(void* self, void* p0) {
    using Fn = void (*)(void*, void*);
    auto table = *reinterpret_cast<const void* const* const*>(self);
    auto function_ptr = reinterpret_cast<Fn>(const_cast<void*>(table[0]));
    function_ptr(self, p0);
}

} // namespace windissect_vcalls
