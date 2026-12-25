// CBillboardCollisionComponent unit: finds whether the given object's sub-area holds the owner's position and
// passes that to the collision object of every active billboard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;

struct UnkSubAreaRecord_l7257c4 {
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

    base::math::Vector3 Translation() const { return base::math::Vector3(x, y, z); }
};

struct UnkBillboard_l7257c4 {
    u8 pad_0x0[0x20];
    u32 record;
    bool active;
    u8 pad_0x25[0x123];
};
static_assert(sizeof(UnkBillboard_l7257c4) == 0x148, "UnkBillboard_l7257c4 layout");

struct UnkBillboardList {
    u8 pad_0x0[0x50];
    UnkBillboard_l7257c4* items;
    u8 pad_0x58[0xb8];
    s32 count;

    UnkBillboard_l7257c4* At(s64 index) {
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
    base::global::CRntVector<UnkSubAreaRecord_l7257c4*> found_records(0xf);
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    base::math::CVector2D pos;
    base::math::Vector3 pos3 = self->transform->Translation();
    fn_710007b430(&pos, reinterpret_cast<const base::math::CVector3D*>(&pos3));
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager),
                      reinterpret_cast<base::global::CRntVector<UnkRecB_b189*>*>(&found_records), &pos, 4, nullptr)) {
        bool inside = false;
        for (u32 i = 0; i < found_records.count && !inside; ++i)
            inside = found_records.GrowAt(i)->owner == query->owner;
        s32 count = self->def->list->count;
        for (s32 i = 0; i < count; ++i) {
            UnkBillboard_l7257c4* billboard = self->def->list->At(i);
            if (billboard->active) {
                UnkCollisionRecord& record = fn_71007253b8(&self->records, billboard->record);
                fn_7100d35a98(reinterpret_cast<UnkEntry*>(record.field_0x28), inside);
            }
        }
    }
    found_records.Free();
    return 0;
}
