// CEmmySancAIComponent's unit (tools/tu_map.py unit 793): looks up the two objects named by `a` and `b`; when
// the owner's position lies inside the box of the shape tracked for `a`, adds a perception modifier with the
// unit's name at the position of `b`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CEmmySancAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaStrData.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkBox_l4ffc38 {
    CVector3D min;
    CVector3D max;
};

struct UnkShape_l4ffc38 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBox_l4ffc38 vf_0x28(void* data);

    u8 field_0x8[8];
};

struct UnkTracker_l4ffc38 {
    u8 pad_0x0[0x30];
    UnkShape_l4ffc38* shape;
};

struct UnkTransform_l4ffc38 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

struct UnkSancComp_l4ffc38 {
    u8 pad_0x0[0x30];
    UnkTransform_l4ffc38* owner;
};

static inline void* FindObject(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 hash;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 h = reinterpret_cast<UnkLuaStrData*>(id.data)->hash;
    hash = h;
    flags = k;
    return fn_7100deba8c(manager, &hash, &flags);
}

static inline UnkManager_71726af468* AIManager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

static inline CVector3D Position(const UnkTransform_l4ffc38* transform) {
    CVector3D pos;
    pos.x = transform->x;
    pos.y = transform->y;
    pos.z = transform->z;
    return pos;
}

void fn_71004ffc38(char* self, void* a, void* b) {
    UnkSancComp_l4ffc38* comp = reinterpret_cast<UnkSancComp_l4ffc38*>(self);
    void* area = FindObject(g_unk_7101d47310, *static_cast<CStrId*>(a), g_unk_71727bebb8);
    auto* target = static_cast<UnkTransform_l4ffc38*>(
        FindObject(g_unk_7101d47310, *static_cast<CStrId*>(b), g_unk_71727bebb8));
    if (!area || !target)
        return;
    auto* tracker = reinterpret_cast<UnkTracker_l4ffc38*>(fn_710028aca8(area));
    if (!tracker)
        return;
    UnkShape_l4ffc38* shape = tracker->shape;
    if (!shape)
        return;
    UnkBox_l4ffc38 box = shape->vf_0x28(shape->field_0x8);
    const UnkTransform_l4ffc38* pos = comp->owner;
    if (pos->x >= box.min.x && pos->x <= box.max.x && pos->y >= box.min.y && pos->y <= box.max.y &&
        pos->z >= box.min.z && pos->z <= box.max.z) {
        fn_7100daa638(AIManager(), CStrId(g_unk_71726dd8f8), 0, Position(target));
    }
}
