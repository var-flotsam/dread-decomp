// Unit 365 (navmesh::CNavMeshGenerator): on first use collects the weak handles of the targets of
// every listed actor whose definition's AI component splits the mesh's edges (each definition looked
// up once), then tells whether any of those targets' trackers reports either half of `query`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorDef.h"
#include "game/UnkActor_l28a764.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU315.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/navmesh/UnkNavResRef_b64a2.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTag_7100241b30;
template <class Tag>
struct UnkSlotArray;
void fn_7100241b30(UnkSlotArray<UnkTag_7100241b30>* self, u32 capacity);

struct UnkActorDef345;
struct UnkActorDefEntry345;

// A counted reference to a weak handle.
struct UnkWeakRef_l28a764 {
    WeakHandle* ptr;

    UnkWeakRef_l28a764(WeakHandle* p) : ptr(p) {
        if (p)
            ++p->ref_count;
    }
    UnkWeakRef_l28a764(const UnkWeakRef_l28a764& other) : ptr(nullptr) { AssignRef(&ptr, other.ptr); }
    ~UnkWeakRef_l28a764() {
        if (ptr && --ptr->ref_count == 0)
            ptr->vf_0x10();
    }

    UnkWeakTarget* Target() const { return ptr ? ptr->target : nullptr; }
};

// The AI component settings of an actor definition.
struct UnkAIComponentDef_l28a764 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x399];
    bool splits_navmesh_edges;
};

struct UnkQueryTarget_l28a764 {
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
    virtual bool vf_0x50(const void* key);
};

struct UnkTracker_l28a764 {
    u8 pad_0x0[0x30];
    UnkQueryTarget_l28a764* field_0x30;
};

struct UnkQuery_l28a764 {
    u64 field_0x0;
    u64 field_0x8;
};

// Whether the list below has been collected.
static bool g_unk_71726a47e8 = false;
__attribute__((visibility("hidden"))) extern base::global::CRntVector<UnkWeakRef_l28a764> g_unk_71726a4828;

// The id of the AI component in the game manager's id table (the callee reads the slot as a u64).
static inline const u64* AIComponentId() {
    return reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x6c0);
}

// The weak handle of `target`, created on first use.
inline WeakHandle* HandleOf_l28a764(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

inline bool Contains_l28a764(const base::global::CRntVector<UnkNavResRef_b64a2>& list, const UnkSpawnDefRef_b52& def) {
    for (u32 i = 0; i < list.count; ++i)
        if (list.data[i].ptr == def.ptr)
            return true;
    return false;
}

// The capacity a push grows a list to; it hangs when that leaves no room, as base::global::CRntVector does.
template <class T>
inline u32 PushCapacity_l28a764(const base::global::CRntVector<T>& list) {
    u32 n = list.count;
    u32 capacity = list.capacity;
    if (capacity <= n && list.step != 0)
        capacity = (n / list.step + 1) * list.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    return capacity;
}

inline void Add_l28a764(base::global::CRntVector<UnkNavResRef_b64a2>& list, UnkSpawnDefRef_b52& def) {
    fn_71002a790c(&list, PushCapacity_l28a764(list));
    new (&list.data[list.count])
        UnkNavResRef_b64a2(static_cast<UnkNavResRef_b64a2&&>(reinterpret_cast<UnkNavResRef_b64a2&>(def)));
    ++list.count;
}

inline void Add_l28a764(base::global::CRntVector<UnkWeakRef_l28a764>& list, const UnkWeakRef_l28a764& ref) {
    fn_7100241b30(reinterpret_cast<UnkSlotArray<UnkTag_7100241b30>*>(&list), PushCapacity_l28a764(list));
    new (&list.data[list.count]) UnkWeakRef_l28a764(ref);
    ++list.count;
}

bool fn_710028a764(UnkNoArg, const UnkQuery_l28a764* query) {
    if (!g_unk_71726a47e8) {
        g_unk_71726a47e8 = true;
        base::global::CRntVector<UnkNavResRef_b64a2> defs(0xf);
        for (UnkActorEntry_l28a764* entry : *fn_71011267fc()) {
            UnkActor_l28a764* actor = entry ? entry->actor : nullptr;
            if (actor && actor->Target()) {
                UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &actor->type, &g_empty_file_path_id);
                if (!Contains_l28a764(defs, def))
                    Add_l28a764(defs, def);
                if (def.ptr) {
                    auto* ai = reinterpret_cast<UnkAIComponentDef_l28a764*>(
                        fn_7100255368(reinterpret_cast<const UnkActorDef345*>(def.ptr), AIComponentId()));
                    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100408b2c()) && ai->splits_navmesh_edges) {
                        if (UnkWeakTarget* target = actor->Target())
                            Add_l28a764(g_unk_71726a4828, UnkWeakRef_l28a764(HandleOf_l28a764(target)));
                    }
                }
            }
            fn_71002191a4(g_unk_7101d47300, 1);
        }
        defs.Free();
        fn_71002191a4(g_unk_7101d47300, 1);
    }

    for (const UnkWeakRef_l28a764& ref : g_unk_71726a4828) {
        UnkWeakTarget* target = ref.Target();
        if (!target)
            continue;
        auto* tracker = reinterpret_cast<UnkTracker_l28a764*>(fn_710028aca8(target));
        if (!tracker || !tracker->field_0x30)
            continue;
        if (tracker->field_0x30->vf_0x50(&query->field_0x0) || tracker->field_0x30->vf_0x50(&query->field_0x8))
            return true;
    }
    return false;
}
