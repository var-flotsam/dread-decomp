// CChangeStageNavMeshItemComponent unit (tools/tu_map.py): rebuilds the component's map from sub-area ids to
// the ids of the scenario objects at the owner's position that belong to the owner.
// Names and layouts are placeholders.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CChangeStageNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::UnkStrIdVec;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);

// The sub-area manager's list of records it starts a search from.
struct UnkSubAreaMgr_l9b9aec {
    u8 pad_0x0[0x858];
    UnkRecB_b189* field_0x858;
};

// A scenario object listed by a record: its id at 0x50.
struct UnkNavObject_l9b9aec {
    u8 pad_0x0[0x50];
    CStrId id;
};

// A record found at a position: its sub-area id and its objects.
struct UnkNavRecord_l9b9aec {
    CStrId id;
    u8 pad_0x8[0x8];
    CRntVector<UnkNavObject_l9b9aec*> objects;
};

// The parts the scenario lists under an object's id (0x40 bytes each).
struct UnkNavPart_l9b9aec {
    u8 pad_0x0[0x40];
};

struct UnkNavParts_l9b9aec {
    UnkNavPart_l9b9aec* data;
    u32 count;
};

// The owner's transform: the position in the last column.
struct UnkNavOwner_l9b9aec {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

// Sub-area ids and, for each, a list of object ids.
struct UnkNavIdMap_l9b9aec {
    UnkStrIdVec* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    UnkStrIdVec* End() { return &values[count]; }

    UnkStrIdVec* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }

    // Adds an empty list under `key` at `index`, the end, and gives it.
    UnkStrIdVec* Add(const CStrId& key, u64 index) {
        if (count == capacity) {
            fn_71009ba838(this, step + count);
            index = count;
        }
        new (&keys[index]) CStrId(key);
        UnkStrIdVec* list = &values[count];
        list->step = 10;
        list->data = nullptr;
        list->count = 0;
        list->capacity = 0;
        list->field_0x14 = true;
        list->flags = 0xf;
        list->allocator = GetDefaultAllocator();
        u32 n = count + 1;
        UnkStrIdVec* end = &values[n];
        UnkStrIdVec* added = n ? end - 1 : &values[0];
        count = n;
        return added;
    }

    // The list under `key`, added empty when there is none.
    UnkStrIdVec* Get(const CStrId& key) {
        UnkStrIdVec* list = Find(key);
        u64 end = count;
        if (list == &values[end])
            list = Add(key, end);
        return list;
    }
};

struct UnkNavItemComponent_l9b9aec {
    u8 pad_0x0[0x18];
    UnkNavOwner_l9b9aec* owner;
    u8 pad_0x20[0x28];
    UnkNavIdMap_l9b9aec map;
};

void fn_71009b9aec(UnkNavItemComponent_l9b9aec* self) {
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    fn_71009ba68c(reinterpret_cast<UnkNavMeshItemMember*>(&self->map));

    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }

    CRntVector<UnkRecB_b189*> records(0xf);
    UnkRecB_b189* first = reinterpret_cast<UnkSubAreaMgr_l9b9aec*>(manager)->field_0x858;
    records.PushBack(first);
    base::math::CVector2D pos;
    {
        UnkNavOwner_l9b9aec* owner = self->owner;
        f32 x = owner->x;
        f32 y = owner->y;
        f32 z = owner->z;
        base::math::CVector3D pos3 = {x, y, z};
        fn_710007b430(&pos, &pos3);
    }
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &records, &pos, 4, nullptr)) {
        for (UnkRecB_b189* r : records) {
            UnkNavRecord_l9b9aec* record = reinterpret_cast<UnkNavRecord_l9b9aec*>(r);
            for (UnkNavObject_l9b9aec* object : record->objects) {
                CStrId id = object->id;
                UnkNavParts_l9b9aec* parts = static_cast<UnkNavParts_l9b9aec*>(
                    fn_71011a3234(reinterpret_cast<UnkScenarioLayer_ovb0032*>(scenario), 0,
                                  reinterpret_cast<UnkScenarioKey_ovb0032* const*>(&id)));
                if (parts && parts->count != 0) {
                    for (UnkNavPart_l9b9aec *part = parts->data, *end = part + parts->count; part != end; ++part) {
                        UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(part));
                        void* holder = target ? target->field_0x10 : nullptr;
                        if (holder == self->owner)
                            self->map.Get(record->id)->PushBack(id);
                    }
                }
            }
        }
    }
    records.Free();
}
