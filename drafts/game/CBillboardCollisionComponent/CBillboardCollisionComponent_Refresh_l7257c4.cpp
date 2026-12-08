// CBillboardCollisionComponent unit: finds whether the given object's sub-area holds the owner's position and
// passes that to the collision object of every active billboard. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;

bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);

struct UnkSubAreaRecord {
    void* owner;
};

struct UnkSubAreaQuery {
    u8 pad_0x0[0x10];
    void* owner;
};

struct UnkBillboardTransform {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;

    base::math::CVector3D Translation() const { return {x, y, z}; }
};

struct UnkBillboard {
    u8 pad_0x0[0x20];
    u32 record;
    bool active;
    u8 pad_0x25[0x123];
};
static_assert(sizeof(UnkBillboard) == 0x148, "UnkBillboard layout");

struct UnkBillboardList {
    u8 pad_0x0[0x50];
    UnkBillboard* items;
    u8 pad_0x58[0xb8];
    s32 count;

    UnkBillboard* At(s64 index) {
        if (index >= count)
            return nullptr;
        return items ? &items[index] : nullptr;
    }
};

struct UnkBillboardDef {
    u8 pad_0x0[0x10];
    UnkBillboardList* list;
};

struct UnkBillboardCollision {
    u8 pad_0x0[0x30];
    UnkBillboardTransform* transform;
    u8 pad_0x38[0x10];
    base::global::CRntVector<UnkCollisionRecord> records;
    u8 pad_0x70[0xc0];
    UnkBillboardDef* def;
};

s32 fn_71007257c4(UnkBillboardCollision* self, UnkSubAreaQuery* query) {
    base::global::CRntVector<UnkSubAreaRecord*> found_records(0xf);
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    base::math::CVector2D pos;
    base::math::CVector3D pos3 = self->transform->Translation();
    fn_710007b430(&pos, &pos3);
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager),
                      reinterpret_cast<base::global::CRntVector<UnkRecB_b189*>*>(&found_records), &pos, 4, nullptr)) {
        bool inside = false;
        for (s32 i = 0; !inside && i < (s32)found_records.count; ++i)
            inside = found_records.GrowAt(i)->owner == query->owner;
        s32 count = self->def->list->count;
        for (s64 i = 0; i < count; ++i) {
            UnkBillboard* billboard = self->def->list->At(i);
            if (billboard->active) {
                UnkCollisionRecord& record = fn_71007253b8(&self->records, billboard->record);
                fn_7100d35a98(reinterpret_cast<UnkEntry*>(record.field_0x28), inside);
            }
        }
    }
    found_records.Free();
    return 0;
}
