// CSpawnPointComponent's unit (unit 2704): adds an actor blueprint to the component. While the game manager is up
// the entity is created, named after the owner and the component's type, and the blueprint refers to it; else the
// blueprint holds an empty stream.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdio.h>

#include "base/UnkHashStream.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CActorComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CSpawnPointComponent.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/CreateAndCacheResourceOnLookupMiss.h"
#include "game/UnkGameManager.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkSpawnDefHolder_b52;

// The loaded actor definition of that type.
extern u8 g_unk_7101d58bd0[];  // the stream's type descriptor

using Blueprints_l12bfc0 = CRntVector<CSpawnerActorBlueprint>;

struct UnkSpawnOwner_l12bfc0 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

static inline void Reserve_l12bfc0(Blueprints_l12bfc0& list, u32 capacity) {
    fn_7101130010(reinterpret_cast<CRntVector<UnkReflValue>*>(&list), capacity);
}

// Appends, growing by the list's step (CRntVector::EmplaceBack, with the reserve out of line).
static inline void Append_l12bfc0(Blueprints_l12bfc0& list, CSpawnerActorBlueprint&& value) {
    const u32 count = list.count;
    u32 capacity = list.capacity;
    if (capacity <= count && list.step != 0)
        capacity = list.GrownCapacity(count);
    if ((s32)count >= (s32)capacity)
        for (;;) {
        }
    Reserve_l12bfc0(list, capacity);
    new (&list.data[list.count]) CSpawnerActorBlueprint(static_cast<CSpawnerActorBlueprint&&>(value));
    ++list.count;
}

// The element at `index`, growing the list to it when it does that (CRntVector::GrowAt, the same).
static inline CSpawnerActorBlueprint& At_l12bfc0(Blueprints_l12bfc0& list, u32 index) {
    if (list.grow_on_access && list.count <= index) {
        if (list.capacity <= index)
            Reserve_l12bfc0(list, list.GrownCapacity(index));
        else
            Reserve_l12bfc0(list, list.capacity);
        Reserve_l12bfc0(list, index + 1);
        for (u32 i = list.count; i < index + 1; ++i)
            new (&list.data[i]) CSpawnerActorBlueprint();
        list.count = index + 1;
    }
    return list.data[index];
}

// A value that refers to `object`, a `type`.
struct UnkObjectValue_l12bfc0 : UnkReflValue {
    UnkObjectValue_l12bfc0(const CType* object_type, void* object) {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        fn_71000a18d4(this, object_type, object, true);
    }
    ~UnkObjectValue_l12bfc0() { fn_71000a1c60(this); }
};

static inline void Assign_l12bfc0(CSpawnerActorBlueprint& blueprint, const UnkReflValue& value) {
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&blueprint.value),
                  reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&value));
}

static inline void* Spawn_l12bfc0(UnkActorDefFactory* factory, const CRntString& name, void* def,
                                  UnkSpawnFlags_le0014c flags) {
    return fn_7101193f88(factory, &name, def, flags, nullptr);
}

// The object a value refers to, or its own bytes; null when it is empty.
static inline void* Payload_l12bfc0(UnkReflValue& value) {
    if (!value.type)
        return nullptr;
    return value.by_reference == 1 || value.type->m_size > 8 ? value.data : &value;
}

CSpawnerActorBlueprint* fn_710112bfc0(CSpawnPointComponent* self) {
    Append_l12bfc0(self->voActorBlueprint, CSpawnerActorBlueprint());
    CSpawnerActorBlueprint& blueprint = At_l12bfc0(self->voActorBlueprint, 0);
    if (fn_7100deabe4(g_unk_7101d47310)) {
        char name[0x200];
        sprintf(name, "%s_%s", self->Owner<UnkSpawnOwner_l12bfc0>()->name.Text(), self->field_0x48.Text());
        CStrId id(name, true);
        fn_710112b96c(reinterpret_cast<UnkSpawnDefHolder_b52*>(self));
        UnkSpawnDefRef_b52 def = fn_710119396c(g_unk_71726a0220, &self->field_0x48);
        Assign_l12bfc0(blueprint, UnkObjectValue_l12bfc0(reinterpret_cast<const CType*>(fn_7100d70c20()),
                                                         Spawn_l12bfc0(g_unk_71726a0220, CRntString(id.Text()), def.ptr,
                                                                       UnkSpawnFlags_le0014c(0xc))));
        if (fn_71007e4924(Payload_l12bfc0(At_l12bfc0(self->voActorBlueprint, 0).value)))
            fn_710024fb64(self, 0.0f);
    } else {
        base::global::CRntFile* stream = static_cast<base::global::CRntFile*>(fn_7100083b60(sizeof(base::global::CRntFile)));
        fn_710007be8c(stream, 0x16, nullptr);
        Assign_l12bfc0(blueprint, UnkObjectValue_l12bfc0(reinterpret_cast<const CType*>(g_unk_7101d58bd0), stream));
    }
    return &blueprint;
}
