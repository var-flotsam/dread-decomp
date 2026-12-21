// CCollisionComponent's unit: picks a named collision object from the owner's facing direction (its
// forward vector's x past +-0.5 selects one of two id table names) and resets and re-registers the
// record that carries that name. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game/UnkTU57.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkTracker_7100863a8c;
struct UnkStruct_7100861148_Collider;

struct UnkFacingOwner_l860c64 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};
static_assert(__builtin_offsetof(UnkFacingOwner_l860c64, xform.flags) == 0x90, "layout");

struct UnkFacingObject_l860c64 : UnkCollisionObject {
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(s32 value);
};

struct UnkFacingComponent_l860c64 {
    u8 pad_0x0[0x30];
    UnkFacingOwner_l860c64* owner;  // 0x30
    u8 pad_0x38[0x10];
    base::global::CRntVector<UnkCollisionRecord> records;  // 0x48
};

struct UnkFacingString_l860c64 {
    alignas(8) u8 bytes[0x30];
};

static inline const CStrId& FacingId(u32 offset) {
    return *reinterpret_cast<const CStrId*>(reinterpret_cast<const char*>(&GameManagerIdTable()) + offset);
}

// The vector v turned by the euler angles.
static inline base::math::Vector3 Rotate(base::math::Vector3& v, const base::math::Vector3& angle) {
    return fn_710007a450(&v, &angle);
}

static inline void AssignName(CRntString* str, const CStrId& id) {
    ++id.data->reads;
    CRntString_Assign(str, &id.data->string);
}

void fn_7100860c64(UnkFacingComponent_l860c64* self) {
    UnkFacingString_l860c64 buf;
    fn_710007e6c4(&buf);
    CRntString* name = reinterpret_cast<CRntString*>(&buf);

    base::math::Vector3 forward(0.0f, 0.0f, 1.0f);
    base::math::Vector3 dir = Rotate(forward, self->owner->xform.GetAngle());

    if (dir.x > 0.5f) {
        AssignName(name, FacingId(0x15e8));
    } else if (dir.x < -0.5f) {
        AssignName(name, FacingId(0x1df8));
    } else {
        CRntString_Destroy(name);
        return;
    }

    for (u32 i = 0; i < self->records.count; ++i) {
        UnkCollisionRecord& rec = fn_71007253b8(&self->records, i);
        ++rec.field_0x0.data->reads;
        if (rec.field_0x0.data->string.key != name->key)
            continue;
        auto* tracker = static_cast<UnkTracker_7100863a8c*>(g_unk_7101d47310->field_0x608->field_0x820);
        *reinterpret_cast<u32*>(&fn_71007253b8(&self->records, i).field_0x20) = 0;
        static_cast<UnkFacingObject_l860c64*>(fn_71007253b8(&self->records, i).field_0x28)->vf_0x60(0);
        UnkCollisionObject* obj = fn_71007253b8(&self->records, i).field_0x28;
        if (fn_7100d5a930(tracker, obj))
            fn_7100d5abfc(tracker, reinterpret_cast<UnkStruct_7100861148_Collider*>(
                                       fn_71007253b8(&self->records, i).field_0x28));
    }
    CRntString_Destroy(name);
}
