// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eee61c applies a setup to the
// sub-area a key names and, when it is the current one, refreshes its settings and picks the sub-area the camera
// is in. Names and layouts are placeholders.

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkTU2577.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;

struct UnkSubAreaRecord_0x188;
struct UnkSubareaSetupState;
struct UnkSubAreaMgr_lee2aa0;
struct UnkSubAreaEntry_lee2aa0;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;

bool fn_7100fad0bc(UnkSubAreaRecord_0x188* self, const CStrId* id, bool flag, bool other);
void fn_7100fad6b0(UnkSubareaSetupState* state, const CStrId& from, const CStrId& to);
void fn_7100faca84(void* self, char* source);
UnkSubAreaEntry_lee2aa0* fn_7100ee2aa0(UnkSubAreaMgr_lee2aa0* self, const CStrId* id);
UnkRecB_b189* fn_7100ee2d84(UnkObjMgrB_b189* manager, const CStrId* id);
void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);

struct UnkSubAreaEntry_leee61c {
    CStrId id;
    u8 pad_0x8[0x30];
    char field_0x38[0x18];
    CStrId setup;  // 0x50
    u8 pad_0x58[0xad];
    bool loaded;  // 0x105
    u8 pad_0x106[0x82];
};
static_assert(sizeof(UnkSubAreaEntry_leee61c) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkSubAreaEntry_leee61c, loaded) == 0x105, "layout");

struct UnkShape_leee61c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 Kind();
};

struct UnkPolygonShape_leee61c : UnkShape_leee61c {
    u8 pad_0x8[0xa0];
    u8 area[1];  // 0xa8
};
static_assert(__builtin_offsetof(UnkPolygonShape_leee61c, area) == 0xa8, "layout");

// What a node of the collision object list refers to: a named object.
struct UnkNamedObject_leee61c {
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
struct UnkAreaObject_leee61c : UnkNamedObject_leee61c {
    u8 pad_0x28[0x130];
    UnkShape_leee61c* shape;  // 0x158

    bool Contains(const base::math::CVector2D* point) const {
        UnkShape_leee61c* own = shape;
        auto* polygons = own->Kind() == 0x10 ? static_cast<UnkPolygonShape_leee61c*>(own) : nullptr;
        return fn_7100d65fb0(polygons->area, point);
    }
};
static_assert(__builtin_offsetof(UnkAreaObject_leee61c, shape) == 0x158, "layout");

struct UnkAreaNode_leee61c {
    u8 pad_0x0[0x10];
    UnkNamedObject_leee61c* object;  // 0x10
};

static inline UnkNamedObject_leee61c* ObjectOf(const UnkAreaNode_leee61c* node) {
    return node ? node->object : nullptr;
}

struct UnkAreaList_leee61c {
    u8 pad_0x0[0x8];
    UnkAreaNode_leee61c** nodes;  // 0x8
    u32 count;                    // 0x10

    UnkAreaNode_leee61c** begin() const { return nodes; }
    UnkAreaNode_leee61c** end() const { return nodes + count; }
};

struct UnkCameraHolder_leee61c {
    u8 pad_0x0[0xc38];
    UnkAreaNode_leee61c* follow;  // 0xc38
};

struct UnkSubAreaMgr_leee61c {
    using Iter = UnkIter<UnkSubAreaEntry_leee61c>;

    u8 pad_0x0[0x110];
    s32 state;  // 0x110
    u8 pad_0x114[0x2dc];
    UnkSubAreaEntry_leee61c* current;  // 0x3f0
    u8 pad_0x3f8[0x468];
    UnkSubAreaEntry_leee61c* entries;  // 0x860
    u32 count;                         // 0x868
    u8 pad_0x86c[0xc4];
    UnkAreaList_leee61c* areas;  // 0x930

    Iter Begin() const { return Iter{entries}; }
    Iter End() const { return Iter{entries + count}; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee61c, state) == 0x110, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee61c, entries) == 0x860, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee61c, areas) == 0x930, "layout");

static inline UnkSubAreaEntry_leee61c* FindSubArea(UnkSubAreaMgr_leee61c* self, const CStrId* id) {
    return reinterpret_cast<UnkSubAreaEntry_leee61c*>(
        fn_7100ee2d84(reinterpret_cast<UnkObjMgrB_b189*>(self), id));
}

struct UnkHasKey_leee61c {
    const CStrId* key;

    bool operator()(const UnkSubAreaEntry_leee61c& entry) const {
        u64 wanted = key->data->Key();
        return entry.id.data->Key() == wanted;
    }
};

// std::find_if with the predicate by reference.
template <class Iter, class Pred>
inline Iter FindIf_leee61c(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first) {
        if (pred(*first))
            break;
    }
    return first;
}

// The last sub-area object, other than `followed`, that holds the point and whose sub-area is not loaded.
static inline UnkAreaObject_leee61c* FindAreaObjectAt(UnkSubAreaMgr_leee61c* self, const base::math::CVector2D& point,
                                                      const UnkNamedObject_leee61c* followed) {
    UnkAreaObject_leee61c* best = nullptr;
    for (UnkAreaNode_leee61c* node : *self->areas) {
        UnkNamedObject_leee61c* named = ObjectOf(node);
        auto* object = static_cast<UnkAreaObject_leee61c*>(named);
        u32 flags = object->Flags();
        if (named != followed && (flags & 4) && object->Contains(&point)) {
            auto* area = reinterpret_cast<UnkSubAreaEntry_leee61c*>(
                fn_7100ee2aa0(reinterpret_cast<UnkSubAreaMgr_lee2aa0*>(self), &object->id));
            if (area && !area->loaded)
                best = object;
        }
    }
    return best;
}

void fn_7100eee61c(void* manager, CStrId* key, CStrId* setup, bool flag, bool other) {
    auto* self = static_cast<UnkSubAreaMgr_leee61c*>(manager);
    auto found = FindIf_leee61c(self->Begin(), self->End(), UnkHasKey_leee61c{key});
    if (found == self->End())
        return;
    UnkSubAreaEntry_leee61c* entry = found.p;

    CStrId previous = entry->setup;
    if (!fn_7100fad0bc(reinterpret_cast<UnkSubAreaRecord_0x188*>(entry), setup, flag, entry == self->current))
        return;

    if (entry == self->current) {
        SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(entry), true,
                                         self->state == 2, UnkMask(0x1c0));
        SubArea_ApplyCameraSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(self->current), self->state == 2);
        if (other) {
            CSubAreaManager_SetCurrentSubArea(reinterpret_cast<CSubAreaManager*>(self),
                                              reinterpret_cast<UnkSubArea*>(self->current), true, false);
        } else if (previous.data != &g_string_pool->empty) {
            fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->current), previous, *setup);
        }
    }
    if (!entry->loaded)
        fn_7100faca84(entry, entry->field_0x38);

    if (entry != self->current || !entry->loaded)
        return;
    auto* holder = static_cast<UnkCameraHolder_leee61c*>(fn_7100defcec(g_unk_7101d47310));
    if (!holder || !holder->follow || !holder->follow->object)
        return;
    UnkSubAreaEntry_leee61c* area = FindSubArea(self, &holder->follow->object->id);
    if (!area) {
        if (!g_unk_7101d47310->field_0x608)
            return;
        base::math::CVector2D point;
        fn_710007b430(&point, static_cast<const base::math::CVector3D*>(fn_71010e537c(holder)));
        UnkAreaObject_leee61c* object = FindAreaObjectAt(self, point, ObjectOf(holder->follow));
        if (!object)
            return;
        area = FindSubArea(self, &object->id);
        if (!area)
            return;
    }
    CSubAreaManager_SetCurrentSubArea(reinterpret_cast<CSubAreaManager*>(self), reinterpret_cast<UnkSubArea*>(area),
                                      false, false);
}
