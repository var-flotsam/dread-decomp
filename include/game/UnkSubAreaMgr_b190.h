#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkIdSet.h"
#include "game/UnkSubArea.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkActor;
struct UnkNamedObjectPtr_b190;
struct UnkObjBRefArray_7100ee29a0;
struct UnkOwnedEntry_b190;
struct UnkSubareaNamedEntry;

struct UnkSubAreaMgr_b190 {
    u8 pad_0x0[0x8];
    base::DeferredSet<base::DeferredCallback<bool>> field_0x8;
    base::DeferredSet<base::DeferredCallback<bool>> field_0x88;
    u32 field_0x108;
    u32 field_0x10c;
    u32 field_0x110;
    u8 pad_0x114[0x8];
    base::math::Vector3 field_0x11c;
    base::math::Vector3 field_0x128;
    base::math::Vector3 field_0x134;
    u32 field_0x140;
    u32 field_0x144;
    UnkActor* field_0x148;
    bool field_0x150;
    u8 pad_0x151[0x7];
    UnkIdSet field_0x158;
    UnkIdSet field_0x248;
    base::global::CRntVector<base::global::CStrId> field_0x338;
    base::global::CRntVector<base::global::CFilePathStrId> field_0x360;
    base::global::CRntVector<base::global::CFilePathStrId> field_0x388;
    bool field_0x3b0;
    u8 pad_0x3b1[0x7];
    base::global::CRntVector<base::global::CFilePathStrId> field_0x3b8;
    u8 pad_0x3e0[0x10];
    UnkSubArea* field_0x3f0;
    UnkSubArea* field_0x3f8;
    UnkSubareaNamedEntry* field_0x400;
    bool field_0x408;
    bool field_0x409;
    u8 pad_0x40a[0x426];
    base::global::CRntVector<UnkNamedObjectPtr_b190> vSubareaSetups;
    UnkSubArea* field_0x858;
    base::global::CRntVector<UnkSubArea> field_0x860;
    base::global::CRntVector<UnkOwnedEntry_b190> vCharclassGroups;
    u8 pad_0x8b0[0x38];
    base::global::CRntVector<void*> field_0x8e8;
    u8 pad_0x910[0x20];
    UnkObjBRefArray_7100ee29a0* field_0x930;
    base::global::CRntVector<void*> field_0x938;
    base::global::CRntVector<void*> field_0x960;
    f32 field_0x988;
    u8 pad_0x98c[0x154];
    bool field_0xae0;
    bool field_0xae1;
    u16 field_0xae2;
    u8 pad_0xae4[0x4];
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_b190, field_0x158) == 0x158, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_b190, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_b190, field_0x860) == 0x860, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_b190, field_0x930) == 0x930, "layout");
static_assert(sizeof(UnkSubAreaMgr_b190) == 0xae8, "layout");
