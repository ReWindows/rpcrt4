//! FFI bindings for `values`.
#![allow(non_snake_case, non_camel_case_types, dead_code)]

use crate::handles::*;

#[cfg_attr(target_os = "windows", link(name = "rpcrt4", kind = "raw-dylib"))]
unsafe extern "C" {
}

/// Method | PDB Internal | ABI __cdecl | ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z
pub unsafe fn RPC_UUID_ConvertToString(this: *mut RPC_UUID, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x1f154);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut RPC_UUID, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z
pub unsafe fn RPC_UUID_ConvertFromString(this: *mut RPC_UUID, p0: *mut ::core::ffi::c_void) -> i32 {
    let address = crate::resolve(0x1f5c8);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut RPC_UUID, *mut ::core::ffi::c_void) -> i32 = ::core::mem::transmute(address);
    f(this, p0)
}

/// Accessor | PDB Internal | ABI __cdecl | ?IsNullUuid@RPC_UUID@@QEAAHXZ
pub unsafe fn RPC_UUID_IsNullUuid(this: *mut RPC_UUID) -> i32 {
    let address = crate::resolve(0x223d0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut RPC_UUID) -> i32 = ::core::mem::transmute(address);
    f(this)
}

/// Method | PDB Internal | ABI __cdecl | ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Size(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> u32 {
    let address = crate::resolve(0x4922c);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> u32 = ::core::mem::transmute(address);
    f(this)
}

/// Method | PDB Internal | ABI __cdecl | ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Insert(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: *mut ::core::ffi::c_void) -> () {
    let address = crate::resolve(0x49254);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, *mut ::core::ffi::c_void) -> () = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_SwitchToTree(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> () {
    let address = crate::resolve(0x492c0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> () = ::core::mem::transmute(address);
    f(this)
}

/// Method | PDB Internal | ABI __cdecl | ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Find(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x596d8);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ListFind@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_ListFind(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x59708);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Insert@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAXPEAVOBJECT_ENTRY@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Insert(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> () {
    let address = crate::resolve(0x59738);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> () = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Allocate(p0: *mut ::core::ffi::c_void, p1: u32) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x5c660);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut ::core::ffi::c_void, u32) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(p0, p1)
}

/// Method | PDB Internal | ABI __cdecl | ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Allocate(p0: *mut ::core::ffi::c_void, p1: u32) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x5c660);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut ::core::ffi::c_void, u32) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(p0, p1)
}

/// Method | PDB Internal | ABI __cdecl | ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Free(p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> () {
    let address = crate::resolve(0x5c6b0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = ::core::mem::transmute(address);
    f(p0, p1)
}

/// Method | PDB Internal | ABI __cdecl | ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Free(p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> () {
    let address = crate::resolve(0x5c6b0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut ::core::ffi::c_void, *mut ::core::ffi::c_void) -> () = ::core::mem::transmute(address);
    f(p0, p1)
}

/// Method | PDB Internal | ABI __cdecl | ?Remove@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAEAEAVRPC_UUID@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Remove(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> u8 {
    let address = crate::resolve(0x5e0c0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> u8 = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Next(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: u8) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x6e3fa);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, u8) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Remove(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: *mut ::core::ffi::c_void) -> u8 {
    let address = crate::resolve(0x6e464);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, *mut ::core::ffi::c_void) -> u8 = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_ListFind(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x93e68);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_SwitchToTree(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY) -> () {
    let address = crate::resolve(0xb4d68);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY) -> () = ::core::mem::transmute(address);
    f(this)
}

