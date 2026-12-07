// CScourgeTongueSlashAttack unit (tools/tu_map.py unit 1031). fn_710069b410: picks the attack's side from
// which tongue outline the Scourge AI can build (0, then 1, else 2), plays the matching action on the owner's
// animation component, then builds the final outline and hands it to the breakable-tile blocker.
// Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::math::CVector3D;

struct UnkScourgeCharClass_b410 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x664 - 0x8];
    f32 field_0x664;
};

struct UnkScourgeAI_b410 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1610 - 0x8];
    base::reflection::ReflectedObject* field_0x1610;  // the character class
    u8 pad_0x1618[0x14740 - 0x1618];
    f32 field_0x14740;
    f32 field_0x14744;
};

struct UnkScourgeTongueSlashAttack_b410 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x28];
    s32 side;  // 0x38
};

struct UnkTongueAction_b410 {
    u8 pad_0x0[0x30];
    u64 hash;
};

__attribute__((visibility("hidden"))) extern UnkTongueAction_b410* g_unk_7172704950;
__attribute__((visibility("hidden"))) extern UnkTongueAction_b410* g_unk_7172704958;
__attribute__((visibility("hidden"))) extern UnkTongueAction_b410* g_unk_7172704960;

void fn_710069afac(UnkScourgeTongueSlashAttack_b410* self, bool active);
void CScourgeTongueSlashAttack_SetTongueBreakableTileBlockerOutline(UnkScourgeTongueSlashAttack_b410* self,
                                                                    UnkTileOutline* outline);
bool fn_71006a0024(f32 x, f32 y, UnkScourgeAI_b410* ai, s32 mode, const CVector3D* pos, const CVector3D* forward,
                   const CVector3D* up, UnkTileOutline* outline);
bool fn_71006a0480(UnkScourgeAI_b410* ai, UnkTileOutline* outline, s32 mode);
void fn_710069fa90(f32 x, f32 y, f32 reach, UnkScourgeAI_b410* ai, const CVector3D* pos, const CVector3D* forward,
                   const CVector3D* up, UnkTileOutline* outline);

static inline CVector3D ActorPosition(const UnkActor* actor) {
    CVector3D v = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return v;
}

static inline CVector3D ActorAxis(const UnkActor* actor, u32 column) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    CVector3D v = {m.m[column], m.m[column + 4], m.m[column + 8]};
    return v;
}

static inline bool TryOutline(UnkScourgeTongueSlashAttack_b410* self, UnkScourgeAI_b410* ai, f32 x, f32 y, s32 mode,
                              UnkTileOutline* outline) {
    CVector3D pos = ActorPosition(self->owner);
    CVector3D forward = ActorAxis(self->owner, 2);
    CVector3D up = ActorAxis(self->owner, 1);
    return fn_71006a0024(x, y, ai, mode, &pos, &forward, &up, outline) && fn_71006a0480(ai, outline, 0);
}

// The object as T when its class is (or derives from) the getter's class, else null.
template <class T, const base::reflection::CClass* (*GetClass)()>
static inline T* DynCast(base::reflection::ReflectedObject* object) {
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()))
        return static_cast<T*>(object);
    return nullptr;
}

void fn_710069b410(UnkScourgeTongueSlashAttack_b410* self) {
    UnkScourgeAI_b410* ai = DynCast<UnkScourgeAI_b410, fn_710069ef44>(
        static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240));
    UnkScourgeCharClass_b410* char_class =
        ai ? DynCast<UnkScourgeCharClass_b410, fn_710069de24>(ai->field_0x1610) : nullptr;
    UnkActor* owner = self->owner;
    if (!owner || !char_class)
        return;
    void* animation = owner->field_0x220;
    if (!animation)
        return;

    f32* range = &ai->field_0x14740;
    fn_710069afac(self, true);
    f32 x = range[0];
    f32 y = range[1];

    UnkTileOutline outline;
    const UnkTongueAction_b410* action;
    if (TryOutline(self, ai, x, y, 0, &outline)) {
        self->side = 0;
        action = g_unk_7172704950;
    } else if (TryOutline(self, ai, x, y, 1, &outline)) {
        self->side = 1;
        action = g_unk_7172704960;
    } else {
        self->side = 2;
        action = g_unk_7172704958;
    }
    UnkSpitSend(animation, action->hash, 0xf4061ff25a2163d6);

    UnkTileOutline blocker;
    CVector3D pos = ActorPosition(self->owner);
    CVector3D forward = ActorAxis(self->owner, 2);
    CVector3D up = ActorAxis(self->owner, 1);
    fn_710069fa90(x, y, char_class->field_0x664, ai, &pos, &forward, &up, &blocker);
    CScourgeTongueSlashAttack_SetTongueBreakableTileBlockerOutline(self, &blocker);
}
