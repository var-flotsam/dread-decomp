// behaviortree::CSluggerGoToPlatformEdgeAction's unit: picks the end of the AI's range on the target's side, keeps
// it as the goal and sends a go-to-point request with it to the navigation. While the way to the target is not clear
// the action keeps the offset from the AI's last known position to the target, and goes the other way when the target
// is higher.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

// A callback and the object it is called on.
struct UnkSluggerCallback_l6c4820 {
    void* context;
    void* function;
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l6c4820 {
    void** vtable;
    Vector3 point;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l6c4820 {
    void** vtable;
    Vector3 dir;         // 0x8
    bool has_direction;  // 0x14
    u8 pad_0x15[0x3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    UnkSluggerCallback_l6c4820 callback;  // 0x20
    bool has_callback;                  // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkGotoParams_l6c4820() : callback() {
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        dir = Vector3(0.0f, 0.0f, 0.0f);
        has_direction = false;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        has_value = false;
        field_0x18 = 1.0f;
        field_0x34 = 1;
        field_0x1c = true;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkGotoParams_l6c4820() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Asks to end up facing along `direction`.
    void SetDirection(const Vector3& direction) {
        dir = direction;
        has_direction = true;
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkGotoParams_l6c4820, value) == 0x70, "params layout");

struct UnkSluggerState_l6c4820 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkSluggerAI_l6c4820 {
    typedef bool (*ProbeFn)(UnkSluggerAI_l6c4820*, u32, const base::math::CVector2D&, const base::math::CVector2D&, u32,
                            u32, void*, void*);
    struct VTable {
        u8 pad_0x0[0x448];
        ProbeFn probe;  // 0x448
    };

    const VTable* vtable;
    u8 pad_0x8[0x1500 - 0x8];
    Vector3 known;  // 0x1500
    u8 pad_0x150c[0x1610 - 0x150c];
    UnkSluggerState_l6c4820* state;  // 0x1610

    // Whether the way to the target is clear.
    bool Probe(u32 mode, const base::math::CVector2D& first, const base::math::CVector2D& second) {
        return vtable->probe(this, mode, first, second, 3, 1, nullptr, nullptr);
    }
};

struct UnkSluggerGoToEdgeAction_l6c4820 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0xc];
    Vector3 goal;       // 0x2c
    Vector3 direction;  // 0x38
    u8 pad_0x44[4];
    UnkSluggerCallback_l6c4820 callback;  // 0x48
    Vector3 lost_offset;                  // 0x58
};
static_assert(__builtin_offsetof(UnkSluggerGoToEdgeAction_l6c4820, callback) == 0x48, "action layout");

// Whether a value lies within a thousandth of `other`.
static inline bool IsNearly(f32 value, f32 other) {
    return value - 0.001f <= other && value + 0.001f >= other;
}

static inline bool IsZero(const Vector3& v) {
    return IsNearly(v.x, 0.0f) && IsNearly(v.y, 0.0f) && IsNearly(v.z, 0.0f);
}

bool fn_71006c4820(UnkSluggerGoToEdgeAction_l6c4820* self) {
    if (!self->owner)
        return false;
    UnkSluggerAI_l6c4820* ai = static_cast<UnkSluggerAI_l6c4820*>(self->owner->field_0x240);
    void* navigation = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!ai || !navigation || !target)
        return false;

    f32 dx = target->field_0x44 - self->owner->field_0x44;
    f32 dy = target->field_0x54 - self->owner->field_0x54;
    if (ai->Probe(1, base::math::CVector2D{0.0f, 0.0f}, base::math::CVector2D{0.0f, 0.0f})) {
        self->lost_offset = Vector3(0.0f, 0.0f, 0.0f);
    } else {
        if (IsZero(self->lost_offset)) {
            const Vector3 known = ai->known;
            self->lost_offset = Vector3(target->field_0x44 - known.x, target->field_0x54 - known.y,
                                        target->field_0x64 - known.z);
        }
        if (dy > 0.0f)
            dx = -self->lost_offset.x;
    }

    Vector3 position(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64);
    Vector3 low = position;
    Vector3 high = position;
    {
        u32 kind = 2;
        if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai),
                           reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                           reinterpret_cast<UnkBigFistLimit_ovb0050*>(&low),
                           reinterpret_cast<UnkBigFistLimit_ovb0050*>(&high)))
            return false;
    }

    f32 side = dx > 0.0f ? 1.0f : -1.0f;
    if (side < 0.0f) {
        self->goal = low;
        self->direction = Vector3(-1.0f, 0.0f, 0.0f);
    } else {
        self->goal = high;
        self->direction = Vector3(1.0f, 0.0f, 0.0f);
    }

    UnkGotoParams_l6c4820 params;
    params.SetDirection(self->direction);
    UnkPointTarget_l6c4820 point;
    point.vtable = g_unk_7101a25b60 + 2;
    point.point = self->goal;
    params.has_value = true;
    params.SetValue(fn_7100701c54(), &point);
    params.field_0x3d = ai->state->field_0xc5;
    params.field_0x3e = true;
    params.callback = self->callback;
    params.has_callback = true;
    fn_71006f4b0c(navigation, &params, 1);
    fn_7101105e14(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(ai), 0.0f);
    return true;
}
