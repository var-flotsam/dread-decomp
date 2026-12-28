// UnkTU2563 (CMinimapData's unit): fills a minimap icon for a usable component: its position (its anchor's, or its
// owner's), a box round it, and the icon's name picked by the component's class (recharge
// stations, save stations, elevators, teleporters...).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkUsable_le41f80;
struct UnkIcon_le41f80;

// An actor: its transform.
struct UnkIconActor_le3c9d0 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38

    Vector3 Position() const { return transform.GetTranslation(); }
};

// The object that an anchor stands on: its transform, where an actor has it.
struct UnkIconPlace_le3c9d0 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38

    Vector3 Position() const { return transform.GetTranslation(); }
};

struct UnkIconAnchor_le3c9d0 {
    u8 pad_0x0[0x10];
    UnkIconPlace_le3c9d0* place;  // 0x10
};

struct UnkIconComponent_le3c9d0 {
    u8 pad_0x0[0x18];
    UnkIconActor_le3c9d0* owner;  // 0x18
    u8 pad_0x20[0xe0 - 0x20];
    UnkIconAnchor_le3c9d0* anchor;  // 0xe0
    u8 pad_0xe8[0x588 - 0xe8];
    u32 destination;  // 0x588

    // Where the component's icon goes: its anchor when it has one, or its owner.
    Vector3 Position() const { return anchor && anchor->place ? anchor->place->Position() : owner->Position(); }
};

struct UnkMinimapIcon_le3c9d0 {
    f32 x, y;          // 0x0
    f32 min_x, min_y;  // 0x8
    f32 max_x, max_y;  // 0x10
    CStrId name;       // 0x18

    void SetPosition(const Vector3& position) {
        fn_710007b444(this, reinterpret_cast<const UnkVec3*>(&position));
    }
    // A box 2 * half wide and height tall, standing on the icon's position.
    void SetBounds(f32 half, f32 height) {
        f32 x1 = x - half;
        f32 y1 = y;
        f32 x2 = x + half;
        f32 y2 = y + height;
        min_y = y1;
        min_x = x1;
        max_x = x2;
        max_y = y2;
    }
};

template <const base::reflection::CClass* (*GetClass)()>
static inline bool IsA(UnkIconComponent_le3c9d0* self) {
    auto* obj = reinterpret_cast<base::reflection::ReflectedObject*>(self);
    return fn_710009d50c(obj->refl_GetDynamicClass(), GetClass());
}

void fn_7100e3c9d0(UnkUsable_le41f80* usable, UnkIcon_le41f80* minimap_icon) {
    auto* self = reinterpret_cast<UnkIconComponent_le3c9d0*>(usable);
    auto* icon = reinterpret_cast<UnkMinimapIcon_le3c9d0*>(minimap_icon);
    icon->SetPosition(self->Position());
    icon->SetBounds(150.0f, 300.0f);

    if (IsA<fn_7100a76ec4>(self)) {
        icon->name = g_unk_71727c8280;
    } else if (IsA<fn_7100a82b10>(self)) {
        icon->name = g_unk_71727c8270;
    } else if (IsA<fn_7100a969f4>(self)) {
        icon->name = g_unk_71727c8290;
    } else if (IsA<fn_7100a896c8>(self)) {
        icon->name = g_unk_71727c82a0;
    } else if (IsA<fn_7100a849c8>(self)) {
        icon->name = g_unk_71727c82b0;
    } else if (IsA<fn_7100a6b630>(self)) {
        icon->name = g_unk_71727c82c0;
    } else if (IsA<fn_7100a77c64>(self)) {
        icon->name = g_unk_71727c8258;
    } else if (IsA<fn_7100a811f0>(self)) {
        icon->name = g_unk_71727c8260;
    } else if (IsA<fn_7100aa4b78>(self)) {
        icon->name = g_unk_71727c8238;
    } else if (IsA<fn_7100a8fbdc>(self)) {
        icon->name = g_unk_71727c8240;
    } else if (IsA<fn_7100a7bfc4>(self)) {
        icon->name = g_unk_71727c8248;
    } else if (IsA<fn_7100a98cd0>(self)) {
        icon->name = g_unk_71727c8250;
    } else if (IsA<fn_7100a802e4>(self)) {
        icon->name = g_unk_71727c8260;
    } else if (IsA<fn_7100a8d6d4>(self)) {
        // Teleporters are named after their destination and get a taller box.
        icon->name = *reinterpret_cast<const CStrId*>(fn_7100e68f20(self->destination));
        icon->SetBounds(150.0f, 500.0f);
    }
}
