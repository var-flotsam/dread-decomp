// CMissileMovement unit (tools/tu_map.py unit 1618): when the sound player's object (fn_7100ed77a0) has a
// collision component with a record for it, takes the transform of the bone the record names from the
// component owner's model, moves it to the missile's position, offsets it and hands the result to
// `target` (slot 0x168). Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CCollisionComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU253.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::ReflectedObject;

u32 fn_71001c14fc(char* self, const void* name);
base::math::Matrix44 fn_71000793c0(const base::math::CVector3D& translation, const base::math::CVector3D& angle);

struct UnkMissileSoundObject_laba6d4 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkMissileModelData_laba6d4 {
    u8 pad_0x0[0x138];
    char* resource;  // 0x138
};

struct UnkMissileModel_laba6d4 {
    u8 pad_0x0[0x50];
    UnkMissileModelData_laba6d4* data;  // 0x50
};

struct UnkMissileOwner_laba6d4 {
    u8 pad_0x0[0x228];
    UnkMissileModel_laba6d4* model;  // 0x228
};

struct UnkMissileCollision_laba6d4 {
    u8 pad_0x0[0x30];
    UnkMissileOwner_laba6d4* owner;  // 0x30
};

struct UnkMissileNameText_laba6d4 {
    u8 pad_0x0[0x30];
    const char* text;  // 0x30
};

struct UnkMissileTarget_laba6d4 {
    void** vtable;
    void vf_0x168(UnkMissileModelData_laba6d4* data, const base::math::Matrix44* m, u32 flag, u32 bone) {
        reinterpret_cast<void (*)(UnkMissileTarget_laba6d4*, UnkMissileModelData_laba6d4*, const base::math::Matrix44*, u32,
                                  u32)>(vtable[0x168 / 8])(this, data, m, flag, bone);
    }
};

struct UnkMissileMovement_laba6d4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline const char* Text(const base::UnkStrIdMember& id) {
    return reinterpret_cast<const UnkMissileNameText_laba6d4*>(id.data)->text;
}

bool fn_7100aba6d4(UnkMissileMovement_laba6d4* self, UnkMissileTarget_laba6d4* target, const base::math::CVector3D* offset,
                   const base::math::CVector3D* angle) {
    UnkMissileSoundObject_laba6d4* object =
        static_cast<UnkMissileSoundObject_laba6d4*>(fn_7100ed77a0(g_unk_71726af0b0));
    if (!object)
        return false;
    ReflectedObject* component = object->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return false;
    UnkCollisionRecord* record = CCollisionComponent_FindRecordByObject(reinterpret_cast<UnkCollisionContainer*>(component),
                                               reinterpret_cast<UnkCollisionObject*>(object));
    if (!record)
        return false;
    UnkMissileModel_laba6d4* model = reinterpret_cast<UnkMissileCollision_laba6d4*>(component)->owner->model;
    if (!model)
        return false;
    UnkMissileModelData_laba6d4* data = model->data;
    if (!data)
        return false;

    base::math::Matrix44 bone = {};
    bool found;
    bone.m[5] = 1.0f;
    bone.m[15] = 1.0f;
    bone.m[10] = 1.0f;
    bone.m[0] = 1.0f;
    {
        const char* name = Text(record->field_0x10);
        found = fn_71001c1694(data->resource, &name, bone.m);
    }
    if (!found)
        return false;

    UnkActor* owner = self->owner;
    UnkMatrix44_7100078c9c move = BuildTranslationMatrixFromVec3(base::math::CVector3D(owner->field_0x44, owner->field_0x54, owner->field_0x64));
    base::math::Matrix44 world = fn_71000127c8(fn_7100078314(&bone), reinterpret_cast<const base::math::Matrix44&>(move));
    // The bone's index by name, and the translation of the bone's transform at the missile.
    f32 x, y, z;
    u32 index;
    {
        x = world.m[3];
        z = world.m[11];
        y = world.m[7];
        const char* name = Text(record->field_0x10);
        index = fn_71001c14fc(data->resource, &name);
    }
    base::math::CVector3D pos(x + offset->x, y + offset->y, z + offset->z);
    base::math::Matrix44 result = fn_71000793c0(pos, *angle);
    target->vf_0x168(data, &result, 0, index);
    return false;
}
