//! Evidence-labelled vftable metadata and raw slot access.
//! Slot calls remain the consumer's responsibility until a signature is unique.

use core::ffi::c_void;

#[derive(Clone, Copy, Debug)]
pub struct VTableInfo { pub name: &'static str, pub rva: u32, pub first_slot: usize, pub slot_count: usize, pub confidence: &'static str }

#[derive(Clone, Copy, Debug)]
pub struct VTableSlot { pub table_rva: u32, pub slot: u32, pub byte_offset: u32, pub target_rva: u32, pub target_id: Option<&'static str>, pub target_name: Option<&'static str>, pub ambiguous: bool, pub this_adjustment: Option<i32> }

pub static VTABLES: &[VTableInfo] = &[
    VTableInfo { name: "const NMP_ADDRESS::`vftable'", rva: 0xDF318, first_slot: 0, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const OSF_SCONNECTION::`vftable'", rva: 0xDF8A0, first_slot: 1, slot_count: 10, confidence: "likely" },
    VTableInfo { name: "const OSF_ASSOCIATION::`vftable'", rva: 0xDF8F0, first_slot: 11, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const OSF_BINDING_HANDLE::`vftable'", rva: 0xDF918, first_slot: 16, slot_count: 46, confidence: "likely" },
    VTableInfo { name: "const SVR_BINDING_HANDLE::`vftable'", rva: 0xDFA88, first_slot: 62, slot_count: 45, confidence: "likely" },
    VTableInfo { name: "const OSF_CASSOCIATION::`vftable'", rva: 0xDFC38, first_slot: 107, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCAUSAL_FLOW::`vftable'", rva: 0xDFCC0, first_slot: 113, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_CAUSAL_FLOW::`vftable'", rva: 0xDFCE8, first_slot: 118, slot_count: 7, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_CAUSAL_FLOW::`vftable'", rva: 0xDFD20, first_slot: 125, slot_count: 7, confidence: "likely" },
    VTableInfo { name: "const RPCP_INTERFACE_GROUP::`vftable'", rva: 0xDFD58, first_slot: 132, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALL::`vftable'", rva: 0xDFDC0, first_slot: 138, slot_count: 58, confidence: "likely" },
    VTableInfo { name: "const LRPC_SASSOCIATION::`vftable'", rva: 0xDFFB0, first_slot: 196, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const OSF_SCALL::`vftable'", rva: 0xDFFF0, first_slot: 202, slot_count: 58, confidence: "likely" },
    VTableInfo { name: "const LRPC_ADDRESS::`vftable'", rva: 0xE01C0, first_slot: 260, slot_count: 25, confidence: "likely" },
    VTableInfo { name: "const OSF_ADDRESS::`vftable'", rva: 0xE0308, first_slot: 285, slot_count: 26, confidence: "likely" },
    VTableInfo { name: "const NORMALIZATION_SID_IO::`vftable'", rva: 0xE0658, first_slot: 311, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const REFERENCED_CLIENT_IO::`vftable'", rva: 0xE0680, first_slot: 316, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xE07C0, first_slot: 321, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const LRPC_CCALLBACK::`vftable'", rva: 0xE0888, first_slot: 322, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALLBACK::`vftable'", rva: 0xE08B8, first_slot: 328, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_S_IN_PIPE::`vftable'", rva: 0xE0DA8, first_slot: 334, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const OSF_CCALL::`vftable'", rva: 0xE0DB8, first_slot: 336, slot_count: 32, confidence: "likely" },
    VTableInfo { name: "const OSF_CCONNECTION::`vftable'", rva: 0xE0EB8, first_slot: 368, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_CASSOCIATION::`vftable'", rva: 0xE0EE0, first_slot: 373, slot_count: 8, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_CCALL::`vftable'", rva: 0xE0F20, first_slot: 381, slot_count: 46, confidence: "likely" },
    VTableInfo { name: "const LRPC_CCALL::`vftable'", rva: 0xE1090, first_slot: 427, slot_count: 48, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_BIND_CCALL::`vftable'", rva: 0xE1210, first_slot: 475, slot_count: 48, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_BINDING_HANDLE::`vftable'", rva: 0xE1390, first_slot: 523, slot_count: 61, confidence: "likely" },
    VTableInfo { name: "const LRPC_BINDING_HANDLE::`vftable'", rva: 0xE1578, first_slot: 584, slot_count: 64, confidence: "likely" },
    VTableInfo { name: "const CO_ADDRESS::`vftable'", rva: 0xEC5C0, first_slot: 648, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const WS_CLIENT_CONNECTION::`vftable'", rva: 0xEC5C8, first_slot: 649, slot_count: 9, confidence: "likely" },
    VTableInfo { name: "const WS_SAN_CONNECTION::`vftable'", rva: 0xEC610, first_slot: 658, slot_count: 9, confidence: "likely" },
    VTableInfo { name: "const NMP_CONNECTION::`vftable'", rva: 0xEC658, first_slot: 667, slot_count: 9, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6A0, first_slot: 676, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_PFNFREE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6A8, first_slot: 677, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const NDR_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6B8, first_slot: 679, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_MINICOMPUTE_QUEUE::`vftable'", rva: 0xEC6C0, first_slot: 680, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const OICF_POINTER_QUEUE_STATE::`vftable'", rva: 0xEC6D0, first_slot: 682, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const NDR64_FREE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6E0, first_slot: 684, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6E8, first_slot: 685, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6F0, first_slot: 686, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_FREE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEC6F8, first_slot: 687, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALL_BROKEN_FLOW::`vftable'", rva: 0xECF58, first_slot: 688, slot_count: 58, confidence: "likely" },
    VTableInfo { name: "const LRPC_SCALL_AVRF::`vftable'", rva: 0xED128, first_slot: 746, slot_count: 58, confidence: "likely" },
    VTableInfo { name: "const LRPC_S_OUT_PIPE::`vftable'", rva: 0xED2F8, first_slot: 804, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_SASSOCIATION_AVRF::`vftable'", rva: 0xED328, first_slot: 810, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_ADDRESS_AVRF::`vftable'", rva: 0xED358, first_slot: 816, slot_count: 25, confidence: "likely" },
    VTableInfo { name: "const OSF_CCALL_AVRF::`vftable'", rva: 0xED420, first_slot: 841, slot_count: 32, confidence: "likely" },
    VTableInfo { name: "const OSF_SCALL_AVRF::`vftable'", rva: 0xED520, first_slot: 873, slot_count: 58, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_CCALL_AVRF::`vftable'", rva: 0xED6F0, first_slot: 931, slot_count: 46, confidence: "likely" },
    VTableInfo { name: "const LRPC_CCALL_AVRF::`vftable'", rva: 0xED860, first_slot: 977, slot_count: 48, confidence: "likely" },
    VTableInfo { name: "const LRPC_CASSOCIATION_AVRF::`vftable'", rva: 0xED9E0, first_slot: 1025, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_S_OUT_SENT_PIPE_BUFFER_INFO::`vftable'", rva: 0xEDA08, first_slot: 1030, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_IN_SENT_PIPE_BUFFER_INFO::`vftable'", rva: 0xEDA30, first_slot: 1035, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_OUT_PIPE::`vftable'", rva: 0xEDA58, first_slot: 1040, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_IN_PIPE::`vftable'", rva: 0xEDA68, first_slot: 1042, slot_count: 6, confidence: "likely" },
    VTableInfo { name: "const LRPC_C_OUT_SENT_PIPE_BUFFER_INFO::`vftable'", rva: 0xEDA98, first_slot: 1048, slot_count: 5, confidence: "likely" },
    VTableInfo { name: "const LRPC_FAST_BIND_CCALL_AVRF::`vftable'", rva: 0xEDAC0, first_slot: 1053, slot_count: 48, confidence: "likely" },
    VTableInfo { name: "const NONOICF_POINTER_QUEUE_STATE::`vftable'", rva: 0xEDC40, first_slot: 1101, slot_count: 2, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC50, first_slot: 1103, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC58, first_slot: 1104, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC60, first_slot: 1105, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC68, first_slot: 1106, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC70, first_slot: 1107, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC78, first_slot: 1108, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_CONVERT_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDC80, first_slot: 1109, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_PIPE_HELPER32::`vftable'", rva: 0xEDC88, first_slot: 1110, slot_count: 18, confidence: "likely" },
    VTableInfo { name: "const WS_SAN_CLIENT_CONNECTION::`vftable'", rva: 0xEDD18, first_slot: 1128, slot_count: 15, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDDA0, first_slot: 1143, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDDA8, first_slot: 1144, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR_PIPE_HELPER64::`vftable'", rva: 0xEDDB0, first_slot: 1145, slot_count: 18, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDE40, first_slot: 1163, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDE48, first_slot: 1164, slot_count: 1, confidence: "likely" },
    VTableInfo { name: "const NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::`vftable'", rva: 0xEDE50, first_slot: 1165, slot_count: 1, confidence: "likely" },
];

pub static VTABLE_SLOTS: &[VTableSlot] = &[
    VTableSlot { table_rva: 0xDF318, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 1, byte_offset: 8, target_rva: 0x231E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 3, byte_offset: 24, target_rva: 0x22BF0, target_id: Some("?FreeObject@OSF_SCONNECTION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCONNECTION::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 5, byte_offset: 40, target_rva: 0x22EB0, target_id: Some("?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z"), target_name: Some("public: virtual long __cdecl OSF_SCONNECTION::TransSend(void *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 6, byte_offset: 48, target_rva: 0x86970, target_id: Some("?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z"), target_name: Some("public: virtual long __cdecl OSF_SCONNECTION::TransAsyncSend(void *, unsigned int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 7, byte_offset: 56, target_rva: 0x22DB0, target_id: Some("?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_SCONNECTION::TransAsyncReceive(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 8, byte_offset: 64, target_rva: 0x22A80, target_id: Some("?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl OSF_SCONNECTION::TransFreeBuffer(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8A0, slot: 9, byte_offset: 72, target_rva: 0x23480, target_id: Some("?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl OSF_SCONNECTION::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8F0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8F0, slot: 1, byte_offset: 8, target_rva: 0x254C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8F0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8F0, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF8F0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 1, byte_offset: 8, target_rva: 0x2D190, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 5, byte_offset: 40, target_rva: 0x8D780, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 6, byte_offset: 48, target_rva: 0x8D780, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 7, byte_offset: 56, target_rva: 0x8D780, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 8, byte_offset: 64, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 9, byte_offset: 72, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 10, byte_offset: 80, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 12, byte_offset: 96, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 13, byte_offset: 104, target_rva: 0x2CE70, target_id: Some("?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 14, byte_offset: 112, target_rva: 0x8D780, target_id: Some("?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 16, byte_offset: 128, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 17, byte_offset: 136, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 18, byte_offset: 144, target_rva: 0x2C220, target_id: Some("?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 20, byte_offset: 160, target_rva: 0x2C140, target_id: Some("?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 21, byte_offset: 168, target_rva: 0x2C080, target_id: Some("?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::PrepareBindingHandle(class TRANS_INFO *, class DCE_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 22, byte_offset: 176, target_rva: 0x2C010, target_id: Some("?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 23, byte_offset: 184, target_rva: 0x2BF20, target_id: Some("?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 24, byte_offset: 192, target_rva: 0x8D6C0, target_id: Some("?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 25, byte_offset: 200, target_rva: 0xB0940, target_id: Some("?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 26, byte_offset: 208, target_rva: 0x2D740, target_id: Some("?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 27, byte_offset: 216, target_rva: 0x2DB80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 28, byte_offset: 224, target_rva: 0x2BFF0, target_id: Some("?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl OSF_BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 29, byte_offset: 232, target_rva: 0x8D6F0, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 30, byte_offset: 240, target_rva: 0xB10C0, target_id: Some("?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::ConstructSPN(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 31, byte_offset: 248, target_rva: 0x8D5A0, target_id: Some("?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 32, byte_offset: 256, target_rva: 0x2D750, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 33, byte_offset: 264, target_rva: 0x2BB00, target_id: Some("?SetTransportOption@OSF_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 34, byte_offset: 272, target_rva: 0x2BAE0, target_id: Some("?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 35, byte_offset: 280, target_rva: 0x8D6B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 36, byte_offset: 288, target_rva: 0x8D6B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 37, byte_offset: 296, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 38, byte_offset: 304, target_rva: 0x2D2A0, target_id: Some("?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_BINDING_HANDLE::Unbind(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 39, byte_offset: 312, target_rva: 0xB21D0, target_id: Some("?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::MarshalBindingHandleAndInterfaceForNDF(struct _RPC_CLIENT_INTERFACE *, void * *, unsigned long *, void * *, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 40, byte_offset: 320, target_rva: 0xB1F20, target_id: Some("?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl OSF_BINDING_HANDLE::GetProtSeq(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 41, byte_offset: 328, target_rva: 0x2BAB0, target_id: Some("?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ"), target_name: Some("public: virtual unsigned short * const __cdecl OSF_BINDING_HANDLE::GetNetworkAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 42, byte_offset: 336, target_rva: 0xB1EF0, target_id: Some("?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ"), target_name: Some("public: virtual unsigned short * __cdecl OSF_BINDING_HANDLE::GetEndpointUnsafe(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 43, byte_offset: 344, target_rva: 0xB17A0, target_id: Some("?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ"), target_name: Some("public: virtual unsigned short * const __cdecl OSF_BINDING_HANDLE::GetBindingOptions(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 44, byte_offset: 352, target_rva: 0xB2030, target_id: Some("?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_BINDING_HANDLE::IsServerLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDF918, slot: 45, byte_offset: 360, target_rva: 0xB00C0, target_id: Some("?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_BINDING_HANDLE::AddReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 1, byte_offset: 8, target_rva: 0x2E0E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 5, byte_offset: 40, target_rva: 0xC2E20, target_id: Some("?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 6, byte_offset: 48, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 7, byte_offset: 56, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 8, byte_offset: 64, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 9, byte_offset: 72, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 10, byte_offset: 80, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 12, byte_offset: 96, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 13, byte_offset: 104, target_rva: 0xC2D60, target_id: Some("?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 14, byte_offset: 112, target_rva: 0xC2C30, target_id: Some("?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 15, byte_offset: 120, target_rva: 0xC2BD0, target_id: Some("?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl SVR_BINDING_HANDLE::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 16, byte_offset: 128, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 17, byte_offset: 136, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 18, byte_offset: 144, target_rva: 0xC2AC0, target_id: Some("?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 20, byte_offset: 160, target_rva: 0x2DFD0, target_id: Some("?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl SVR_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 21, byte_offset: 168, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 22, byte_offset: 176, target_rva: 0x2E080, target_id: Some("?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 23, byte_offset: 184, target_rva: 0xC2DC0, target_id: Some("?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::ResolveBinding(struct _RPC_CLIENT_INTERFACE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 24, byte_offset: 192, target_rva: 0x2E030, target_id: Some("?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 25, byte_offset: 200, target_rva: 0xC2B70, target_id: Some("?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 26, byte_offset: 208, target_rva: 0x2D740, target_id: Some("?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 27, byte_offset: 216, target_rva: 0x2DB80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 28, byte_offset: 224, target_rva: 0x8D6D0, target_id: Some("?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 29, byte_offset: 232, target_rva: 0x8D6F0, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 30, byte_offset: 240, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 31, byte_offset: 248, target_rva: 0xC2CA0, target_id: Some("?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl SVR_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 32, byte_offset: 256, target_rva: 0x2D750, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 33, byte_offset: 264, target_rva: 0x2DA10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 34, byte_offset: 272, target_rva: 0x2DAB0, target_id: Some("?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 35, byte_offset: 280, target_rva: 0x8D6B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 36, byte_offset: 288, target_rva: 0x8D6B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 37, byte_offset: 296, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 38, byte_offset: 304, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 39, byte_offset: 312, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 40, byte_offset: 320, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 41, byte_offset: 328, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 42, byte_offset: 336, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 43, byte_offset: 344, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFA88, slot: 44, byte_offset: 352, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFC38, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFC38, slot: 1, byte_offset: 8, target_rva: 0x32AE0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFC38, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFC38, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFC38, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFC38, slot: 5, byte_offset: 40, target_rva: 0xB4AC0, target_id: Some("?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CASSOCIATION::ToStringBinding(unsigned short * *, class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCC0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCC0, slot: 1, byte_offset: 8, target_rva: 0x36520, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCC0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCC0, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCC0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 1, byte_offset: 8, target_rva: 0x37860, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 5, byte_offset: 40, target_rva: 0xC4030, target_id: Some("?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z"), target_name: Some("public: virtual void __cdecl LRPC_CAUSAL_FLOW::SetFlowOutOfSync(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFCE8, slot: 6, byte_offset: 48, target_rva: 0x37A10, target_id: Some("?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_CAUSAL_FLOW::SendNextCalls(class LRPC_BASE_CCALL *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 1, byte_offset: 8, target_rva: 0x37DD0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 5, byte_offset: 40, target_rva: 0xC4090, target_id: Some("?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CAUSAL_FLOW::SetFlowOutOfSync(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD20, slot: 6, byte_offset: 48, target_rva: 0x37E90, target_id: Some("?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CAUSAL_FLOW::SendNextCalls(class LRPC_BASE_CCALL *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD58, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD58, slot: 1, byte_offset: 8, target_rva: 0x380F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD58, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD58, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD58, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFD58, slot: 5, byte_offset: 40, target_rva: 0x8ACC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 1, byte_offset: 8, target_rva: 0x1A3E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 3, byte_offset: 24, target_rva: 0x181F0, target_id: Some("?FreeObject@LRPC_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 5, byte_offset: 40, target_rva: 0x17010, target_id: Some("?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 6, byte_offset: 48, target_rva: 0xAD740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 7, byte_offset: 56, target_rva: 0xAD740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 8, byte_offset: 64, target_rva: 0x18840, target_id: Some("?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 9, byte_offset: 72, target_rva: 0xAB360, target_id: Some("?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 10, byte_offset: 80, target_rva: 0x17AA0, target_id: Some("?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 11, byte_offset: 88, target_rva: 0x17A20, target_id: Some("?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 12, byte_offset: 96, target_rva: 0x8D750, target_id: Some("?GetCallStatus@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 13, byte_offset: 104, target_rva: 0x18EA0, target_id: Some("?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 14, byte_offset: 112, target_rva: 0x18D50, target_id: Some("?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 16, byte_offset: 128, target_rva: 0xABA00, target_id: Some("?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 17, byte_offset: 136, target_rva: 0xAD050, target_id: Some("?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 19, byte_offset: 152, target_rva: 0x1A690, target_id: Some("?IsSyncCall@LRPC_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALL::IsSyncCall(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 21, byte_offset: 168, target_rva: 0x8D750, target_id: Some("?GetCallStatus@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: Some("?GetCallStatus@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 24, byte_offset: 192, target_rva: 0x1A680, target_id: Some("?TestCancel@LRPC_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 26, byte_offset: 208, target_rva: 0xB80E0, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 29, byte_offset: 232, target_rva: 0x1A5F0, target_id: Some("?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 30, byte_offset: 240, target_rva: 0x176E0, target_id: Some("?InquireProcNum@LRPC_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 31, byte_offset: 248, target_rva: 0x8D650, target_id: Some("?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InquireIfUuid(struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 32, byte_offset: 256, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 33, byte_offset: 264, target_rva: 0x176C0, target_id: Some("?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 34, byte_offset: 272, target_rva: 0x17530, target_id: Some("?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 35, byte_offset: 280, target_rva: 0x17440, target_id: Some("?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 36, byte_offset: 288, target_rva: 0x178C0, target_id: Some("?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 37, byte_offset: 296, target_rva: 0x17850, target_id: Some("?RevertToSelf@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 38, byte_offset: 304, target_rva: 0xAC490, target_id: Some("?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 39, byte_offset: 312, target_rva: 0xAD6E0, target_id: Some("?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 40, byte_offset: 320, target_rva: 0x175B0, target_id: Some("?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 41, byte_offset: 328, target_rva: 0x17610, target_id: Some("?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 42, byte_offset: 336, target_rva: 0x8D5A0, target_id: Some("?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::IsClientLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 43, byte_offset: 344, target_rva: 0x8D590, target_id: Some("?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 44, byte_offset: 352, target_rva: 0x176F0, target_id: Some("?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 45, byte_offset: 360, target_rva: 0x1A6A0, target_id: Some("?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 46, byte_offset: 368, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 47, byte_offset: 376, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 48, byte_offset: 384, target_rva: 0x17F50, target_id: Some("?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 49, byte_offset: 392, target_rva: 0x17F20, target_id: Some("?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 50, byte_offset: 400, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 51, byte_offset: 408, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 52, byte_offset: 416, target_rva: 0x17750, target_id: Some("?GetAuthorizationContext@LRPC_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 53, byte_offset: 424, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 54, byte_offset: 432, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 55, byte_offset: 440, target_rva: 0xACD50, target_id: Some("?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 56, byte_offset: 448, target_rva: 0x16ED0, target_id: Some("?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFDC0, slot: 57, byte_offset: 456, target_rva: 0x1A5A0, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SCALL::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFB0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFB0, slot: 1, byte_offset: 8, target_rva: 0x15150, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFB0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFB0, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFB0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFB0, slot: 5, byte_offset: 40, target_rva: 0x83400, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SASSOCIATION::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 1, byte_offset: 8, target_rva: 0x1FFA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 2, byte_offset: 16, target_rva: 0x87260, target_id: Some("?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 3, byte_offset: 24, target_rva: 0x20190, target_id: Some("?FreeObject@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 4, byte_offset: 32, target_rva: 0x202C0, target_id: Some("?RemoveReference@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 5, byte_offset: 40, target_rva: 0x87960, target_id: Some("?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 6, byte_offset: 48, target_rva: 0x1DDA0, target_id: Some("?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 7, byte_offset: 56, target_rva: 0xB6140, target_id: Some("?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 8, byte_offset: 64, target_rva: 0x87760, target_id: Some("?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 9, byte_offset: 72, target_rva: 0xB54C0, target_id: Some("?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 10, byte_offset: 80, target_rva: 0x877E0, target_id: Some("?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 11, byte_offset: 88, target_rva: 0xB5330, target_id: Some("?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 12, byte_offset: 96, target_rva: 0x8D5F0, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 13, byte_offset: 104, target_rva: 0x87930, target_id: Some("?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 14, byte_offset: 112, target_rva: 0x1FE90, target_id: Some("?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 15, byte_offset: 120, target_rva: 0x1FD30, target_id: Some("?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 16, byte_offset: 128, target_rva: 0xB5B90, target_id: Some("?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 17, byte_offset: 136, target_rva: 0xB6080, target_id: Some("?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 19, byte_offset: 152, target_rva: 0x1A690, target_id: Some("?IsSyncCall@OSF_SCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl OSF_SCALL::IsSyncCall(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 21, byte_offset: 168, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 23, byte_offset: 184, target_rva: 0x8D630, target_id: Some("?Cancel@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 24, byte_offset: 192, target_rva: 0x8D690, target_id: Some("?TestCancel@OSF_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl OSF_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 26, byte_offset: 208, target_rva: 0xB80E0, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 27, byte_offset: 216, target_rva: 0x20440, target_id: Some("?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 28, byte_offset: 224, target_rva: 0x87B60, target_id: Some("?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 29, byte_offset: 232, target_rva: 0x8D5E0, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 30, byte_offset: 240, target_rva: 0x20480, target_id: Some("?InquireProcNum@OSF_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 31, byte_offset: 248, target_rva: 0x8D650, target_id: Some("?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InquireIfUuid(struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 32, byte_offset: 256, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 33, byte_offset: 264, target_rva: 0x87A70, target_id: Some("?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InquireObjectUuid(class RPC_UUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 34, byte_offset: 272, target_rva: 0x87850, target_id: Some("?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 35, byte_offset: 280, target_rva: 0x1FB70, target_id: Some("?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InquireCallAttributes(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 36, byte_offset: 288, target_rva: 0x1DCD0, target_id: Some("?ImpersonateClient@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 37, byte_offset: 296, target_rva: 0x1DC50, target_id: Some("?RevertToSelf@OSF_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_SCALL::RevertToSelf(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 38, byte_offset: 304, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 39, byte_offset: 312, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 40, byte_offset: 320, target_rva: 0x87140, target_id: Some("?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 41, byte_offset: 328, target_rva: 0x87090, target_id: Some("?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 42, byte_offset: 336, target_rva: 0x20460, target_id: Some("?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 43, byte_offset: 344, target_rva: 0x8D670, target_id: Some("?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 44, byte_offset: 352, target_rva: 0x1DA90, target_id: Some("?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 45, byte_offset: 360, target_rva: 0x86CA0, target_id: Some("?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 46, byte_offset: 368, target_rva: 0xB5E90, target_id: Some("?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 47, byte_offset: 376, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 48, byte_offset: 384, target_rva: 0x1DB50, target_id: Some("?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 49, byte_offset: 392, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 50, byte_offset: 400, target_rva: 0xB5AE0, target_id: Some("?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVAuditCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class AuditCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 51, byte_offset: 408, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 52, byte_offset: 416, target_rva: 0x87160, target_id: Some("?GetAuthorizationContext@OSF_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAuthorizationContext(int, struct AUTHZ_RESOURCE_MANAGER_HANDLE__*, union _LARGE_INTEGER *, struct _LUID, unsigned long, void *, struct AUTHZ_CLIENT_CONTEXT_HANDLE__* *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 53, byte_offset: 424, target_rva: 0xB6660, target_id: Some("?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 54, byte_offset: 432, target_rva: 0xB65F0, target_id: Some("?SetTransportOption@OSF_SCALL@@UEAAXK_K@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 55, byte_offset: 440, target_rva: 0xB5F40, target_id: Some("?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 56, byte_offset: 448, target_rva: 0x1D8E0, target_id: Some("?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xDFFF0, slot: 57, byte_offset: 456, target_rva: 0xA8B10, target_id: Some("?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::TransFreeBuffer(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 1, byte_offset: 8, target_rva: 0x14CF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 5, byte_offset: 40, target_rva: 0x13520, target_id: Some("?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 6, byte_offset: 48, target_rva: 0xAD7E0, target_id: Some("?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStopAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 7, byte_offset: 56, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 8, byte_offset: 64, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 9, byte_offset: 72, target_rva: 0x13460, target_id: Some("?CompleteListen@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::CompleteListen(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 10, byte_offset: 80, target_rva: 0x12830, target_id: Some("?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CompleteListenAbort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 11, byte_offset: 88, target_rva: 0x14B30, target_id: Some("?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 12, byte_offset: 96, target_rva: 0x14B20, target_id: Some("?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStoppedListening(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 13, byte_offset: 104, target_rva: 0x8D6A0, target_id: Some("?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 14, byte_offset: 112, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 15, byte_offset: 120, target_rva: 0x13270, target_id: Some("?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 16, byte_offset: 128, target_rva: 0x13200, target_id: Some("?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupIdleSContexts(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 17, byte_offset: 136, target_rva: 0x12730, target_id: Some("?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ"), target_name: Some("public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl LRPC_ADDRESS::GetNetworkAddressVector(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 18, byte_offset: 144, target_rva: 0xAB660, target_id: Some("?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupSparsePipes(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 19, byte_offset: 152, target_rva: 0x12DD0, target_id: Some("?CleanupCachedSections@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupCachedSections(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 20, byte_offset: 160, target_rva: 0x12AF0, target_id: Some("?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CheckCompletionListUsage(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 21, byte_offset: 168, target_rva: 0x12A80, target_id: Some("?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::PrepareDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 22, byte_offset: 176, target_rva: 0x12820, target_id: Some("?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 23, byte_offset: 184, target_rva: 0xAD710, target_id: Some("?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE01C0, slot: 24, byte_offset: 192, target_rva: 0x83400, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_ADDRESS::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 1, byte_offset: 8, target_rva: 0xC0E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 5, byte_offset: 40, target_rva: 0xC040, target_id: Some("?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 6, byte_offset: 48, target_rva: 0xB65A0, target_id: Some("?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::ServerStopAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 7, byte_offset: 56, target_rva: 0x84CF0, target_id: Some("?PnpNotify@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::PnpNotify(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 8, byte_offset: 64, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 9, byte_offset: 72, target_rva: 0xBED0, target_id: Some("?CompleteListen@OSF_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::CompleteListen(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 10, byte_offset: 80, target_rva: 0xB5A20, target_id: Some("?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::CompleteListenAbort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 11, byte_offset: 88, target_rva: 0xBEB0, target_id: Some("?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 12, byte_offset: 96, target_rva: 0x8D680, target_id: Some("?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::ServerStoppedListening(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 13, byte_offset: 104, target_rva: 0x8D6A0, target_id: Some("?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 14, byte_offset: 112, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 15, byte_offset: 120, target_rva: 0xBB30, target_id: Some("?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 16, byte_offset: 128, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 17, byte_offset: 136, target_rva: 0xBAF0, target_id: Some("?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ"), target_name: Some("public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl OSF_ADDRESS::GetNetworkAddressVector(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 18, byte_offset: 144, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 19, byte_offset: 152, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 21, byte_offset: 168, target_rva: 0x89A90, target_id: Some("?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::PrepareDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 22, byte_offset: 176, target_rva: 0x89A20, target_id: Some("?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::CommitDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 23, byte_offset: 184, target_rva: 0xB6240, target_id: Some("?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_ADDRESS::RevertDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 24, byte_offset: 192, target_rva: 0xBDC0, target_id: Some("?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl OSF_ADDRESS::TransSecondarySize(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0308, slot: 25, byte_offset: 200, target_rva: 0xBD60, target_id: Some("?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z"), target_name: Some("public: virtual long __cdecl OSF_ADDRESS::TransSecondary(unsigned char *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0658, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0658, slot: 1, byte_offset: 8, target_rva: 0x3A960, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0658, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0658, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0658, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0680, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0680, slot: 1, byte_offset: 8, target_rva: 0x3B4F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0680, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0680, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0680, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE07C0, slot: 0, byte_offset: 0, target_rva: 0x6FBD0, target_id: Some("?Dispatch@NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0888, slot: 0, byte_offset: 0, target_rva: 0x8D750, target_id: Some("?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_CCALLBACK::IsLargeBufferInGetBuffer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0888, slot: 1, byte_offset: 8, target_rva: 0xBED60, target_id: Some("?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALLBACK::ReplyWithLargeData(unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0888, slot: 2, byte_offset: 16, target_rva: 0x7C090, target_id: Some("?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALLBACK::ReplyWithSmallData(struct _LRPC_REQUEST_MESSAGE *, struct _LRPC_RESPONSE_MESSAGE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0888, slot: 3, byte_offset: 24, target_rva: 0x7C030, target_id: Some("?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALLBACK::PreDispatch(union _LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0888, slot: 4, byte_offset: 32, target_rva: 0x7BFB0, target_id: Some("?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALLBACK::PostDispatch(union _LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0888, slot: 5, byte_offset: 40, target_rva: 0x7BF00, target_id: Some("?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALLBACK::DealWithLargeResponse(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE08B8, slot: 0, byte_offset: 0, target_rva: 0xBED40, target_id: Some("?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_SCALLBACK::IsLargeBufferInGetBuffer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE08B8, slot: 1, byte_offset: 8, target_rva: 0xBEE50, target_id: Some("?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALLBACK::ReplyWithLargeData(unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE08B8, slot: 2, byte_offset: 16, target_rva: 0xBEE70, target_id: Some("?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALLBACK::ReplyWithSmallData(struct _LRPC_REQUEST_MESSAGE *, struct _LRPC_RESPONSE_MESSAGE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE08B8, slot: 3, byte_offset: 24, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE08B8, slot: 4, byte_offset: 32, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE08B8, slot: 5, byte_offset: 40, target_rva: 0xBEB70, target_id: Some("?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALLBACK::DealWithLargeResponse(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DA8, slot: 0, byte_offset: 0, target_rva: 0xBD720, target_id: Some("?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_PIPE_RECEIVER::KillPipe(long, int, int *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DA8, slot: 1, byte_offset: 8, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 1, byte_offset: 8, target_rva: 0x2AF20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 2, byte_offset: 16, target_rva: 0xB2C80, target_id: Some("?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 3, byte_offset: 24, target_rva: 0xB1750, target_id: Some("?FreeObject@OSF_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 5, byte_offset: 40, target_rva: 0x2A380, target_id: Some("?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 6, byte_offset: 48, target_rva: 0xB38E0, target_id: Some("?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 7, byte_offset: 56, target_rva: 0xB3010, target_id: Some("?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 8, byte_offset: 64, target_rva: 0xB0750, target_id: Some("?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 9, byte_offset: 72, target_rva: 0xB0610, target_id: Some("?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 10, byte_offset: 80, target_rva: 0xB4940, target_id: Some("?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 12, byte_offset: 96, target_rva: 0x8D5F0, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 13, byte_offset: 104, target_rva: 0x8D600, target_id: Some("?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 14, byte_offset: 112, target_rva: 0x29790, target_id: Some("?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 15, byte_offset: 120, target_rva: 0x28FC0, target_id: Some("?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 16, byte_offset: 128, target_rva: 0xB1770, target_id: Some("?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 17, byte_offset: 136, target_rva: 0xB2F20, target_id: Some("?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 21, byte_offset: 168, target_rva: 0xB0BE0, target_id: Some("?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 23, byte_offset: 184, target_rva: 0x8D5D0, target_id: Some("?Cancel@OSF_CCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 26, byte_offset: 208, target_rva: 0xB20A0, target_id: Some("?IssueNotification@OSF_CCALL@@EEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("private: virtual int __cdecl OSF_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 27, byte_offset: 216, target_rva: 0xB1F50, target_id: Some("?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 28, byte_offset: 224, target_rva: 0xB1F70, target_id: Some("?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 29, byte_offset: 232, target_rva: 0x8D5E0, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 30, byte_offset: 240, target_rva: 0x2B100, target_id: Some("?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0DB8, slot: 31, byte_offset: 248, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EB8, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EB8, slot: 1, byte_offset: 8, target_rva: 0x288C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EB8, slot: 2, byte_offset: 16, target_rva: 0xB2D60, target_id: Some("?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_CCONNECTION::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EB8, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EB8, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 1, byte_offset: 8, target_rva: 0x4AEF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 4, byte_offset: 32, target_rva: 0x4A9D0, target_id: Some("?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CASSOCIATION::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 5, byte_offset: 40, target_rva: 0xBCBD0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 6, byte_offset: 48, target_rva: 0xBCEB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0EE0, slot: 7, byte_offset: 56, target_rva: 0xBCF30, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 1, byte_offset: 8, target_rva: 0x759A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 3, byte_offset: 24, target_rva: 0x57C90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 5, byte_offset: 40, target_rva: 0x56D10, target_id: Some("?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 6, byte_offset: 48, target_rva: 0xC1930, target_id: Some("?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 7, byte_offset: 56, target_rva: 0xC1770, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 8, byte_offset: 64, target_rva: 0x75B90, target_id: Some("?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 9, byte_offset: 72, target_rva: 0x581B0, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 10, byte_offset: 80, target_rva: 0x57E20, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 12, byte_offset: 96, target_rva: 0x58120, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 13, byte_offset: 104, target_rva: 0x8D780, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 14, byte_offset: 112, target_rva: 0x57280, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 15, byte_offset: 120, target_rva: 0x55290, target_id: Some("?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 16, byte_offset: 128, target_rva: 0xBFF50, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 17, byte_offset: 136, target_rva: 0xC1570, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 21, byte_offset: 168, target_rva: 0x55660, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 26, byte_offset: 208, target_rva: 0x584E0, target_id: Some("?IssueNotification@LRPC_BASE_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 29, byte_offset: 232, target_rva: 0x8B890, target_id: Some("?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 30, byte_offset: 240, target_rva: 0x58500, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 31, byte_offset: 248, target_rva: 0x58190, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 32, byte_offset: 256, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 33, byte_offset: 264, target_rva: 0x8AED0, target_id: Some("?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 34, byte_offset: 272, target_rva: 0x57BD0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 35, byte_offset: 280, target_rva: 0xC0230, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 36, byte_offset: 288, target_rva: 0xC01B0, target_id: Some("?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 37, byte_offset: 296, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 38, byte_offset: 304, target_rva: 0x8AF20, target_id: Some("?ActualCancelCall@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 39, byte_offset: 312, target_rva: 0x8AE40, target_id: Some("?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 40, byte_offset: 320, target_rva: 0x8D780, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 41, byte_offset: 328, target_rva: 0x75BF0, target_id: Some("?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 42, byte_offset: 336, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 43, byte_offset: 344, target_rva: 0x75C10, target_id: Some("?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 44, byte_offset: 352, target_rva: 0x8D780, target_id: Some("?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE0F20, slot: 45, byte_offset: 360, target_rva: 0x8C900, target_id: Some("?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 1, byte_offset: 8, target_rva: 0x52B50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 3, byte_offset: 24, target_rva: 0x531B0, target_id: Some("?FreeObject@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 5, byte_offset: 40, target_rva: 0x52880, target_id: Some("?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 6, byte_offset: 48, target_rva: 0xC1930, target_id: Some("?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 7, byte_offset: 56, target_rva: 0xC1770, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 8, byte_offset: 64, target_rva: 0x52790, target_id: Some("?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 9, byte_offset: 72, target_rva: 0x581B0, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 10, byte_offset: 80, target_rva: 0x57E20, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 12, byte_offset: 96, target_rva: 0x58120, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 13, byte_offset: 104, target_rva: 0x8D790, target_id: Some("?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 14, byte_offset: 112, target_rva: 0x57280, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 15, byte_offset: 120, target_rva: 0x533B0, target_id: Some("?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 16, byte_offset: 128, target_rva: 0xBFF50, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 17, byte_offset: 136, target_rva: 0xC1570, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 21, byte_offset: 168, target_rva: 0x55660, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 26, byte_offset: 208, target_rva: 0x53760, target_id: Some("?IssueNotification@LRPC_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 29, byte_offset: 232, target_rva: 0x8B920, target_id: Some("?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 30, byte_offset: 240, target_rva: 0x58500, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 31, byte_offset: 248, target_rva: 0x58190, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 32, byte_offset: 256, target_rva: 0x54420, target_id: Some("?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 33, byte_offset: 264, target_rva: 0x537F0, target_id: Some("?AbortCall@LRPC_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 34, byte_offset: 272, target_rva: 0x53890, target_id: Some("?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 35, byte_offset: 280, target_rva: 0xBED00, target_id: Some("?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 36, byte_offset: 288, target_rva: 0x53B60, target_id: Some("?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 37, byte_offset: 296, target_rva: 0x53B90, target_id: Some("?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::UnregisterCallForCancels(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 38, byte_offset: 304, target_rva: 0x53C20, target_id: Some("?ActualCancelCall@LRPC_CCALL@@MEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("protected: virtual void __cdecl LRPC_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 39, byte_offset: 312, target_rva: 0x53C90, target_id: Some("?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 40, byte_offset: 320, target_rva: 0x53DB0, target_id: Some("?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleReinitSecurityAttributes(class RPCP_ALPC_SECURITY_ATTR *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 41, byte_offset: 328, target_rva: 0x53EC0, target_id: Some("?GetPresentationContext@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 42, byte_offset: 336, target_rva: 0x53EE0, target_id: Some("?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_CCALL::HandleCallbackSequence(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 43, byte_offset: 344, target_rva: 0x541C0, target_id: Some("?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 44, byte_offset: 352, target_rva: 0x54350, target_id: Some("?NotifyPreStateChange@LRPC_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 45, byte_offset: 360, target_rva: 0x7AF00, target_id: Some("?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 46, byte_offset: 368, target_rva: 0x52700, target_id: Some("?CallBound@LRPC_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1090, slot: 47, byte_offset: 376, target_rva: 0x543D0, target_id: Some("?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 1, byte_offset: 8, target_rva: 0x4FB10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 3, byte_offset: 24, target_rva: 0x57C90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 5, byte_offset: 40, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 6, byte_offset: 48, target_rva: 0xC1930, target_id: Some("?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 7, byte_offset: 56, target_rva: 0xC1770, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 8, byte_offset: 64, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 9, byte_offset: 72, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 10, byte_offset: 80, target_rva: 0x57E20, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 12, byte_offset: 96, target_rva: 0x58120, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 13, byte_offset: 104, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 14, byte_offset: 112, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 16, byte_offset: 128, target_rva: 0xBFF50, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 17, byte_offset: 136, target_rva: 0xC1570, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 21, byte_offset: 168, target_rva: 0x55660, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 25, byte_offset: 200, target_rva: 0xBFF10, target_id: Some("?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeAPCInfo(struct RPC_APC_INFO *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 26, byte_offset: 208, target_rva: 0x4F9F0, target_id: Some("?IssueNotification@LRPC_FAST_BIND_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_FAST_BIND_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 29, byte_offset: 232, target_rva: 0x8D5E0, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 30, byte_offset: 240, target_rva: 0x58500, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 31, byte_offset: 248, target_rva: 0x58190, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 32, byte_offset: 256, target_rva: 0x8D750, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 33, byte_offset: 264, target_rva: 0xBF530, target_id: Some("?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 34, byte_offset: 272, target_rva: 0x7B0F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 35, byte_offset: 280, target_rva: 0xC0230, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 36, byte_offset: 288, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 37, byte_offset: 296, target_rva: 0x8C900, target_id: Some("?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 38, byte_offset: 304, target_rva: 0xBF6A0, target_id: Some("?ActualCancelCall@LRPC_FAST_BIND_CCALL@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 39, byte_offset: 312, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 40, byte_offset: 320, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 41, byte_offset: 328, target_rva: 0x8D770, target_id: Some("?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ"), target_name: Some("protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 42, byte_offset: 336, target_rva: 0x8D750, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 43, byte_offset: 344, target_rva: 0x8D750, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 44, byte_offset: 352, target_rva: 0x4FAF0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_BIND_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_BIND_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 45, byte_offset: 360, target_rva: 0x4F9B0, target_id: Some("?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 46, byte_offset: 368, target_rva: 0x4FA90, target_id: Some("?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1210, slot: 47, byte_offset: 376, target_rva: 0x8D750, target_id: Some("?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 1, byte_offset: 8, target_rva: 0x46ED0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 3, byte_offset: 24, target_rva: 0x4F6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 5, byte_offset: 40, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 6, byte_offset: 48, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 7, byte_offset: 56, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 8, byte_offset: 64, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 9, byte_offset: 72, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 10, byte_offset: 80, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 12, byte_offset: 96, target_rva: 0x45E30, target_id: Some("?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 13, byte_offset: 104, target_rva: 0x45EF0, target_id: Some("?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 14, byte_offset: 112, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 16, byte_offset: 128, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 17, byte_offset: 136, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 18, byte_offset: 144, target_rva: 0x45E60, target_id: Some("?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 20, byte_offset: 160, target_rva: 0x4F3C0, target_id: Some("?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 21, byte_offset: 168, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 22, byte_offset: 176, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 23, byte_offset: 184, target_rva: 0x4F2D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 24, byte_offset: 192, target_rva: 0x8D6C0, target_id: Some("?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 25, byte_offset: 200, target_rva: 0xC3820, target_id: Some("?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 26, byte_offset: 208, target_rva: 0x2D740, target_id: Some("?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 27, byte_offset: 216, target_rva: 0x45CB0, target_id: Some("?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 28, byte_offset: 224, target_rva: 0x8D6D0, target_id: Some("?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 29, byte_offset: 232, target_rva: 0x8D6F0, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 30, byte_offset: 240, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 31, byte_offset: 248, target_rva: 0x8D810, target_id: Some("?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 32, byte_offset: 256, target_rva: 0x2D750, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 33, byte_offset: 264, target_rva: 0x45C80, target_id: Some("?SetTransportOption@LRPC_FAST_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 34, byte_offset: 272, target_rva: 0xC3950, target_id: Some("?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 35, byte_offset: 280, target_rva: 0x4D5F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 36, byte_offset: 288, target_rva: 0x8D6B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 37, byte_offset: 296, target_rva: 0x465A0, target_id: Some("?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::Bind(struct _RPC_ASYNC_STATE *, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 38, byte_offset: 304, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 39, byte_offset: 312, target_rva: 0x8D6E0, target_id: Some("?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 40, byte_offset: 320, target_rva: 0x8D800, target_id: Some("?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_BASE_BINDING_HANDLE::GetProtSeq(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 41, byte_offset: 328, target_rva: 0x8D750, target_id: Some("?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_FAST_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 42, byte_offset: 336, target_rva: 0x8D7F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 43, byte_offset: 344, target_rva: 0x8D750, target_id: Some("?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_FAST_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 44, byte_offset: 352, target_rva: 0x8D5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 45, byte_offset: 360, target_rva: 0x44E50, target_id: Some("?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::Unbind(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 46, byte_offset: 368, target_rva: 0x45D90, target_id: Some("?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::FreeEndpoint(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 47, byte_offset: 376, target_rva: 0x8D7F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 48, byte_offset: 384, target_rva: 0x45D80, target_id: Some("?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::SetEndpoint(unsigned short *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 49, byte_offset: 392, target_rva: 0x8D750, target_id: Some("?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_FAST_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 50, byte_offset: 400, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 51, byte_offset: 408, target_rva: 0x45DF0, target_id: Some("?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::CopyBindingHandleWithFailurePath(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 52, byte_offset: 416, target_rva: 0xC3AA0, target_id: Some("?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::RollbackBindingCopy(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 53, byte_offset: 424, target_rva: 0x45DE0, target_id: Some("?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CommitBindingCopy(class LRPC_BASE_BINDING_HANDLE *, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 54, byte_offset: 432, target_rva: 0x45DC0, target_id: Some("?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CopyBindingHandleWithoutFailurePath(class LRPC_BASE_BINDING_HANDLE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 55, byte_offset: 440, target_rva: 0x45C30, target_id: Some("?GetErrorAndErrorClass@LRPC_FAST_BINDING_HANDLE@@UEAA?AVLRPC_ERROR_CLASS@@PEAJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual class LRPC_ERROR_CLASS __cdecl LRPC_FAST_BINDING_HANDLE::GetErrorAndErrorClass(long *, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 56, byte_offset: 448, target_rva: 0x45C00, target_id: Some("?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BINDING_HANDLE::PrepareForRetry(long, class LRPC_BIND_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 57, byte_offset: 456, target_rva: 0x45BB0, target_id: Some("?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::AbortAssociation(long, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 58, byte_offset: 464, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 59, byte_offset: 472, target_rva: 0x45A50, target_id: Some("?CallStateChangeNotify@LRPC_FAST_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1390, slot: 60, byte_offset: 480, target_rva: 0x45A20, target_id: Some("?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_FAST_BINDING_HANDLE::AssociationReady(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 1, byte_offset: 8, target_rva: 0x524E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 3, byte_offset: 24, target_rva: 0x4F6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 5, byte_offset: 40, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 6, byte_offset: 48, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 7, byte_offset: 56, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 8, byte_offset: 64, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 9, byte_offset: 72, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 10, byte_offset: 80, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 12, byte_offset: 96, target_rva: 0x8D7D0, target_id: Some("?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 13, byte_offset: 104, target_rva: 0x50F70, target_id: Some("?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 14, byte_offset: 112, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 16, byte_offset: 128, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 17, byte_offset: 136, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 18, byte_offset: 144, target_rva: 0x521B0, target_id: Some("?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::BindingCopy(class BINDING_HANDLE * *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: Some("?GetDefaultIdentityTracking@LRPC_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 20, byte_offset: 160, target_rva: 0x4F3C0, target_id: Some("?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_BINDING_HANDLE::BindingFree(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 21, byte_offset: 168, target_rva: 0x52240, target_id: Some("?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::PrepareBindingHandle(class TRANS_INFO *, class DCE_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 22, byte_offset: 176, target_rva: 0x50D10, target_id: Some("?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 23, byte_offset: 184, target_rva: 0x4F2D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 24, byte_offset: 192, target_rva: 0x8D6C0, target_id: Some("?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::InquireDynamicEndpoint(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 25, byte_offset: 200, target_rva: 0xC3850, target_id: Some("?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::BindingReset(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 26, byte_offset: 208, target_rva: 0x50F20, target_id: Some("?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ"), target_name: Some("public: virtual struct CLIENT_AUTH_INFO * __cdecl LRPC_BINDING_HANDLE::InquireAuthInformation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 27, byte_offset: 216, target_rva: 0x50D50, target_id: Some("?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, class SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 28, byte_offset: 224, target_rva: 0x8D6D0, target_id: Some("?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z"), target_name: Some("public: virtual unsigned long __cdecl BINDING_HANDLE::MapAuthenticationLevel(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 29, byte_offset: 232, target_rva: 0x8D6F0, target_id: Some("?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z"), target_name: Some("public: virtual int __cdecl BINDING_HANDLE::SetTransportAuthentication(unsigned long, unsigned long, long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 30, byte_offset: 240, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 31, byte_offset: 248, target_rva: 0x8D810, target_id: Some("?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InquireTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 32, byte_offset: 256, target_rva: 0x2D750, target_id: Some("?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl BINDING_HANDLE::ReAcquireCredentialsIfNecessary(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 33, byte_offset: 264, target_rva: 0x4D6A0, target_id: Some("?SetTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJK_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 34, byte_offset: 272, target_rva: 0xC3950, target_id: Some("?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_BINDING_HANDLE::InqTransportOption(unsigned long, uint64_t *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 35, byte_offset: 280, target_rva: 0x4D5F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 36, byte_offset: 288, target_rva: 0x8D6B0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 37, byte_offset: 296, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 38, byte_offset: 304, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 39, byte_offset: 312, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 40, byte_offset: 320, target_rva: 0x8D800, target_id: Some("?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ"), target_name: Some("public: virtual unsigned long __cdecl LRPC_BASE_BINDING_HANDLE::GetProtSeq(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 41, byte_offset: 328, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 42, byte_offset: 336, target_rva: 0x8D7E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 43, byte_offset: 344, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 44, byte_offset: 352, target_rva: 0x8D5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 45, byte_offset: 360, target_rva: 0x506C0, target_id: Some("?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::Unbind(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 46, byte_offset: 368, target_rva: 0x52140, target_id: Some("?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::FreeEndpoint(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 47, byte_offset: 376, target_rva: 0x8D7E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 48, byte_offset: 384, target_rva: 0x52120, target_id: Some("?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::SetEndpoint(unsigned short *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 49, byte_offset: 392, target_rva: 0x8D740, target_id: Some("?GetDefaultIdentityTracking@LRPC_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ"), target_name: Some("public: virtual enum tagLrpcIdentityTracking __cdecl LRPC_BINDING_HANDLE::GetDefaultIdentityTracking(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 50, byte_offset: 400, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 51, byte_offset: 408, target_rva: 0x52170, target_id: Some("?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::CopyBindingHandleWithFailurePath(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 52, byte_offset: 416, target_rva: 0xC3A80, target_id: Some("?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::RollbackBindingCopy(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 53, byte_offset: 424, target_rva: 0x52160, target_id: Some("?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CommitBindingCopy(class LRPC_BASE_BINDING_HANDLE *, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 54, byte_offset: 432, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 55, byte_offset: 440, target_rva: 0x4FF50, target_id: Some("?GetErrorAndErrorClass@LRPC_BINDING_HANDLE@@UEAA?AVLRPC_ERROR_CLASS@@PEAJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual class LRPC_ERROR_CLASS __cdecl LRPC_BINDING_HANDLE::GetErrorAndErrorClass(long *, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 56, byte_offset: 448, target_rva: 0x50640, target_id: Some("?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BINDING_HANDLE::PrepareForRetry(long, class LRPC_BIND_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 57, byte_offset: 456, target_rva: 0x50580, target_id: Some("?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::AbortAssociation(long, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 58, byte_offset: 464, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 59, byte_offset: 472, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 60, byte_offset: 480, target_rva: 0x50540, target_id: Some("?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_BINDING_HANDLE::AssociationReady(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 61, byte_offset: 488, target_rva: 0xC3B80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 62, byte_offset: 496, target_rva: 0x8C900, target_id: Some("?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BINDING_HANDLE::CallStateChangeNotify(enum tagLrpcCallStates, class LRPC_BASE_CCALL *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xE1578, slot: 63, byte_offset: 504, target_rva: 0xC3D30, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 1, byte_offset: 8, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 3, byte_offset: 24, target_rva: 0x7B00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 4, byte_offset: 32, target_rva: 0x7AC0, target_id: Some("?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 5, byte_offset: 40, target_rva: 0x25140, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 6, byte_offset: 48, target_rva: 0x79F0, target_id: Some("?Abort@WS_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 7, byte_offset: 56, target_rva: 0xD1740, target_id: Some("?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC5C8, slot: 8, byte_offset: 64, target_rva: 0x8A740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 1, byte_offset: 8, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 3, byte_offset: 24, target_rva: 0x88C70, target_id: Some("?Receive@WS_SAN_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 4, byte_offset: 32, target_rva: 0x88CE0, target_id: Some("?Send@WS_SAN_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 5, byte_offset: 40, target_rva: 0x25140, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 6, byte_offset: 48, target_rva: 0x79F0, target_id: Some("?Abort@WS_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 7, byte_offset: 56, target_rva: 0xD1740, target_id: Some("?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC610, slot: 8, byte_offset: 64, target_rva: 0x8A740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 1, byte_offset: 8, target_rva: 0xD1610, target_id: Some("?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl NMP_CONNECTION::PrepareConnectionRelocation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 2, byte_offset: 16, target_rva: 0xD1560, target_id: Some("?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl NMP_CONNECTION::CompleteConnectionRelocation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 3, byte_offset: 24, target_rva: 0x7B00, target_id: Some("?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("public: virtual long __cdecl NMP_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 4, byte_offset: 32, target_rva: 0x86BB0, target_id: Some("?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("public: virtual long __cdecl NMP_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 5, byte_offset: 40, target_rva: 0x25140, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 6, byte_offset: 48, target_rva: 0x238B0, target_id: Some("?Abort@NMP_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl NMP_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 7, byte_offset: 56, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC658, slot: 8, byte_offset: 64, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6A0, slot: 0, byte_offset: 0, target_rva: 0x3D1D0, target_id: Some("?Dispatch@NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6A8, slot: 0, byte_offset: 0, target_rva: 0x715E0, target_id: Some("?Dispatch@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PFNFREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6A8, slot: 1, byte_offset: 8, target_rva: 0xC4920, target_id: Some("?Print@NDR_PFNFREE_POINTER_QUEUE_ELEMENT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl NDR_PFNFREE_POINTER_QUEUE_ELEMENT::Print(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6B8, slot: 0, byte_offset: 0, target_rva: 0x5A4F0, target_id: Some("?Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6C0, slot: 0, byte_offset: 0, target_rva: 0x5D5A0, target_id: Some("?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl NDR_MINICOMPUTE_QUEUE::Allocate(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6C0, slot: 1, byte_offset: 8, target_rva: 0x5D780, target_id: Some("?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z"), target_name: Some("public: virtual void __cdecl NDR_MINICOMPUTE_QUEUE::Free(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6D0, slot: 0, byte_offset: 0, target_rva: 0x5A1A0, target_id: Some("?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ"), target_name: Some("public: virtual class NDR_POINTER_QUEUE_ELEMENT * __cdecl OICF_POINTER_QUEUE_STATE::Allocate(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6D0, slot: 1, byte_offset: 8, target_rva: 0x5A280, target_id: Some("?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z"), target_name: Some("public: virtual void __cdecl OICF_POINTER_QUEUE_STATE::Free(class NDR_POINTER_QUEUE_ELEMENT *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6E0, slot: 0, byte_offset: 0, target_rva: 0x71540, target_id: Some("?Dispatch@NDR64_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_FREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6E8, slot: 0, byte_offset: 0, target_rva: 0x70420, target_id: Some("?Dispatch@NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6F0, slot: 0, byte_offset: 0, target_rva: 0x702E0, target_id: Some("?Dispatch@NDR64_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEC6F8, slot: 0, byte_offset: 0, target_rva: 0x83D30, target_id: Some("?Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_FREE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 1, byte_offset: 8, target_rva: 0xAAC30, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 3, byte_offset: 24, target_rva: 0xAB9C0, target_id: Some("?FreeObject@LRPC_SCALL_BROKEN_FLOW@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_SCALL_BROKEN_FLOW::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 5, byte_offset: 40, target_rva: 0x17010, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 6, byte_offset: 48, target_rva: 0xAD740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 7, byte_offset: 56, target_rva: 0xAD740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 8, byte_offset: 64, target_rva: 0x18840, target_id: Some("?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 9, byte_offset: 72, target_rva: 0xAB360, target_id: Some("?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 10, byte_offset: 80, target_rva: 0x17AA0, target_id: Some("?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 11, byte_offset: 88, target_rva: 0x17A20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 12, byte_offset: 96, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 13, byte_offset: 104, target_rva: 0x18EA0, target_id: Some("?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 14, byte_offset: 112, target_rva: 0x18D50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 16, byte_offset: 128, target_rva: 0xABA00, target_id: Some("?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 17, byte_offset: 136, target_rva: 0xAD050, target_id: Some("?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 19, byte_offset: 152, target_rva: 0x1A690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 21, byte_offset: 168, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 24, byte_offset: 192, target_rva: 0x1A680, target_id: Some("?TestCancel@LRPC_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 26, byte_offset: 208, target_rva: 0xB80E0, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 29, byte_offset: 232, target_rva: 0x1A5F0, target_id: Some("?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 30, byte_offset: 240, target_rva: 0x176E0, target_id: Some("?InquireProcNum@LRPC_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 31, byte_offset: 248, target_rva: 0x8D650, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 32, byte_offset: 256, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 33, byte_offset: 264, target_rva: 0x176C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 34, byte_offset: 272, target_rva: 0x17530, target_id: Some("?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 35, byte_offset: 280, target_rva: 0x17440, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 36, byte_offset: 288, target_rva: 0x178C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 37, byte_offset: 296, target_rva: 0x17850, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 38, byte_offset: 304, target_rva: 0xAC490, target_id: Some("?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 39, byte_offset: 312, target_rva: 0xAD6E0, target_id: Some("?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 40, byte_offset: 320, target_rva: 0x175B0, target_id: Some("?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 41, byte_offset: 328, target_rva: 0x17610, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 42, byte_offset: 336, target_rva: 0x8D5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 43, byte_offset: 344, target_rva: 0x8D590, target_id: Some("?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 44, byte_offset: 352, target_rva: 0x176F0, target_id: Some("?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 45, byte_offset: 360, target_rva: 0x1A6A0, target_id: Some("?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 46, byte_offset: 368, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 47, byte_offset: 376, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 48, byte_offset: 384, target_rva: 0x17F50, target_id: Some("?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 49, byte_offset: 392, target_rva: 0x17F20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 50, byte_offset: 400, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 51, byte_offset: 408, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 52, byte_offset: 416, target_rva: 0x17750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 53, byte_offset: 424, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 54, byte_offset: 432, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 55, byte_offset: 440, target_rva: 0xACD50, target_id: Some("?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 56, byte_offset: 448, target_rva: 0x16ED0, target_id: Some("?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xECF58, slot: 57, byte_offset: 456, target_rva: 0x1A5A0, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SCALL::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 1, byte_offset: 8, target_rva: 0xAAC30, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 3, byte_offset: 24, target_rva: 0x181F0, target_id: Some("?FreeObject@LRPC_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 5, byte_offset: 40, target_rva: 0x17010, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 6, byte_offset: 48, target_rva: 0xAD740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 7, byte_offset: 56, target_rva: 0xAD740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 8, byte_offset: 64, target_rva: 0x18840, target_id: Some("?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 9, byte_offset: 72, target_rva: 0xAB360, target_id: Some("?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 10, byte_offset: 80, target_rva: 0x17AA0, target_id: Some("?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 11, byte_offset: 88, target_rva: 0x17A20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 12, byte_offset: 96, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 13, byte_offset: 104, target_rva: 0x18EA0, target_id: Some("?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 14, byte_offset: 112, target_rva: 0xABAD0, target_id: Some("?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 16, byte_offset: 128, target_rva: 0xABA00, target_id: Some("?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 17, byte_offset: 136, target_rva: 0xAD050, target_id: Some("?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 19, byte_offset: 152, target_rva: 0x1A690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 21, byte_offset: 168, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 24, byte_offset: 192, target_rva: 0x1A680, target_id: Some("?TestCancel@LRPC_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl LRPC_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 26, byte_offset: 208, target_rva: 0xB80E0, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 29, byte_offset: 232, target_rva: 0x1A5F0, target_id: Some("?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 30, byte_offset: 240, target_rva: 0x176E0, target_id: Some("?InquireProcNum@LRPC_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 31, byte_offset: 248, target_rva: 0x8D650, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 32, byte_offset: 256, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 33, byte_offset: 264, target_rva: 0x176C0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 34, byte_offset: 272, target_rva: 0x17530, target_id: Some("?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 35, byte_offset: 280, target_rva: 0x17440, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 36, byte_offset: 288, target_rva: 0xAC340, target_id: Some("?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL_AVRF::ImpersonateClient(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 37, byte_offset: 296, target_rva: 0x17850, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 38, byte_offset: 304, target_rva: 0xAC490, target_id: Some("?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 39, byte_offset: 312, target_rva: 0xAD6E0, target_id: Some("?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 40, byte_offset: 320, target_rva: 0x175B0, target_id: Some("?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 41, byte_offset: 328, target_rva: 0x17610, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 42, byte_offset: 336, target_rva: 0x8D5A0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 43, byte_offset: 344, target_rva: 0x8D590, target_id: Some("?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 44, byte_offset: 352, target_rva: 0x176F0, target_id: Some("?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 45, byte_offset: 360, target_rva: 0x1A6A0, target_id: Some("?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 46, byte_offset: 368, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 47, byte_offset: 376, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 48, byte_offset: 384, target_rva: 0x17F50, target_id: Some("?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 49, byte_offset: 392, target_rva: 0x17F20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 50, byte_offset: 400, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 51, byte_offset: 408, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 52, byte_offset: 416, target_rva: 0x17750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 53, byte_offset: 424, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 54, byte_offset: 432, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 55, byte_offset: 440, target_rva: 0xACD50, target_id: Some("?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 56, byte_offset: 448, target_rva: 0x16ED0, target_id: Some("?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED128, slot: 57, byte_offset: 456, target_rva: 0xABB30, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_SCALL_AVRF::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED2F8, slot: 0, byte_offset: 0, target_rva: 0xBD8F0, target_id: Some("?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_SERVER_PIPE_SENDER::KillPipe(long, int, int *, class LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED2F8, slot: 1, byte_offset: 8, target_rva: 0xBD450, target_id: Some("?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z"), target_name: Some("private: virtual int __cdecl LRPC_SERVER_PIPE_SENDER::CanSendThisBuffer(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED2F8, slot: 2, byte_offset: 16, target_rva: 0xBDBD0, target_id: Some("?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_SERVER_PIPE_SENDER::PreinitRequestAlpcHeaders(struct _LRPC_REQUEST_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED2F8, slot: 3, byte_offset: 24, target_rva: 0xBD480, target_id: Some("?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z"), target_name: Some("private: virtual long __cdecl LRPC_SERVER_PIPE_SENDER::HandlePipeAckBuffer(struct _LRPC_PIPE_ACK *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED2F8, slot: 4, byte_offset: 32, target_rva: 0xBD3C0, target_id: Some("?AllocateSentPipeChunkInfo@LRPC_SERVER_PIPE_SENDER@@EEAAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@_KKPEAX@Z"), target_name: Some("private: virtual class LRPC_SENT_PIPE_BUFFER_INFO * __cdecl LRPC_SERVER_PIPE_SENDER::AllocateSentPipeChunkInfo(uint64_t, unsigned long, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED2F8, slot: 5, byte_offset: 40, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED328, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED328, slot: 1, byte_offset: 8, target_rva: 0xAABC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED328, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED328, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED328, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED328, slot: 5, byte_offset: 40, target_rva: 0x83400, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 1, byte_offset: 8, target_rva: 0xAAB80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 5, byte_offset: 40, target_rva: 0x13520, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 6, byte_offset: 48, target_rva: 0xAD7E0, target_id: Some("?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStopAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 7, byte_offset: 56, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 8, byte_offset: 64, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 9, byte_offset: 72, target_rva: 0x13460, target_id: Some("?CompleteListen@LRPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::CompleteListen(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 10, byte_offset: 80, target_rva: 0x12830, target_id: Some("?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CompleteListenAbort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 11, byte_offset: 88, target_rva: 0x14B30, target_id: Some("?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z"), target_name: Some("public: virtual long __cdecl LRPC_ADDRESS::ServerStartingToListen(unsigned int, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 12, byte_offset: 96, target_rva: 0x14B20, target_id: Some("?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::ServerStoppedListening(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 13, byte_offset: 104, target_rva: 0x8D6A0, target_id: Some("?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl RPC_ADDRESS::InqNumberOfActiveCalls(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 14, byte_offset: 112, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 15, byte_offset: 120, target_rva: 0x13270, target_id: Some("?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::DestroyContextHandlesForInterface(struct _RPC_SERVER_INTERFACE *, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 16, byte_offset: 128, target_rva: 0x13200, target_id: Some("?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupIdleSContexts(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 17, byte_offset: 136, target_rva: 0x12730, target_id: Some("?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ"), target_name: Some("public: virtual struct NETWORK_ADDRESS_VECTOR * __cdecl LRPC_ADDRESS::GetNetworkAddressVector(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 18, byte_offset: 144, target_rva: 0xAB660, target_id: Some("?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupSparsePipes(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 19, byte_offset: 152, target_rva: 0x12DD0, target_id: Some("?CleanupCachedSections@LRPC_ADDRESS@@EEAAXXZ"), target_name: Some("private: virtual void __cdecl LRPC_ADDRESS::CleanupCachedSections(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 20, byte_offset: 160, target_rva: 0x12AF0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 21, byte_offset: 168, target_rva: 0x12A80, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 22, byte_offset: 176, target_rva: 0x12820, target_id: Some("?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 23, byte_offset: 184, target_rva: 0xAD710, target_id: Some("?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED358, slot: 24, byte_offset: 192, target_rva: 0xABB30, target_id: Some("?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS_AVRF@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_ADDRESS_AVRF::GetRpcpStrictAlpcToRpcStatus(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 1, byte_offset: 8, target_rva: 0xAFDC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 2, byte_offset: 16, target_rva: 0xB2C80, target_id: Some("?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 3, byte_offset: 24, target_rva: 0xB1750, target_id: Some("?FreeObject@OSF_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 5, byte_offset: 40, target_rva: 0xB48E0, target_id: Some("?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 6, byte_offset: 48, target_rva: 0xB3900, target_id: Some("?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 7, byte_offset: 56, target_rva: 0xB3010, target_id: Some("?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 8, byte_offset: 64, target_rva: 0xB07A0, target_id: Some("?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 9, byte_offset: 72, target_rva: 0xB0610, target_id: Some("?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 10, byte_offset: 80, target_rva: 0xB4940, target_id: Some("?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 12, byte_offset: 96, target_rva: 0x8D5F0, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 13, byte_offset: 104, target_rva: 0x8D600, target_id: Some("?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 14, byte_offset: 112, target_rva: 0xB17D0, target_id: Some("?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 15, byte_offset: 120, target_rva: 0x28FC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 16, byte_offset: 128, target_rva: 0xB1770, target_id: Some("?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 17, byte_offset: 136, target_rva: 0xB2F20, target_id: Some("?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 21, byte_offset: 168, target_rva: 0xB0BE0, target_id: Some("?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::CancelAsyncCall(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 23, byte_offset: 184, target_rva: 0x8D5D0, target_id: Some("?Cancel@OSF_CCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_CCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 26, byte_offset: 208, target_rva: 0xB20A0, target_id: Some("?IssueNotification@OSF_CCALL@@EEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("private: virtual int __cdecl OSF_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 27, byte_offset: 216, target_rva: 0xB1F50, target_id: Some("?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 28, byte_offset: 224, target_rva: 0xB1F70, target_id: Some("?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z"), target_name: Some("private: virtual long __cdecl OSF_CCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 29, byte_offset: 232, target_rva: 0x8D5E0, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 30, byte_offset: 240, target_rva: 0x2B100, target_id: Some("?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED420, slot: 31, byte_offset: 248, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 1, byte_offset: 8, target_rva: 0xB52F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 2, byte_offset: 16, target_rva: 0x87260, target_id: Some("?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::ProcessSendComplete(long, unsigned char *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 3, byte_offset: 24, target_rva: 0x20190, target_id: Some("?FreeObject@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 4, byte_offset: 32, target_rva: 0x202C0, target_id: Some("?RemoveReference@OSF_SCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl OSF_SCALL::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 5, byte_offset: 40, target_rva: 0x87960, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 6, byte_offset: 48, target_rva: 0x1DDA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 7, byte_offset: 56, target_rva: 0xB6140, target_id: Some("?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 8, byte_offset: 64, target_rva: 0x87760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 9, byte_offset: 72, target_rva: 0xB54C0, target_id: Some("?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 10, byte_offset: 80, target_rva: 0x877E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 11, byte_offset: 88, target_rva: 0xB5330, target_id: Some("?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::AbortAsyncCall(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 12, byte_offset: 96, target_rva: 0x8D5F0, target_id: Some("?GetCallStatus@CALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl CALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 13, byte_offset: 104, target_rva: 0x87930, target_id: Some("?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 14, byte_offset: 112, target_rva: 0xB5BB0, target_id: Some("?GetBuffer@OSF_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 15, byte_offset: 120, target_rva: 0x1FD30, target_id: Some("?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 16, byte_offset: 128, target_rva: 0xB5B90, target_id: Some("?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 17, byte_offset: 136, target_rva: 0xB6080, target_id: Some("?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 19, byte_offset: 152, target_rva: 0x1A690, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 21, byte_offset: 168, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 23, byte_offset: 184, target_rva: 0x8D630, target_id: Some("?Cancel@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::Cancel(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 24, byte_offset: 192, target_rva: 0x8D690, target_id: Some("?TestCancel@OSF_SCALL@@UEAAIXZ"), target_name: Some("public: virtual unsigned int __cdecl OSF_SCALL::TestCancel(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 26, byte_offset: 208, target_rva: 0xB80E0, target_id: Some("?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl SCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 27, byte_offset: 216, target_rva: 0x20440, target_id: Some("?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContext(void * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 28, byte_offset: 224, target_rva: 0x87B60, target_id: Some("?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqSecurityContextKeyInfo(void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 29, byte_offset: 232, target_rva: 0x8D5E0, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 30, byte_offset: 240, target_rva: 0x20480, target_id: Some("?InquireProcNum@OSF_SCALL@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 31, byte_offset: 248, target_rva: 0x8D650, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 32, byte_offset: 256, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 33, byte_offset: 264, target_rva: 0x87A70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 34, byte_offset: 272, target_rva: 0x87850, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 35, byte_offset: 280, target_rva: 0x1FB70, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 36, byte_offset: 288, target_rva: 0x1DCD0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 37, byte_offset: 296, target_rva: 0x1DC50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 38, byte_offset: 304, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 39, byte_offset: 312, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 40, byte_offset: 320, target_rva: 0x87140, target_id: Some("?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 41, byte_offset: 328, target_rva: 0x87090, target_id: Some("?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 42, byte_offset: 336, target_rva: 0x20460, target_id: Some("?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 43, byte_offset: 344, target_rva: 0x8D670, target_id: Some("?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 44, byte_offset: 352, target_rva: 0x1DA90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 45, byte_offset: 360, target_rva: 0x86CA0, target_id: Some("?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 46, byte_offset: 368, target_rva: 0xB5E90, target_id: Some("?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 47, byte_offset: 376, target_rva: 0x8D640, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 48, byte_offset: 384, target_rva: 0x1DB50, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 49, byte_offset: 392, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 50, byte_offset: 400, target_rva: 0xB5AE0, target_id: Some("?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVAuditCacheEntry@@@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class AuditCacheEntry * *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 51, byte_offset: 408, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 52, byte_offset: 416, target_rva: 0x87160, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 53, byte_offset: 424, target_rva: 0xB6660, target_id: Some("?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z"), target_name: Some("public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 54, byte_offset: 432, target_rva: 0xB65F0, target_id: Some("?SetTransportOption@OSF_SCALL@@UEAAXK_K@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::SetTransportOption(unsigned long, uint64_t)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 55, byte_offset: 440, target_rva: 0xB5F40, target_id: Some("?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 56, byte_offset: 448, target_rva: 0x1D8E0, target_id: Some("?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED520, slot: 57, byte_offset: 456, target_rva: 0xA8B10, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 1, byte_offset: 8, target_rva: 0xBC950, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 3, byte_offset: 24, target_rva: 0x57C90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 5, byte_offset: 40, target_rva: 0xC1B10, target_id: Some("?SendReceive@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 6, byte_offset: 48, target_rva: 0xC1A00, target_id: Some("?Send@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 7, byte_offset: 56, target_rva: 0xC1770, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 8, byte_offset: 64, target_rva: 0xBFD30, target_id: Some("?AsyncSend@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 9, byte_offset: 72, target_rva: 0x581B0, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 10, byte_offset: 80, target_rva: 0x57E20, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 12, byte_offset: 96, target_rva: 0x58120, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 13, byte_offset: 104, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 14, byte_offset: 112, target_rva: 0xC0150, target_id: Some("?GetBuffer@LRPC_FAST_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 15, byte_offset: 120, target_rva: 0x55290, target_id: Some("?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 16, byte_offset: 128, target_rva: 0xBFF50, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 17, byte_offset: 136, target_rva: 0xC1570, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 21, byte_offset: 168, target_rva: 0x55660, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 26, byte_offset: 208, target_rva: 0x584E0, target_id: Some("?IssueNotification@LRPC_BASE_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_BASE_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 29, byte_offset: 232, target_rva: 0x8B890, target_id: Some("?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 30, byte_offset: 240, target_rva: 0x58500, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 31, byte_offset: 248, target_rva: 0x58190, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 32, byte_offset: 256, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 33, byte_offset: 264, target_rva: 0x8AED0, target_id: Some("?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 34, byte_offset: 272, target_rva: 0x57BD0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 35, byte_offset: 280, target_rva: 0xC0230, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 36, byte_offset: 288, target_rva: 0xC01B0, target_id: Some("?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 37, byte_offset: 296, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 38, byte_offset: 304, target_rva: 0x8AF20, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 39, byte_offset: 312, target_rva: 0x8AE40, target_id: Some("?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z"), target_name: Some("private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 40, byte_offset: 320, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 41, byte_offset: 328, target_rva: 0x75BF0, target_id: Some("?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 42, byte_offset: 336, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 43, byte_offset: 344, target_rva: 0x75C10, target_id: Some("?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 44, byte_offset: 352, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED6F0, slot: 45, byte_offset: 360, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 1, byte_offset: 8, target_rva: 0xBC910, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 3, byte_offset: 24, target_rva: 0x531B0, target_id: Some("?FreeObject@LRPC_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 5, byte_offset: 40, target_rva: 0xC1A60, target_id: Some("?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::SendReceive(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 6, byte_offset: 48, target_rva: 0xC1A00, target_id: Some("?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 7, byte_offset: 56, target_rva: 0xC1770, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 8, byte_offset: 64, target_rva: 0xBFCD0, target_id: Some("?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::AsyncSend(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 9, byte_offset: 72, target_rva: 0x581B0, target_id: Some("?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::AsyncReceive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 10, byte_offset: 80, target_rva: 0x57E20, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 12, byte_offset: 96, target_rva: 0x58120, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 13, byte_offset: 104, target_rva: 0x8D790, target_id: Some("?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 14, byte_offset: 112, target_rva: 0xC0150, target_id: Some("?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL_AVRF::GetBuffer(struct _RPC_MESSAGE *, struct _GUID *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 15, byte_offset: 120, target_rva: 0x533B0, target_id: Some("?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::FreeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 16, byte_offset: 128, target_rva: 0xBFF50, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 17, byte_offset: 136, target_rva: 0xC1570, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 21, byte_offset: 168, target_rva: 0x55660, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 25, byte_offset: 200, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 26, byte_offset: 208, target_rva: 0x53760, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 29, byte_offset: 232, target_rva: 0x8B920, target_id: Some("?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 30, byte_offset: 240, target_rva: 0x58500, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 31, byte_offset: 248, target_rva: 0x58190, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 32, byte_offset: 256, target_rva: 0x54420, target_id: Some("?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 33, byte_offset: 264, target_rva: 0x537F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 34, byte_offset: 272, target_rva: 0x53890, target_id: Some("?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 35, byte_offset: 280, target_rva: 0xBED00, target_id: Some("?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 36, byte_offset: 288, target_rva: 0x53B60, target_id: Some("?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 37, byte_offset: 296, target_rva: 0x53B90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 38, byte_offset: 304, target_rva: 0x53C20, target_id: Some("?ActualCancelCall@LRPC_CCALL@@MEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("protected: virtual void __cdecl LRPC_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 39, byte_offset: 312, target_rva: 0x53C90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 40, byte_offset: 320, target_rva: 0x53DB0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 41, byte_offset: 328, target_rva: 0x53EC0, target_id: Some("?GetPresentationContext@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 42, byte_offset: 336, target_rva: 0x53EE0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 43, byte_offset: 344, target_rva: 0x541C0, target_id: Some("?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ"), target_name: Some("private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 44, byte_offset: 352, target_rva: 0x54350, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 45, byte_offset: 360, target_rva: 0x7AF00, target_id: Some("?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 46, byte_offset: 368, target_rva: 0x52700, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED860, slot: 47, byte_offset: 376, target_rva: 0x543D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED9E0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED9E0, slot: 1, byte_offset: 8, target_rva: 0xBC890, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED9E0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xED9E0, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xED9E0, slot: 4, byte_offset: 32, target_rva: 0x4A9D0, target_id: Some("?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_CASSOCIATION::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA08, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA08, slot: 1, byte_offset: 8, target_rva: 0xBD300, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA08, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA08, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA08, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA30, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA30, slot: 1, byte_offset: 8, target_rva: 0xBD2D0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA30, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA30, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA30, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA58, slot: 0, byte_offset: 0, target_rva: 0xBD720, target_id: Some("?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_PIPE_RECEIVER::KillPipe(long, int, int *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA58, slot: 1, byte_offset: 8, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA68, slot: 0, byte_offset: 0, target_rva: 0xBD7A0, target_id: Some("?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_PIPE_SENDER::KillPipe(long, int, int *, class LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, struct _LIST_ENTRY *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA68, slot: 1, byte_offset: 8, target_rva: 0xBD420, target_id: Some("?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z"), target_name: Some("protected: virtual int __cdecl LRPC_PIPE_SENDER::CanSendThisBuffer(unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA68, slot: 2, byte_offset: 16, target_rva: 0x8D760, target_id: Some("?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_PIPE_SENDER::PreinitRequestAlpcHeaders(struct _LRPC_REQUEST_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA68, slot: 3, byte_offset: 24, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA68, slot: 4, byte_offset: 32, target_rva: 0xBD330, target_id: Some("?AllocateSentPipeChunkInfo@LRPC_PIPE_SENDER@@EEAAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@_KKPEAX@Z"), target_name: Some("private: virtual class LRPC_SENT_PIPE_BUFFER_INFO * __cdecl LRPC_PIPE_SENDER::AllocateSentPipeChunkInfo(uint64_t, unsigned long, void *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA68, slot: 5, byte_offset: 40, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA98, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA98, slot: 1, byte_offset: 8, target_rva: 0xBF500, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA98, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA98, slot: 3, byte_offset: 24, target_rva: 0x54890, target_id: Some("?FreeObject@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDA98, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 1, byte_offset: 8, target_rva: 0xC37E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 3, byte_offset: 24, target_rva: 0x57C90, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 4, byte_offset: 32, target_rva: 0x54450, target_id: Some("?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl REFERENCED_OBJECT::RemoveReference(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 5, byte_offset: 40, target_rva: 0xC1AC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 6, byte_offset: 48, target_rva: 0xC1A00, target_id: Some("?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL_AVRF::Send(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 7, byte_offset: 56, target_rva: 0xC1770, target_id: Some("?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::Receive(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 8, byte_offset: 64, target_rva: 0xC1AC0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 9, byte_offset: 72, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 10, byte_offset: 80, target_rva: 0x57E20, target_id: Some("?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::SetAsyncHandle(struct _RPC_ASYNC_STATE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 11, byte_offset: 88, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 12, byte_offset: 96, target_rva: 0x58120, target_id: Some("?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::GetCallStatus(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 13, byte_offset: 104, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 14, byte_offset: 112, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 16, byte_offset: 128, target_rva: 0xBFF50, target_id: Some("?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::FreePipeBuffer(struct _RPC_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 17, byte_offset: 136, target_rva: 0xC1570, target_id: Some("?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z"), target_name: Some("public: virtual long __cdecl LRPC_BASE_CCALL::ReallocPipeBuffer(struct _RPC_MESSAGE *, unsigned int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 18, byte_offset: 144, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 19, byte_offset: 152, target_rva: 0x8D740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 20, byte_offset: 160, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 21, byte_offset: 168, target_rva: 0x55660, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 22, byte_offset: 176, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 23, byte_offset: 184, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 24, byte_offset: 192, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 25, byte_offset: 200, target_rva: 0xBFF10, target_id: Some("?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeAPCInfo(struct RPC_APC_INFO *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 26, byte_offset: 208, target_rva: 0x4F9F0, target_id: Some("?IssueNotification@LRPC_FAST_BIND_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z"), target_name: Some("public: virtual int __cdecl LRPC_FAST_BIND_CCALL::IssueNotification(enum _RPC_ASYNC_EVENT)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 27, byte_offset: 216, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 28, byte_offset: 224, target_rva: 0x8D6E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 29, byte_offset: 232, target_rva: 0x8D5E0, target_id: Some("?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z"), target_name: Some("public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 30, byte_offset: 240, target_rva: 0x58500, target_id: Some("?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ"), target_name: Some("public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 31, byte_offset: 248, target_rva: 0x58190, target_id: Some("?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 32, byte_offset: 256, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 33, byte_offset: 264, target_rva: 0xBF530, target_id: Some("?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 34, byte_offset: 272, target_rva: 0x7B0F0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 35, byte_offset: 280, target_rva: 0xC0230, target_id: Some("?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z"), target_name: Some("public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 36, byte_offset: 288, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 37, byte_offset: 296, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 38, byte_offset: 304, target_rva: 0xBF6A0, target_id: Some("?ActualCancelCall@LRPC_FAST_BIND_CCALL@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z"), target_name: Some("public: virtual void __cdecl LRPC_FAST_BIND_CCALL::ActualCancelCall(enum tagLrpcCallStates, class LRPC_CASSOCIATION *, class LRPC_BASE_BINDING_HANDLE *, class LRPC_FAST_CAUSAL_FLOW *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 39, byte_offset: 312, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 40, byte_offset: 320, target_rva: 0x8D780, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 41, byte_offset: 328, target_rva: 0x8D770, target_id: Some("?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ"), target_name: Some("protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 42, byte_offset: 336, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 43, byte_offset: 344, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 44, byte_offset: 352, target_rva: 0x4FAF0, target_id: Some("?NotifyPreStateChange@LRPC_FAST_BIND_CCALL@@EEAAXW4tagLrpcCallStates@@@Z"), target_name: Some("private: virtual void __cdecl LRPC_FAST_BIND_CCALL::NotifyPreStateChange(enum tagLrpcCallStates)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 45, byte_offset: 360, target_rva: 0x4F9B0, target_id: Some("?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 46, byte_offset: 368, target_rva: 0x4FA90, target_id: Some("?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z"), target_name: Some("public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDAC0, slot: 47, byte_offset: 376, target_rva: 0x8D750, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC40, slot: 0, byte_offset: 0, target_rva: 0xD06C0, target_id: Some("?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ"), target_name: Some("public: virtual class NDR_POINTER_QUEUE_ELEMENT * __cdecl NONOICF_POINTER_QUEUE_STATE::Allocate(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC40, slot: 1, byte_offset: 8, target_rva: 0x8D940, target_id: Some("?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z"), target_name: Some("public: virtual void __cdecl NONOICF_POINTER_QUEUE_STATE::Free(class NDR_POINTER_QUEUE_ELEMENT *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC50, slot: 0, byte_offset: 0, target_rva: 0xC57C0, target_id: Some("?Dispatch@NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC58, slot: 0, byte_offset: 0, target_rva: 0xC56A0, target_id: Some("?Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC60, slot: 0, byte_offset: 0, target_rva: 0xC65E0, target_id: Some("?Dispatch@NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC68, slot: 0, byte_offset: 0, target_rva: 0xC5FF0, target_id: Some("?Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC70, slot: 0, byte_offset: 0, target_rva: 0xC9F80, target_id: Some("?Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC78, slot: 0, byte_offset: 0, target_rva: 0xCA200, target_id: Some("?Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC80, slot: 0, byte_offset: 0, target_rva: 0xCAB90, target_id: Some("?Dispatch@NDR_CONVERT_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_CONVERT_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 0, byte_offset: 0, target_rva: 0x8D910, target_id: Some("?GetPipeDesc@NDR_PIPE_HELPER32@@UEAAPEAU_NDR_PIPE_DESC@@XZ"), target_name: Some("public: virtual struct _NDR_PIPE_DESC * __cdecl NDR_PIPE_HELPER32::GetPipeDesc(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 1, byte_offset: 8, target_rva: 0xD3550, target_id: Some("?InitParamEnum@NDR_PIPE_HELPER32@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::InitParamEnum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 2, byte_offset: 16, target_rva: 0xCE280, target_id: Some("?GotoNextParam@NDR_PIPE_HELPER32@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::GotoNextParam(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 3, byte_offset: 24, target_rva: 0xCE240, target_id: Some("?GetParamPipeFlags@NDR_PIPE_HELPER32@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl NDR_PIPE_HELPER32::GetParamPipeFlags(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 4, byte_offset: 32, target_rva: 0x8D8F0, target_id: Some("?GetParamTypeFormat@NDR_PIPE_HELPER32@@UEAAPEBEXZ"), target_name: Some("public: virtual unsigned char const * __cdecl NDR_PIPE_HELPER32::GetParamTypeFormat(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 5, byte_offset: 40, target_rva: 0x8D8E0, target_id: Some("?GetParamArgument@NDR_PIPE_HELPER32@@UEAAPEADXZ"), target_name: Some("public: virtual char * __cdecl NDR_PIPE_HELPER32::GetParamArgument(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 6, byte_offset: 48, target_rva: 0xCE2B0, target_id: Some("?InitPipeStateWithType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::InitPipeStateWithType(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 7, byte_offset: 56, target_rva: 0xCE3D0, target_id: Some("?MarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::MarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 8, byte_offset: 64, target_rva: 0xD04A0, target_id: Some("?UnmarshallType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::UnmarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 9, byte_offset: 72, target_rva: 0xCE100, target_id: Some("?BufferSizeType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::BufferSizeType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 10, byte_offset: 80, target_rva: 0xCE1A0, target_id: Some("?ConvertType@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::ConvertType(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 11, byte_offset: 88, target_rva: 0x8D8C0, target_id: Some("?BufferSizeChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::BufferSizeChunkCounter(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 12, byte_offset: 96, target_rva: 0xD0410, target_id: Some("?UnmarshallChunkCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::UnmarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 13, byte_offset: 104, target_rva: 0xCE380, target_id: Some("?MarshallChunkCounter@NDR_PIPE_HELPER32@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER32::MarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 14, byte_offset: 112, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 15, byte_offset: 120, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 16, byte_offset: 128, target_rva: 0x8D930, target_id: Some("?VerifyChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::VerifyChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDC88, slot: 17, byte_offset: 136, target_rva: 0x8D920, target_id: Some("?HasChunkTailCounter@NDR_PIPE_HELPER32@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER32::HasChunkTailCounter(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 0, byte_offset: 0, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 1, byte_offset: 8, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 2, byte_offset: 16, target_rva: 0x8C900, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 3, byte_offset: 24, target_rva: 0xD16A0, target_id: Some("?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CLIENT_CONNECTION::Receive(void *, void *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 4, byte_offset: 32, target_rva: 0xD14A0, target_id: Some("?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z"), target_name: Some("private: virtual long __cdecl WS_SAN_CLIENT_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 5, byte_offset: 40, target_rva: 0x25140, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 6, byte_offset: 48, target_rva: 0x79F0, target_id: Some("?Abort@WS_CONNECTION@@UEAAJXZ"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::Abort(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 7, byte_offset: 56, target_rva: 0xD1740, target_id: Some("?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z"), target_name: Some("public: virtual long __cdecl WS_CONNECTION::TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 8, byte_offset: 64, target_rva: 0x8A740, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 9, byte_offset: 72, target_rva: 0xD8EA0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 10, byte_offset: 80, target_rva: 0xDB570, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 11, byte_offset: 88, target_rva: 0xD90E0, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 12, byte_offset: 96, target_rva: 0xD6B00, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 13, byte_offset: 104, target_rva: 0xDBC60, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDD18, slot: 14, byte_offset: 112, target_rva: 0x9B60, target_id: None, target_name: None, ambiguous: true, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDA0, slot: 0, byte_offset: 0, target_rva: 0xD3080, target_id: Some("?Dispatch@NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDA8, slot: 0, byte_offset: 0, target_rva: 0xD3040, target_id: Some("?Dispatch@NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_MEMSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 0, byte_offset: 0, target_rva: 0x8D910, target_id: Some("?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ"), target_name: Some("public: virtual struct _NDR_PIPE_DESC * __cdecl NDR_PIPE_HELPER64::GetPipeDesc(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 1, byte_offset: 8, target_rva: 0xD3550, target_id: Some("?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::InitParamEnum(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 2, byte_offset: 16, target_rva: 0xD3520, target_id: Some("?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::GotoNextParam(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 3, byte_offset: 24, target_rva: 0xD34E0, target_id: Some("?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ"), target_name: Some("public: virtual unsigned short __cdecl NDR_PIPE_HELPER64::GetParamPipeFlags(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 4, byte_offset: 32, target_rva: 0x8D9F0, target_id: Some("?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ"), target_name: Some("public: virtual unsigned char const * __cdecl NDR_PIPE_HELPER64::GetParamTypeFormat(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 5, byte_offset: 40, target_rva: 0x8D9E0, target_id: Some("?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ"), target_name: Some("public: virtual char * __cdecl NDR_PIPE_HELPER64::GetParamArgument(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 6, byte_offset: 48, target_rva: 0xD3570, target_id: Some("?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::InitPipeStateWithType(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 7, byte_offset: 56, target_rva: 0xD36A0, target_id: Some("?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 8, byte_offset: 64, target_rva: 0xD3850, target_id: Some("?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::UnmarshallType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 9, byte_offset: 72, target_rva: 0xD3450, target_id: Some("?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeType(struct _NDR_PIPE_MESSAGE *, unsigned char *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 10, byte_offset: 80, target_rva: 0x8C900, target_id: Some("?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::ConvertType(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 11, byte_offset: 88, target_rva: 0x8D9C0, target_id: Some("?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeChunkCounter(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 12, byte_offset: 96, target_rva: 0xD37F0, target_id: Some("?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::UnmarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 13, byte_offset: 104, target_rva: 0xD3600, target_id: Some("?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallChunkCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 14, byte_offset: 112, target_rva: 0xD3400, target_id: Some("?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::BufferSizeChunkTailCounter(struct _NDR_PIPE_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 15, byte_offset: 120, target_rva: 0xD3650, target_id: Some("?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual void __cdecl NDR_PIPE_HELPER64::MarshallChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 16, byte_offset: 128, target_rva: 0xD38D0, target_id: Some("?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::VerifyChunkTailCounter(struct _NDR_PIPE_MESSAGE *, unsigned long)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDDB0, slot: 17, byte_offset: 136, target_rva: 0x8D930, target_id: Some("?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ"), target_name: Some("public: virtual bool __cdecl NDR_PIPE_HELPER64::HasChunkTailCounter(void)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDE40, slot: 0, byte_offset: 0, target_rva: 0xD3970, target_id: Some("?Dispatch@NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_BUFSIZE_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDE48, slot: 0, byte_offset: 0, target_rva: 0xD3AE0, target_id: Some("?Dispatch@NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_MRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
    VTableSlot { table_rva: 0xEDE50, slot: 0, byte_offset: 0, target_rva: 0xD3BF0, target_id: Some("?Dispatch@NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT@@UEAAXPEAU_MIDL_STUB_MESSAGE@@@Z"), target_name: Some("public: virtual void __cdecl NDR64_USR_MRSHL_UNMRSHL_POINTER_QUEUE_ELEMENT::Dispatch(struct _MIDL_STUB_MESSAGE *)"), ambiguous: false, this_adjustment: None },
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
pub unsafe fn OSF_ASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ASSOCIATION_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn OSF_BINDING_HANDLE_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_BINDING_HANDLE_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn SVR_BINDING_HANDLE_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn SVR_BINDING_HANDLE_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn OSF_CASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CASSOCIATION_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn LRPC_SCAUSAL_FLOW_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCAUSAL_FLOW_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn LRPC_SCAUSAL_FLOW_vslot_4_RemoveReference(this: *mut c_void) -> () {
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CAUSAL_FLOW_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CAUSAL_FLOW_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn RPCP_INTERFACE_GROUP_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn RPCP_INTERFACE_GROUP_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn RPCP_INTERFACE_GROUP_vslot_4_RemoveReference(this: *mut c_void) -> () {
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

/// Slot 29: public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_30_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_SCALL::InquireIfUuid(struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_31_InquireIfUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 32: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_32_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl LRPC_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_33_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_34_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 35: public: virtual long __cdecl LRPC_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_35_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: public: virtual long __cdecl LRPC_SCALL::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_36_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 37: public: virtual long __cdecl LRPC_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_37_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 38: public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_38_ImpersonateClientContainer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 39: public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_39_RevertContainerImpersonation(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 40: public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_40_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl LRPC_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_41_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl LRPC_SCALL::IsClientLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_42_IsClientLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 43: public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_43_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_44_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_45_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_47_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 48: public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_48_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 49: public: virtual void __cdecl LRPC_SCALL::ReleaseCacheEntry(class SecurityCacheEntry *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_49_ReleaseCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 49) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 51: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_51_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 51) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 54: public: virtual void __cdecl LRPC_SCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_54_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 54) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 55: public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_55_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_56_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 57: private: virtual long __cdecl LRPC_SCALL::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_vslot_57_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 57) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 29: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_30_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl OSF_SCALL::InquireIfUuid(struct _GUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_31_InquireIfUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 32: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_32_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl OSF_SCALL::InquireObjectUuid(class RPC_UUID *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_33_InquireObjectUuid(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual long __cdecl OSF_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_34_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 35: public: virtual long __cdecl OSF_SCALL::InquireCallAttributes(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_35_InquireCallAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: public: virtual long __cdecl OSF_SCALL::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_36_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 37: public: virtual long __cdecl OSF_SCALL::RevertToSelf(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_37_RevertToSelf(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 40: public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_40_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_41_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_42_IsClientLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 43: public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_43_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: public: virtual long __cdecl OSF_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_44_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_45_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_46_InqClientTransportIdentity(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: multiple names share this proven ABI signature
/// Identity ambiguity: true; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_47_abi_equivalent(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 48: public: virtual long __cdecl OSF_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_48_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 50: public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class AuditCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_50_FindOrCreateAuditCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 53: public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_53_TurnOnOffKeepAlives(this: *mut c_void, p0: i32, p1: u32, p2: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 55: public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_55_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_56_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 57: public: virtual void __cdecl OSF_SCALL::TransFreeBuffer(void *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_vslot_57_TransFreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 57) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 19: private: virtual void __cdecl LRPC_ADDRESS::CleanupCachedSections(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_19_CleanupCachedSections(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 20: public: virtual void __cdecl LRPC_ADDRESS::CheckCompletionListUsage(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_20_CheckCompletionListUsage(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 20) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 21: public: virtual long __cdecl LRPC_ADDRESS::PrepareDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_21_PrepareDeactivateAddress(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_22_CommitDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_23_RevertDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 24: private: virtual long __cdecl LRPC_ADDRESS::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_vslot_24_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 21: public: virtual long __cdecl OSF_ADDRESS::PrepareDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_21_PrepareDeactivateAddress(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 21) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl OSF_ADDRESS::CommitDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_22_CommitDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: public: virtual void __cdecl OSF_ADDRESS::RevertDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_23_RevertDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 24: public: virtual unsigned int __cdecl OSF_ADDRESS::TransSecondarySize(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_24_TransSecondarySize(this: *mut c_void) -> u32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 25: public: virtual long __cdecl OSF_ADDRESS::TransSecondary(unsigned char *, unsigned int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_ADDRESS_vslot_25_TransSecondary(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 25) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn NORMALIZATION_SID_IO_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn NORMALIZATION_SID_IO_vslot_4_RemoveReference(this: *mut c_void) -> () {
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
pub unsafe fn REFERENCED_CLIENT_IO_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn REFERENCED_CLIENT_IO_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn REFERENCED_CLIENT_IO_vslot_4_RemoveReference(this: *mut c_void) -> () {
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

/// Slot 29: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCONNECTION_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn OSF_CCONNECTION_vslot_4_RemoveReference(this: *mut c_void) -> () {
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
pub unsafe fn LRPC_CASSOCIATION_vslot_1_abi_equivalent(this: *mut c_void, p0: u32) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 1) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CASSOCIATION_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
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

/// Slot 29: public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_31_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_33_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_35_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_36_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 39: private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_39_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: public: virtual long __cdecl LRPC_FAST_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_40_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_41_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_vslot_43_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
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

/// Slot 29: public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_31_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_32_IsCallbackDataPresent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl LRPC_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_33_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 34: public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_34_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 35: public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_35_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_36_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 37: public: virtual void __cdecl LRPC_CCALL::UnregisterCallForCancels(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_37_UnregisterCallForCancels(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 39: private: virtual long __cdecl LRPC_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_39_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 40: private: virtual long __cdecl LRPC_CCALL::HandleReinitSecurityAttributes(class RPCP_ALPC_SECURITY_ATTR *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_40_HandleReinitSecurityAttributes(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_41_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 42: private: virtual long __cdecl LRPC_CCALL::HandleCallbackSequence(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_42_HandleCallbackSequence(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 43: private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_43_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_45_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 46: public: virtual long __cdecl LRPC_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_46_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 47: public: virtual long __cdecl LRPC_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_vslot_47_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 47) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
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

/// Slot 29: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_31_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_32_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_33_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_35_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 37: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::FreeBuffer(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_37_FreeBuffer(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 37) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_41_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 42: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_42_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CopyLargeDataIfNecessary(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_43_CopyLargeDataIfNecessary(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_45_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 46: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_vslot_46_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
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

/// Slot 4: public: virtual long __cdecl WS_CONNECTION::Send(void *, void const *, unsigned long, unsigned long *, struct _OVERLAPPED *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn WS_CLIENT_CONNECTION_vslot_4_Send(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: u32, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4) }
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

/// Slot 13: public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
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

/// Slot 29: public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_30_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_34_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 38: public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_38_ImpersonateClientContainer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 39: public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_39_RevertContainerImpersonation(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 40: public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_40_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 43: public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_43_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_44_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_45_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_48_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 55: public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_55_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_56_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 57: private: virtual long __cdecl LRPC_SCALL::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_BROKEN_FLOW_vslot_57_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 57) }.expect("null object or vftable slot");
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

/// Slot 13: public: virtual long __cdecl LRPC_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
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

/// Slot 29: public: virtual void __cdecl LRPC_SCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual unsigned short __cdecl LRPC_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_30_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual long __cdecl LRPC_SCALL::InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_34_InquireAuthClient(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void, p3: *mut ::core::ffi::c_void, p4: *mut ::core::ffi::c_void, p5: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3, p4, p5) }
}

/// Slot 36: public: virtual long __cdecl LRPC_SCALL_AVRF::ImpersonateClient(unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_36_ImpersonateClient(this: *mut c_void, p0: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 38: public: virtual long __cdecl LRPC_SCALL::ImpersonateClientContainer(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_38_ImpersonateClientContainer(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 38) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 39: public: virtual long __cdecl LRPC_SCALL::RevertContainerImpersonation(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_39_RevertContainerImpersonation(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 40: public: virtual long __cdecl LRPC_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_40_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 43: public: virtual void __cdecl LRPC_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_43_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 44: public: virtual long __cdecl LRPC_SCALL::ConvertToServerBinding(void * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_44_ConvertToServerBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 44) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: public: virtual void __cdecl LRPC_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_45_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 48: public: virtual long __cdecl LRPC_SCALL::FindOrCreateCacheEntry(class RPC_INTERFACE *, class SecurityCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_48_FindOrCreateCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 48) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 55: public: virtual void __cdecl LRPC_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_55_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual void * __cdecl LRPC_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_56_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 57: private: virtual long __cdecl LRPC_SCALL_AVRF::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SCALL_AVRF_vslot_57_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 57) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_SASSOCIATION_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_4_RemoveReference(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 4) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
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

/// Slot 19: private: virtual void __cdecl LRPC_ADDRESS::CleanupCachedSections(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_19_CleanupCachedSections(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 19) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 22: public: virtual void __cdecl LRPC_ADDRESS::CommitDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_22_CommitDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 22) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 23: public: virtual void __cdecl LRPC_ADDRESS::RevertDeactivateAddress(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_23_RevertDeactivateAddress(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 23) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 24: private: virtual long __cdecl LRPC_ADDRESS_AVRF::GetRpcpStrictAlpcToRpcStatus(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_ADDRESS_AVRF_vslot_24_GetRpcpStrictAlpcToRpcStatus(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 24) }.expect("null object or vftable slot");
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

/// Slot 29: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl OSF_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_CCALL_AVRF_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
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

/// Slot 13: public: virtual long __cdecl OSF_SCALL::NegotiateTransferSyntax(struct _RPC_MESSAGE *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_13_NegotiateTransferSyntax(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 13) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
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

/// Slot 29: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual unsigned short __cdecl OSF_SCALL::InquireProcNum(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_30_InquireProcNum(this: *mut c_void) -> u16 {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> u16 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 40: public: virtual long __cdecl OSF_SCALL::GetAssociationContextCollection(class ContextCollection * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_40_GetAssociationContextCollection(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 40) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: public: virtual long __cdecl OSF_SCALL::ToStringBinding(unsigned short * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_41_ToStringBinding(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 42: public: virtual long __cdecl OSF_SCALL::IsClientLocal(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_42_IsClientLocal(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 42) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 43: public: virtual void __cdecl OSF_SCALL::IsClientDisconnected(int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_43_IsClientDisconnected(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 45: public: virtual void __cdecl OSF_SCALL::InqTransportType(unsigned int *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_45_InqTransportType(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 46: public: virtual long __cdecl OSF_SCALL::InqClientTransportIdentity(class RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_46_InqClientTransportIdentity(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 50: public: virtual long __cdecl OSF_SCALL::FindOrCreateAuditCacheEntry(class RPC_INTERFACE *, class AuditCacheEntry * *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_50_FindOrCreateAuditCacheEntry(this: *mut c_void, p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 50) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 53: public: virtual long __cdecl OSF_SCALL::TurnOnOffKeepAlives(int, unsigned long, unsigned long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_53_TurnOnOffKeepAlives(this: *mut c_void, p0: i32, p1: u32, p2: u32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 53) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, u32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 55: public: virtual void __cdecl OSF_SCALL::PerformDelayedDispatch(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_55_PerformDelayedDispatch(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 55) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 56: public: virtual void * __cdecl OSF_SCALL::GetTransportSecurityDescriptor(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn OSF_SCALL_AVRF_vslot_56_GetTransportSecurityDescriptor(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 56) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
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

/// Slot 29: public: virtual void __cdecl LRPC_FAST_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_31_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl LRPC_FAST_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_33_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_35_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: public: virtual long __cdecl LRPC_FAST_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_36_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 39: private: virtual long __cdecl LRPC_FAST_CCALL::HandleSendReceiveFailure(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_39_HandleSendReceiveFailure(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 39) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: private: virtual int __cdecl LRPC_FAST_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_41_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: private: virtual int __cdecl LRPC_FAST_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_CCALL_AVRF_vslot_43_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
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

/// Slot 29: public: virtual void __cdecl LRPC_CCALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_31_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 32: public: virtual int __cdecl LRPC_CCALL::IsCallbackDataPresent(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_32_IsCallbackDataPresent(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 32) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 34: public: virtual int __cdecl LRPC_CCALL::HandleReply(long, struct _LRPC_PACKET_HEADER *, class RPCP_ALPC_MESSAGE_ATTRIBUTES *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_34_HandleReply(this: *mut c_void, p0: i32, p1: *mut ::core::ffi::c_void, p2: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 34) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, *mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2) }
}

/// Slot 35: public: virtual void __cdecl LRPC_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_35_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 36: public: virtual long __cdecl LRPC_CCALL::HandleAsyncSendFailure(long, int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_36_HandleAsyncSendFailure(this: *mut c_void, p0: i32, p1: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 36) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, i32) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1) }
}

/// Slot 41: private: virtual int __cdecl LRPC_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_41_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 43: private: virtual int __cdecl LRPC_CCALL::PrepareCallForCaching(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_43_PrepareCallForCaching(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 43) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CCALL_AVRF_vslot_45_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_CASSOCIATION_AVRF_vslot_3_FreeObject(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 3) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_S_OUT_SENT_PIPE_BUFFER_INFO_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_3_FreeObject(this: *mut c_void) -> () {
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
pub unsafe fn LRPC_C_IN_SENT_PIPE_BUFFER_INFO_vslot_4_RemoveReference(this: *mut c_void) -> () {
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

/// Slot 3: public: virtual void __cdecl REFERENCED_OBJECT::FreeObject(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_C_OUT_SENT_PIPE_BUFFER_INFO_vslot_3_FreeObject(this: *mut c_void) -> () {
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

/// Slot 29: public: virtual void __cdecl CALL::GenerateCorrelationID(struct _GUID &)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_29_GenerateCorrelationID(this: *mut c_void, p0: *mut ::core::ffi::c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 29) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, *mut ::core::ffi::c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 30: public: virtual void * __cdecl LRPC_BASE_CCALL::GetBindingHandle(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_30_GetBindingHandle(this: *mut c_void) -> *mut ::core::ffi::c_void {
    let target = unsafe { raw_object_slot(this.cast(), 30) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> *mut ::core::ffi::c_void = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 31: public: virtual void __cdecl LRPC_BASE_CCALL::BindingHandleIsDestroyed(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_31_BindingHandleIsDestroyed(this: *mut c_void) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 31) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 33: public: virtual void __cdecl LRPC_FAST_BIND_CCALL::AbortCall(long)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_33_AbortCall(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 33) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 35: public: virtual void __cdecl LRPC_BASE_CCALL::HandleCancelMessage(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_35_HandleCancelMessage(this: *mut c_void, p0: i32) -> () {
    let target = unsafe { raw_object_slot(this.cast(), 35) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> () = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0) }
}

/// Slot 41: protected: virtual int __cdecl LRPC_BASE_CCALL::GetPresentationContext(void)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_41_GetPresentationContext(this: *mut c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 41) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this) }
}

/// Slot 45: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::Bind(int, unsigned long, int, class LRPC_BINDING *)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_45_Bind(this: *mut c_void, p0: i32, p1: u32, p2: i32, p3: *mut ::core::ffi::c_void) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 45) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32, u32, i32, *mut ::core::ffi::c_void) -> i32 = unsafe { core::mem::transmute(target) };
    unsafe { function(this, p0, p1, p2, p3) }
}

/// Slot 46: public: virtual long __cdecl LRPC_FAST_BIND_CCALL::CallBound(int)
/// Identity ambiguity: false; ABI-equivalent candidates: true.
///
/// # Safety
/// `this` must be a live instance using the expected vftable and all arguments must satisfy the private ABI.
#[inline]
pub unsafe fn LRPC_FAST_BIND_CCALL_AVRF_vslot_46_CallBound(this: *mut c_void, p0: i32) -> i32 {
    let target = unsafe { raw_object_slot(this.cast(), 46) }.expect("null object or vftable slot");
    let function: unsafe extern "C" fn(*mut c_void, i32) -> i32 = unsafe { core::mem::transmute(target) };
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
