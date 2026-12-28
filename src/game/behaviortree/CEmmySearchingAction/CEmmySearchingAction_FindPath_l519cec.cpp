// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): finds the search path from the
// EMMI to the player, when the player can be reached.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU365.h"
#include "game/UnkTU811.h"
#include "types.h"

struct UnkActor;
struct UnkNavAI_b0194;
struct UnkSearch_b0068;
struct UnkPathOwner_b56a3;
struct UnkPathList_b56a3;

// What the search starts and ends on.
struct UnkSearchRequest_l519cec {
    void* field_0x0;
    bool wide;          // 0x8
    u32 kind;           // 0xc
    void* from;         // 0x10
    void* to;           // 0x18
    void* field_0x20;

    UnkSearchRequest_l519cec(void* from, void* to, bool wide) : field_0x0(nullptr), wide(wide), kind(1), from(from), to(to), field_0x20(nullptr) {}
};

void* fn_7100555e14(UnkNavAI_b0194* self, UnkActor* actor, u32 flag, u32 flags, bool a, u32 b);
struct UnkPathSearch_l51c710;
struct UnkPathRequest_l51c710;
void fn_710051c710(UnkPathSearch_l51c710* self, const UnkPathRequest_l51c710* request);
bool fn_710051c9b0(UnkSearch_b0068* self);
void fn_710051cb3c(UnkPathOwner_b56a3* self, UnkPathList_b56a3* list);

struct UnkZone_l519cec {
    struct Entry {
        u8 pad_0x0[0x48];
    };
    void** vtable;
    u8 pad_0x8[0xa0];
    Entry* entries;  // 0xa8
    u32 count;       // 0xb0

    u32 vf_0x18() {
        return reinterpret_cast<u32 (*)(UnkZone_l519cec*)>(vtable[3])(this);
    }
};
static_assert(__builtin_offsetof(UnkZone_l519cec, count) == 0xb0, "layout");

struct UnkTrackerView_l519cec {
    u8 pad_0x0[0x30];
    UnkZone_l519cec* zone;  // 0x30
};

struct UnkTargetView_l519cec {
    u8 pad_0x0[0x10];
    void* link;  // 0x10
};

struct UnkPartOwner_l519cec {
    u8 pad_0x0[0x5a8];
    u8 part[8];  // 0x5a8
};

struct UnkNavLink_l519cec {
    u8 pad_0x0[0x10];
    UnkPartOwner_l519cec* owner;  // 0x10
};

struct UnkSearchState_l519cec {
    u8 pad_0x0[0x15f0];
    s32 state;  // 0x15f0
};

struct UnkSearchHolder_l519cec {
    u8 pad_0x0[0x58];
    UnkSearchState_l519cec search;  // 0x58
};

struct UnkNav_l519cec {
    UnkNavLink_l519cec* link;  // 0x0
    u8 pad_0x8[0x160];
    UnkSearchHolder_l519cec* holder;  // 0x168
};

struct UnkFilter_l519cec {
    u8 pad_0x0[0x208];
    u32 field_0x208;
};

struct UnkEmmyAI_l519cec {
    void** vtable;
    u8 pad_0x8[0x1608];
    UnkFilter_l519cec* filter;  // 0x1610
    u8 pad_0x1618[0x29558 - 0x1618];
    UnkNav_l519cec nav;  // 0x29558

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l519cec*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l519cec, nav.holder) == 0x296c0, "layout");

struct UnkTransform_l519cec {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38

    base::math::CVector3D Position() const {
        return {transform[0][3], transform[1][3], transform[2][3]};
    }
};

struct UnkEmmyActor_l519cec : UnkTransform_l519cec {
    u8 pad_0x68[0x1d8];
    UnkEmmyAI_l519cec* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkEmmyActor_l519cec, ai) == 0x240, "layout");

struct UnkPathNode_l519cec {
    u8 pad_0x0[0x20];
    UnkPathNode_l519cec* next;  // 0x20
};

struct UnkPathList_l519cec {
    u32 count;                    // 0x0
    UnkPathNode_l519cec* head;    // 0x8
    UnkPathNode_l519cec* tail;    // 0x10
    base::IAllocator* allocator;  // 0x18

    void Clear() {
        for (UnkPathNode_l519cec* node = head; node;) {
            UnkPathNode_l519cec* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkPath_l519cec {
    u8 pad_0x0[0x10];
    UnkPathList_l519cec list;  // 0x10
};

struct UnkEmmySearch_l519cec {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l519cec* actor;  // 0x18
    u8 pad_0x20[0x12af8 - 0x20];
    UnkPath_l519cec path;  // 0x12af8
};
static_assert(__builtin_offsetof(UnkEmmySearch_l519cec, path.list.allocator) == 0x12b20, "layout");

static inline UnkZone_l519cec* CurrentZone(const UnkNav_l519cec& nav) {
    if (!nav.link || !nav.link->owner)
        return nullptr;
    UnkBreakableTarget** target =
        fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(nav.link->owner->part));
    UnkTargetView_l519cec* view = reinterpret_cast<UnkTargetView_l519cec*>(*target);
    if (!view || !view->link)
        return nullptr;
    UnkTrackerView_l519cec* tracker = reinterpret_cast<UnkTrackerView_l519cec*>(fn_710028aca8(view->link));
    if (!tracker)
        return nullptr;
    return tracker->zone;
}

static inline bool Contains(UnkZone_l519cec* zone, const UnkTransform_l519cec* object, base::math::CVector2D& point) {
    if (zone->count == 0)
        return false;
    for (UnkZone_l519cec::Entry* entry = zone->entries; entry != zone->entries + zone->count; ++entry) {
        base::math::CVector3D position = object->Position();
        fn_710007b430(&point, &position);
        if (fn_7100116de0(reinterpret_cast<UnkEntry*>(entry), &point, 0, 1, 1.0f))
            return true;
    }
    return false;
}

static inline UnkNavMeshManager* NavMesh() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100519cec(UnkEmmySearch_l519cec* self, bool flag) {
    UnkEmmyAI_l519cec* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return false;

    UnkFilter_l519cec* filter = ai->filter;
    UnkTransform_l519cec* player = reinterpret_cast<UnkTransform_l519cec*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return false;

    base::math::CVector2D point;
    if (UnkZone_l519cec* zone = CurrentZone(ai->nav)) {
        if (zone->vf_0x18() != 0x10)
            return false;
        if (!Contains(zone, player, point))
            return false;
    }

    u32 include = fn_7100413fd8(reinterpret_cast<UnkSource_7100286798*>(filter)) & ~0x1eu;
    u32 exclude = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(filter));
    u32 extra = filter->field_0x208;
    UnkNavMeshManager* manager = NavMesh();
    base::math::CVector3D from = self->actor->Position();
    base::math::CVector3D to = player->Position();
    if (!fn_7100ec14e4(manager, &from, &to, include, extra))
        return false;

    u32 flags = exclude & ~0x1eu;
    bool wide = flag && fn_71005472bc(reinterpret_cast<UnkEmmyAI_b0068*>(ai));
    void* target = fn_7100555e14(reinterpret_cast<UnkNavAI_b0194*>(ai), reinterpret_cast<UnkActor*>(player), wide,
                                 flags, true, 0xa);
    void* start = fn_7100555e14(reinterpret_cast<UnkNavAI_b0194*>(ai), reinterpret_cast<UnkActor*>(self->actor),
                                wide, flags, true, 0xa);
    if (!target || !start)
        return false;

    UnkSearchRequest_l519cec request(start, target, wide);
    if (UnkSearchHolder_l519cec* holder = ai->nav.holder) {
        UnkSearch_b0068* search = reinterpret_cast<UnkSearch_b0068*>(&holder->search);
        fn_710051c710(reinterpret_cast<UnkPathSearch_l51c710*>(search),
                      reinterpret_cast<const UnkPathRequest_l51c710*>(&request));
        while (fn_710051c9b0(search)) {
        }
        if (holder->search.state == 3)
            fn_710051cb3c(reinterpret_cast<UnkPathOwner_b56a3*>(search),
                          reinterpret_cast<UnkPathList_b56a3*>(&self->path));
        else
            self->path.list.Clear();
    }
    return self->path.list.count != 0;
}
