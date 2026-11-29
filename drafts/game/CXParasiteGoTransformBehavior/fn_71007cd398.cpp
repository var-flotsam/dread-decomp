#include "types.h"
#include "base/UnkHandleCallbackSet.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CSpawnPointComponent.h"
#include "base/UnkPooledStrId.h"
#include "game_s2/UnkWeakHandle.h"

struct UnkGoTransformBehavior_71007cd398 {
    u8 pad_0x0[0x20];
    UnkHandleCallbackSet field_0x20;  // 0x20
};

struct UnkSmartObject_71007cd398 {
    u8 pad_0x0[0x40];
    UnkWeakHandle* field_0x40;  // 0x40
};

struct UnkNamedTarget_71007cd398 : UnkWeakTarget {
    u8 pad_0x8[0x28];
    base::global::CStrId field_0x30;  // 0x30
};

// What a weak handle refers to, or null.
static inline UnkWeakTarget* GetTarget_71007cd398(UnkWeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

base::global::CStrId fn_71007cd398(UnkGoTransformBehavior_71007cd398* self) {
    base::global::CStrId result(base::global::CStrId::Empty());
    UnkHandleCallbackSet& link = self->field_0x20;
    if (link.field_0x30 == 1) {
        {
            UnkRefPtr ref = fn_710023b580(&link.callbacks);
            fn_7100234f78(&link.owner, reinterpret_cast<const base::UnkRefHandle*>(&ref));
        }
        link.field_0x30 = 2;
    }
    UnkWeakRef* slot = reinterpret_cast<UnkWeakRef*>(&link.owner);
    if (GetTarget_71007cd398(slot->handle) != nullptr) {
        UnkSmartObject_71007cd398* object =
            reinterpret_cast<UnkSmartObject_71007cd398*>(fn_7100360044(GetTarget_71007cd398(slot->handle)));
        if (object) {
            UnkNamedTarget_71007cd398* target =
                static_cast<UnkNamedTarget_71007cd398*>(GetTarget_71007cd398(object->field_0x40));
            if (target)
                result = target->field_0x30;
        }
    }
    return result;
}
