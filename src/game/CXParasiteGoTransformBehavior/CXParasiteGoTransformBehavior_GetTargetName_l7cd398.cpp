// CXParasiteGoTransformBehavior's unit (tools/tu_map.py unit 1228): the name of the entity the behavior's
// lazily resolved link leads to, or the empty id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CAISmartObjectComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGoTransformEntity_l7cd398 {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
};

// A counted weak handle: its target at +0x10.
struct UnkGoTransformHandle_l7cd398 : base::RefCounted {
    void* target;  // 0x10
};

// What this file reads of the registered object fn_7100360044 returns.
struct UnkRegistered_l7cd398 {
    u8 pad_0x0[0x40];
    UnkGoTransformHandle_l7cd398* holder;  // 0x40
};

struct UnkGoTransformBehavior_l7cd398 {
    u8 pad_0x0[0x28];
    u8 source[0x28];          // 0x28
    u32 state;                // 0x50
    u32 pad_0x54;
    base::CountedRef handle;  // 0x58
};

// What the lazily resolved link refers to (the handle takes its value on first use), or null.
static inline void* GetLinked_l7cd398(UnkGoTransformBehavior_l7cd398* self) {
    if (self->state == 1) {
        {
            UnkRefPtr reference = fn_710023b580(self->source);
            fn_7100234f78(&self->handle, reinterpret_cast<const base::CountedRef*>(&reference));
        }
        self->state = 2;
    }
    auto* handle = static_cast<UnkGoTransformHandle_l7cd398*>(self->handle.ptr);
    return handle ? handle->target : nullptr;
}

base::global::CStrId fn_71007cd398(void* behavior) {
    auto* self = static_cast<UnkGoTransformBehavior_l7cd398*>(behavior);
    base::global::CStrId result(base::global::CStrId::Empty());
    if (GetLinked_l7cd398(self)) {
        auto* registered = reinterpret_cast<UnkRegistered_l7cd398*>(fn_7100360044(GetLinked_l7cd398(self)));
        if (registered && registered->holder) {
            if (auto* entity = static_cast<UnkGoTransformEntity_l7cd398*>(registered->holder->target))
                result = entity->name;
        }
    }
    return result;
}
