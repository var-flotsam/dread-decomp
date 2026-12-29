// CSpittailMagmaBallMovementComponent's unit (tools/tu_map.py, unit 1069): the pool's factory for the ball's
// model (fn_71006cae2c), the ball's handle appended to its spawner's list (fn_71006ca2ac) and the set-up
// that creates its model (fn_71006ca3fc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/UnkModel.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU127.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU291.h"
#include "game/UnkTU432.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassSpittailMagmaBallMovementComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// As src/base/UnkTaggedObjectSubCtors.cpp defines it.
struct UnkTaggedSubObject127;
struct UnkTaggedSubArg;
// As src/game/CSpittailMagmaBallMovementComponent/fn_71006caf80.cpp defines it.
struct UnkSpittailModelHolder;
bool fn_71006caf80(UnkSpittailModelHolder* self, const base::global::CFilePathStrId& path);

struct UnkModel;

// The pool's chained hash map, as src/game/CAbilitySonar/CAbilitySonar_Pulse_ovb0085.cpp has it.
// The render pool's objects, by their base.
using UnkPoolMap_ovb0130 = base::global::CRntDictionary<void*, void*>;

struct UnkDeletable_ovb0130 {
    void** vtable;
    void Delete() { reinterpret_cast<void (*)(UnkDeletable_ovb0130*)>(vtable[1])(this); }
};

// fn_71006cae2c: the pool's factory for the magma ball's model (0x218 bytes), loaded from `path` unless it
// is empty and filed in the pool's map under its scene node (+0x8). Kept out of line: the original calls it.
__attribute__((noinline)) void* fn_71006cae2c(UnkRenderPool* pool, const CFilePathStrId& path, UnkModel** out, CStrId* name) {
    UnkModel* object = static_cast<UnkModel*>(AllocateObject(0x218, 0x38));
    fn_710014333c(reinterpret_cast<UnkTaggedSubObject127*>(object), reinterpret_cast<UnkTaggedSubArg*>(name));
    void* node = nullptr;
    if (object) {
        fn_710020d32c(object->field_0x20);
        if (path.data != &g_file_path_pool->empty &&
            !fn_71006caf80(reinterpret_cast<UnkSpittailModelHolder*>(object), path)) {
            reinterpret_cast<UnkDeletable_ovb0130*>(object)->Delete();
            return nullptr;
        }
        node = &object->field_0x8;
        reinterpret_cast<UnkPoolMap_ovb0130*>(pool)->Insert(node, object);
    }
    if (out)
        *out = object;
    return node;
}

using base::reflection::ReflectedObject;

// As src/game/CAbilityMultiLockon/CAbilityMultiLockon_Targets_ovb0092.cpp declares them.
template <class Tag>
struct UnkSlotArray;
struct UnkTag_710031da18;

struct UnkSpittailMovement_ovb0130;
void CVulkranMagmaBallMovementComponent_BeginPlay(UnkSpittailMovement_ovb0130* self);

struct UnkHandlePtr_ovb0130 {
    WeakHandle* p = nullptr;
};

struct UnkHandleRef_ovb0130 {
    WeakHandle* p;
    UnkHandleRef_ovb0130(WeakHandle* h) : p(h) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHandleRef_ovb0130() {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

struct UnkVulkranAI_ovb0130 {
    u8 pad_0x0[0x14760];
    base::global::CRntVector<UnkHandlePtr_ovb0130> balls;  // 0x14760
};

struct UnkSpittailActor_ovb0130 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};

struct UnkSpittailLink_ovb0130 {
    u8 pad_0x0[0x10];
    UnkSpittailActor_ovb0130* actor;  // 0x10
};

struct UnkSpittailMovement_ovb0130 {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkSpittailLink_ovb0130* spawner;  // 0x230
    u8 pad_0x238[0x5d8 - 0x238];
    bool field_0x5d8;
};

// fn_71006ca2ac: after the base step (fn_71006df774) the flag at +0x5d8 is cleared, and the ball's handle is
// appended to the spawning CVulkranAIComponent's list (+0x14760) when the spawner's actor has one.
void CSpittailMagmaBallMovementComponent_BeginPlay(UnkSpittailMovement_ovb0130* self) {
    CVulkranMagmaBallMovementComponent_BeginPlay(self);
    self->field_0x5d8 = false;
    UnkSpittailLink_ovb0130* link = self->spawner;
    if (!link || !link->actor)
        return;
    ReflectedObject* o = link->actor->ai;
    if (!o || !fn_710009d50c(o->refl_GetDynamicClass(), fn_71006db2b8()))
        return;
    base::global::CRntVector<UnkHandlePtr_ovb0130>& v = reinterpret_cast<UnkVulkranAI_ovb0130*>(o)->balls;
    UnkHandleRef_ovb0130 ref(fn_7100d78378(self->owner));
    u32 n = v.count;
    u32 capacity = v.capacity;
    if (capacity <= n && v.step != 0)
        capacity = v.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(&v), capacity);
    WeakHandle** slot = &v.data[v.count].p;
    __builtin_memset(slot, 0, sizeof(*slot));
    AssignRef(slot, ref.p);
    ++v.count;
}

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

// As src/game/CAreaFXComponent/CAreaFXComponent_Models_ovb0081.cpp declares them.
// As src/game/CVulkranMagmaBallMovementComponent/CVulkranMagmaBallMovementComponent.cpp defines it.
struct UnkVulkranMagmaBallMovement;
struct UnkKraidCreatureArg;
bool fn_71006df684(UnkVulkranMagmaBallMovement* self, UnkKraidCreatureArg* arg);

extern CFilePathStrId g_unk_7172708918 __attribute__((visibility("hidden")));  // the magma ball's model

// An id built from a string out of line, released like CStrId.
struct UnkSpittailBuiltId_ovb0130 {
    union {
        CStrId id;
    };

    explicit UnkSpittailBuiltId_ovb0130(const CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkSpittailBuiltId_ovb0130() { id.~CStrId(); }
};

struct UnkSpittailBall_ovb0130 {
    u8 pad_0x0[0x10];
    ReflectedObject* field_0x10;
    u8 pad_0x18[0x2e8];
    CStrId field_0x300;
    u8 pad_0x308[0x2d8];
    ReflectedObject* field_0x5e0;
    UnkModel* model;  // 0x5e8
};
static_assert(__builtin_offsetof(UnkSpittailBall_ovb0130, model) == 0x5e8, "layout");

static inline UnkSceneNode* Node_ovb0130(UnkModel* model) {
    return model ? &model->field_0x8 : nullptr;
}

bool CSpittailMagmaBallMovementComponent_CacheCharClassAndCreateModel(UnkSpittailBall_ovb0130* self, UnkKraidCreatureArg* arg) {
    bool result = fn_71006df684(reinterpret_cast<UnkVulkranMagmaBallMovement*>(self), arg);
    ReflectedObject* obj = self->field_0x10;
    if (!obj || !fn_710009d50c(obj->refl_GetDynamicClass(), fn_71006c9848())) {
        self->field_0x5e0 = nullptr;
    } else {
        self->field_0x5e0 = obj;
        UnkSpittailBuiltId_ovb0130 built(
            reinterpret_cast<const CCharClassSpittailMagmaBallMovementComponent*>(obj)->sDamageID);
        self->field_0x300.ReleaseAndTake(built.id);
    }
    if (!self->model) {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkModel* model = nullptr;
        fn_71006cae2c(manager->field_0x218, g_unk_7172708918, &model, &base::global::CStrId::Empty());
        fn_7100219ae0(manager, Node_ovb0130(model), 0);
        self->model = model;
        if (model) {
            fn_71001436a0(model, 0);
            fn_710014364c(self->model, 0);
        }
    }
    return result;
}
