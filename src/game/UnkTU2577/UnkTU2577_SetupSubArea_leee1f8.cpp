// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eee1f8 applies the setup an id
// names to a sub-area (the default one for the reserved id, else the one the id's key names) and, when it is the
// current one, refreshes its settings and picks the sub-area the camera is in. Names and layouts are placeholders.

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMask.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;

struct UnkSubareaSetupState;
struct UnkSubAreaMgr_lee2aa0;
struct UnkSubAreaEntry_lee2aa0;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;

void fn_7100fad6b0(UnkSubareaSetupState* state, const CStrId& from, const CStrId& to);
void fn_7100faca84(void* self, char* source);
UnkSubAreaEntry_lee2aa0* fn_7100ee2aa0(UnkSubAreaMgr_lee2aa0* self, const CStrId* id);
UnkRecB_b189* fn_7100ee2d84(UnkObjMgrB_b189* manager, const CStrId* id);
void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);
void CSubAreaManager_ChangeSubAreaResources(CSubAreaManager* self, UnkSubArea* prev, UnkSubArea* cur, UnkIdSet* set,
                                            bool flag);

struct UnkSubAreaEntry_leee1f8 {
    CStrId id;
    u8 pad_0x8[0x30];
    char field_0x38[0x18];
    CStrId setup;  // 0x50
    u8 pad_0x58[0xad];
    bool loaded;  // 0x105
    u8 pad_0x106[0x82];
};
static_assert(sizeof(UnkSubAreaEntry_leee1f8) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkSubAreaEntry_leee1f8, loaded) == 0x105, "layout");

struct UnkShape_leee1f8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 Kind();
};

struct UnkPolygonShape_leee1f8 : UnkShape_leee1f8 {
    u8 pad_0x8[0xa0];
    u8 area[1];  // 0xa8
};
static_assert(__builtin_offsetof(UnkPolygonShape_leee1f8, area) == 0xa8, "layout");

// What a node of the collision object list refers to: a named object.
struct UnkNamedObject_leee1f8 {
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
    virtual void vf_0x50();
    virtual u32 Flags();
    u8 pad_0x8[0x18];
    CStrId id;  // 0x20
};

// The collision object itself, with its shape.
struct UnkAreaObject_leee1f8 : UnkNamedObject_leee1f8 {
    u8 pad_0x28[0x130];
    UnkShape_leee1f8* shape;  // 0x158

    bool Contains(const base::math::CVector2D* point) const {
        UnkShape_leee1f8* own = shape;
        auto* polygons = own->Kind() == 0x10 ? static_cast<UnkPolygonShape_leee1f8*>(own) : nullptr;
        return fn_7100d65fb0(polygons->area, point);
    }
};
static_assert(__builtin_offsetof(UnkAreaObject_leee1f8, shape) == 0x158, "layout");

struct UnkAreaNode_leee1f8 {
    u8 pad_0x0[0x10];
    UnkNamedObject_leee1f8* object;  // 0x10
};

static inline UnkNamedObject_leee1f8* ObjectOf(const UnkAreaNode_leee1f8* node) {
    return node ? node->object : nullptr;
}

struct UnkAreaList_leee1f8 {
    u8 pad_0x0[0x8];
    UnkAreaNode_leee1f8** nodes;  // 0x8
    u32 count;                    // 0x10

    UnkAreaNode_leee1f8** begin() const { return nodes; }
    UnkAreaNode_leee1f8** end() const { return nodes + count; }
};

struct UnkCameraHolder_leee1f8 {
    u8 pad_0x0[0xc38];
    UnkAreaNode_leee1f8* follow;  // 0xc38
};

struct UnkSubAreaMgr_leee1f8 {
    using Iter = UnkIter<UnkSubAreaEntry_leee1f8>;

    u8 pad_0x0[0x110];
    s32 state;  // 0x110
    u8 pad_0x114[0x134];
    u8 field_0x248;
    u8 pad_0x249[0x1a7];
    UnkSubAreaEntry_leee1f8* current;  // 0x3f0
    u8 pad_0x3f8[0x460];
    UnkSubAreaEntry_leee1f8* defaultArea;  // 0x858
    UnkSubAreaEntry_leee1f8* entries;      // 0x860
    u32 count;                             // 0x868
    u8 pad_0x86c[0xc4];
    UnkAreaList_leee1f8* areas;  // 0x930

    Iter Begin() const { return Iter{entries}; }
    Iter End() const { return Iter{entries + count}; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, current) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, defaultArea) == 0x858, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, entries) == 0x860, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, areas) == 0x930, "layout");

static inline UnkSubAreaEntry_leee1f8* FindSubArea(UnkSubAreaMgr_leee1f8* self, const CStrId* id) {
    return reinterpret_cast<UnkSubAreaEntry_leee1f8*>(
        fn_7100ee2d84(reinterpret_cast<UnkObjMgrB_b189*>(self), id));
}

struct UnkHasKey_leee1f8 {
    const CStrId* key;

    bool operator()(const UnkSubAreaEntry_leee1f8& entry) const {
        u64 wanted = key->data->Key();
        return entry.id.data->Key() == wanted;
    }
};

// std::find_if with the predicate by reference.
template <class Iter, class Pred>
inline Iter FindIf_leee1f8(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first) {
        if (pred(*first))
            break;
    }
    return first;
}

// The last sub-area object, other than `followed`, that holds the point and whose sub-area is not loaded.
static inline UnkAreaObject_leee1f8* FindAreaObjectAt(UnkSubAreaMgr_leee1f8* self, const base::math::CVector2D& point,
                                                      const UnkNamedObject_leee1f8* followed) {
    UnkAreaObject_leee1f8* best = nullptr;
    for (UnkAreaNode_leee1f8* node : *self->areas) {
        UnkNamedObject_leee1f8* named = ObjectOf(node);
        auto* object = static_cast<UnkAreaObject_leee1f8*>(named);
        u32 flags = object->Flags();
        if (named != followed && (flags & 4) && object->Contains(&point)) {
            auto* area = reinterpret_cast<UnkSubAreaEntry_leee1f8*>(
                fn_7100ee2aa0(reinterpret_cast<UnkSubAreaMgr_lee2aa0*>(self), &object->id));
            if (area && !area->loaded)
                best = object;
        }
    }
    return best;
}

void fn_7100eee1f8(void* manager, CStrId* subArea, const CStrId* setup, bool a, bool b) {
    auto* self = static_cast<UnkSubAreaMgr_leee1f8*>(manager);
    auto* mgr = static_cast<CSubAreaManager*>(manager);
    if (*subArea == GameManagerIdTable().field_0x11a8) {
        CSubAreaManager_ChangeSubAreaResources(mgr, nullptr, reinterpret_cast<UnkSubArea*>(self->defaultArea),
                                               reinterpret_cast<UnkIdSet*>(&self->field_0x248), false);
        fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->defaultArea), self->defaultArea->setup, *setup);
        fn_7100fabd60(reinterpret_cast<UnkSubareaSetupState*>(self->defaultArea), setup, a, true);
        return;
    }

    auto found = FindIf_leee1f8(self->Begin(), self->End(), UnkHasKey_leee1f8{subArea});
    if (found == self->End())
        return;
    UnkSubAreaEntry_leee1f8* entry = found.p;

    CStrId previous = entry->setup;
    if (!fn_7100fabd60(reinterpret_cast<UnkSubareaSetupState*>(entry), setup, a, entry == self->current))
        return;

    if (entry == self->current) {
        SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(entry), true,
                                         self->state == 2, UnkMask(0x1c0));
        SubArea_ApplyCameraSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(self->current), self->state == 2);
        if (b) {
            CSubAreaManager_SetCurrentSubArea(mgr, reinterpret_cast<UnkSubArea*>(self->current), true, false);
        } else if (previous.data != &g_string_pool->empty) {
            fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->current), previous, *setup);
        }
    }
    if (!entry->loaded)
        fn_7100faca84(entry, entry->field_0x38);

    if (entry != self->current || !entry->loaded)
        return;
    auto* holder = static_cast<UnkCameraHolder_leee1f8*>(fn_7100defcec(g_unk_7101d47310));
    if (!holder || !holder->follow || !holder->follow->object)
        return;
    UnkSubAreaEntry_leee1f8* area = FindSubArea(self, &holder->follow->object->id);
    if (!area) {
        if (!g_unk_7101d47310->field_0x608)
            return;
        base::math::CVector2D point;
        fn_710007b430(&point, static_cast<const base::math::CVector3D*>(fn_71010e537c(holder)));
        UnkAreaObject_leee1f8* object = FindAreaObjectAt(self, point, ObjectOf(holder->follow));
        if (!object)
            return;
        area = FindSubArea(self, &object->id);
        if (!area)
            return;
    }
    CSubAreaManager_SetCurrentSubArea(mgr, reinterpret_cast<UnkSubArea*>(area), false, false);
}
