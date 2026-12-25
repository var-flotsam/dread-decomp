// CCameraComponent unit (tools/tu_map.py, the name from reflection): two Vec3 property setters. The
// Vec3 picked from the argument's holder (none when the argument has no type; inline, or behind a pointer
// for 9 or more entries or kind 1) goes to the current controller, the first of the component's
// list at +0x50, when there is one: to +0x38, then its vf_0xa0 with the value (fn_71010e717c), or to +0x44 and vf_0xa8 (fn_71010e7278). Each
// returns an empty result of kind 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkValueSet_ccc {
    u8 unk_0x0[0x18];
    u64 count;
};

struct UnkValueSource_ccc {
    void* holder;
    UnkValueSet_ccc* set;
    u8 unk_0x10[4];
    s32 kind;
};

struct UnkResult_0x18_ccc {
    u64 empty[2];
    u64 kind_and_flag;
};

using base::math::CVector3D;

struct UnkCamera_ccc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0(const struct CVector3D* value);  // told of the new +0x38
    virtual void vf_0xa8(const struct CVector3D* value);  // told of the new +0x44

    u8 unk_0x8[0x30];
    CVector3D field_0x38;
    CVector3D field_0x44;
};

struct UnkCameraComponentOwner_ccc {
    u8 unk_0x0[8];
    CCameraComponent* target;
};

static inline const CVector3D* PickArg_ccc(UnkValueSource_ccc* src) {
    if (!src->set)
        return nullptr;
    if (src->kind == 1 || src->set->count >= 9)
        return static_cast<const CVector3D*>(src->holder);
    return reinterpret_cast<const CVector3D*>(src);
}

static inline UnkResult_0x18_ccc Done_ccc() {
    UnkResult_0x18_ccc result = {};
    result.kind_and_flag = 0x100000002;
    return result;
}

UnkResult_0x18_ccc fn_71010e717c(void*, UnkCameraComponentOwner_ccc* owner, UnkValueSource_ccc** source) {
    CCameraComponent* target = owner->target;
    const CVector3D* v = PickArg_ccc(*source);
    if (target->ctrls_by_priority.first) {
        if (auto* camera = reinterpret_cast<UnkCamera_ccc*>(target->ctrls_by_priority.first->value)) {
            camera->field_0x38.x = v->x;
            camera->field_0x38.y = v->y;
            camera->field_0x38.z = v->z;
            camera->vf_0xa0(v);
        }
    }
    return Done_ccc();
}

UnkResult_0x18_ccc fn_71010e7278(void*, UnkCameraComponentOwner_ccc* owner, UnkValueSource_ccc** source) {
    CCameraComponent* target = owner->target;
    const CVector3D* v = PickArg_ccc(*source);
    if (target->ctrls_by_priority.first) {
        if (auto* camera = reinterpret_cast<UnkCamera_ccc*>(target->ctrls_by_priority.first->value)) {
            camera->field_0x44.x = v->x;
            camera->field_0x44.y = v->y;
            camera->field_0x44.z = v->z;
            camera->vf_0xa8(v);
        }
    }
    return Done_ccc();
}
