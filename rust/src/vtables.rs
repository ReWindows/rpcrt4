//! Evidence-labelled vftable metadata and raw slot access.
//! Slot calls remain the consumer's responsibility until a signature is unique.

use core::ffi::c_void;

#[derive(Clone, Copy, Debug)]
pub struct VTableInfo { pub name: &'static str, pub rva: u32, pub first_slot: usize, pub slot_count: usize, pub confidence: &'static str }

#[derive(Clone, Copy, Debug)]
pub struct VTableSlot { pub table_rva: u32, pub slot: u32, pub byte_offset: u32, pub target_rva: u32, pub target_id: Option<&'static str>, pub target_name: Option<&'static str>, pub ambiguous: bool, pub this_adjustment: Option<i32> }

pub static VTABLES: &[VTableInfo] = &[
    VTableInfo { name: "const OSF_CASSOCIATION::`vftable'", rva: 0xDD000, first_slot: 0, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const OSF_SCALL::`vftable'", rva: 0xDD030, first_slot: 6, slot_count: 63, confidence: "likely" },
    VTableInfo { name: "const OSF_CCALL::`vftable'", rva: 0xDD228, first_slot: 69, slot_count: 36, confidence: "likely" },
    VTableInfo { name: "const OSF_SCONNECTION::`vftable'", rva: 0xDD348, first_slot: 105, slot_count: 10, confidence: "likely" },
    VTableInfo { name: "const RPCP_INTERFACE_GROUP::`vftable'", rva: 0xDD398, first_slot: 115, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const NMP_CONNECTION::`vftable'", rva: 0xDD3C0, first_slot: 120, slot_count: 9, confidence: "likely" },
    VTableInfo { name: "const OSF_BINDING_HANDLE::`vftable'", rva: 0xDD408, first_slot: 129, slot_count: 46, confidence: "likely" },
    VTableInfo { name: "const LRPC_SASSOCIATION::`vftable'", rva: 0xDD578, first_slot: 175, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_CASSOCIATION::`vftable'", rva: 0xDD5A8, first_slot: 181, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALL::`vftable'", rva: 0xDD5D0, first_slot: 186, slot_count: 63, confidence: "likely" },
    VTableInfo { name: "const LRPC_CCALL::`vftable'", rva: 0xDD7C8, first_slot: 249, slot_count: 53, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_CCALL::`vftable'", rva: 0xDD980, first_slot: 302, slot_count: 50, confidence: "likely" },
    VTableInfo { name: "const REFERENCED_CLIENT_IO::`vftable'", rva: 0xDDB10, first_slot: 352, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const SVR_BINDING_HANDLE::`vftable'", rva: 0xDDC30, first_slot: 357, slot_count: 45, confidence: "likely" },
    VTableInfo { name: "const LRPC_CCALL_AVRF::`vftable'", rva: 0xDDEE0, first_slot: 402, slot_count: 52, confidence: "likely" },
    VTableInfo { name: "const LRPC_ADDRESS::`vftable'", rva: 0xDE080, first_slot: 454, slot_count: 24, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALL_AVRF::`vftable'", rva: 0xDE140, first_slot: 478, slot_count: 63, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_CCALL_AVRF::`vftable'", rva: 0xDE338, first_slot: 541, slot_count: 50, confidence: "likely" },
    VTableInfo { name: "const OSF_ADDRESS::`vftable'", rva: 0xDE4C8, first_slot: 591, slot_count: 69, confidence: "likely" },
    VTableInfo { name: "const NDR_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xDE790, first_slot: 660, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const OICF_POINTER_QUEUE_STATE::`vftable'", rva: 0xDE798, first_slot: 661, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const NDR_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xDE9B0, first_slot: 663, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_FREE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xDE9B8, first_slot: 664, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xDE9C0, first_slot: 665, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xDE9C8, first_slot: 666, slot_count: 54, confidence: "likely" },
    VTableInfo { name: "const NDR64_FREE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE1BD0, first_slot: 720, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const LRPC_CCALLBACK::`vftable'", rva: 0xE23E0, first_slot: 721, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALLBACK::`vftable'", rva: 0xE2410, first_slot: 727, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_BINDING_HANDLE::`vftable'", rva: 0xE2440, first_slot: 733, slot_count: 61, confidence: "likely" },
    VTableInfo { name: "const OSF_CCONNECTION::`vftable'", rva: 0xE2628, first_slot: 794, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_BIND_CCALL::`vftable'", rva: 0xE2650, first_slot: 799, slot_count: 52, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALL_BROKEN_FLOW::`vftable'", rva: 0xE2850, first_slot: 851, slot_count: 63, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCAUSAL_FLOW::`vftable'", rva: 0xE2A48, first_slot: 914, slot_count: 11, confidence: "likely" },
    VTableInfo { name: "const NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE3670, first_slot: 925, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE3678, first_slot: 926, slot_count: 114, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE3AA0, first_slot: 1040, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_MINICOMPUTE_QUEUE::`vftable'", rva: 0xE3AA8, first_slot: 1041, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const CO_ADDRESS::`vftable'", rva: 0xE3CC0, first_slot: 1043, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE3CC8, first_slot: 1044, slot_count: 4, confidence: "likely" },
    VTableInfo { name: "const NDR_PFNFREE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE46F0, first_slot: 1048, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_BINDING_HANDLE::`vftable'", rva: 0xE4700, first_slot: 1050, slot_count: 61, confidence: "likely" },
    VTableInfo { name: "const WS_CLIENT_CONNECTION::`vftable'", rva: 0xE48E8, first_slot: 1111, slot_count: 9, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_CAUSAL_FLOW::`vftable'", rva: 0xE4930, first_slot: 1120, slot_count: 7, confidence: "likely" },
    VTableInfo { name: "const OSF_ASSOCIATION::`vftable'", rva: 0xE4998, first_slot: 1127, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_CAUSAL_FLOW::`vftable'", rva: 0xE49C0, first_slot: 1132, slot_count: 7, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE4C10, first_slot: 1139, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NONOICF_POINTER_QUEUE_STATE::`vftable'", rva: 0xE4C18, first_slot: 1140, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const NORMALIZATION_SID_IO::`vftable'", rva: 0xE4CB0, first_slot: 1142, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const NDR_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE4CD8, first_slot: 1147, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const LRPC_S_OUT_PIPE::`vftable'", rva: 0xE4CE0, first_slot: 1148, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_S_IN_PIPE::`vftable'", rva: 0xE4D40, first_slot: 1154, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const LRPC_SASSOCIATION_AVRF::`vftable'", rva: 0xE4D50, first_slot: 1156, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_ADDRESS_AVRF::`vftable'", rva: 0xE4D80, first_slot: 1162, slot_count: 24, confidence: "likely" },
    VTableInfo { name: "const OSF_CCALL_AVRF::`vftable'", rva: 0xE4E40, first_slot: 1186, slot_count: 36, confidence: "likely" },
    VTableInfo { name: "const OSF_SCALL_AVRF::`vftable'", rva: 0xE4F60, first_slot: 1222, slot_count: 63, confidence: "likely" },
    VTableInfo { name: "const LRPC_S_OUT_SENT_PIPE_BUFFER_INFO::`vftable'", rva: 0xE5180, first_slot: 1285, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_IN_SENT_PIPE_BUFFER_INFO::`vftable'", rva: 0xE51A8, first_slot: 1290, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_CASSOCIATION_AVRF::`vftable'", rva: 0xE51D0, first_slot: 1295, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_OUT_PIPE::`vftable'", rva: 0xE51F8, first_slot: 1300, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_IN_PIPE::`vftable'", rva: 0xE5208, first_slot: 1302, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_OUT_SENT_PIPE_BUFFER_INFO::`vftable'", rva: 0xE5238, first_slot: 1308, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_BIND_CCALL_AVRF::`vftable'", rva: 0xE5260, first_slot: 1313, slot_count: 55, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE5418, first_slot: 1368, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE5420, first_slot: 1369, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_CONVERT_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE5428, first_slot: 1370, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_PIPE_HELPER32::`vftable'", rva: 0xE5430, first_slot: 1371, slot_count: 18, confidence: "likely" },
    VTableInfo { name: "const WS_SAN_CLIENT_CONNECTION::`vftable'", rva: 0xE54C0, first_slot: 1389, slot_count: 9, confidence: "likely" },
    VTableInfo { name: "const WS_SAN_CONNECTION::`vftable'", rva: 0xE5508, first_slot: 1398, slot_count: 15, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE5590, first_slot: 1413, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE5598, first_slot: 1414, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_PIPE_HELPER64::`vftable'", rva: 0xE55A0, first_slot: 1415, slot_count: 18, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE6630, first_slot: 1433, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE6638, first_slot: 1434, slot_count: 1, confidence: "likely" },
];

pub static VTABLE_SLOTS: &[VTableSlot] = &[
    VTableSlot { table_rva: 0xDD000, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD000, slot: 1, byte_offset: 8, target_rva: 0x6740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD000, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD000, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD000, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD000, slot: 5, byte_offset: 40, target_rva: 0xB2F10, target_id: Some("?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CASSOCIATION::ToStringBinding(unsigned short * *, class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 1, byte_offset: 8, target_rva: 0x7A80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 2, byte_offset: 16, target_rva: 0x784F0, target_id: Some("?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 3, byte_offset: 24, target_rva: 0x99CB0, target_id: Some("?FreeObject@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 4, byte_offset: 32, target_rva: 0x1DD10, target_id: Some("?RemoveReference@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 5, byte_offset: 40, target_rva: 0xB7110, target_id: Some("?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 6, byte_offset: 48, target_rva: 0x78F30, target_id: Some("?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 7, byte_offset: 56, target_rva: 0xB6F70, target_id: Some("?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 8, byte_offset: 64, target_rva: 0xB3E70, target_id: Some("?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 9, byte_offset: 72, target_rva: 0xB3D10, target_id: Some("?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 10, byte_offset: 80, target_rva: 0xB7650, target_id: Some("?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 11, byte_offset: 88, target_rva: 0xB3BB0, target_id: Some("?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 12, byte_offset: 96, target_rva: 0xB1C00, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 13, byte_offset: 104, target_rva: 0x9EF80, target_id: Some("?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 14, byte_offset: 112, target_rva: 0x78E70, target_id: Some("?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 15, byte_offset: 120, target_rva: 0x98FE0, target_id: Some("?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 16, byte_offset: 128, target_rva: 0xB5FA0, target_id: Some("?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 17, byte_offset: 136, target_rva: 0xB6EB0, target_id: Some("?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 19, byte_offset: 152, target_rva: 0x907F0, target_id: Some("?IsSyncCall@OSF_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl OSF_SCALL::IsSyncCall(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 21, byte_offset: 168, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 23, byte_offset: 184, target_rva: 0xB4840, target_id: Some("?Cancel@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 24, byte_offset: 192, target_rva: 0xB76F0, target_id: Some("?TestCancel@OSF_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl OSF_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 26, byte_offset: 208, target_rva: 0xB9790, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 27, byte_offset: 216, target_rva: 0xB6A40, target_id: Some("?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 28, byte_offset: 224, target_rva: 0xB6A60, target_id: Some("?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 29, byte_offset: 232, target_rva: 0xB2E70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 30, byte_offset: 240, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 31, byte_offset: 248, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 32, byte_offset: 256, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 33, byte_offset: 264, target_rva: 0xB1670, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 34, byte_offset: 272, target_rva: 0xA5E20, target_id: Some("?InquireProcNum@OSF_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 35, byte_offset: 280, target_rva: 0x8E5A0, target_id: Some("?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InquireIfUuid(struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 36, byte_offset: 288, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 37, byte_offset: 296, target_rva: 0xB6420, target_id: Some("?GetAssociationID@OSF_SCALL@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl OSF_SCALL::GetAssociationID(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 38, byte_offset: 304, target_rva: 0xB6BA0, target_id: Some("?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 39, byte_offset: 312, target_rva: 0xB6AB0, target_id: Some("?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 40, byte_offset: 320, target_rva: 0x13E80, target_id: Some("?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 41, byte_offset: 328, target_rva: 0x5EF0, target_id: Some("?ImpersonateClient@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 42, byte_offset: 336, target_rva: 0x78E00, target_id: Some("?RevertToSelf@OSF_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 43, byte_offset: 344, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 44, byte_offset: 352, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 45, byte_offset: 360, target_rva: 0xA29F0, target_id: Some("?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 46, byte_offset: 368, target_rva: 0xB7700, target_id: Some("?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 47, byte_offset: 376, target_rva: 0x9E600, target_id: Some("?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 48, byte_offset: 384, target_rva: 0x9BC90, target_id: Some("?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 49, byte_offset: 392, target_rva: 0x3D490, target_id: Some("?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 50, byte_offset: 400, target_rva: 0xB6A80, target_id: Some("?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 51, byte_offset: 408, target_rva: 0xB6A00, target_id: Some("?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 52, byte_offset: 416, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 53, byte_offset: 424, target_rva: 0x14B60, target_id: Some("?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 54, byte_offset: 432, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 55, byte_offset: 440, target_rva: 0xB5EE0, target_id: Some("?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 56, byte_offset: 448, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 57, byte_offset: 456, target_rva: 0xA47D0, target_id: Some("?GetAuthorizationContext@OSF_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 58, byte_offset: 464, target_rva: 0xB7790, target_id: Some("?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 59, byte_offset: 472, target_rva: 0xB76D0, target_id: Some("?SetTransportOption@OSF_SCALL@@UEAAXK_K@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 60, byte_offset: 480, target_rva: 0xB6C00, target_id: Some("?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 61, byte_offset: 488, target_rva: 0x9B6A0, target_id: Some("?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD030, slot: 62, byte_offset: 496, target_rva: 0x9CCD0, target_id: Some("?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::TransFreeBuffer(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 1, byte_offset: 8, target_rva: 0x7970, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 2, byte_offset: 16, target_rva: 0x4680, target_id: Some("?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 3, byte_offset: 24, target_rva: 0xA3EC0, target_id: Some("?FreeObject@OSF_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 5, byte_offset: 40, target_rva: 0x9BC20, target_id: Some("?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 6, byte_offset: 48, target_rva: 0xA2E20, target_id: Some("?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 7, byte_offset: 56, target_rva: 0xB2790, target_id: Some("?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 8, byte_offset: 64, target_rva: 0xA3B20, target_id: Some("?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 9, byte_offset: 72, target_rva: 0x9B850, target_id: Some("?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 10, byte_offset: 80, target_rva: 0x8E040, target_id: Some("?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 12, byte_offset: 96, target_rva: 0xB1C00, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 13, byte_offset: 104, target_rva: 0xB2450, target_id: Some("?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 14, byte_offset: 112, target_rva: 0xC640, target_id: Some("?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 15, byte_offset: 120, target_rva: 0x6C20, target_id: Some("?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 16, byte_offset: 128, target_rva: 0xB1640, target_id: Some("?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 17, byte_offset: 136, target_rva: 0xB26A0, target_id: Some("?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 21, byte_offset: 168, target_rva: 0xB0990, target_id: Some("?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 23, byte_offset: 184, target_rva: 0xB0970, target_id: Some("?Cancel@OSF_CCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 26, byte_offset: 208, target_rva: 0x5A70, target_id: Some("?IssueNotification@OSF_CCALL@@EEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("private: virtual int __cdecl OSF_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 27, byte_offset: 216, target_rva: 0xB1C10, target_id: Some("?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 28, byte_offset: 224, target_rva: 0xB1C30, target_id: Some("?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 29, byte_offset: 232, target_rva: 0xB2E70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 30, byte_offset: 240, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 31, byte_offset: 248, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 32, byte_offset: 256, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 33, byte_offset: 264, target_rva: 0xB1670, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 34, byte_offset: 272, target_rva: 0xA29A0, target_id: Some("?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD228, slot: 35, byte_offset: 280, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 1, byte_offset: 8, target_rva: 0x7AE0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 3, byte_offset: 24, target_rva: 0x95D60, target_id: Some("?FreeObject@OSF_SCONNECTION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCONNECTION::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 5, byte_offset: 40, target_rva: 0x95130, target_id: Some("?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z"), target_name: Some("public: virtual long __cdecl OSF_SCONNECTION::TransSend(void *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 6, byte_offset: 48, target_rva: 0x9AB20, target_id: Some("?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z"), target_name: Some("public: virtual long __cdecl OSF_SCONNECTION::TransAsyncSend(void *, unsigned int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 7, byte_offset: 56, target_rva: 0x6140, target_id: Some("?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_SCONNECTION::TransAsyncReceive(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 8, byte_offset: 64, target_rva: 0x9CCD0, target_id: Some("?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl OSF_SCONNECTION::TransFreeBuffer(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD348, slot: 9, byte_offset: 72, target_rva: 0xB6AA0, target_id: Some("?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl OSF_SCONNECTION::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD398, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD398, slot: 1, byte_offset: 8, target_rva: 0x98760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD398, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD398, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD398, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 1, byte_offset: 8, target_rva: 0xCF470, target_id: Some("?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl NMP_CONNECTION::PrepareConnectionRelocation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 2, byte_offset: 16, target_rva: 0xCF0A0, target_id: Some("?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl NMP_CONNECTION::CompleteConnectionRelocation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 3, byte_offset: 24, target_rva: 0x989E0, target_id: Some("?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("public: virtual long __cdecl NMP_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 4, byte_offset: 32, target_rva: 0x9BBF0, target_id: Some("?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("public: virtual long __cdecl NMP_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 5, byte_offset: 40, target_rva: 0xA8140, target_id: Some("?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z"), target_name: Some("public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 6, byte_offset: 48, target_rva: 0xA0210, target_id: Some("?Abort@NMP_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl NMP_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 7, byte_offset: 56, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD3C0, slot: 8, byte_offset: 64, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 1, byte_offset: 8, target_rva: 0x1D7C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 5, byte_offset: 40, target_rva: 0xB1690, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 6, byte_offset: 48, target_rva: 0xB1690, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 7, byte_offset: 56, target_rva: 0xB1690, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 8, byte_offset: 64, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 9, byte_offset: 72, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 10, byte_offset: 80, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 12, byte_offset: 96, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 13, byte_offset: 104, target_rva: 0x6FF50, target_id: Some("?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 14, byte_offset: 112, target_rva: 0xB1690, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 16, byte_offset: 128, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 17, byte_offset: 136, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 18, byte_offset: 144, target_rva: 0x8E9D0, target_id: Some("?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 20, byte_offset: 160, target_rva: 0x95410, target_id: Some("?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 21, byte_offset: 168, target_rva: 0x72370, target_id: Some("?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::PrepareBindingHandle(class TRANS_INFO *, class DCE_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 22, byte_offset: 176, target_rva: 0x3D430, target_id: Some("?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 23, byte_offset: 184, target_rva: 0x6DD50, target_id: Some("?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 24, byte_offset: 192, target_rva: 0xA52E0, target_id: Some("?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 25, byte_offset: 200, target_rva: 0xB07B0, target_id: Some("?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 26, byte_offset: 208, target_rva: 0x97BC0, target_id: Some("?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 27, byte_offset: 216, target_rva: 0x7B110, target_id: Some("?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 28, byte_offset: 224, target_rva: 0xA12A0, target_id: Some("?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl OSF_BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 29, byte_offset: 232, target_rva: 0xAA540, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 30, byte_offset: 240, target_rva: 0xB0CB0, target_id: Some("?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::ConstructSPN(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 31, byte_offset: 248, target_rva: 0x967A0, target_id: Some("?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 32, byte_offset: 256, target_rva: 0x6E840, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 33, byte_offset: 264, target_rva: 0x9F8E0, target_id: Some("?SetTransportOption@OSF_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 34, byte_offset: 272, target_rva: 0x88AC0, target_id: Some("?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 35, byte_offset: 280, target_rva: 0xB2D20, target_id: Some("?SetPrivateOption@OSF_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::SetPrivateOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 36, byte_offset: 288, target_rva: 0xBC5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 37, byte_offset: 296, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 38, byte_offset: 304, target_rva: 0x1D110, target_id: Some("?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_BINDING_HANDLE::Unbind(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 39, byte_offset: 312, target_rva: 0xB1F30, target_id: Some("?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::MarshalBindingHandleAndInterfaceForNDF(struct _RPC_CLIENT_INTERFACE *, void * *, unsigned long *, void * *, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 40, byte_offset: 320, target_rva: 0xA9850, target_id: Some("?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl OSF_BINDING_HANDLE::GetProtSeq(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 41, byte_offset: 328, target_rva: 0x98060, target_id: Some("?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ"), target_name: Some("public: virtual unsigned short * const __cdecl OSF_BINDING_HANDLE::GetNetworkAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 42, byte_offset: 336, target_rva: 0x98000, target_id: Some("?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ"), target_name: Some("public: virtual unsigned short * __cdecl OSF_BINDING_HANDLE::GetEndpointUnsafe(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 43, byte_offset: 344, target_rva: 0x98030, target_id: Some("?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ"), target_name: Some("public: virtual unsigned short * const __cdecl OSF_BINDING_HANDLE::GetBindingOptions(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 44, byte_offset: 352, target_rva: 0xB1E70, target_id: Some("?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::IsServerLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD408, slot: 45, byte_offset: 360, target_rva: 0xB0380, target_id: Some("?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_BINDING_HANDLE::AddReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD578, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD578, slot: 1, byte_offset: 8, target_rva: 0x1BA20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD578, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD578, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD578, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD578, slot: 5, byte_offset: 40, target_rva: 0xA0B50, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SASSOCIATION::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5A8, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5A8, slot: 1, byte_offset: 8, target_rva: 0x1C400, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5A8, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5A8, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5A8, slot: 4, byte_offset: 32, target_rva: 0x2AED0, target_id: Some("?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CASSOCIATION::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 1, byte_offset: 8, target_rva: 0x1E860, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 3, byte_offset: 24, target_rva: 0x27AA0, target_id: Some("?FreeObject@LRPC_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 5, byte_offset: 40, target_rva: 0x6B980, target_id: Some("?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 6, byte_offset: 48, target_rva: 0xADBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 7, byte_offset: 56, target_rva: 0xADBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 8, byte_offset: 64, target_rva: 0x37F30, target_id: Some("?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 9, byte_offset: 72, target_rva: 0xACCA0, target_id: Some("?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 10, byte_offset: 80, target_rva: 0x27F40, target_id: Some("?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 11, byte_offset: 88, target_rva: 0x757B0, target_id: Some("?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 12, byte_offset: 96, target_rva: 0x98A10, target_id: Some("?GetCallStatus@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 13, byte_offset: 104, target_rva: 0x9EF80, target_id: Some("?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 14, byte_offset: 112, target_rva: 0x6AA20, target_id: Some("?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 16, byte_offset: 128, target_rva: 0xAD190, target_id: Some("?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 17, byte_offset: 136, target_rva: 0xAD9F0, target_id: Some("?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 19, byte_offset: 152, target_rva: 0x907F0, target_id: Some("?IsSyncCall@LRPC_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::IsSyncCall(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 21, byte_offset: 168, target_rva: 0x98A10, target_id: Some("?GetCallStatus@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: Some("?GetCallStatus@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 24, byte_offset: 192, target_rva: 0x96240, target_id: Some("?TestCancel@LRPC_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 26, byte_offset: 208, target_rva: 0xB9790, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 29, byte_offset: 232, target_rva: 0x98580, target_id: Some("?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 30, byte_offset: 240, target_rva: 0x98B90, target_id: Some("?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 31, byte_offset: 248, target_rva: 0x8CD00, target_id: Some("?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 32, byte_offset: 256, target_rva: 0x8FA90, target_id: Some("?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 33, byte_offset: 264, target_rva: 0x91920, target_id: Some("?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 34, byte_offset: 272, target_rva: 0x97CB0, target_id: Some("?InquireProcNum@LRPC_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 35, byte_offset: 280, target_rva: 0x8E5A0, target_id: Some("?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InquireIfUuid(struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 36, byte_offset: 288, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 37, byte_offset: 296, target_rva: 0x98230, target_id: Some("?GetAssociationID@LRPC_SCALL@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_SCALL::GetAssociationID(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 38, byte_offset: 304, target_rva: 0x88D30, target_id: Some("?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 39, byte_offset: 312, target_rva: 0x8A460, target_id: Some("?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 40, byte_offset: 320, target_rva: 0x81C00, target_id: Some("?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 41, byte_offset: 328, target_rva: 0x28650, target_id: Some("?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 42, byte_offset: 336, target_rva: 0x34850, target_id: Some("?RevertToSelf@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 43, byte_offset: 344, target_rva: 0xAD630, target_id: Some("?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 44, byte_offset: 352, target_rva: 0xADE30, target_id: Some("?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 45, byte_offset: 360, target_rva: 0x85650, target_id: Some("?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 46, byte_offset: 368, target_rva: 0x3D610, target_id: Some("?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 47, byte_offset: 376, target_rva: 0x967A0, target_id: Some("?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::IsClientLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 48, byte_offset: 384, target_rva: 0xAD860, target_id: Some("?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 49, byte_offset: 392, target_rva: 0x9DCD0, target_id: Some("?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 50, byte_offset: 400, target_rva: 0x8E5C0, target_id: Some("?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 51, byte_offset: 408, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 52, byte_offset: 416, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 53, byte_offset: 424, target_rva: 0x1E300, target_id: Some("?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 54, byte_offset: 432, target_rva: 0x1E0C0, target_id: Some("?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 55, byte_offset: 440, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 56, byte_offset: 448, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 57, byte_offset: 456, target_rva: 0x28260, target_id: Some("?GetAuthorizationContext@LRPC_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 58, byte_offset: 464, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 59, byte_offset: 472, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 60, byte_offset: 480, target_rva: 0xAD950, target_id: Some("?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 61, byte_offset: 488, target_rva: 0x93E00, target_id: Some("?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD5D0, slot: 62, byte_offset: 496, target_rva: 0xA0B50, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SCALL::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 1, byte_offset: 8, target_rva: 0x2A7E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 3, byte_offset: 24, target_rva: 0x6AD80, target_id: Some("?FreeObject@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 5, byte_offset: 40, target_rva: 0x20570, target_id: Some("?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 6, byte_offset: 48, target_rva: 0xBFFB0, target_id: Some("?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 7, byte_offset: 56, target_rva: 0xBFE20, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 8, byte_offset: 64, target_rva: 0x22790, target_id: Some("?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 9, byte_offset: 72, target_rva: 0x39070, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 10, byte_offset: 80, target_rva: 0x15D30, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 12, byte_offset: 96, target_rva: 0x91BD0, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 13, byte_offset: 104, target_rva: 0xBFB20, target_id: Some("?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 14, byte_offset: 112, target_rva: 0x6A570, target_id: Some("?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 15, byte_offset: 120, target_rva: 0x20850, target_id: Some("?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 16, byte_offset: 128, target_rva: 0xBF410, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 17, byte_offset: 136, target_rva: 0xBFC10, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 21, byte_offset: 168, target_rva: 0x42940, target_id: Some("?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 26, byte_offset: 208, target_rva: 0x16010, target_id: Some("?IssueNotification@LRPC_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 29, byte_offset: 232, target_rva: 0x989B0, target_id: Some("?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 30, byte_offset: 240, target_rva: 0x98600, target_id: Some("?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 31, byte_offset: 248, target_rva: 0x8D8D0, target_id: Some("?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 32, byte_offset: 256, target_rva: 0x8FEF0, target_id: Some("?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 33, byte_offset: 264, target_rva: 0x90810, target_id: Some("?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 34, byte_offset: 272, target_rva: 0x91BB0, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 35, byte_offset: 280, target_rva: 0x93E20, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 36, byte_offset: 288, target_rva: 0x85800, target_id: Some("?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 37, byte_offset: 296, target_rva: 0x15250, target_id: Some("?AbortCall@LRPC_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 38, byte_offset: 304, target_rva: 0x22160, target_id: Some("?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 39, byte_offset: 312, target_rva: 0xA2E40, target_id: Some("?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 40, byte_offset: 320, target_rva: 0xA2410, target_id: Some("?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 41, byte_offset: 328, target_rva: 0x21DA0, target_id: Some("?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::UnregisterCallForCancels(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 42, byte_offset: 336, target_rva: 0x99FF0, target_id: Some("?ActualCancelCall@LRPC_CCALL@@MEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("protected: virtual void __cdecl LRPC_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 43, byte_offset: 344, target_rva: 0x9A8C0, target_id: Some("?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 44, byte_offset: 352, target_rva: 0x979A0, target_id: Some("?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleReinitSecurityAttributes(class RPCP_ALPC_SECURITY_ATTR *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 45, byte_offset: 360, target_rva: 0x8E420, target_id: Some("?GetPresentationContext@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 46, byte_offset: 368, target_rva: 0x6B5B0, target_id: Some("?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleCallbackSequence(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 47, byte_offset: 376, target_rva: 0x7FCE0, target_id: Some("?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 48, byte_offset: 384, target_rva: 0x7FC40, target_id: Some("?NotifyPreStateChange@LRPC_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 49, byte_offset: 392, target_rva: 0x2D590, target_id: Some("?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 50, byte_offset: 400, target_rva: 0x96F00, target_id: Some("?CallBound@LRPC_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 51, byte_offset: 408, target_rva: 0x92060, target_id: Some("?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD7C8, slot: 52, byte_offset: 416, target_rva: 0x9DF10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 1, byte_offset: 8, target_rva: 0x7FBC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 3, byte_offset: 24, target_rva: 0x6AFC0, target_id: Some("?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 5, byte_offset: 40, target_rva: 0x20BC0, target_id: Some("?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 6, byte_offset: 48, target_rva: 0xBFFB0, target_id: Some("?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 7, byte_offset: 56, target_rva: 0xBFE20, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 8, byte_offset: 64, target_rva: 0x957E0, target_id: Some("?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 9, byte_offset: 72, target_rva: 0x39070, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 10, byte_offset: 80, target_rva: 0x15D30, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 12, byte_offset: 96, target_rva: 0x91BD0, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 13, byte_offset: 104, target_rva: 0xB1690, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 14, byte_offset: 112, target_rva: 0x6A570, target_id: Some("?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 15, byte_offset: 120, target_rva: 0x20E70, target_id: Some("?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 16, byte_offset: 128, target_rva: 0xBF410, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 17, byte_offset: 136, target_rva: 0xBFC10, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 21, byte_offset: 168, target_rva: 0x42940, target_id: Some("?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 26, byte_offset: 208, target_rva: 0x95BF0, target_id: Some("?IssueNotification@LRPC_BASE_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 29, byte_offset: 232, target_rva: 0x989B0, target_id: Some("?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 30, byte_offset: 240, target_rva: 0x98600, target_id: Some("?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 31, byte_offset: 248, target_rva: 0x8D8D0, target_id: Some("?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 32, byte_offset: 256, target_rva: 0x8FEF0, target_id: Some("?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 33, byte_offset: 264, target_rva: 0x94DE0, target_id: Some("?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 34, byte_offset: 272, target_rva: 0x91BB0, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 35, byte_offset: 280, target_rva: 0x93E20, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 36, byte_offset: 288, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 37, byte_offset: 296, target_rva: 0xA01D0, target_id: Some("?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 38, byte_offset: 304, target_rva: 0x1F7B0, target_id: Some("?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 39, byte_offset: 312, target_rva: 0x9C810, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 40, byte_offset: 320, target_rva: 0xA12C0, target_id: Some("?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 41, byte_offset: 328, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 42, byte_offset: 336, target_rva: 0xBF040, target_id: Some("?ActualCancelCall@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 43, byte_offset: 344, target_rva: 0x9FAE0, target_id: Some("?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 44, byte_offset: 352, target_rva: 0xB1690, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 45, byte_offset: 360, target_rva: 0x90580, target_id: Some("?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 46, byte_offset: 368, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 47, byte_offset: 376, target_rva: 0x85E60, target_id: Some("?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 48, byte_offset: 384, target_rva: 0xB1690, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDD980, slot: 49, byte_offset: 392, target_rva: 0x957D0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDB10, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDB10, slot: 1, byte_offset: 8, target_rva: 0x8E290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDB10, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDB10, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDB10, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 1, byte_offset: 8, target_rva: 0x3D270, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 5, byte_offset: 40, target_rva: 0xC1920, target_id: Some("?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 6, byte_offset: 48, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 7, byte_offset: 56, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 8, byte_offset: 64, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 9, byte_offset: 72, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 10, byte_offset: 80, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 12, byte_offset: 96, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 13, byte_offset: 104, target_rva: 0xC1880, target_id: Some("?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 14, byte_offset: 112, target_rva: 0xC1770, target_id: Some("?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 15, byte_offset: 120, target_rva: 0xC1730, target_id: Some("?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl SVR_BINDING_HANDLE::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 16, byte_offset: 128, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 17, byte_offset: 136, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 18, byte_offset: 144, target_rva: 0xA0D70, target_id: Some("?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 20, byte_offset: 160, target_rva: 0x983C0, target_id: Some("?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl SVR_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 21, byte_offset: 168, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 22, byte_offset: 176, target_rva: 0x3D880, target_id: Some("?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 23, byte_offset: 184, target_rva: 0xC18D0, target_id: Some("?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 24, byte_offset: 192, target_rva: 0x9BC40, target_id: Some("?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 25, byte_offset: 200, target_rva: 0xC16F0, target_id: Some("?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 26, byte_offset: 208, target_rva: 0x97BC0, target_id: Some("?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 27, byte_offset: 216, target_rva: 0x7B110, target_id: Some("?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 28, byte_offset: 224, target_rva: 0xBC6D0, target_id: Some("?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 29, byte_offset: 232, target_rva: 0xAA540, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 30, byte_offset: 240, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 31, byte_offset: 248, target_rva: 0xC17D0, target_id: Some("?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 32, byte_offset: 256, target_rva: 0x6E840, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 33, byte_offset: 264, target_rva: 0x3C050, target_id: Some("?SetTransportOption@BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 34, byte_offset: 272, target_rva: 0x88AF0, target_id: Some("?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 35, byte_offset: 280, target_rva: 0xBC5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 36, byte_offset: 288, target_rva: 0xBC5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 37, byte_offset: 296, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 38, byte_offset: 304, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 39, byte_offset: 312, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 40, byte_offset: 320, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 41, byte_offset: 328, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 42, byte_offset: 336, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 43, byte_offset: 344, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDC30, slot: 44, byte_offset: 352, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 1, byte_offset: 8, target_rva: 0x2A7E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 3, byte_offset: 24, target_rva: 0x6AD80, target_id: Some("?FreeObject@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 5, byte_offset: 40, target_rva: 0xC00E0, target_id: Some("?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 6, byte_offset: 48, target_rva: 0xC0090, target_id: Some("?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 7, byte_offset: 56, target_rva: 0xBFE20, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 8, byte_offset: 64, target_rva: 0xBF210, target_id: Some("?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 9, byte_offset: 72, target_rva: 0x39070, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 10, byte_offset: 80, target_rva: 0x15D30, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 12, byte_offset: 96, target_rva: 0x91BD0, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 13, byte_offset: 104, target_rva: 0xBFB20, target_id: Some("?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 14, byte_offset: 112, target_rva: 0xBF560, target_id: Some("?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 15, byte_offset: 120, target_rva: 0x20850, target_id: Some("?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 16, byte_offset: 128, target_rva: 0xBF410, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 17, byte_offset: 136, target_rva: 0xBFC10, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 21, byte_offset: 168, target_rva: 0x42940, target_id: Some("?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 26, byte_offset: 208, target_rva: 0x16010, target_id: Some("?IssueNotification@LRPC_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 29, byte_offset: 232, target_rva: 0x989B0, target_id: Some("?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 30, byte_offset: 240, target_rva: 0x98600, target_id: Some("?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 31, byte_offset: 248, target_rva: 0x8D8D0, target_id: Some("?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 32, byte_offset: 256, target_rva: 0x8FEF0, target_id: Some("?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 33, byte_offset: 264, target_rva: 0x90810, target_id: Some("?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 34, byte_offset: 272, target_rva: 0x91BB0, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 35, byte_offset: 280, target_rva: 0x93E20, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 36, byte_offset: 288, target_rva: 0x85800, target_id: Some("?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 37, byte_offset: 296, target_rva: 0x15250, target_id: Some("?AbortCall@LRPC_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 38, byte_offset: 304, target_rva: 0x22160, target_id: Some("?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 39, byte_offset: 312, target_rva: 0xA2E40, target_id: Some("?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 40, byte_offset: 320, target_rva: 0xA2410, target_id: Some("?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 41, byte_offset: 328, target_rva: 0x21DA0, target_id: Some("?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::UnregisterCallForCancels(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 42, byte_offset: 336, target_rva: 0x99FF0, target_id: Some("?ActualCancelCall@LRPC_CCALL@@MEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("protected: virtual void __cdecl LRPC_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 43, byte_offset: 344, target_rva: 0x9A8C0, target_id: Some("?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 44, byte_offset: 352, target_rva: 0x979A0, target_id: Some("?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleReinitSecurityAttributes(class RPCP_ALPC_SECURITY_ATTR *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 45, byte_offset: 360, target_rva: 0x8E420, target_id: Some("?GetPresentationContext@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 46, byte_offset: 368, target_rva: 0x6B5B0, target_id: Some("?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleCallbackSequence(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 47, byte_offset: 376, target_rva: 0x7FCE0, target_id: Some("?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 48, byte_offset: 384, target_rva: 0x7FC40, target_id: Some("?NotifyPreStateChange@LRPC_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 49, byte_offset: 392, target_rva: 0x2D590, target_id: Some("?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 50, byte_offset: 400, target_rva: 0x96F00, target_id: Some("?CallBound@LRPC_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDDEE0, slot: 51, byte_offset: 408, target_rva: 0x92060, target_id: Some("?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 1, byte_offset: 8, target_rva: 0x9CA90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 5, byte_offset: 40, target_rva: 0x95870, target_id: Some("?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 6, byte_offset: 48, target_rva: 0xADED0, target_id: Some("?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStopAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 7, byte_offset: 56, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 8, byte_offset: 64, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 9, byte_offset: 72, target_rva: 0x99E40, target_id: Some("?CompleteListen@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::CompleteListen(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 10, byte_offset: 80, target_rva: 0xA3690, target_id: Some("?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CompleteListenAbort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 11, byte_offset: 88, target_rva: 0x10AE0, target_id: Some("?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 12, byte_offset: 96, target_rva: 0xADEF0, target_id: Some("?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStoppedListening(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 13, byte_offset: 104, target_rva: 0xB94A0, target_id: Some("?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 14, byte_offset: 112, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 15, byte_offset: 120, target_rva: 0x9DEE0, target_id: Some("?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 16, byte_offset: 128, target_rva: 0x99F10, target_id: Some("?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupIdleSContexts(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 17, byte_offset: 136, target_rva: 0x9C800, target_id: Some("?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ"), target_name: Some("public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl LRPC_ADDRESS::GetNetworkAddressVector(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 18, byte_offset: 144, target_rva: 0xACE80, target_id: Some("?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupSparsePipes(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 19, byte_offset: 152, target_rva: 0x968C0, target_id: Some("?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CheckCompletionListUsage(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 20, byte_offset: 160, target_rva: 0x9E820, target_id: Some("?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::PrepareDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 21, byte_offset: 168, target_rva: 0xA4A70, target_id: Some("?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 22, byte_offset: 176, target_rva: 0xADE60, target_id: Some("?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE080, slot: 23, byte_offset: 184, target_rva: 0xA0B50, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_ADDRESS::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 1, byte_offset: 8, target_rva: 0x1E860, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 3, byte_offset: 24, target_rva: 0x27AA0, target_id: Some("?FreeObject@LRPC_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 5, byte_offset: 40, target_rva: 0x6B980, target_id: Some("?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 6, byte_offset: 48, target_rva: 0xADBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 7, byte_offset: 56, target_rva: 0xADBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 8, byte_offset: 64, target_rva: 0x37F30, target_id: Some("?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 9, byte_offset: 72, target_rva: 0xACCA0, target_id: Some("?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 10, byte_offset: 80, target_rva: 0x27F40, target_id: Some("?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 11, byte_offset: 88, target_rva: 0x757B0, target_id: Some("?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 12, byte_offset: 96, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 13, byte_offset: 104, target_rva: 0x9EF80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 14, byte_offset: 112, target_rva: 0xAD1D0, target_id: Some("?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 16, byte_offset: 128, target_rva: 0xAD190, target_id: Some("?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 17, byte_offset: 136, target_rva: 0xAD9F0, target_id: Some("?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 19, byte_offset: 152, target_rva: 0x907F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 21, byte_offset: 168, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 24, byte_offset: 192, target_rva: 0x96240, target_id: Some("?TestCancel@LRPC_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 26, byte_offset: 208, target_rva: 0xB9790, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 29, byte_offset: 232, target_rva: 0x98580, target_id: Some("?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 30, byte_offset: 240, target_rva: 0x98B90, target_id: Some("?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 31, byte_offset: 248, target_rva: 0x8CD00, target_id: Some("?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 32, byte_offset: 256, target_rva: 0x8FA90, target_id: Some("?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 33, byte_offset: 264, target_rva: 0x91920, target_id: Some("?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 34, byte_offset: 272, target_rva: 0x97CB0, target_id: Some("?InquireProcNum@LRPC_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 35, byte_offset: 280, target_rva: 0x8E5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 36, byte_offset: 288, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 37, byte_offset: 296, target_rva: 0x98230, target_id: Some("?GetAssociationID@LRPC_SCALL@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_SCALL::GetAssociationID(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 38, byte_offset: 304, target_rva: 0x88D30, target_id: Some("?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 39, byte_offset: 312, target_rva: 0x8A460, target_id: Some("?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 40, byte_offset: 320, target_rva: 0x81C00, target_id: Some("?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 41, byte_offset: 328, target_rva: 0xAD4D0, target_id: Some("?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL_AVRF::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 42, byte_offset: 336, target_rva: 0x34850, target_id: Some("?RevertToSelf@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 43, byte_offset: 344, target_rva: 0xAD630, target_id: Some("?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 44, byte_offset: 352, target_rva: 0xADE30, target_id: Some("?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 45, byte_offset: 360, target_rva: 0x85650, target_id: Some("?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 46, byte_offset: 368, target_rva: 0x3D610, target_id: Some("?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 47, byte_offset: 376, target_rva: 0x967A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 48, byte_offset: 384, target_rva: 0xAD860, target_id: Some("?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 49, byte_offset: 392, target_rva: 0x9DCD0, target_id: Some("?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 50, byte_offset: 400, target_rva: 0x8E5C0, target_id: Some("?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 51, byte_offset: 408, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 52, byte_offset: 416, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 53, byte_offset: 424, target_rva: 0x1E300, target_id: Some("?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 54, byte_offset: 432, target_rva: 0x1E0C0, target_id: Some("?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 55, byte_offset: 440, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 56, byte_offset: 448, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 57, byte_offset: 456, target_rva: 0x28260, target_id: Some("?GetAuthorizationContext@LRPC_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 58, byte_offset: 464, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 59, byte_offset: 472, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 60, byte_offset: 480, target_rva: 0xAD950, target_id: Some("?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 61, byte_offset: 488, target_rva: 0x93E00, target_id: Some("?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE140, slot: 62, byte_offset: 496, target_rva: 0xAD230, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SCALL_AVRF::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 1, byte_offset: 8, target_rva: 0x7FBC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 3, byte_offset: 24, target_rva: 0x6AFC0, target_id: Some("?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 5, byte_offset: 40, target_rva: 0xC0130, target_id: Some("?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 6, byte_offset: 48, target_rva: 0xC0090, target_id: Some("?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 7, byte_offset: 56, target_rva: 0xBFE20, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 8, byte_offset: 64, target_rva: 0xBF2A0, target_id: Some("?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 9, byte_offset: 72, target_rva: 0x39070, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 10, byte_offset: 80, target_rva: 0x15D30, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 12, byte_offset: 96, target_rva: 0x91BD0, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 13, byte_offset: 104, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 14, byte_offset: 112, target_rva: 0xBF560, target_id: Some("?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 15, byte_offset: 120, target_rva: 0x20E70, target_id: Some("?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 16, byte_offset: 128, target_rva: 0xBF410, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 17, byte_offset: 136, target_rva: 0xBFC10, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 21, byte_offset: 168, target_rva: 0x42940, target_id: Some("?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 26, byte_offset: 208, target_rva: 0x95BF0, target_id: Some("?IssueNotification@LRPC_BASE_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 29, byte_offset: 232, target_rva: 0x989B0, target_id: Some("?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 30, byte_offset: 240, target_rva: 0x98600, target_id: Some("?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 31, byte_offset: 248, target_rva: 0x8D8D0, target_id: Some("?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 32, byte_offset: 256, target_rva: 0x8FEF0, target_id: Some("?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 33, byte_offset: 264, target_rva: 0x94DE0, target_id: Some("?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 34, byte_offset: 272, target_rva: 0x91BB0, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 35, byte_offset: 280, target_rva: 0x93E20, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 36, byte_offset: 288, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 37, byte_offset: 296, target_rva: 0xA01D0, target_id: Some("?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 38, byte_offset: 304, target_rva: 0x1F7B0, target_id: Some("?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 39, byte_offset: 312, target_rva: 0x9C810, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 40, byte_offset: 320, target_rva: 0xA12C0, target_id: Some("?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 41, byte_offset: 328, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 42, byte_offset: 336, target_rva: 0xBF040, target_id: Some("?ActualCancelCall@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 43, byte_offset: 344, target_rva: 0x9FAE0, target_id: Some("?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 44, byte_offset: 352, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 45, byte_offset: 360, target_rva: 0x90580, target_id: Some("?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 46, byte_offset: 368, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 47, byte_offset: 376, target_rva: 0x85E60, target_id: Some("?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 48, byte_offset: 384, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE338, slot: 49, byte_offset: 392, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 1, byte_offset: 8, target_rva: 0xB3B70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 5, byte_offset: 40, target_rva: 0xB75A0, target_id: Some("?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 6, byte_offset: 48, target_rva: 0xB7600, target_id: Some("?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::ServerStopAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 7, byte_offset: 56, target_rva: 0xB6C60, target_id: Some("?PnpNotify@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::PnpNotify(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 8, byte_offset: 64, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 9, byte_offset: 72, target_rva: 0xB48C0, target_id: Some("?CompleteListen@OSF_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::CompleteListen(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 10, byte_offset: 80, target_rva: 0xB4A50, target_id: Some("?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::CompleteListenAbort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 11, byte_offset: 88, target_rva: 0xA2A10, target_id: Some("?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 12, byte_offset: 96, target_rva: 0xB7640, target_id: Some("?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::ServerStoppedListening(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 13, byte_offset: 104, target_rva: 0xB94A0, target_id: Some("?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 14, byte_offset: 112, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 15, byte_offset: 120, target_rva: 0xB4A90, target_id: Some("?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 16, byte_offset: 128, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 17, byte_offset: 136, target_rva: 0xA08E0, target_id: Some("?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ"), target_name: Some("public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl OSF_ADDRESS::GetNetworkAddressVector(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 18, byte_offset: 144, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 19, byte_offset: 152, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 20, byte_offset: 160, target_rva: 0xB6C80, target_id: Some("?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::PrepareDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 21, byte_offset: 168, target_rva: 0xB4860, target_id: Some("?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::CommitDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 22, byte_offset: 176, target_rva: 0xB70B0, target_id: Some("?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::RevertDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 23, byte_offset: 184, target_rva: 0x97D30, target_id: Some("?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl OSF_ADDRESS::TransSecondarySize(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 24, byte_offset: 192, target_rva: 0x43B30, target_id: Some("?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::TransSecondary(unsigned char *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 25, byte_offset: 200, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 26, byte_offset: 208, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 27, byte_offset: 216, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 28, byte_offset: 224, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 29, byte_offset: 232, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 30, byte_offset: 240, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 31, byte_offset: 248, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 32, byte_offset: 256, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 33, byte_offset: 264, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 34, byte_offset: 272, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 35, byte_offset: 280, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 36, byte_offset: 288, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 37, byte_offset: 296, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 38, byte_offset: 304, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 39, byte_offset: 312, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 40, byte_offset: 320, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 41, byte_offset: 328, target_rva: 0xC7CA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 42, byte_offset: 336, target_rva: 0xC8180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 43, byte_offset: 344, target_rva: 0xC8180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 44, byte_offset: 352, target_rva: 0xC8180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 45, byte_offset: 360, target_rva: 0xC8180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 46, byte_offset: 368, target_rva: 0x48910, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 47, byte_offset: 376, target_rva: 0x48910, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 48, byte_offset: 384, target_rva: 0x5B5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 49, byte_offset: 392, target_rva: 0x5B5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 50, byte_offset: 400, target_rva: 0xC7EE0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 51, byte_offset: 408, target_rva: 0x66F60, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 52, byte_offset: 416, target_rva: 0x91B20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 53, byte_offset: 424, target_rva: 0xA5A90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 54, byte_offset: 432, target_rva: 0x8DDA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 55, byte_offset: 440, target_rva: 0x8DDA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 56, byte_offset: 448, target_rva: 0x5B9E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 57, byte_offset: 456, target_rva: 0x5B9E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 58, byte_offset: 464, target_rva: 0x57B20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 59, byte_offset: 472, target_rva: 0x903A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 60, byte_offset: 480, target_rva: 0x903A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 61, byte_offset: 488, target_rva: 0x903A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 62, byte_offset: 496, target_rva: 0x903A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 63, byte_offset: 504, target_rva: 0x9D420, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 64, byte_offset: 512, target_rva: 0x9D420, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 65, byte_offset: 520, target_rva: 0x9D420, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 66, byte_offset: 528, target_rva: 0x9D420, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 67, byte_offset: 536, target_rva: 0xA8C50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE4C8, slot: 68, byte_offset: 544, target_rva: 0x48240, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE790, slot: 0, byte_offset: 0, target_rva: 0x4AFC0, target_id: Some("?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE798, slot: 0, byte_offset: 0, target_rva: 0x7EAB0, target_id: Some("?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ"), target_name: Some("public: virtual class NDR_POINTER_QUEUE_ELEMENT * __cdecl OICF_POINTER_QUEUE_STATE::Allocate(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE798, slot: 1, byte_offset: 8, target_rva: 0x864A0, target_id: Some("?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z"), target_name: Some("public: virtual void __cdecl OICF_POINTER_QUEUE_STATE::Free(class NDR_POINTER_QUEUE_ELEMENT *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9B0, slot: 0, byte_offset: 0, target_rva: 0x65EE0, target_id: Some("?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9B8, slot: 0, byte_offset: 0, target_rva: 0x60A70, target_id: Some("?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_FREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C0, slot: 0, byte_offset: 0, target_rva: 0x84ED0, target_id: Some("?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 0, byte_offset: 0, target_rva: 0x81D50, target_id: Some("?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 1, byte_offset: 8, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 2, byte_offset: 16, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 3, byte_offset: 24, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 4, byte_offset: 32, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 5, byte_offset: 40, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 6, byte_offset: 48, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 7, byte_offset: 56, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 8, byte_offset: 64, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 9, byte_offset: 72, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 10, byte_offset: 80, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 11, byte_offset: 88, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 12, byte_offset: 96, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 13, byte_offset: 104, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 14, byte_offset: 112, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 15, byte_offset: 120, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 16, byte_offset: 128, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 17, byte_offset: 136, target_rva: 0xA07C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 18, byte_offset: 144, target_rva: 0x4F760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 19, byte_offset: 152, target_rva: 0x4F760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 20, byte_offset: 160, target_rva: 0x4F760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 21, byte_offset: 168, target_rva: 0x4F760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 22, byte_offset: 176, target_rva: 0x55670, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 23, byte_offset: 184, target_rva: 0x55670, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 24, byte_offset: 192, target_rva: 0x54750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 25, byte_offset: 200, target_rva: 0x54750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 26, byte_offset: 208, target_rva: 0xC4380, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 27, byte_offset: 216, target_rva: 0x66520, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 28, byte_offset: 224, target_rva: 0x55040, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 29, byte_offset: 232, target_rva: 0x946A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 30, byte_offset: 240, target_rva: 0x8CE60, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 31, byte_offset: 248, target_rva: 0x8CE60, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 32, byte_offset: 256, target_rva: 0x82060, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 33, byte_offset: 264, target_rva: 0x82060, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 34, byte_offset: 272, target_rva: 0x53730, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 35, byte_offset: 280, target_rva: 0x84BA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 36, byte_offset: 288, target_rva: 0x84BA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 37, byte_offset: 296, target_rva: 0x84BA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 38, byte_offset: 304, target_rva: 0x84BA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 39, byte_offset: 312, target_rva: 0x9DD50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 40, byte_offset: 320, target_rva: 0x9DD50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 41, byte_offset: 328, target_rva: 0x9DD50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 42, byte_offset: 336, target_rva: 0x9DD50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 43, byte_offset: 344, target_rva: 0xA62D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 44, byte_offset: 352, target_rva: 0x83A20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 45, byte_offset: 360, target_rva: 0x91FC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 46, byte_offset: 368, target_rva: 0xC44D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 47, byte_offset: 376, target_rva: 0xC44D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 48, byte_offset: 384, target_rva: 0x4F760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 49, byte_offset: 392, target_rva: 0xA0540, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 50, byte_offset: 400, target_rva: 0x66520, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 51, byte_offset: 408, target_rva: 0xC44D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 52, byte_offset: 416, target_rva: 0xC44D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDE9C8, slot: 53, byte_offset: 424, target_rva: 0x85300, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1BD0, slot: 0, byte_offset: 0, target_rva: 0x5C800, target_id: Some("?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_FREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE23E0, slot: 0, byte_offset: 0, target_rva: 0x98A10, target_id: Some("?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_CCALLBACK::IsLargeBufferInGetBuffer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE23E0, slot: 1, byte_offset: 8, target_rva: 0xBEBE0, target_id: Some("?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALLBACK::ReplyWithLargeData(unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE23E0, slot: 2, byte_offset: 16, target_rva: 0x9C460, target_id: Some("?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALLBACK::ReplyWithSmallData(struct _LRPC_REQUEST_MESSAGE *, struct _LRPC_RESPONSE_MESSAGE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE23E0, slot: 3, byte_offset: 24, target_rva: 0x9EFC0, target_id: Some("?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALLBACK::PreDispatch(union _LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE23E0, slot: 4, byte_offset: 32, target_rva: 0xA0220, target_id: Some("?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALLBACK::PostDispatch(union _LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE23E0, slot: 5, byte_offset: 40, target_rva: 0xBE980, target_id: Some("?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALLBACK::DealWithLargeResponse(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2410, slot: 0, byte_offset: 0, target_rva: 0xBEBC0, target_id: Some("?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALLBACK::IsLargeBufferInGetBuffer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2410, slot: 1, byte_offset: 8, target_rva: 0xBED20, target_id: Some("?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALLBACK::ReplyWithLargeData(unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2410, slot: 2, byte_offset: 16, target_rva: 0xA1330, target_id: Some("?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALLBACK::ReplyWithSmallData(struct _LRPC_REQUEST_MESSAGE *, struct _LRPC_RESPONSE_MESSAGE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2410, slot: 3, byte_offset: 24, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2410, slot: 4, byte_offset: 32, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2410, slot: 5, byte_offset: 40, target_rva: 0xBEAC0, target_id: Some("?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALLBACK::DealWithLargeResponse(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 1, byte_offset: 8, target_rva: 0x6F740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 3, byte_offset: 24, target_rva: 0x8C5D0, target_id: Some("?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 5, byte_offset: 40, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 6, byte_offset: 48, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 7, byte_offset: 56, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 8, byte_offset: 64, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 9, byte_offset: 72, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 10, byte_offset: 80, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 12, byte_offset: 96, target_rva: 0xC2CD0, target_id: Some("?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 13, byte_offset: 104, target_rva: 0x24390, target_id: Some("?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 14, byte_offset: 112, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 16, byte_offset: 128, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 17, byte_offset: 136, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 18, byte_offset: 144, target_rva: 0x2A600, target_id: Some("?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: Some("?GetDefaultIdentityTracking@LRPC_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 20, byte_offset: 160, target_rva: 0x2B580, target_id: Some("?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 21, byte_offset: 168, target_rva: 0x29AA0, target_id: Some("?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::PrepareBindingHandle(class TRANS_INFO *, class DCE_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 22, byte_offset: 176, target_rva: 0x9CCE0, target_id: Some("?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 23, byte_offset: 184, target_rva: 0x39AB0, target_id: Some("?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 24, byte_offset: 192, target_rva: 0xA52E0, target_id: Some("?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 25, byte_offset: 200, target_rva: 0xC2C10, target_id: Some("?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 26, byte_offset: 208, target_rva: 0x90030, target_id: Some("?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl LRPC_BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 27, byte_offset: 216, target_rva: 0x2B6D0, target_id: Some("?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 28, byte_offset: 224, target_rva: 0xBC6D0, target_id: Some("?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 29, byte_offset: 232, target_rva: 0xAA540, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 30, byte_offset: 240, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 31, byte_offset: 248, target_rva: 0xC2D00, target_id: Some("?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 32, byte_offset: 256, target_rva: 0x6E840, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 33, byte_offset: 264, target_rva: 0x3CDC0, target_id: Some("?SetTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 34, byte_offset: 272, target_rva: 0xC2CE0, target_id: Some("?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 35, byte_offset: 280, target_rva: 0xA2E80, target_id: Some("?SetPrivateOption@LRPC_BASE_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::SetPrivateOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 36, byte_offset: 288, target_rva: 0xBC5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 37, byte_offset: 296, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 38, byte_offset: 304, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 39, byte_offset: 312, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 40, byte_offset: 320, target_rva: 0x97990, target_id: Some("?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_BASE_BINDING_HANDLE::GetProtSeq(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 41, byte_offset: 328, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 42, byte_offset: 336, target_rva: 0x8B710, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 43, byte_offset: 344, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 44, byte_offset: 352, target_rva: 0x967A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 45, byte_offset: 360, target_rva: 0x2AB70, target_id: Some("?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::Unbind(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 46, byte_offset: 368, target_rva: 0x98620, target_id: Some("?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::FreeEndpoint(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 47, byte_offset: 376, target_rva: 0x8B710, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 48, byte_offset: 384, target_rva: 0x98CA0, target_id: Some("?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::SetEndpoint(unsigned short *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 49, byte_offset: 392, target_rva: 0x9CC20, target_id: Some("?GetDefaultIdentityTracking@LRPC_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 50, byte_offset: 400, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 51, byte_offset: 408, target_rva: 0x3E3B0, target_id: Some("?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::CopyBindingHandleWithFailurePath(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 52, byte_offset: 416, target_rva: 0xC2DC0, target_id: Some("?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::RollbackBindingCopy(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 53, byte_offset: 424, target_rva: 0x94AB0, target_id: Some("?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CommitBindingCopy(class LRPC_BASE_BINDING_HANDLE *, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 54, byte_offset: 432, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 55, byte_offset: 440, target_rva: 0x8FC60, target_id: Some("?GetErrorAndErrorClass@LRPC_BINDING_HANDLE@@UEAA?AVLRPC_ERROR_CLASS@@PEAJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual class LRPC_ERROR_CLASS __cdecl LRPC_BINDING_HANDLE::GetErrorAndErrorClass(long *, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 56, byte_offset: 448, target_rva: 0x91A60, target_id: Some("?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::PrepareForRetry(long, class LRPC_BIND_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 57, byte_offset: 456, target_rva: 0x74950, target_id: Some("?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::AbortAssociation(long, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 58, byte_offset: 464, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 59, byte_offset: 472, target_rva: 0x957D0, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2440, slot: 60, byte_offset: 480, target_rva: 0x8FF10, target_id: Some("?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_BINDING_HANDLE::AssociationReady(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2628, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2628, slot: 1, byte_offset: 8, target_rva: 0x7DA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2628, slot: 2, byte_offset: 16, target_rva: 0x4170, target_id: Some("?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_CCONNECTION::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2628, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2628, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 1, byte_offset: 8, target_rva: 0x923B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 3, byte_offset: 24, target_rva: 0x6AFC0, target_id: Some("?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 5, byte_offset: 40, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 6, byte_offset: 48, target_rva: 0xBFFB0, target_id: Some("?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 7, byte_offset: 56, target_rva: 0xBFE20, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 8, byte_offset: 64, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 9, byte_offset: 72, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 10, byte_offset: 80, target_rva: 0x15D30, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 12, byte_offset: 96, target_rva: 0x91BD0, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 13, byte_offset: 104, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 14, byte_offset: 112, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 16, byte_offset: 128, target_rva: 0xBF410, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 17, byte_offset: 136, target_rva: 0xBFC10, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 21, byte_offset: 168, target_rva: 0x42940, target_id: Some("?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 25, byte_offset: 200, target_rva: 0xBF3F0, target_id: Some("?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeAPCInfo(struct RPC_APC_INFO *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 26, byte_offset: 208, target_rva: 0x747F0, target_id: Some("?IssueNotification@LRPC_FAST_BIND_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_FAST_BIND_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 29, byte_offset: 232, target_rva: 0x989B0, target_id: Some("?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 30, byte_offset: 240, target_rva: 0x98600, target_id: Some("?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 31, byte_offset: 248, target_rva: 0x8D8D0, target_id: Some("?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 32, byte_offset: 256, target_rva: 0x8FEF0, target_id: Some("?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 33, byte_offset: 264, target_rva: 0xB1670, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 34, byte_offset: 272, target_rva: 0x91BB0, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 35, byte_offset: 280, target_rva: 0x93E20, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 36, byte_offset: 288, target_rva: 0x98A10, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 37, byte_offset: 296, target_rva: 0x75380, target_id: Some("?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 38, byte_offset: 304, target_rva: 0x22520, target_id: Some("?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BIND_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 39, byte_offset: 312, target_rva: 0x9C810, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 40, byte_offset: 320, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 41, byte_offset: 328, target_rva: 0x957D0, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 42, byte_offset: 336, target_rva: 0x75430, target_id: Some("?ActualCancelCall@LRPC_FAST_BIND_CCALL@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 43, byte_offset: 344, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 44, byte_offset: 352, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 45, byte_offset: 360, target_rva: 0xBF5C0, target_id: Some("?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ"), target_name: Some("protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 46, byte_offset: 368, target_rva: 0x98A10, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 47, byte_offset: 376, target_rva: 0x98A10, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 48, byte_offset: 384, target_rva: 0x91F10, target_id: Some("?NotifyPreStateChange@LRPC_FAST_BIND_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_BIND_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 49, byte_offset: 392, target_rva: 0x92360, target_id: Some("?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 50, byte_offset: 400, target_rva: 0x747A0, target_id: Some("?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2650, slot: 51, byte_offset: 408, target_rva: 0x98A10, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 1, byte_offset: 8, target_rva: 0x1E860, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: Some("?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_SCALL_BROKEN_FLOW::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 5, byte_offset: 40, target_rva: 0x6B980, target_id: Some("?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 6, byte_offset: 48, target_rva: 0xADBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 7, byte_offset: 56, target_rva: 0xADBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 8, byte_offset: 64, target_rva: 0x37F30, target_id: Some("?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 9, byte_offset: 72, target_rva: 0xACCA0, target_id: Some("?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 10, byte_offset: 80, target_rva: 0x27F40, target_id: Some("?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 11, byte_offset: 88, target_rva: 0x757B0, target_id: Some("?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 12, byte_offset: 96, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 13, byte_offset: 104, target_rva: 0x9EF80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 14, byte_offset: 112, target_rva: 0x6AA20, target_id: Some("?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 16, byte_offset: 128, target_rva: 0xAD190, target_id: Some("?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 17, byte_offset: 136, target_rva: 0xAD9F0, target_id: Some("?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 19, byte_offset: 152, target_rva: 0x907F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 21, byte_offset: 168, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 24, byte_offset: 192, target_rva: 0x96240, target_id: Some("?TestCancel@LRPC_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 26, byte_offset: 208, target_rva: 0xB9790, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 29, byte_offset: 232, target_rva: 0x98580, target_id: Some("?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 30, byte_offset: 240, target_rva: 0x98B90, target_id: Some("?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 31, byte_offset: 248, target_rva: 0x8CD00, target_id: Some("?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 32, byte_offset: 256, target_rva: 0x8FA90, target_id: Some("?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 33, byte_offset: 264, target_rva: 0x91920, target_id: Some("?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 34, byte_offset: 272, target_rva: 0x97CB0, target_id: Some("?InquireProcNum@LRPC_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 35, byte_offset: 280, target_rva: 0x8E5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 36, byte_offset: 288, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 37, byte_offset: 296, target_rva: 0x98230, target_id: Some("?GetAssociationID@LRPC_SCALL@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_SCALL::GetAssociationID(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 38, byte_offset: 304, target_rva: 0x88D30, target_id: Some("?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 39, byte_offset: 312, target_rva: 0x8A460, target_id: Some("?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 40, byte_offset: 320, target_rva: 0x81C00, target_id: Some("?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 41, byte_offset: 328, target_rva: 0x28650, target_id: Some("?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 42, byte_offset: 336, target_rva: 0x34850, target_id: Some("?RevertToSelf@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 43, byte_offset: 344, target_rva: 0xAD630, target_id: Some("?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 44, byte_offset: 352, target_rva: 0xADE30, target_id: Some("?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 45, byte_offset: 360, target_rva: 0x85650, target_id: Some("?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 46, byte_offset: 368, target_rva: 0x3D610, target_id: Some("?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 47, byte_offset: 376, target_rva: 0x967A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 48, byte_offset: 384, target_rva: 0xAD860, target_id: Some("?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 49, byte_offset: 392, target_rva: 0x9DCD0, target_id: Some("?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 50, byte_offset: 400, target_rva: 0x8E5C0, target_id: Some("?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 51, byte_offset: 408, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 52, byte_offset: 416, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 53, byte_offset: 424, target_rva: 0x1E300, target_id: Some("?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 54, byte_offset: 432, target_rva: 0x1E0C0, target_id: Some("?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 55, byte_offset: 440, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 56, byte_offset: 448, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 57, byte_offset: 456, target_rva: 0x28260, target_id: Some("?GetAuthorizationContext@LRPC_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 58, byte_offset: 464, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 59, byte_offset: 472, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 60, byte_offset: 480, target_rva: 0xAD950, target_id: Some("?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 61, byte_offset: 488, target_rva: 0x93E00, target_id: Some("?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2850, slot: 62, byte_offset: 496, target_rva: 0xA0B50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 1, byte_offset: 8, target_rva: 0x74EF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 5, byte_offset: 40, target_rva: 0x63360, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 6, byte_offset: 48, target_rva: 0x4B820, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 7, byte_offset: 56, target_rva: 0xA7B70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 8, byte_offset: 64, target_rva: 0x768E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 9, byte_offset: 72, target_rva: 0x95300, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE2A48, slot: 10, byte_offset: 80, target_rva: 0x61B90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3670, slot: 0, byte_offset: 0, target_rva: 0x7D3F0, target_id: Some("?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 0, byte_offset: 0, target_rva: 0xC4650, target_id: Some("?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 1, byte_offset: 8, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 2, byte_offset: 16, target_rva: 0x8C610, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 3, byte_offset: 24, target_rva: 0x8C610, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 4, byte_offset: 32, target_rva: 0x8C610, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 5, byte_offset: 40, target_rva: 0x8C610, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 6, byte_offset: 48, target_rva: 0x603D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 7, byte_offset: 56, target_rva: 0x603D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 8, byte_offset: 64, target_rva: 0x603D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 9, byte_offset: 72, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 10, byte_offset: 80, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 11, byte_offset: 88, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 12, byte_offset: 96, target_rva: 0x60A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 13, byte_offset: 104, target_rva: 0x60A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 14, byte_offset: 112, target_rva: 0x8E800, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 15, byte_offset: 120, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 16, byte_offset: 128, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 17, byte_offset: 136, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 18, byte_offset: 144, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 19, byte_offset: 152, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 20, byte_offset: 160, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 21, byte_offset: 168, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 22, byte_offset: 176, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 23, byte_offset: 184, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 24, byte_offset: 192, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 25, byte_offset: 200, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 26, byte_offset: 208, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 27, byte_offset: 216, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 28, byte_offset: 224, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 29, byte_offset: 232, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 30, byte_offset: 240, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 31, byte_offset: 248, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 32, byte_offset: 256, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 33, byte_offset: 264, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 34, byte_offset: 272, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 35, byte_offset: 280, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 36, byte_offset: 288, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 37, byte_offset: 296, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 38, byte_offset: 304, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 39, byte_offset: 312, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 40, byte_offset: 320, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 41, byte_offset: 328, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 42, byte_offset: 336, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 43, byte_offset: 344, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 44, byte_offset: 352, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 45, byte_offset: 360, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 46, byte_offset: 368, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 47, byte_offset: 376, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 48, byte_offset: 384, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 49, byte_offset: 392, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 50, byte_offset: 400, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 51, byte_offset: 408, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 52, byte_offset: 416, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 53, byte_offset: 424, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 54, byte_offset: 432, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 55, byte_offset: 440, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 56, byte_offset: 448, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 57, byte_offset: 456, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 58, byte_offset: 464, target_rva: 0x603A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 59, byte_offset: 472, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 60, byte_offset: 480, target_rva: 0xC3D40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 61, byte_offset: 488, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 62, byte_offset: 496, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 63, byte_offset: 504, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 64, byte_offset: 512, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 65, byte_offset: 520, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 66, byte_offset: 528, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 67, byte_offset: 536, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 68, byte_offset: 544, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 69, byte_offset: 552, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 70, byte_offset: 560, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 71, byte_offset: 568, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 72, byte_offset: 576, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 73, byte_offset: 584, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 74, byte_offset: 592, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 75, byte_offset: 600, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 76, byte_offset: 608, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 77, byte_offset: 616, target_rva: 0x5C290, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 78, byte_offset: 624, target_rva: 0x7DA00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 79, byte_offset: 632, target_rva: 0x7DA00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 80, byte_offset: 640, target_rva: 0x7DA00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 81, byte_offset: 648, target_rva: 0x7DA00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 82, byte_offset: 656, target_rva: 0x4F0C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 83, byte_offset: 664, target_rva: 0x4F0C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 84, byte_offset: 672, target_rva: 0x59960, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 85, byte_offset: 680, target_rva: 0x59960, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 86, byte_offset: 688, target_rva: 0xC51C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 87, byte_offset: 696, target_rva: 0x4E070, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 88, byte_offset: 704, target_rva: 0x58E40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 89, byte_offset: 712, target_rva: 0x5B1B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 90, byte_offset: 720, target_rva: 0x8D940, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 91, byte_offset: 728, target_rva: 0x8D940, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 92, byte_offset: 736, target_rva: 0x5BB50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 93, byte_offset: 744, target_rva: 0x5BB50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 94, byte_offset: 752, target_rva: 0x56D30, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 95, byte_offset: 760, target_rva: 0x86BB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 96, byte_offset: 768, target_rva: 0x86BB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 97, byte_offset: 776, target_rva: 0x86BB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 98, byte_offset: 784, target_rva: 0x86BB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 99, byte_offset: 792, target_rva: 0x9D270, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 100, byte_offset: 800, target_rva: 0x9D270, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 101, byte_offset: 808, target_rva: 0x9D270, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 102, byte_offset: 816, target_rva: 0x9D270, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 103, byte_offset: 824, target_rva: 0xC5820, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 104, byte_offset: 832, target_rva: 0x5A150, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 105, byte_offset: 840, target_rva: 0x47E90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 106, byte_offset: 848, target_rva: 0xC59E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 107, byte_offset: 856, target_rva: 0xC59E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 108, byte_offset: 864, target_rva: 0x7DA00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 109, byte_offset: 872, target_rva: 0x63EE0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 110, byte_offset: 880, target_rva: 0x4E070, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 111, byte_offset: 888, target_rva: 0xC59E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 112, byte_offset: 896, target_rva: 0xC59E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3678, slot: 113, byte_offset: 904, target_rva: 0xA79B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3AA0, slot: 0, byte_offset: 0, target_rva: 0x88650, target_id: Some("?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE3AA8, slot: 0, byte_offset: 0, target_rva: 0x84E20, target_id: Some("?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl NDR_MINICOMPUTE_QUEUE::Allocate(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE3AA8, slot: 1, byte_offset: 8, target_rva: 0x8CEE0, target_id: Some("?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl NDR_MINICOMPUTE_QUEUE::Free(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE3CC0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3CC8, slot: 0, byte_offset: 0, target_rva: 0xD1790, target_id: Some("?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE3CC8, slot: 1, byte_offset: 8, target_rva: 0xBE300, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3CC8, slot: 2, byte_offset: 16, target_rva: 0xBE540, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE3CC8, slot: 3, byte_offset: 24, target_rva: 0xBE590, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE46F0, slot: 0, byte_offset: 0, target_rva: 0x91900, target_id: Some("?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PFNFREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE46F0, slot: 1, byte_offset: 8, target_rva: 0xC3AA0, target_id: Some("?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl NDR_PFNFREE_POINTER_QUEUE_ELEMENT::Print(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 1, byte_offset: 8, target_rva: 0x8FAB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 3, byte_offset: 24, target_rva: 0x8C5D0, target_id: Some("?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 5, byte_offset: 40, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 6, byte_offset: 48, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 7, byte_offset: 56, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 8, byte_offset: 64, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 9, byte_offset: 72, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 10, byte_offset: 80, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 12, byte_offset: 96, target_rva: 0x9A610, target_id: Some("?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 13, byte_offset: 104, target_rva: 0x37170, target_id: Some("?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 14, byte_offset: 112, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 16, byte_offset: 128, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 17, byte_offset: 136, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 18, byte_offset: 144, target_rva: 0x90410, target_id: Some("?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 20, byte_offset: 160, target_rva: 0x2B580, target_id: Some("?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 21, byte_offset: 168, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 22, byte_offset: 176, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 23, byte_offset: 184, target_rva: 0x39AB0, target_id: Some("?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 24, byte_offset: 192, target_rva: 0xA52E0, target_id: Some("?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 25, byte_offset: 200, target_rva: 0xC2BD0, target_id: Some("?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 26, byte_offset: 208, target_rva: 0x97BC0, target_id: Some("?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 27, byte_offset: 216, target_rva: 0x8FF50, target_id: Some("?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 28, byte_offset: 224, target_rva: 0xBC6D0, target_id: Some("?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 29, byte_offset: 232, target_rva: 0xAA540, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 30, byte_offset: 240, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 31, byte_offset: 248, target_rva: 0xC2D00, target_id: Some("?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 32, byte_offset: 256, target_rva: 0x6E840, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 33, byte_offset: 264, target_rva: 0x92930, target_id: Some("?SetTransportOption@LRPC_FAST_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 34, byte_offset: 272, target_rva: 0xC2CE0, target_id: Some("?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 35, byte_offset: 280, target_rva: 0xA2E80, target_id: Some("?SetPrivateOption@LRPC_BASE_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::SetPrivateOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 36, byte_offset: 288, target_rva: 0xBC5C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 37, byte_offset: 296, target_rva: 0x72CC0, target_id: Some("?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::Bind(struct _RPC_ASYNC_STATE *, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 38, byte_offset: 304, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 39, byte_offset: 312, target_rva: 0xAD180, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 40, byte_offset: 320, target_rva: 0x97990, target_id: Some("?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_BASE_BINDING_HANDLE::GetProtSeq(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 41, byte_offset: 328, target_rva: 0x98A10, target_id: Some("?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_FAST_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 42, byte_offset: 336, target_rva: 0x93E40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 43, byte_offset: 344, target_rva: 0x98A10, target_id: Some("?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_FAST_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 44, byte_offset: 352, target_rva: 0x967A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 45, byte_offset: 360, target_rva: 0x908A0, target_id: Some("?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::Unbind(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 46, byte_offset: 368, target_rva: 0x8FB60, target_id: Some("?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::FreeEndpoint(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 47, byte_offset: 376, target_rva: 0x93E40, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 48, byte_offset: 384, target_rva: 0x99A30, target_id: Some("?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::SetEndpoint(unsigned short *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 49, byte_offset: 392, target_rva: 0x98A10, target_id: Some("?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_FAST_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 50, byte_offset: 400, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 51, byte_offset: 408, target_rva: 0x92430, target_id: Some("?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::CopyBindingHandleWithFailurePath(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 52, byte_offset: 416, target_rva: 0xC2DE0, target_id: Some("?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::RollbackBindingCopy(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 53, byte_offset: 424, target_rva: 0x989D0, target_id: Some("?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CommitBindingCopy(class LRPC_BASE_BINDING_HANDLE *, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 54, byte_offset: 432, target_rva: 0x97D10, target_id: Some("?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CopyBindingHandleWithoutFailurePath(class LRPC_BASE_BINDING_HANDLE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 55, byte_offset: 440, target_rva: 0x8FC00, target_id: Some("?GetErrorAndErrorClass@LRPC_FAST_BINDING_HANDLE@@UEAA?AVLRPC_ERROR_CLASS@@PEAJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual class LRPC_ERROR_CLASS __cdecl LRPC_FAST_BINDING_HANDLE::GetErrorAndErrorClass(long *, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 56, byte_offset: 448, target_rva: 0x92540, target_id: Some("?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::PrepareForRetry(long, class LRPC_BIND_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 57, byte_offset: 456, target_rva: 0x748F0, target_id: Some("?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::AbortAssociation(long, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 58, byte_offset: 464, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 59, byte_offset: 472, target_rva: 0x901F0, target_id: Some("?CallStateChangeNotify@LRPC_FAST_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4700, slot: 60, byte_offset: 480, target_rva: 0x94510, target_id: Some("?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::AssociationReady(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 1, byte_offset: 8, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 3, byte_offset: 24, target_rva: 0x989E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 4, byte_offset: 32, target_rva: 0x9BBF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 5, byte_offset: 40, target_rva: 0xA8140, target_id: Some("?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z"), target_name: Some("public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 6, byte_offset: 48, target_rva: 0x12BA0, target_id: Some("?Abort@WS_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 7, byte_offset: 56, target_rva: 0xCE7D0, target_id: Some("?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE48E8, slot: 8, byte_offset: 64, target_rva: 0xCE5E0, target_id: Some("?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::RestoreKeepAlivesIfNecessary(void *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 1, byte_offset: 8, target_rva: 0x927E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 5, byte_offset: 40, target_rva: 0xC3250, target_id: Some("?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CAUSAL_FLOW::SetFlowOutOfSync(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4930, slot: 6, byte_offset: 48, target_rva: 0x9E640, target_id: Some("?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CAUSAL_FLOW::SendNextCalls(class LRPC_BASE_CCALL *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4998, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4998, slot: 1, byte_offset: 8, target_rva: 0x96670, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4998, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4998, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4998, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 1, byte_offset: 8, target_rva: 0x97E70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 5, byte_offset: 40, target_rva: 0xC31F0, target_id: Some("?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z"), target_name: Some("public: virtual void __cdecl LRPC_CAUSAL_FLOW::SetFlowOutOfSync(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE49C0, slot: 6, byte_offset: 48, target_rva: 0x22EA0, target_id: Some("?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_CAUSAL_FLOW::SendNextCalls(class LRPC_BASE_CCALL *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4C10, slot: 0, byte_offset: 0, target_rva: 0xC4CD0, target_id: Some("?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4C18, slot: 0, byte_offset: 0, target_rva: 0xA0A30, target_id: Some("?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ"), target_name: Some("public: virtual class NDR_POINTER_QUEUE_ELEMENT * __cdecl NONOICF_POINTER_QUEUE_STATE::Allocate(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4C18, slot: 1, byte_offset: 8, target_rva: 0xA4980, target_id: Some("?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z"), target_name: Some("public: virtual void __cdecl NONOICF_POINTER_QUEUE_STATE::Free(class NDR_POINTER_QUEUE_ELEMENT *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CB0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CB0, slot: 1, byte_offset: 8, target_rva: 0xA29B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CB0, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CB0, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CB0, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CD8, slot: 0, byte_offset: 0, target_rva: 0xC79A0, target_id: Some("?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CE0, slot: 0, byte_offset: 0, target_rva: 0xA9610, target_id: Some("?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SERVER_PIPE_SENDER::KillPipe(long, int, int *, class LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CE0, slot: 1, byte_offset: 8, target_rva: 0xBD8B0, target_id: Some("?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z"), target_name: Some("private: virtual int __cdecl LRPC_SERVER_PIPE_SENDER::CanSendThisBuffer(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CE0, slot: 2, byte_offset: 16, target_rva: 0xBDA80, target_id: Some("?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_SERVER_PIPE_SENDER::PreinitRequestAlpcHeaders(struct _LRPC_REQUEST_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CE0, slot: 3, byte_offset: 24, target_rva: 0xBD8E0, target_id: Some("?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_SERVER_PIPE_SENDER::HandlePipeAckBuffer(struct _LRPC_PIPE_ACK *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CE0, slot: 4, byte_offset: 32, target_rva: 0xBD810, target_id: Some("?AllocateSentPipeChunkInfo@LRPC_SERVER_PIPE_SENDER@@EEAAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@_KKPEAX@Z"), target_name: Some("private: virtual class LRPC_SENT_PIPE_BUFFER_INFO * __cdecl LRPC_SERVER_PIPE_SENDER::AllocateSentPipeChunkInfo(uint64_t, unsigned long, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4CE0, slot: 5, byte_offset: 40, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D40, slot: 0, byte_offset: 0, target_rva: 0xBD9E0, target_id: Some("?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_PIPE_RECEIVER::KillPipe(long, int, int *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D40, slot: 1, byte_offset: 8, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D50, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D50, slot: 1, byte_offset: 8, target_rva: 0xACA00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D50, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D50, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D50, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D50, slot: 5, byte_offset: 40, target_rva: 0xA0B50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 1, byte_offset: 8, target_rva: 0x9CA90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 5, byte_offset: 40, target_rva: 0x95870, target_id: Some("?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 6, byte_offset: 48, target_rva: 0xADED0, target_id: Some("?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStopAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 7, byte_offset: 56, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 8, byte_offset: 64, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 9, byte_offset: 72, target_rva: 0x99E40, target_id: Some("?CompleteListen@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::CompleteListen(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 10, byte_offset: 80, target_rva: 0xA3690, target_id: Some("?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CompleteListenAbort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 11, byte_offset: 88, target_rva: 0x10AE0, target_id: Some("?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 12, byte_offset: 96, target_rva: 0xADEF0, target_id: Some("?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStoppedListening(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 13, byte_offset: 104, target_rva: 0xB94A0, target_id: Some("?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 14, byte_offset: 112, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 15, byte_offset: 120, target_rva: 0x9DEE0, target_id: Some("?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 16, byte_offset: 128, target_rva: 0x99F10, target_id: Some("?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupIdleSContexts(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 17, byte_offset: 136, target_rva: 0x9C800, target_id: Some("?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ"), target_name: Some("public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl LRPC_ADDRESS::GetNetworkAddressVector(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 18, byte_offset: 144, target_rva: 0xACE80, target_id: Some("?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupSparsePipes(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 19, byte_offset: 152, target_rva: 0x968C0, target_id: Some("?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CheckCompletionListUsage(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 20, byte_offset: 160, target_rva: 0x9E820, target_id: Some("?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::PrepareDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 21, byte_offset: 168, target_rva: 0xA4A70, target_id: Some("?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 22, byte_offset: 176, target_rva: 0xADE60, target_id: Some("?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4D80, slot: 23, byte_offset: 184, target_rva: 0xAD230, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_ADDRESS_AVRF::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 1, byte_offset: 8, target_rva: 0x7970, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 2, byte_offset: 16, target_rva: 0x4680, target_id: Some("?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 3, byte_offset: 24, target_rva: 0xA3EC0, target_id: Some("?FreeObject@OSF_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 5, byte_offset: 40, target_rva: 0xB2CD0, target_id: Some("?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 6, byte_offset: 48, target_rva: 0xB2AA0, target_id: Some("?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 7, byte_offset: 56, target_rva: 0xB2790, target_id: Some("?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 8, byte_offset: 64, target_rva: 0xB0610, target_id: Some("?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 9, byte_offset: 72, target_rva: 0x9B850, target_id: Some("?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 10, byte_offset: 80, target_rva: 0x8E040, target_id: Some("?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 12, byte_offset: 96, target_rva: 0xB1C00, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 13, byte_offset: 104, target_rva: 0xB2450, target_id: Some("?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 14, byte_offset: 112, target_rva: 0xB16A0, target_id: Some("?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 15, byte_offset: 120, target_rva: 0x6C20, target_id: Some("?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 16, byte_offset: 128, target_rva: 0xB1640, target_id: Some("?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 17, byte_offset: 136, target_rva: 0xB26A0, target_id: Some("?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 21, byte_offset: 168, target_rva: 0xB0990, target_id: Some("?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 23, byte_offset: 184, target_rva: 0xB0970, target_id: Some("?Cancel@OSF_CCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 26, byte_offset: 208, target_rva: 0x5A70, target_id: Some("?IssueNotification@OSF_CCALL@@EEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("private: virtual int __cdecl OSF_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 27, byte_offset: 216, target_rva: 0xB1C10, target_id: Some("?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 28, byte_offset: 224, target_rva: 0xB1C30, target_id: Some("?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 29, byte_offset: 232, target_rva: 0xB2E70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 30, byte_offset: 240, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 31, byte_offset: 248, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 32, byte_offset: 256, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 33, byte_offset: 264, target_rva: 0xB1670, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 34, byte_offset: 272, target_rva: 0xA29A0, target_id: Some("?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4E40, slot: 35, byte_offset: 280, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 1, byte_offset: 8, target_rva: 0x7A80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 2, byte_offset: 16, target_rva: 0x784F0, target_id: Some("?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 3, byte_offset: 24, target_rva: 0x99CB0, target_id: Some("?FreeObject@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 4, byte_offset: 32, target_rva: 0x1DD10, target_id: Some("?RemoveReference@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 5, byte_offset: 40, target_rva: 0xB7110, target_id: Some("?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 6, byte_offset: 48, target_rva: 0x78F30, target_id: Some("?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 7, byte_offset: 56, target_rva: 0xB6F70, target_id: Some("?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 8, byte_offset: 64, target_rva: 0xB3E70, target_id: Some("?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 9, byte_offset: 72, target_rva: 0xB3D10, target_id: Some("?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 10, byte_offset: 80, target_rva: 0xB7650, target_id: Some("?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 11, byte_offset: 88, target_rva: 0xB3BB0, target_id: Some("?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 12, byte_offset: 96, target_rva: 0xB1C00, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 13, byte_offset: 104, target_rva: 0x9EF80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 14, byte_offset: 112, target_rva: 0xB6440, target_id: Some("?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 15, byte_offset: 120, target_rva: 0x98FE0, target_id: Some("?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 16, byte_offset: 128, target_rva: 0xB5FA0, target_id: Some("?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 17, byte_offset: 136, target_rva: 0xB6EB0, target_id: Some("?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 19, byte_offset: 152, target_rva: 0x907F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 21, byte_offset: 168, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 23, byte_offset: 184, target_rva: 0xB4840, target_id: Some("?Cancel@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 24, byte_offset: 192, target_rva: 0xB76F0, target_id: Some("?TestCancel@OSF_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl OSF_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 25, byte_offset: 200, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 26, byte_offset: 208, target_rva: 0xB9790, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 27, byte_offset: 216, target_rva: 0xB6A40, target_id: Some("?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 28, byte_offset: 224, target_rva: 0xB6A60, target_id: Some("?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 29, byte_offset: 232, target_rva: 0xB2E70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 30, byte_offset: 240, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 31, byte_offset: 248, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 32, byte_offset: 256, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 33, byte_offset: 264, target_rva: 0xB1670, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 34, byte_offset: 272, target_rva: 0xA5E20, target_id: Some("?InquireProcNum@OSF_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 35, byte_offset: 280, target_rva: 0x8E5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 36, byte_offset: 288, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 37, byte_offset: 296, target_rva: 0xB6420, target_id: Some("?GetAssociationID@OSF_SCALL@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl OSF_SCALL::GetAssociationID(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 38, byte_offset: 304, target_rva: 0xB6BA0, target_id: Some("?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 39, byte_offset: 312, target_rva: 0xB6AB0, target_id: Some("?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 40, byte_offset: 320, target_rva: 0x13E80, target_id: Some("?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 41, byte_offset: 328, target_rva: 0x5EF0, target_id: Some("?ImpersonateClient@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 42, byte_offset: 336, target_rva: 0x78E00, target_id: Some("?RevertToSelf@OSF_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 43, byte_offset: 344, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 44, byte_offset: 352, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 45, byte_offset: 360, target_rva: 0xA29F0, target_id: Some("?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 46, byte_offset: 368, target_rva: 0xB7700, target_id: Some("?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 47, byte_offset: 376, target_rva: 0x9E600, target_id: Some("?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 48, byte_offset: 384, target_rva: 0x9BC90, target_id: Some("?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 49, byte_offset: 392, target_rva: 0x3D490, target_id: Some("?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 50, byte_offset: 400, target_rva: 0xB6A80, target_id: Some("?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 51, byte_offset: 408, target_rva: 0xB6A00, target_id: Some("?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 52, byte_offset: 416, target_rva: 0x94D80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 53, byte_offset: 424, target_rva: 0x14B60, target_id: Some("?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 54, byte_offset: 432, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 55, byte_offset: 440, target_rva: 0xB5EE0, target_id: Some("?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 56, byte_offset: 448, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 57, byte_offset: 456, target_rva: 0xA47D0, target_id: Some("?GetAuthorizationContext@OSF_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 58, byte_offset: 464, target_rva: 0xB7790, target_id: Some("?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 59, byte_offset: 472, target_rva: 0xB76D0, target_id: Some("?SetTransportOption@OSF_SCALL@@UEAAXK_K@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 60, byte_offset: 480, target_rva: 0xB6C00, target_id: Some("?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 61, byte_offset: 488, target_rva: 0x9B6A0, target_id: Some("?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE4F60, slot: 62, byte_offset: 496, target_rva: 0x9CCD0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5180, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5180, slot: 1, byte_offset: 8, target_rva: 0x927E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5180, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5180, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5180, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE51A8, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51A8, slot: 1, byte_offset: 8, target_rva: 0xBD750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51A8, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51A8, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51A8, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE51D0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51D0, slot: 1, byte_offset: 8, target_rva: 0xBE2C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51D0, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51D0, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE51D0, slot: 4, byte_offset: 32, target_rva: 0x2AED0, target_id: Some("?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CASSOCIATION::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE51F8, slot: 0, byte_offset: 0, target_rva: 0xBD9E0, target_id: Some("?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_PIPE_RECEIVER::KillPipe(long, int, int *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE51F8, slot: 1, byte_offset: 8, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5208, slot: 0, byte_offset: 0, target_rva: 0xA20E0, target_id: Some("?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_PIPE_SENDER::KillPipe(long, int, int *, class LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5208, slot: 1, byte_offset: 8, target_rva: 0xBD880, target_id: Some("?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z"), target_name: Some("protected: virtual int __cdecl LRPC_PIPE_SENDER::CanSendThisBuffer(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5208, slot: 2, byte_offset: 16, target_rva: 0xBDA60, target_id: Some("?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_PIPE_SENDER::PreinitRequestAlpcHeaders(struct _LRPC_REQUEST_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5208, slot: 3, byte_offset: 24, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5208, slot: 4, byte_offset: 32, target_rva: 0xBD780, target_id: Some("?AllocateSentPipeChunkInfo@LRPC_PIPE_SENDER@@EEAAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@_KKPEAX@Z"), target_name: Some("private: virtual class LRPC_SENT_PIPE_BUFFER_INFO * __cdecl LRPC_PIPE_SENDER::AllocateSentPipeChunkInfo(uint64_t, unsigned long, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5208, slot: 5, byte_offset: 40, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5238, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5238, slot: 1, byte_offset: 8, target_rva: 0xBF010, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5238, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5238, slot: 3, byte_offset: 24, target_rva: 0x927B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5238, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 1, byte_offset: 8, target_rva: 0x923B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 3, byte_offset: 24, target_rva: 0x6AFC0, target_id: Some("?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 4, byte_offset: 32, target_rva: 0x1EE90, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 5, byte_offset: 40, target_rva: 0xBF260, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 6, byte_offset: 48, target_rva: 0xC0090, target_id: Some("?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 7, byte_offset: 56, target_rva: 0xBFE20, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 8, byte_offset: 64, target_rva: 0xBF260, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 9, byte_offset: 72, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 10, byte_offset: 80, target_rva: 0x15D30, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 11, byte_offset: 88, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 12, byte_offset: 96, target_rva: 0x91BD0, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 13, byte_offset: 104, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 14, byte_offset: 112, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 16, byte_offset: 128, target_rva: 0xBF410, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 17, byte_offset: 136, target_rva: 0xBFC10, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 18, byte_offset: 144, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 19, byte_offset: 152, target_rva: 0x9CC20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 20, byte_offset: 160, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 21, byte_offset: 168, target_rva: 0x42940, target_id: Some("?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 22, byte_offset: 176, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 23, byte_offset: 184, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 24, byte_offset: 192, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 25, byte_offset: 200, target_rva: 0xBF3F0, target_id: Some("?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeAPCInfo(struct RPC_APC_INFO *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 26, byte_offset: 208, target_rva: 0x747F0, target_id: Some("?IssueNotification@LRPC_FAST_BIND_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_FAST_BIND_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 27, byte_offset: 216, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 28, byte_offset: 224, target_rva: 0xAD180, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 29, byte_offset: 232, target_rva: 0x989B0, target_id: Some("?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 30, byte_offset: 240, target_rva: 0x98600, target_id: Some("?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 31, byte_offset: 248, target_rva: 0x8D8D0, target_id: Some("?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 32, byte_offset: 256, target_rva: 0x8FEF0, target_id: Some("?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 33, byte_offset: 264, target_rva: 0xB1670, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 34, byte_offset: 272, target_rva: 0x91BB0, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 35, byte_offset: 280, target_rva: 0x93E20, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 36, byte_offset: 288, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 37, byte_offset: 296, target_rva: 0x75380, target_id: Some("?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 38, byte_offset: 304, target_rva: 0x22520, target_id: Some("?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BIND_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 39, byte_offset: 312, target_rva: 0x9C810, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 40, byte_offset: 320, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 41, byte_offset: 328, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 42, byte_offset: 336, target_rva: 0x75430, target_id: Some("?ActualCancelCall@LRPC_FAST_BIND_CCALL@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 43, byte_offset: 344, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 44, byte_offset: 352, target_rva: 0xB1690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 45, byte_offset: 360, target_rva: 0xBF5C0, target_id: Some("?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ"), target_name: Some("protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 46, byte_offset: 368, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 47, byte_offset: 376, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 48, byte_offset: 384, target_rva: 0x91F10, target_id: Some("?NotifyPreStateChange@LRPC_FAST_BIND_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_BIND_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 49, byte_offset: 392, target_rva: 0x92360, target_id: Some("?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 50, byte_offset: 400, target_rva: 0x747A0, target_id: Some("?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 51, byte_offset: 408, target_rva: 0x98A10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 52, byte_offset: 416, target_rva: 0xC2EF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 53, byte_offset: 424, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5260, slot: 54, byte_offset: 432, target_rva: 0xC2FC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5418, slot: 0, byte_offset: 0, target_rva: 0xC4220, target_id: Some("?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5420, slot: 0, byte_offset: 0, target_rva: 0xC7C10, target_id: Some("?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5428, slot: 0, byte_offset: 0, target_rva: 0xC8540, target_id: Some("?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_CONVERT_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 0, byte_offset: 0, target_rva: 0xCB220, target_id: Some("?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ"), target_name: Some("public: virtual struct _NDR_PIPE_DESC * __cdecl NDR_PIPE_HELPER32::GetPipeDesc(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 1, byte_offset: 8, target_rva: 0xCB270, target_id: Some("?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::InitParamEnum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 2, byte_offset: 16, target_rva: 0xCB230, target_id: Some("?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::GotoNextParam(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 3, byte_offset: 24, target_rva: 0xCB1A0, target_id: Some("?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl NDR_PIPE_HELPER32::GetParamPipeFlags(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 4, byte_offset: 32, target_rva: 0xCB200, target_id: Some("?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ"), target_name: Some("public: virtual unsigned char const * __cdecl NDR_PIPE_HELPER32::GetParamTypeFormat(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 5, byte_offset: 40, target_rva: 0xCB180, target_id: Some("?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ"), target_name: Some("public: virtual char * __cdecl NDR_PIPE_HELPER32::GetParamArgument(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 6, byte_offset: 48, target_rva: 0xCB290, target_id: Some("?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::InitPipeStateWithType(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 7, byte_offset: 56, target_rva: 0xCB3D0, target_id: Some("?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::MarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 8, byte_offset: 64, target_rva: 0xCCA90, target_id: Some("?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::UnmarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 9, byte_offset: 72, target_rva: 0xCAFF0, target_id: Some("?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::BufferSizeType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 10, byte_offset: 80, target_rva: 0xCB0D0, target_id: Some("?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::ConvertType(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 11, byte_offset: 88, target_rva: 0xCAFB0, target_id: Some("?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::BufferSizeChunkCounter(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 12, byte_offset: 96, target_rva: 0xCC9F0, target_id: Some("?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::UnmarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 13, byte_offset: 104, target_rva: 0xCB350, target_id: Some("?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::MarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 14, byte_offset: 112, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 15, byte_offset: 120, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 16, byte_offset: 128, target_rva: 0xCCB60, target_id: Some("?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::VerifyChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5430, slot: 17, byte_offset: 136, target_rva: 0xCB260, target_id: Some("?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::HasChunkTailCounter(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 1, byte_offset: 8, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 3, byte_offset: 24, target_rva: 0xCE5C0, target_id: Some("?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CLIENT_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 4, byte_offset: 32, target_rva: 0xAA7C0, target_id: Some("?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CLIENT_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 5, byte_offset: 40, target_rva: 0xA8140, target_id: Some("?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z"), target_name: Some("public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 6, byte_offset: 48, target_rva: 0x12BA0, target_id: Some("?Abort@WS_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 7, byte_offset: 56, target_rva: 0xCE7D0, target_id: Some("?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE54C0, slot: 8, byte_offset: 64, target_rva: 0xCE5E0, target_id: Some("?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::RestoreKeepAlivesIfNecessary(void *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 0, byte_offset: 0, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 1, byte_offset: 8, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 2, byte_offset: 16, target_rva: 0x957D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 3, byte_offset: 24, target_rva: 0xA52C0, target_id: Some("?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 4, byte_offset: 32, target_rva: 0xAA7C0, target_id: Some("?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 5, byte_offset: 40, target_rva: 0xA8140, target_id: Some("?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z"), target_name: Some("public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 6, byte_offset: 48, target_rva: 0x12BA0, target_id: Some("?Abort@WS_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 7, byte_offset: 56, target_rva: 0xCE7D0, target_id: Some("?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 8, byte_offset: 64, target_rva: 0xCE5E0, target_id: Some("?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::RestoreKeepAlivesIfNecessary(void *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 9, byte_offset: 72, target_rva: 0x63360, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 10, byte_offset: 80, target_rva: 0x4B820, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 11, byte_offset: 88, target_rva: 0xA7B70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 12, byte_offset: 96, target_rva: 0x768E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 13, byte_offset: 104, target_rva: 0xCA4F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5508, slot: 14, byte_offset: 112, target_rva: 0x61B90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE5590, slot: 0, byte_offset: 0, target_rva: 0xD0E80, target_id: Some("?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE5598, slot: 0, byte_offset: 0, target_rva: 0xD0E40, target_id: Some("?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 0, byte_offset: 0, target_rva: 0xCB220, target_id: Some("?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ"), target_name: Some("public: virtual struct _NDR_PIPE_DESC * __cdecl NDR_PIPE_HELPER64::GetPipeDesc(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 1, byte_offset: 8, target_rva: 0xCB270, target_id: Some("?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::InitParamEnum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 2, byte_offset: 16, target_rva: 0xD1390, target_id: Some("?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::GotoNextParam(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 3, byte_offset: 24, target_rva: 0xD1320, target_id: Some("?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl NDR_PIPE_HELPER64::GetParamPipeFlags(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 4, byte_offset: 32, target_rva: 0xD1380, target_id: Some("?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ"), target_name: Some("public: virtual unsigned char const * __cdecl NDR_PIPE_HELPER64::GetParamTypeFormat(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 5, byte_offset: 40, target_rva: 0xD1300, target_id: Some("?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ"), target_name: Some("public: virtual char * __cdecl NDR_PIPE_HELPER64::GetParamArgument(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 6, byte_offset: 48, target_rva: 0xD13C0, target_id: Some("?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::InitPipeStateWithType(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 7, byte_offset: 56, target_rva: 0xD1530, target_id: Some("?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 8, byte_offset: 64, target_rva: 0xD1650, target_id: Some("?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::UnmarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 9, byte_offset: 72, target_rva: 0xD1230, target_id: Some("?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 10, byte_offset: 80, target_rva: 0x957D0, target_id: Some("?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::ConvertType(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 11, byte_offset: 88, target_rva: 0xD11D0, target_id: Some("?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeChunkCounter(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 12, byte_offset: 96, target_rva: 0xD15F0, target_id: Some("?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::UnmarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 13, byte_offset: 104, target_rva: 0xD1440, target_id: Some("?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 14, byte_offset: 112, target_rva: 0xD1210, target_id: Some("?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeChunkTailCounter(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 15, byte_offset: 120, target_rva: 0xD14B0, target_id: Some("?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 16, byte_offset: 128, target_rva: 0xD1710, target_id: Some("?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::VerifyChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE55A0, slot: 17, byte_offset: 136, target_rva: 0xCCB60, target_id: Some("?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::HasChunkTailCounter(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE6630, slot: 0, byte_offset: 0, target_rva: 0xD1950, target_id: Some("?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE6638, slot: 0, byte_offset: 0, target_rva: 0xD1990, target_id: Some("?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
];

/// Reads a raw function pointer from an object's primary vftable.
///
/// # Safety
/// `object` must point to a live object with a readable primary vftable,
/// and `slot` must be valid for that concrete object. This function does
/// not invent or transmute a callable signature.
pub unsafe fn raw_object_slot(object: *const c_void, slot: usize) -> Option<*const ()> {
if object.is_null() { return None; }
let table = unsafe { *(object.cast::<*const *const ()>()) };
if table.is_null() { return None; }
let target = unsafe { *table.add(slot) };
(!target.is_null()).then_some(target)
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CASSOCIATION_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_CASSOCIATION::ToStringBinding(unsigned short * *, class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CASSOCIATION_vslot_5_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl OSF_SCALL::ProcessSendComplete(long, unsigned char *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_2_ProcessSendComplete(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 3: public: virtual void __cdecl OSF_SCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl OSF_SCALL::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_SCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl OSF_SCALL::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl OSF_SCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl OSF_SCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl OSF_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl OSF_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 11: public: virtual long __cdecl OSF_SCALL::AbortAsyncCall(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_11_AbortAsyncCall(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl CALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl OSF_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl OSF_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl OSF_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl OSF_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl OSF_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 19: public: virtual int __cdecl OSF_SCALL::IsSyncCall(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_19_IsSyncCall(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: public: virtual long __cdecl OSF_SCALL::Cancel(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_23_Cancel(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 24: public: virtual unsigned int __cdecl OSF_SCALL::TestCancel(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_24_TestCancel(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 27: public: virtual long __cdecl OSF_SCALL::InqSecurityContext(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_27_InqSecurityContext(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 28: public: virtual long __cdecl OSF_SCALL::InqSecurityContextKeyInfo(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_28_InqSecurityContextKeyInfo(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_34_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl OSF_SCALL::InquireIfUuid(struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_35_InquireIfUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_36_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual unsigned long __cdecl OSF_SCALL::GetAssociationID(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_37_GetAssociationID(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 38: public: virtual void __cdecl OSF_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_38_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 39: public: virtual long __cdecl OSF_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_39_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 40: public: virtual long __cdecl OSF_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_40_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl OSF_SCALL::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_41_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl OSF_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_42_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_45_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_46_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_47_IsClientLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_48_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 49: public: virtual long __cdecl OSF_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_49_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_50_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 51: public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_51_InqClientTransportIdentity(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 52: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_52_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 52) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 53: public: virtual long __cdecl OSF_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_53_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 55: public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_55_FindOrCreateAuditCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 58: public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_58_TurnOnOffKeepAlives(this: *mut c_void, p0: i32, p1: u32, p2: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 58) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 60: public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_60_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 61: public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_61_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 61) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 62: public: virtual void __cdecl OSF_SCALL::TransFreeBuffer(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_62_TransFreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 62) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl OSF_CCALL::ProcessSendComplete(long, unsigned char *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_2_ProcessSendComplete(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 3: public: virtual void __cdecl OSF_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_CCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl OSF_CCALL::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl OSF_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl OSF_CCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl OSF_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl OSF_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl CALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl OSF_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl OSF_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl OSF_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl OSF_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl OSF_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 21: public: virtual long __cdecl OSF_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl OSF_CCALL::Cancel(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_23_Cancel(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 27: private: virtual long __cdecl OSF_CCALL::InqSecurityContext(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_27_InqSecurityContext(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 28: private: virtual long __cdecl OSF_CCALL::InqSecurityContextKeyInfo(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_28_InqSecurityContextKeyInfo(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl OSF_SCONNECTION::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_SCONNECTION::TransSend(void *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_5_TransSend(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 6: public: virtual long __cdecl OSF_SCONNECTION::TransAsyncSend(void *, unsigned int, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_6_TransAsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 7: public: virtual long __cdecl OSF_SCONNECTION::TransAsyncReceive(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_7_TransAsyncReceive(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 8: public: virtual void __cdecl OSF_SCONNECTION::TransFreeBuffer(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_8_TransFreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual void __cdecl OSF_SCONNECTION::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCONNECTION_vslot_9_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn RPCP_INTERFACE_GROUP_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn RPCP_INTERFACE_GROUP_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual void __cdecl NMP_CONNECTION::PrepareConnectionRelocation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NMP_CONNECTION_vslot_1_PrepareConnectionRelocation(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 2: public: virtual void __cdecl NMP_CONNECTION::CompleteConnectionRelocation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NMP_CONNECTION_vslot_2_CompleteConnectionRelocation(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 3: public: virtual long __cdecl NMP_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NMP_CONNECTION_vslot_3_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 4: public: virtual long __cdecl NMP_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NMP_CONNECTION_vslot_4_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 5: public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NMP_CONNECTION_vslot_5_ProcessRead(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 6: public: virtual long __cdecl NMP_CONNECTION::Abort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NMP_CONNECTION_vslot_6_Abort(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_5_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 6: public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_6_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 7: public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_7_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 13: public: virtual long __cdecl OSF_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 18: public: virtual long __cdecl OSF_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_18_BindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 20: public: virtual void __cdecl OSF_BINDING_HANDLE::BindingFree(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_20_BindingFree(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 21: public: virtual long __cdecl OSF_BINDING_HANDLE::PrepareBindingHandle(class TRANS_INFO *, class DCE_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_21_PrepareBindingHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 22: public: virtual long __cdecl OSF_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_22_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl OSF_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_23_ResolveBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 24: public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 25: public: virtual long __cdecl OSF_BINDING_HANDLE::BindingReset(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_25_BindingReset(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 26: public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_26_InquireAuthInformation(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 26) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 27: public: virtual long __cdecl BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_27_SetAuthInformation(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32, p6: *mut ::core::ffi::c_void, p7: u32, p8: u32, p9: u32, p10: u32, p11: u32, p12: *mut ::core::ffi::c_void, p13: *mut ::core::ffi::c_void, p14: i32, p15: i32, p16: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32, u32, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, i32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16) }
}

/// Slot 28: public: virtual unsigned long __cdecl OSF_BINDING_HANDLE::MapAuthenticationLevel(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(this: *mut c_void, p0: u32) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_29_SetTransportAuthentication(this: *mut c_void, p0: u32, p1: u32, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 30: public: virtual long __cdecl OSF_BINDING_HANDLE::ConstructSPN(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_30_ConstructSPN(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 31: public: virtual long __cdecl OSF_BINDING_HANDLE::InquireTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_31_InquireTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 32: public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual long __cdecl OSF_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_34_InqTransportOption(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 38: public: virtual void __cdecl OSF_BINDING_HANDLE::Unbind(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_38_Unbind(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 39: public: virtual long __cdecl OSF_BINDING_HANDLE::MarshalBindingHandleAndInterfaceForNDF(struct _RPC_CLIENT_INTERFACE *, void * *, unsigned long *, void * *, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_39_MarshalBindingHandleAndInterfaceForNDF(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 40: public: virtual unsigned long __cdecl OSF_BINDING_HANDLE::GetProtSeq(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_40_GetProtSeq(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 41: public: virtual unsigned short * const __cdecl OSF_BINDING_HANDLE::GetNetworkAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_41_GetNetworkAddress(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 42: public: virtual unsigned short * __cdecl OSF_BINDING_HANDLE::GetEndpointUnsafe(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_42_GetEndpointUnsafe(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: public: virtual unsigned short * const __cdecl OSF_BINDING_HANDLE::GetBindingOptions(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_43_GetBindingOptions(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 44: public: virtual long __cdecl OSF_BINDING_HANDLE::IsServerLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_44_IsServerLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: public: virtual void __cdecl OSF_BINDING_HANDLE::AddReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_45_AddReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: private: virtual long __cdecl LRPC_SASSOCIATION::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_vslot_5_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl LRPC_CASSOCIATION::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CASSOCIATION_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 0: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_0_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_2_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_SCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 8: public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 11: public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_11_AbortAsyncCall(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl LRPC_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 19: public: virtual int __cdecl LRPC_SCALL::IsSyncCall(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_19_IsSyncCall(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 20: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_20_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 21: public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_21_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_22_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_23_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 24: public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_24_TestCancel(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 25: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_25_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_SCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_SCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_SCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_SCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_34_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_SCALL::InquireIfUuid(struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_35_InquireIfUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_36_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual unsigned long __cdecl LRPC_SCALL::GetAssociationID(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_37_GetAssociationID(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 38: public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_38_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 39: public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_39_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 40: public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_40_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl LRPC_SCALL::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_41_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_42_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_43_ImpersonateClientContainer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 44: public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_44_RevertContainerImpersonation(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_45_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_46_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: public: virtual long __cdecl LRPC_SCALL::IsClientLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_47_IsClientLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_48_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 49: public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_49_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_50_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 52: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_52_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 52) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 53: public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_53_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 54: public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_54_ReleaseCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 54) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_56_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 59: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_59_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 59) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 60: public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_60_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 61: public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_61_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 61) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 62: private: virtual long __cdecl LRPC_SCALL::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_62_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 62) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_CCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl LRPC_CCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl LRPC_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl LRPC_BASE_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl LRPC_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_35_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 36: public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_36_IsCallbackDataPresent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual void __cdecl LRPC_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_37_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_38_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 39: public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_39_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_40_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 41: public: virtual void __cdecl LRPC_CCALL::UnregisterCallForCancels(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_41_UnregisterCallForCancels(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: private: virtual long __cdecl LRPC_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_43_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: private: virtual long __cdecl LRPC_CCALL::HandleReinitSecurityAttributes(class RPCP_ALPC_SECURITY_ATTR *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_44_HandleReinitSecurityAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_45_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 46: private: virtual long __cdecl LRPC_CCALL::HandleCallbackSequence(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_46_HandleCallbackSequence(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_47_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 49: public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_49_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 50: public: virtual long __cdecl LRPC_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_50_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 51: public: virtual long __cdecl LRPC_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_51_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_BASE_CCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl LRPC_FAST_CCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_13_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl LRPC_BASE_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl LRPC_BASE_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 18: public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_18_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_35_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_37_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual int __cdecl LRPC_BASE_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_38_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 39: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_39_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_40_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 43: private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_43_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_44_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_45_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 47: private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_47_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 48: public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_48_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn REFERENCED_CLIENT_IO_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn REFERENCED_CLIENT_IO_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl SVR_BINDING_HANDLE::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 13: public: virtual long __cdecl SVR_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl SVR_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl SVR_BINDING_HANDLE::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 18: public: virtual long __cdecl SVR_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_18_BindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 20: public: virtual void __cdecl SVR_BINDING_HANDLE::BindingFree(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_20_BindingFree(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual long __cdecl SVR_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_22_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl SVR_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_23_ResolveBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 24: public: virtual long __cdecl SVR_BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 25: public: virtual long __cdecl SVR_BINDING_HANDLE::BindingReset(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_25_BindingReset(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 26: public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_26_InquireAuthInformation(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 26) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 27: public: virtual long __cdecl BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_27_SetAuthInformation(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32, p6: *mut ::core::ffi::c_void, p7: u32, p8: u32, p9: u32, p10: u32, p11: u32, p12: *mut ::core::ffi::c_void, p13: *mut ::core::ffi::c_void, p14: i32, p15: i32, p16: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32, u32, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, i32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16) }
}

/// Slot 28: public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(this: *mut c_void, p0: u32) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_29_SetTransportAuthentication(this: *mut c_void, p0: u32, p1: u32, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 31: public: virtual long __cdecl SVR_BINDING_HANDLE::InquireTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_31_InquireTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 32: public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual long __cdecl BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_34_InqTransportOption(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_CCALL_AVRF::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl LRPC_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl LRPC_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl LRPC_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl LRPC_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 36: public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_36_IsCallbackDataPresent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual void __cdecl LRPC_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_37_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_38_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 39: public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_39_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_40_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 41: public: virtual void __cdecl LRPC_CCALL::UnregisterCallForCancels(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_41_UnregisterCallForCancels(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: private: virtual long __cdecl LRPC_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_43_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: private: virtual long __cdecl LRPC_CCALL::HandleReinitSecurityAttributes(class RPCP_ALPC_SECURITY_ATTR *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_44_HandleReinitSecurityAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_45_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 46: private: virtual long __cdecl LRPC_CCALL::HandleCallbackSequence(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_46_HandleCallbackSequence(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_47_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 49: public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_49_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 50: public: virtual long __cdecl LRPC_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_50_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 51: public: virtual long __cdecl LRPC_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_51_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_5_ServerSetupAddress(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: u32, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 6: public: virtual void __cdecl LRPC_ADDRESS::ServerStopAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_6_ServerStopAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 9: public: virtual long __cdecl LRPC_ADDRESS::CompleteListen(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_9_CompleteListen(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 10: public: virtual void __cdecl LRPC_ADDRESS::CompleteListenAbort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_10_CompleteListenAbort(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 11: public: virtual long __cdecl LRPC_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_11_ServerStartingToListen(this: *mut c_void, p0: u32, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 12: public: virtual void __cdecl LRPC_ADDRESS::ServerStoppedListening(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_12_ServerStoppedListening(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_13_InqNumberOfActiveCalls(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 15: private: virtual void __cdecl LRPC_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_15_DestroyContextHandlesForInterface(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 16: private: virtual void __cdecl LRPC_ADDRESS::CleanupIdleSContexts(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_16_CleanupIdleSContexts(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 17: public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl LRPC_ADDRESS::GetNetworkAddressVector(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_17_GetNetworkAddressVector(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 18: private: virtual void __cdecl LRPC_ADDRESS::CleanupSparsePipes(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_18_CleanupSparsePipes(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 19: public: virtual void __cdecl LRPC_ADDRESS::CheckCompletionListUsage(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_19_CheckCompletionListUsage(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 20: public: virtual long __cdecl LRPC_ADDRESS::PrepareDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_20_PrepareDeactivateAddress(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 21: public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_21_CommitDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_22_RevertDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: private: virtual long __cdecl LRPC_ADDRESS::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_23_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_SCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 8: public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 11: public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_11_AbortAsyncCall(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl LRPC_SCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 16: public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 24: public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_24_TestCancel(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 29: public: virtual long __cdecl LRPC_SCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_SCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_SCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_SCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_34_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual unsigned long __cdecl LRPC_SCALL::GetAssociationID(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_37_GetAssociationID(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 38: public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_38_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 39: public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_39_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 40: public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_40_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl LRPC_SCALL_AVRF::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_41_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_42_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_43_ImpersonateClientContainer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 44: public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_44_RevertContainerImpersonation(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_45_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_46_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_48_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 49: public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_49_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_50_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 53: public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_53_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 54: public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_54_ReleaseCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 54) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 60: public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_60_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 61: public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_61_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 61) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 62: private: virtual long __cdecl LRPC_SCALL_AVRF::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_62_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 62) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 14: public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl LRPC_BASE_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_37_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual int __cdecl LRPC_BASE_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_38_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 39: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_39_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_40_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 43: private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_43_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_45_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 47: private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_47_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_5_ServerSetupAddress(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: u32, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 6: public: virtual void __cdecl OSF_ADDRESS::ServerStopAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_6_ServerStopAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 7: public: virtual void __cdecl OSF_ADDRESS::PnpNotify(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_7_PnpNotify(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 9: public: virtual long __cdecl OSF_ADDRESS::CompleteListen(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_9_CompleteListen(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 10: public: virtual void __cdecl OSF_ADDRESS::CompleteListenAbort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_10_CompleteListenAbort(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 11: public: virtual long __cdecl OSF_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_11_ServerStartingToListen(this: *mut c_void, p0: u32, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 12: public: virtual void __cdecl OSF_ADDRESS::ServerStoppedListening(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_12_ServerStoppedListening(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_13_InqNumberOfActiveCalls(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 15: public: virtual void __cdecl OSF_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_15_DestroyContextHandlesForInterface(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 17: public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl OSF_ADDRESS::GetNetworkAddressVector(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_17_GetNetworkAddressVector(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 20: public: virtual long __cdecl OSF_ADDRESS::PrepareDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_20_PrepareDeactivateAddress(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 21: public: virtual void __cdecl OSF_ADDRESS::CommitDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_21_CommitDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl OSF_ADDRESS::RevertDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_22_RevertDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: public: virtual unsigned int __cdecl OSF_ADDRESS::TransSecondarySize(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_23_TransSecondarySize(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 24: public: virtual long __cdecl OSF_ADDRESS::TransSecondary(unsigned char *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_24_TransSecondary(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 0: public: virtual void __cdecl NDR_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual class NDR_POINTER_QUEUE_ELEMENT * __cdecl OICF_POINTER_QUEUE_STATE::Allocate(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OICF_POINTER_QUEUE_STATE_vslot_0_Allocate(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual void __cdecl OICF_POINTER_QUEUE_STATE::Free(class NDR_POINTER_QUEUE_ELEMENT *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OICF_POINTER_QUEUE_STATE_vslot_1_Free(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_FREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_FREE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR64_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR64_FREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_FREE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual int __cdecl LRPC_CCALLBACK::IsLargeBufferInGetBuffer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALLBACK_vslot_0_IsLargeBufferInGetBuffer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual long __cdecl LRPC_CCALLBACK::ReplyWithLargeData(unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALLBACK_vslot_1_ReplyWithLargeData(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual long __cdecl LRPC_CCALLBACK::ReplyWithSmallData(struct _LRPC_REQUEST_MESSAGE *, struct _LRPC_RESPONSE_MESSAGE *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALLBACK_vslot_2_ReplyWithSmallData(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 3: public: virtual void __cdecl LRPC_CCALLBACK::PreDispatch(union _LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALLBACK_vslot_3_PreDispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl LRPC_CCALLBACK::PostDispatch(union _LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALLBACK_vslot_4_PostDispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 5: public: virtual long __cdecl LRPC_CCALLBACK::DealWithLargeResponse(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALLBACK_vslot_5_DealWithLargeResponse(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual int __cdecl LRPC_SCALLBACK::IsLargeBufferInGetBuffer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALLBACK_vslot_0_IsLargeBufferInGetBuffer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual long __cdecl LRPC_SCALLBACK::ReplyWithLargeData(unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALLBACK_vslot_1_ReplyWithLargeData(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual long __cdecl LRPC_SCALLBACK::ReplyWithSmallData(struct _LRPC_REQUEST_MESSAGE *, struct _LRPC_RESPONSE_MESSAGE *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALLBACK_vslot_2_ReplyWithSmallData(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 5: public: virtual long __cdecl LRPC_SCALLBACK::DealWithLargeResponse(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALLBACK_vslot_5_DealWithLargeResponse(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl LRPC_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 18: public: virtual long __cdecl LRPC_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_18_BindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 20: public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::BindingFree(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_20_BindingFree(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BINDING_HANDLE::PrepareBindingHandle(class TRANS_INFO *, class DCE_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_21_PrepareBindingHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 22: public: virtual long __cdecl LRPC_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_22_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_23_ResolveBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 24: public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 25: public: virtual long __cdecl LRPC_BINDING_HANDLE::BindingReset(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_25_BindingReset(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 26: public: virtual struct CLIENT_AUTH_INFO * __cdecl LRPC_BINDING_HANDLE::InquireAuthInformation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_26_InquireAuthInformation(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 26) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 27: public: virtual long __cdecl LRPC_BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_27_SetAuthInformation(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32, p6: *mut ::core::ffi::c_void, p7: u32, p8: u32, p9: u32, p10: u32, p11: u32, p12: *mut ::core::ffi::c_void, p13: *mut ::core::ffi::c_void, p14: i32, p15: i32, p16: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32, u32, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, i32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16) }
}

/// Slot 28: public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(this: *mut c_void, p0: u32) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_29_SetTransportAuthentication(this: *mut c_void, p0: u32, p1: u32, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 31: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InquireTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_31_InquireTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 32: public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_34_InqTransportOption(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 40: public: virtual unsigned long __cdecl LRPC_BASE_BINDING_HANDLE::GetProtSeq(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_40_GetProtSeq(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 41: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_41_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 42: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_42_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_43_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual void __cdecl LRPC_BINDING_HANDLE::Unbind(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_45_Unbind(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual void __cdecl LRPC_BINDING_HANDLE::FreeEndpoint(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_46_FreeEndpoint(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 47: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_47_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 48: public: virtual void __cdecl LRPC_BINDING_HANDLE::SetEndpoint(unsigned short *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_48_SetEndpoint(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_50_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 51: public: virtual long __cdecl LRPC_BINDING_HANDLE::CopyBindingHandleWithFailurePath(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_51_CopyBindingHandleWithFailurePath(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 52: public: virtual void __cdecl LRPC_BINDING_HANDLE::RollbackBindingCopy(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_52_RollbackBindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 52) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 53: public: virtual void __cdecl LRPC_BINDING_HANDLE::CommitBindingCopy(class LRPC_BASE_BINDING_HANDLE *, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_53_CommitBindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 56: public: virtual long __cdecl LRPC_BINDING_HANDLE::PrepareForRetry(long, class LRPC_BIND_CCALL *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_56_PrepareForRetry(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 57: public: virtual void __cdecl LRPC_BINDING_HANDLE::AbortAssociation(long, class LRPC_BASE_CCALL *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_57_AbortAssociation(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 57) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 58: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_58_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 58) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 60: private: virtual void __cdecl LRPC_BINDING_HANDLE::AssociationReady(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_BINDING_HANDLE_vslot_60_AssociationReady(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCONNECTION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl OSF_CCONNECTION::ProcessSendComplete(long, unsigned char *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCONNECTION_vslot_2_ProcessSendComplete(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCONNECTION_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 0: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_0_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_2_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 6: public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 15: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 20: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_20_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 22: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_22_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_23_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 24: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_24_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 25: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeAPCInfo(struct RPC_APC_INFO *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_25_FreeAPCInfo(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_35_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 36: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_36_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_37_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual int __cdecl LRPC_BIND_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_38_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 39: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_39_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_41_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_45_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 46: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_46_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 47: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_47_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 49: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_49_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 50: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_50_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 51: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_51_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_SCALL_BROKEN_FLOW::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 8: public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 11: public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_11_AbortAsyncCall(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl LRPC_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 16: public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 24: public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_24_TestCancel(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 29: public: virtual long __cdecl LRPC_SCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_SCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_SCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_SCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_34_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual unsigned long __cdecl LRPC_SCALL::GetAssociationID(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_37_GetAssociationID(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 38: public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_38_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 39: public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_39_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 40: public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_40_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl LRPC_SCALL::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_41_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_42_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_43_ImpersonateClientContainer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 44: public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_44_RevertContainerImpersonation(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_45_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_46_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_48_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 49: public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_49_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_50_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 53: public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_53_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 54: public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_54_ReleaseCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 54) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 60: public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_60_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 61: public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_61_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 61) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCAUSAL_FLOW_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCAUSAL_FLOW_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 0: public: virtual void __cdecl NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void * __cdecl NDR_MINICOMPUTE_QUEUE::Allocate(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_MINICOMPUTE_QUEUE_vslot_0_Allocate(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual void __cdecl NDR_MINICOMPUTE_QUEUE::Free(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_MINICOMPUTE_QUEUE_vslot_1_Free(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_PFNFREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PFNFREE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: public: virtual void __cdecl NDR_PFNFREE_POINTER_QUEUE_ELEMENT::Print(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PFNFREE_POINTER_QUEUE_ELEMENT_vslot_1_Print(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 8: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_8_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_9_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 10: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_10_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 11: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_11_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_17_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 18: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_18_BindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 19: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_19_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 20: public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::BindingFree(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_20_BindingFree(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_22_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_23_ResolveBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 24: public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_24_InquireDynamicEndpoint(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 25: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::BindingReset(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_25_BindingReset(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 26: public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_26_InquireAuthInformation(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 26) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 27: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_27_SetAuthInformation(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32, p6: *mut ::core::ffi::c_void, p7: u32, p8: u32, p9: u32, p10: u32, p11: u32, p12: *mut ::core::ffi::c_void, p13: *mut ::core::ffi::c_void, p14: i32, p15: i32, p16: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32, u32, u32, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, i32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16) }
}

/// Slot 28: public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_28_MapAuthenticationLevel(this: *mut c_void, p0: u32) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_29_SetTransportAuthentication(this: *mut c_void, p0: u32, p1: u32, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 31: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InquireTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_31_InquireTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 32: public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_32_ReAcquireCredentialsIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_34_InqTransportOption(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 37: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::Bind(struct _RPC_ASYNC_STATE *, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_37_Bind(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 39: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_39_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: public: virtual unsigned long __cdecl LRPC_BASE_BINDING_HANDLE::GetProtSeq(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_40_GetProtSeq(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 42: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_42_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::Unbind(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_45_Unbind(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::FreeEndpoint(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_46_FreeEndpoint(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 47: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_47_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 48: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::SetEndpoint(unsigned short *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_48_SetEndpoint(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_50_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 51: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::CopyBindingHandleWithFailurePath(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_51_CopyBindingHandleWithFailurePath(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 52: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::RollbackBindingCopy(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_52_RollbackBindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 52) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 53: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CommitBindingCopy(class LRPC_BASE_BINDING_HANDLE *, void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_53_CommitBindingCopy(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 54: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CopyBindingHandleWithoutFailurePath(class LRPC_BASE_BINDING_HANDLE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_54_CopyBindingHandleWithoutFailurePath(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 54) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::PrepareForRetry(long, class LRPC_BIND_CCALL *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_56_PrepareForRetry(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 57: public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::AbortAssociation(long, class LRPC_BASE_CCALL *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_57_AbortAssociation(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 57) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 58: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_58_abi_equivalent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 58) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 60: private: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::AssociationReady(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BINDING_HANDLE_vslot_60_AssociationReady(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_CLIENT_CONNECTION_vslot_5_ProcessRead(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 6: public: virtual long __cdecl WS_CONNECTION::Abort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_CLIENT_CONNECTION_vslot_6_Abort(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 7: public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_CLIENT_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32, p2: u32, p3: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 8: public: virtual long __cdecl WS_CONNECTION::RestoreKeepAlivesIfNecessary(void *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_CLIENT_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CAUSAL_FLOW_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CAUSAL_FLOW_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual void __cdecl LRPC_FAST_CAUSAL_FLOW::SetFlowOutOfSync(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CAUSAL_FLOW_vslot_5_SetFlowOutOfSync(this: *mut c_void, p0: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_FAST_CAUSAL_FLOW::SendNextCalls(class LRPC_BASE_CCALL *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CAUSAL_FLOW_vslot_6_SendNextCalls(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ASSOCIATION_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CAUSAL_FLOW_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CAUSAL_FLOW_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual void __cdecl LRPC_CAUSAL_FLOW::SetFlowOutOfSync(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CAUSAL_FLOW_vslot_5_SetFlowOutOfSync(this: *mut c_void, p0: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_CAUSAL_FLOW::SendNextCalls(class LRPC_BASE_CCALL *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CAUSAL_FLOW_vslot_6_SendNextCalls(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 0: public: virtual void __cdecl NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual class NDR_POINTER_QUEUE_ELEMENT * __cdecl NONOICF_POINTER_QUEUE_STATE::Allocate(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NONOICF_POINTER_QUEUE_STATE_vslot_0_Allocate(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual void __cdecl NONOICF_POINTER_QUEUE_STATE::Free(class NDR_POINTER_QUEUE_ELEMENT *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NONOICF_POINTER_QUEUE_STATE_vslot_1_Free(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NORMALIZATION_SID_IO_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NORMALIZATION_SID_IO_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 0: public: virtual void __cdecl NDR_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl LRPC_SERVER_PIPE_SENDER::KillPipe(long, int, int *, class LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, struct _LIST_ENTRY *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_PIPE_vslot_0_KillPipe(this: *mut c_void, p0: i32, p1: i32, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 1: private: virtual int __cdecl LRPC_SERVER_PIPE_SENDER::CanSendThisBuffer(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_PIPE_vslot_1_CanSendThisBuffer(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: private: virtual void __cdecl LRPC_SERVER_PIPE_SENDER::PreinitRequestAlpcHeaders(struct _LRPC_REQUEST_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_PIPE_vslot_2_PreinitRequestAlpcHeaders(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: private: virtual long __cdecl LRPC_SERVER_PIPE_SENDER::HandlePipeAckBuffer(struct _LRPC_PIPE_ACK *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_PIPE_vslot_3_HandlePipeAckBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl LRPC_PIPE_RECEIVER::KillPipe(long, int, int *, struct _LIST_ENTRY *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_IN_PIPE_vslot_0_KillPipe(this: *mut c_void, p0: i32, p1: i32, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl LRPC_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_5_ServerSetupAddress(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: u32, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 6: public: virtual void __cdecl LRPC_ADDRESS::ServerStopAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_6_ServerStopAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 9: public: virtual long __cdecl LRPC_ADDRESS::CompleteListen(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_9_CompleteListen(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 10: public: virtual void __cdecl LRPC_ADDRESS::CompleteListenAbort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_10_CompleteListenAbort(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 11: public: virtual long __cdecl LRPC_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_11_ServerStartingToListen(this: *mut c_void, p0: u32, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 12: public: virtual void __cdecl LRPC_ADDRESS::ServerStoppedListening(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_12_ServerStoppedListening(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_13_InqNumberOfActiveCalls(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 15: private: virtual void __cdecl LRPC_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_15_DestroyContextHandlesForInterface(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 16: private: virtual void __cdecl LRPC_ADDRESS::CleanupIdleSContexts(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_16_CleanupIdleSContexts(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 17: public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl LRPC_ADDRESS::GetNetworkAddressVector(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_17_GetNetworkAddressVector(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 18: private: virtual void __cdecl LRPC_ADDRESS::CleanupSparsePipes(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_18_CleanupSparsePipes(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 18) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 19: public: virtual void __cdecl LRPC_ADDRESS::CheckCompletionListUsage(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_19_CheckCompletionListUsage(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 20: public: virtual long __cdecl LRPC_ADDRESS::PrepareDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_20_PrepareDeactivateAddress(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 21: public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_21_CommitDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_22_RevertDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: private: virtual long __cdecl LRPC_ADDRESS_AVRF::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_23_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl OSF_CCALL::ProcessSendComplete(long, unsigned char *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_2_ProcessSendComplete(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 3: public: virtual void __cdecl OSF_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl OSF_CCALL_AVRF::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl OSF_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl OSF_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl OSF_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl OSF_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl CALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 13: public: virtual long __cdecl OSF_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 14: public: virtual long __cdecl OSF_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl OSF_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl OSF_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl OSF_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 21: public: virtual long __cdecl OSF_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 23: public: virtual long __cdecl OSF_CCALL::Cancel(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_23_Cancel(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 27: private: virtual long __cdecl OSF_CCALL::InqSecurityContext(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_27_InqSecurityContext(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 28: private: virtual long __cdecl OSF_CCALL::InqSecurityContextKeyInfo(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: public: virtual void __cdecl OSF_SCALL::ProcessSendComplete(long, unsigned char *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_2_ProcessSendComplete(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 3: public: virtual void __cdecl OSF_SCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl OSF_SCALL::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual long __cdecl OSF_SCALL::SendReceive(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_5_SendReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl OSF_SCALL::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl OSF_SCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: public: virtual long __cdecl OSF_SCALL::AsyncSend(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_8_AsyncSend(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 9: public: virtual long __cdecl OSF_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_9_AsyncReceive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 10: public: virtual long __cdecl OSF_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 11: public: virtual long __cdecl OSF_SCALL::AbortAsyncCall(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_11_AbortAsyncCall(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl CALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 14: public: virtual long __cdecl OSF_SCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_14_GetBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 15: public: virtual void __cdecl OSF_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_15_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 16: public: virtual void __cdecl OSF_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl OSF_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 23: public: virtual long __cdecl OSF_SCALL::Cancel(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_23_Cancel(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 24: public: virtual unsigned int __cdecl OSF_SCALL::TestCancel(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_24_TestCancel(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 27: public: virtual long __cdecl OSF_SCALL::InqSecurityContext(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_27_InqSecurityContext(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 27) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 28: public: virtual long __cdecl OSF_SCALL::InqSecurityContextKeyInfo(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_28_InqSecurityContextKeyInfo(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 28) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_34_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual unsigned long __cdecl OSF_SCALL::GetAssociationID(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_37_GetAssociationID(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 38: public: virtual void __cdecl OSF_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_38_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 39: public: virtual long __cdecl OSF_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_39_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 40: public: virtual long __cdecl OSF_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_40_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl OSF_SCALL::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_41_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl OSF_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_42_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_45_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_46_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_47_IsClientLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_48_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 49: public: virtual long __cdecl OSF_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_49_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_50_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 51: public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_51_InqClientTransportIdentity(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 53: public: virtual long __cdecl OSF_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_53_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 55: public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_55_FindOrCreateAuditCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 58: public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_58_TurnOnOffKeepAlives(this: *mut c_void, p0: i32, p1: u32, p2: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 58) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 60: public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_60_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 60) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 61: public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_61_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 61) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_SENT_PIPE_BUFFER_INFO_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_SENT_PIPE_BUFFER_INFO_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CASSOCIATION_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl LRPC_CASSOCIATION::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CASSOCIATION_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 0: public: virtual void __cdecl LRPC_PIPE_RECEIVER::KillPipe(long, int, int *, struct _LIST_ENTRY *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_OUT_PIPE_vslot_0_KillPipe(this: *mut c_void, p0: i32, p1: i32, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 0: public: virtual void __cdecl LRPC_PIPE_SENDER::KillPipe(long, int, int *, class LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, struct _LIST_ENTRY *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_IN_PIPE_vslot_0_KillPipe(this: *mut c_void, p0: i32, p1: i32, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 1: protected: virtual int __cdecl LRPC_PIPE_SENDER::CanSendThisBuffer(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_IN_PIPE_vslot_1_CanSendThisBuffer(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 2: private: virtual void __cdecl LRPC_PIPE_SENDER::PreinitRequestAlpcHeaders(struct _LRPC_REQUEST_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_IN_PIPE_vslot_2_PreinitRequestAlpcHeaders(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_OUT_SENT_PIPE_BUFFER_INFO_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_OUT_SENT_PIPE_BUFFER_INFO_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl LRPC_BASE_CCALL::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_5_abi_equivalent(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 6: public: virtual long __cdecl LRPC_FAST_BIND_CCALL_AVRF::Send(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_6_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_7_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 8: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_8_abi_equivalent(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 10: public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_10_SetAsyncHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_12_GetCallStatus(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 16: public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_16_FreePipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 17: public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_17_ReallocPipeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 21: public: virtual long __cdecl LRPC_BASE_CCALL::CancelAsyncCall(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_21_CancelAsyncCall(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 25: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeAPCInfo(struct RPC_APC_INFO *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_25_FreeAPCInfo(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 29: public: virtual long __cdecl LRPC_BASE_CCALL::SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_29_SetSystemHandle(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 30: public: virtual long __cdecl LRPC_BASE_CCALL::GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_30_GetSystemHandle(this: *mut c_void, p0: u32, p1: u8, p2: u32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, u8, u32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 31: public: virtual int __cdecl LRPC_BASE_CCALL::IsSystemHandleSet(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_31_IsSystemHandleSet(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_BASE_CCALL::CleanupSystemHandles(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_32_CleanupSystemHandles(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 33: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_33_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_34_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_35_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 37: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_37_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual int __cdecl LRPC_BIND_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_38_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 39: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_39_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_45_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 49: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_49_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 50: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_50_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR_CONVERT_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_CONVERT_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual struct _NDR_PIPE_DESC * __cdecl NDR_PIPE_HELPER32::GetPipeDesc(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_0_GetPipeDesc(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual bool __cdecl NDR_PIPE_HELPER32::InitParamEnum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_1_InitParamEnum(this: *mut c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 2: public: virtual bool __cdecl NDR_PIPE_HELPER32::GotoNextParam(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_2_GotoNextParam(this: *mut c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 3: public: virtual unsigned short __cdecl NDR_PIPE_HELPER32::GetParamPipeFlags(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_3_GetParamPipeFlags(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual unsigned char const * __cdecl NDR_PIPE_HELPER32::GetParamTypeFormat(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_4_GetParamTypeFormat(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual char * __cdecl NDR_PIPE_HELPER32::GetParamArgument(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_5_GetParamArgument(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 6: public: virtual void __cdecl NDR_PIPE_HELPER32::InitPipeStateWithType(struct _NDR_PIPE_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_6_InitPipeStateWithType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual void __cdecl NDR_PIPE_HELPER32::MarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_7_MarshallType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 8: public: virtual void __cdecl NDR_PIPE_HELPER32::UnmarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_8_UnmarshallType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 9: public: virtual void __cdecl NDR_PIPE_HELPER32::BufferSizeType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_9_BufferSizeType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 10: public: virtual void __cdecl NDR_PIPE_HELPER32::ConvertType(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_10_ConvertType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 11: public: virtual void __cdecl NDR_PIPE_HELPER32::BufferSizeChunkCounter(struct _NDR_PIPE_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_11_BufferSizeChunkCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual bool __cdecl NDR_PIPE_HELPER32::UnmarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_12_UnmarshallChunkCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 13: public: virtual void __cdecl NDR_PIPE_HELPER32::MarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_13_MarshallChunkCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 16: public: virtual bool __cdecl NDR_PIPE_HELPER32::VerifyChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_16_VerifyChunkTailCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 17: public: virtual bool __cdecl NDR_PIPE_HELPER32::HasChunkTailCounter(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER32_vslot_17_HasChunkTailCounter(this: *mut c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 3: private: virtual long __cdecl WS_SAN_CLIENT_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CLIENT_CONNECTION_vslot_3_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 4: private: virtual long __cdecl WS_SAN_CLIENT_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CLIENT_CONNECTION_vslot_4_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 5: public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CLIENT_CONNECTION_vslot_5_ProcessRead(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 6: public: virtual long __cdecl WS_CONNECTION::Abort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CLIENT_CONNECTION_vslot_6_Abort(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 7: public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CLIENT_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32, p2: u32, p3: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 8: public: virtual long __cdecl WS_CONNECTION::RestoreKeepAlivesIfNecessary(void *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CLIENT_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 3: private: virtual long __cdecl WS_SAN_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CONNECTION_vslot_3_Receive(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 4: private: virtual long __cdecl WS_SAN_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CONNECTION_vslot_4_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
}

/// Slot 5: public: virtual long __cdecl BASE_CONNECTION::ProcessRead(unsigned long, unsigned char * *, unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CONNECTION_vslot_5_ProcessRead(this: *mut c_void, p0: u32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 6: public: virtual long __cdecl WS_CONNECTION::Abort(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CONNECTION_vslot_6_Abort(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 7: public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CONNECTION_vslot_7_TurnOnKeepAlivesTemp(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32, p2: u32, p3: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 8: public: virtual long __cdecl WS_CONNECTION::RestoreKeepAlivesIfNecessary(void *, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_SAN_CONNECTION_vslot_8_RestoreKeepAlivesIfNecessary(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 0: public: virtual void __cdecl NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual struct _NDR_PIPE_DESC * __cdecl NDR_PIPE_HELPER64::GetPipeDesc(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_0_GetPipeDesc(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 1: public: virtual bool __cdecl NDR_PIPE_HELPER64::InitParamEnum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_1_InitParamEnum(this: *mut c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 2: public: virtual bool __cdecl NDR_PIPE_HELPER64::GotoNextParam(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_2_GotoNextParam(this: *mut c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 2) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 3: public: virtual unsigned short __cdecl NDR_PIPE_HELPER64::GetParamPipeFlags(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_3_GetParamPipeFlags(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 4: public: virtual unsigned char const * __cdecl NDR_PIPE_HELPER64::GetParamTypeFormat(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_4_GetParamTypeFormat(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 5: public: virtual char * __cdecl NDR_PIPE_HELPER64::GetParamArgument(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_5_GetParamArgument(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 5) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 6: public: virtual void __cdecl NDR_PIPE_HELPER64::InitPipeStateWithType(struct _NDR_PIPE_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_6_InitPipeStateWithType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 6) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 7: public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_7_MarshallType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 7) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 8: public: virtual void __cdecl NDR_PIPE_HELPER64::UnmarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_8_UnmarshallType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 8) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 9: public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_9_BufferSizeType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 9) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 10: public: virtual void __cdecl NDR_PIPE_HELPER64::ConvertType(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_10_ConvertType(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 10) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 11: public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeChunkCounter(struct _NDR_PIPE_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_11_BufferSizeChunkCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 11) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 12: public: virtual bool __cdecl NDR_PIPE_HELPER64::UnmarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_12_UnmarshallChunkCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 12) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 13: public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_13_MarshallChunkCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 14: public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeChunkTailCounter(struct _NDR_PIPE_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_14_BufferSizeChunkTailCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 14) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 15: public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_15_MarshallChunkTailCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 15) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 16: public: virtual bool __cdecl NDR_PIPE_HELPER64::VerifyChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_16_VerifyChunkTailCounter(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 16) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 17: public: virtual bool __cdecl NDR_PIPE_HELPER64::HasChunkTailCounter(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR_PIPE_HELPER64_vslot_17_HasChunkTailCounter(this: *mut c_void) -> bool {
    let target = unsafe { raw_object_slot(this.cast(), 17) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> bool = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 0: public: virtual void __cdecl NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 0: public: virtual void __cdecl NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT_vslot_0_Dispatch(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 0) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}
