// CScourgeTongueSlashAttack unit (tools/tu_map.py unit 1031): picks the attack's side from which tongue outline the
// Scourge AI can build (0, then 1, else 2), plays the matching action on the owner's animation component, then
// builds the final outline and hands it to the breakable-tile blocker.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CScourgeTongueSlashAttack.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkScourgeCharClass_l69b410 : ReflectedObject {
    u8 pad_0x8[0x664 - 0x8];
    f32 field_0x664;
};

struct UnkScourgeAI_l69b410 : ReflectedObject {
    u8 pad_0x8[0x1610 - 0x8];
    ReflectedObject* char_class;  // 0x1610
    u8 pad_0x1618[0x14740 - 0x1618];
    f32 aim[2];  // 0x14740: the tongue's angle and distance
};
static_assert(__builtin_offsetof(UnkScourgeAI_l69b410, aim) == 0x14740, "layout");

struct UnkScourgeTongueSlash_l69b410 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x28];
    s32 side;  // 0x38
};

struct UnkScourgeEventId_l69bc90 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

// The actions of the three sides (0, 2 and 1).
__attribute__((visibility("hidden"))) extern UnkScourgeEventId_l69bc90* g_unk_7172704950;
__attribute__((visibility("hidden"))) extern UnkScourgeEventId_l69bc90* g_unk_7172704958;
__attribute__((visibility("hidden"))) extern UnkScourgeEventId_l69bc90* g_unk_7172704960;

struct UnkScourgeTongueSlashAttack;
struct UnkScourgeSlashShape_ovb0115;
void fn_710069afac(UnkScourgeTongueSlashAttack* self, bool);
void CScourgeTongueSlashAttack_SetTongueBreakableTileBlockerOutline(UnkScourgeSlashShape_ovb0115* self,
                                                                    UnkTileOutline* outline);
bool fn_71006a0024(UnkScourgeAI_l69b410* ai, f32 angle, f32 distance, s32 side, const Vector3& pos,
                   const Vector3& forward, const Vector3& up, UnkTileOutline* outline);
bool fn_71006a0480(UnkScourgeAI_l69b410* ai, UnkTileOutline* outline, s32 mode);
void fn_710069fa90(void* self, const base::math::CVector3D* center, const base::math::CVector3D* from,
                   const base::math::CVector3D* to, UnkTileOutline* out, f32 angle, f32 length, f32 width);

// The address of a point passed by address.
static inline const base::math::CVector3D* At(const Vector3& v) {
    return reinterpret_cast<const base::math::CVector3D*>(&v);
}

static inline Transform& TransformOf(UnkActor* actor) {
    return *reinterpret_cast<Transform*>(actor->field_0x38);
}

static inline Vector3 Position(UnkActor* actor) {
    return TransformOf(actor).GetTranslation();
}

// A column of the actor's matrix: 2 is forward, 1 is up.
static inline Vector3 Axis(UnkActor* actor, u32 column) {
    const base::math::Matrix44& m = TransformOf(actor).GetMatrix();
    return Vector3(m.m[column], m.m[column + 4], m.m[column + 8]);
}

// The object as T when its class is (or derives from) the getter's class, else null.
template <class T, const base::reflection::CClass* (*GetClass)()>
static inline T* DynCast(ReflectedObject* object) {
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()))
        return static_cast<T*>(object);
    return nullptr;
}

void fn_710069b410(UnkScourgeTongueSlashAttack* attack) {
    UnkScourgeTongueSlash_l69b410* self = reinterpret_cast<UnkScourgeTongueSlash_l69b410*>(attack);
    UnkScourgeAI_l69b410* ai =
        DynCast<UnkScourgeAI_l69b410, fn_710069ef44>(static_cast<ReflectedObject*>(self->owner->field_0x240));
    UnkScourgeCharClass_l69b410* char_class =
        ai ? DynCast<UnkScourgeCharClass_l69b410, fn_710069de24>(ai->char_class) : nullptr;
    void* animation = self->owner ? self->owner->field_0x220 : nullptr;
    if (!char_class || !animation)
        return;

    f32* aim = ai->aim;
    fn_710069afac(attack, true);
    f32 angle = aim[0];
    f32 distance = aim[1];

    UnkTileOutline outline;
    const UnkScourgeEventId_l69bc90* action;
    if (fn_71006a0024(ai, angle, distance, 0, Position(self->owner), Axis(self->owner, 2), Axis(self->owner, 1),
                      &outline) &&
        fn_71006a0480(ai, &outline, 0)) {
        self->side = 0;
        action = g_unk_7172704950;
    } else if (fn_71006a0024(ai, angle, distance, 1, Position(self->owner), Axis(self->owner, 2),
                             Axis(self->owner, 1), &outline) &&
               fn_71006a0480(ai, &outline, 0)) {
        self->side = 1;
        action = g_unk_7172704960;
    } else {
        self->side = 2;
        action = g_unk_7172704958;
    }
    UnkSendAction(animation, action->id, 0xf4061ff25a2163d6, 0,
                  base::global::timeline::AllLayers().bits);

    UnkTileOutline blocker;
    fn_710069fa90(ai, At(Position(self->owner)), At(Axis(self->owner, 2)), At(Axis(self->owner, 1)), &blocker, angle,
                  distance, char_class->field_0x664);
    CScourgeTongueSlashAttack_SetTongueBreakableTileBlockerOutline(
        reinterpret_cast<UnkScourgeSlashShape_ovb0115*>(self), &blocker);
}
