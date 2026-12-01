//! FFI bindings for `values`.
#![allow(non_snake_case, non_camel_case_types, dead_code)]

use crate::handles::*;

#[cfg_attr(target_os = "windows", link(name = "rpcrt4", kind = "raw-dylib"))]
unsafe extern "C" {
    /// Method | PE Export | ABI __cdecl | ?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z
    #[link_name = "?Free@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z"]
    pub fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Free(p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> ();

    /// Method | PE Export | ABI __cdecl | ?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z
    #[link_name = "?Free@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAXPEAU_RTL_AVL_TABLE@@PEAX@Z"]
    pub fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Free(p0: *mut ::core::ffi::c_void, p1: *mut ::core::ffi::c_void) -> ();

}

/// Method | PDB Internal | ABI __cdecl | ?Find@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Find(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x4dafc);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Accessor | PDB Internal | ABI __cdecl | ?IsNullUuid@RPC_UUID@@QEAAHXZ
pub unsafe fn RPC_UUID_IsNullUuid(this: *mut RPC_UUID) -> i32 {
    let address = crate::resolve(0x504ac);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut RPC_UUID) -> i32 = ::core::mem::transmute(address);
    f(this)
}

/// Method | PDB Internal | ABI __cdecl | ?Insert@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAXPEAVOBJECT_ENTRY@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Insert(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> () {
    let address = crate::resolve(0x51e30);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> () = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Remove@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@QEAAEAEAVRPC_UUID@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Remove(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> u8 {
    let address = crate::resolve(0x52590);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> u8 = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ListFind@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAPEAVOBJECT_ENTRY@@AEAVRPC_UUID@@@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_ListFind(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x52608);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z
pub unsafe fn RPC_UUID_ConvertToString(this: *mut RPC_UUID, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x67d9c);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut RPC_UUID, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z
pub unsafe fn RPC_UUID_ConvertFromString(this: *mut RPC_UUID, p0: *mut ::core::ffi::c_void) -> i32 {
    let address = crate::resolve(0x688bc);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut RPC_UUID, *mut ::core::ffi::c_void) -> i32 = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Size@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAKXZ
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Size(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> u32 {
    let address = crate::resolve(0x73390);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> u32 = ::core::mem::transmute(address);
    f(this)
}

/// Method | PDB Internal | ABI __cdecl | ?Insert@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAXPEAVHashedSecurityCacheEntry@@@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Insert(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: *mut ::core::ffi::c_void) -> () {
    let address = crate::resolve(0x733b8);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, *mut ::core::ffi::c_void) -> () = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Remove@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAEAEAU_LUID@@@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Remove(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: *mut ::core::ffi::c_void) -> u8 {
    let address = crate::resolve(0x73fdc);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, *mut ::core::ffi::c_void) -> u8 = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?ListFind@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAPEAVHashedSecurityCacheEntry@@AEAU_LUID@@@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_ListFind(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x740fc);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, *mut ::core::ffi::c_void) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?SwitchToTree@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@AEAAXXZ
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_SwitchToTree(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> () {
    let address = crate::resolve(0x7412c);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry) -> () = ::core::mem::transmute(address);
    f(this)
}

/// Method | PDB Internal | ABI __cdecl | ?Next@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@QEAAPEAVHashedSecurityCacheEntry@@E@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Next(this: *mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, p0: u8) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x7422c);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry, u8) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(this, p0)
}

/// Method | PDB Internal | ABI __cdecl | ?Allocate@?$GenericTable@VHashedSecurityCacheEntry@@$03$1?CompareLuid@1@CAHAEBU_LUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z
pub unsafe fn GenericTable_class_HashedSecurityCacheEntry__4__int____cdecl_HashedSecurityCacheEntry__CompareLuid_____struct__LUID_const____class_HashedSecurityCacheEntry_Allocate(p0: *mut ::core::ffi::c_void, p1: u32) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x9b9a0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut ::core::ffi::c_void, u32) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(p0, p1)
}

/// Method | PDB Internal | ABI __cdecl | ?Allocate@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@CAPEAXPEAU_RTL_AVL_TABLE@@K@Z
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_Allocate(p0: *mut ::core::ffi::c_void, p1: u32) -> *mut ::core::ffi::c_void {
    let address = crate::resolve(0x9b9a0);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut ::core::ffi::c_void, u32) -> *mut ::core::ffi::c_void = ::core::mem::transmute(address);
    f(p0, p1)
}

/// Method | PDB Internal | ABI __cdecl | ?SwitchToTree@?$GenericTable@VOBJECT_ENTRY@@$03$1??$DefaultCompareKeys@VRPC_UUID@@@@YAHAEBVRPC_UUID@@0@Z@@AEAAXXZ
pub unsafe fn GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY_SwitchToTree(this: *mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY) -> () {
    let address = crate::resolve(0xc2f84);
    assert!(!address.is_null(), "target module is unavailable, mismatched, or RVA is out of bounds");
    let f: unsafe extern "C" fn(*mut GenericTable_class_OBJECT_ENTRY__4__int____cdecl_DefaultCompareKeys_class_RPC_UUID______class_RPC_UUID_const____class_OBJECT_ENTRY) -> () = ::core::mem::transmute(address);
    f(this)
}

