// Unit 2563 (minimap data): rebuilds the outline record of every freeze room and every no-freeze room (points
// moved by the owner's position and flattened to one height, then their 2D bounds).
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CLogicShapeComponent.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU110.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkRecord60_7100e5493c;
UnkRecord60_7100e5493c* fn_7100e44f58(void* self, const u64* key);
struct UnkBoundsRec_b0223;
void fn_7100131020(void* shape, UnkBoundsRec_b0223* rec, void* v, bool flag);
char* fn_7100a23208();

struct UnkRoomOwner_le40c3c {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
    u8 pad_0x38[0xc];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    CVector3D Position() const { return {x, y, z}; }
};

struct UnkRoomCorners_le40c3c {
    u64 a, b, c;
    ~UnkRoomCorners_le40c3c() {}
};

struct UnkRoomShape_le40c3c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    virtual void vf_0x20();
    virtual UnkRoomCorners_le40c3c vf_0x28(void* arg);
    u64 field_0x8;
    u8 pad_0x10[0x98];
    u8 field_0xa8[1];
};

struct UnkRoomTracker_le40c3c {
    u8 pad_0x0[0x30];
    UnkRoomShape_le40c3c* shape;  // 0x30
};

struct UnkRoomRecord_le40c3c {
    CVector3D* points;  // 0x0
    u32 count;          // 0x8
    u8 pad_0xc[0x1c];
    u8 field_0x28[0x28];
    CVector2D min;  // 0x50
    CVector2D max;  // 0x58
};

struct UnkRoomComp_le40c3c : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkRoomOwner_le40c3c* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkRoomShape_le40c3c* shape;  // 0x30
};

struct UnkMinimapData_le40c3c {
    u8 pad_0x0[0x60a0];
    u8 freezeRecords[0x28];    // 0x60a0
    u8 noFreezeRecords[0x28];  // 0x60c8
};

inline UnkRoomRecord_le40c3c* FindRecord(void* records, UnkRoomComp_le40c3c* comp) {
    return reinterpret_cast<UnkRoomRecord_le40c3c*>(fn_7100e44f58(records, &comp->owner->id));
}

inline CVector2D Min_le40c3c(const CVector2D& a, const CVector2D& b) {
    return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y};
}

inline CVector2D Max_le40c3c(const CVector2D& a, const CVector2D& b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y};
}

inline void Splat_le40c3c(CVector2D& out, const f32& value) {
    out.x = value;
    out.y = value;
}

inline void Rebuild(UnkRoomRecord_le40c3c* rec, UnkRoomComp_le40c3c* comp) {
    CVector3D* v = rec->points;
    CVector3D* e = v + rec->count;
    if (v != e) {
        CVector3D offset = comp->owner->Position();
        for (; v != e; ++v) {
            if (fn_7100deabe4(g_unk_7101d47310)) {
                v->x += offset.x;
                v->y += offset.y;
                v->z += offset.z;
            }
            v->z = 200.0f;
        }
    }
    Splat_le40c3c(rec->min, __FLT_MAX__);
    rec->max = {-__FLT_MAX__, -__FLT_MAX__};
    for (CVector3D *q = rec->points, *e = q + rec->count; q != e; ++q) {
        CVector2D v;
        fn_710007b430(&v, q);
        rec->min = Min_le40c3c(rec->min, v);
        rec->max = Max_le40c3c(rec->max, v);
    }
}

void fn_7100e40c3c(UnkMinimapData_le40c3c* self) {
    UnkCentralUnitList* freezeRooms = reinterpret_cast<UnkCentralUnitList*>(fn_7100a23208());
    for (UnkCentralUnitEntry **it = freezeRooms->data, **end = it + freezeRooms->count; it != end; ++it) {
        UnkCentralUnitEntry* entry = *it;
        if (!entry)
            continue;
        ReflectedObject* object = entry->object;
        if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100a226c4()))
            continue;
        UnkRoomComp_le40c3c* comp = static_cast<UnkRoomComp_le40c3c*>(object);
        UnkRoomRecord_le40c3c* rec = FindRecord(self->freezeRecords, comp);
        UnkRoomShape_le40c3c* shape = reinterpret_cast<UnkRoomTracker_le40c3c*>(fn_710028aca8(comp->owner))->shape;
        if (shape && shape->vf_0x18() == 0x10)
            fn_7100131020(shape->field_0xa8, reinterpret_cast<UnkBoundsRec_b0223*>(rec), rec->field_0x28, true);
        Rebuild(rec, comp);
    }

    UnkCentralUnitList* noFreezeRooms = fn_7100914230();
    for (UnkCentralUnitEntry **it = noFreezeRooms->data, **end = it + noFreezeRooms->count; it != end; ++it) {
        UnkCentralUnitEntry* entry = *it;
        if (!entry)
            continue;
        ReflectedObject* object = entry->object;
        if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100a28800()))
            continue;
        UnkRoomComp_le40c3c* comp = static_cast<UnkRoomComp_le40c3c*>(object);
        UnkRoomRecord_le40c3c* rec = FindRecord(self->noFreezeRecords, comp);
        UnkRoomShape_le40c3c* shape = comp->shape;
        if (!shape)
            continue;
        if (shape->vf_0x18() == 0x10) {
            fn_7100131020(shape->field_0xa8, reinterpret_cast<UnkBoundsRec_b0223*>(rec), rec->field_0x28, true);
        } else {
            UnkRoomCorners_le40c3c corners = shape->vf_0x28(&shape->field_0x8);
            fn_710012f880(reinterpret_cast<const UnkQuadCorners*>(&corners),
                          reinterpret_cast<UnkQuadArray<UnkQuadVertex>*>(rec),
                          reinterpret_cast<UnkQuadArray<u16>*>(rec->field_0x28), true);
        }
        Rebuild(rec, comp);
    }
}
