// What CDrop's two spawn functions (fn_71007bfc24 and fn_71007c02dc) share: handing the drop to the
// dropped-item manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDropLayout.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/UnkTU2562.h"
#include "types.h"

struct UnkDropEntity_b0105;

// The actor's drop component (CCharClassDropComponent): the offset the drop is moved by.
struct UnkDropComponent_7c02dc : base::reflection::ReflectedObject {
    u8 pad_0x8[0x54];
    base::math::Vector3 field_0x5c;
};
static_assert(__builtin_offsetof(UnkDropComponent_7c02dc, field_0x5c) == 0x5c, "placeholder layout");

// The actor's record as fn_71004dad10 finds it.
struct UnkDropRecord_7c02dc {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;  // 0x10
};

// The drop's owner and callback, handed on together by value (its copy is user-written, so it is passed
// through a temporary).
struct UnkDropOwner_7c02dc {
    void* owner;
    decltype(CDrop::callback) callback;

    explicit UnkDropOwner_7c02dc(const CDrop& drop) : owner(drop.owner), callback(drop.callback) {}
    UnkDropOwner_7c02dc(const UnkDropOwner_7c02dc& o) : owner(o.owner), callback(o.callback) {}
};

f32 CDrop_GetEasyModeScaledAmount(CDrop* self);
void* fn_71007c01a0(UnkNoArg, UnkDropEntity_b0105* entity);
void fn_7100e2dad4(void* manager, base::global::CStrId* item, base::math::Vector3* pos, void* d,
                   UnkDropOwner_7c02dc owner, f32 g, f32 h, f32 field_0x490, f32 field_0x494, f32 amount,
                   f32 field_0x48c, UnkDropTable* table, void* linked, const void* velocity, bool a, bool b, bool e,
                   u8 mode, bool field_0x4e8, u32 field_0x498, void* i, const base::global::CStrId* j, bool f,
                   base::core::CAssetLink* link0, base::core::CAssetLink* link1, base::core::CAssetLink* link2);

// The header types these as words; here they are passed on as floats.
inline f32 AsFloat_l7c02dc(const u32& bits) {
    return *reinterpret_cast<const f32*>(&bits);
}

// The dropped-item manager, made on first use.
inline void* DroppedItemManager_l7c02dc() {
    void* manager = g_unk_71726eb3e8;
    if (!manager) {
        manager = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(manager);
        g_unk_71726eb3e8 = manager;
    }
    return manager;
}
