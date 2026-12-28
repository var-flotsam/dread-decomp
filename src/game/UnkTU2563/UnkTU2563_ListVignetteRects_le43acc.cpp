// CMinimapData's unit (2563): rebuilds the map from each breakable vignette's owner id to the ids of the
// doors and the other keyed rectangles whose centres lie inside the vignette's shape.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChangeStageNavMeshItemComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::UnkIterValue;
using base::UnkStrIdVec;
using base::global::CRntSmallDictionary;
using base::global::CStrId;
using base::math::CVector2D;
using base::reflection::ReflectedObject;

// A 0x60-byte record with its 2D bounds at 8, destroyed out of line.
struct UnkRect60_le43acc {
    u64 field_0x0;
    CVector2D min;
    CVector2D max;
    u8 unk_0x18[0x48];

    ~UnkRect60_le43acc() { fn_7100e4a1d0(reinterpret_cast<UnkRecord60*>(this)); }
};
static_assert(sizeof(UnkRect60_le43acc) == 0x60, "UnkRect60_le43acc layout");

// A 0x28-byte record with its 2D bounds at 8 and a string id at 0x18.
struct UnkRect28_le43acc {
    u64 field_0x0;
    CVector2D min;
    CVector2D max;
    CStrId field_0x18;
    u64 field_0x20;
};
static_assert(sizeof(UnkRect28_le43acc) == 0x28, "UnkRect28_le43acc layout");

struct UnkShape_le43acc {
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
    virtual bool Contains(const CVector2D* point);  // 0x50
};

struct UnkOwner_le43acc {
    u8 unk_0x0[0x30];
    CStrId id;
};

struct UnkVignette_le43acc : ReflectedObject {
    u8 unk_0x8[0x10];
    UnkOwner_le43acc* owner;  // 0x18
    u8 unk_0x20[0x10];
    UnkShape_le43acc* shape;  // 0x30
};

using UnkIdLists_le43acc = CRntSmallDictionary<CStrId, UnkStrIdVec>;

struct UnkMinimapRects_le43acc {
    u8 pad_0x0[0x6140];
    CRntSmallDictionary<CStrId, UnkRect60_le43acc> field_0x6140;
    CRntSmallDictionary<CStrId, UnkRect28_le43acc> field_0x6168;
    CRntSmallDictionary<CStrId, UnkRect28_le43acc> field_0x6190;
    CRntSmallDictionary<CStrId, UnkRect28_le43acc> field_0x61b8;
    CRntSmallDictionary<CStrId, UnkRect28_le43acc> field_0x61e0;
    CRntSmallDictionary<CStrId, UnkRect28_le43acc> field_0x6208;
    u8 pad_0x6230[0xf0];
    UnkIdLists_le43acc field_0x6320;
};
static_assert(__builtin_offsetof(UnkMinimapRects_le43acc, field_0x6208) == 0x6208, "layout");
static_assert(__builtin_offsetof(UnkMinimapRects_le43acc, field_0x6320) == 0x6320, "layout");

// Adds an empty id list under `key` and returns it.
inline UnkStrIdVec& AddIdList_le43acc(UnkIdLists_le43acc& lists, const CStrId& key) {
    base::IAllocator* allocator = GetDefaultAllocator();
    if (lists.count == lists.capacity)
        fn_71009ba838(&lists, lists.count + lists.step);
    new (&lists.keys[lists.count]) CStrId(key);
    UnkStrIdVec& ids = lists.values[lists.count];
    ids.data = nullptr;
    ids.count = 0;
    ids.capacity = 0;
    ids.step = 10;
    ids.field_0x14 = true;
    ids.flags = 0xf;
    ids.allocator = allocator;
    u32 n = ++lists.count;
    return n ? (&lists.values[n])[-1] : lists.values[0];
}

// Appends a copy of `id`, growing by the step (it hangs when it cannot grow, as every such append does).
static inline void Append_le43acc(UnkStrIdVec& ids, const CStrId& id) {
    u32 n = ids.count;
    u32 capacity = ids.capacity;
    if (capacity <= n && ids.step != 0)
        capacity = (n / ids.step + 1) * ids.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    ids.Reserve(capacity);
    new (&ids.data[ids.count]) CStrId(id);
    ++ids.count;
}

static inline CVector2D Add_le43acc(const CVector2D& a, const CVector2D& b) { return {a.x + b.x, a.y + b.y}; }
static inline CVector2D Scale_le43acc(const CVector2D& a, f32 s) { return {a.x * s, a.y * s}; }

// Whether the centre of a record's bounds lies inside `shape`.
template <class Rect>
inline bool CentreInside_le43acc(UnkShape_le43acc* shape, const Rect& rect) {
    CVector2D centre = Scale_le43acc(Add_le43acc(rect.min, rect.max), 0.5f);
    return shape->Contains(&centre);
}

// What an iterator stands at, as the map's own code reads it: a key and a record, held or referred to.
template <class Rect>
struct UnkRectAt_le43acc {
    struct Held {
        CStrId key;
        Rect rect;
    };
    struct Referred {
        const CStrId* key;
        const Rect* rect;
    };
    union {
        Held held;
        Referred referred;
    };
    s32 state;  // 2: referred

    const Rect& Record() const { return state == 2 ? *referred.rect : held.rect; }
};

// A position in one of the tables: the record it stands at, by reference.
template <class Rect>
struct UnkRectIter_le43acc {
    UnkIterValue<Rect, CStrId> current;

    UnkRectIter_le43acc(const CStrId* key, Rect* rect) { current.SetRef(key, rect); }

    UnkRectIter_le43acc& operator++() {
        ++current.ref.index;
        ++current.ref.element;
        return *this;
    }
    const UnkRectAt_le43acc<Rect>& At() const {
        return reinterpret_cast<const UnkRectAt_le43acc<Rect>&>(current);
    }
    bool operator!=(const UnkRectIter_le43acc& other) const { return current.ref.index != other.current.ref.index; }
};

template <class Rect>
inline UnkRectIter_le43acc<Rect> Begin_le43acc(CRntSmallDictionary<CStrId, Rect>& rects) {
    return UnkRectIter_le43acc<Rect>(rects.keys, rects.values);
}
template <class Rect>
inline UnkRectIter_le43acc<Rect> End_le43acc(CRntSmallDictionary<CStrId, Rect>& rects) {
    return UnkRectIter_le43acc<Rect>(rects.keys + rects.count, rects.values + rects.count);
}

void fn_7100e43acc(UnkMinimapRects_le43acc* self) {
    fn_71009ba68c(reinterpret_cast<UnkNavMeshItemMember*>(&self->field_0x6320));
    UnkCentralUnitList* list = fn_7100914230();
    for (UnkCentralUnitEntry **h = list->data, **end = list->data + list->count; h != end; ++h) {
        UnkCentralUnitEntry* handle = *h;
        if (!handle)
            continue;
        ReflectedObject* target = handle->object;
        if (!target || !fn_710009d50c(target->refl_GetDynamicClass(), fn_710076238c()))
            continue;
        UnkVignette_le43acc* vignette = static_cast<UnkVignette_le43acc*>(target);
        UnkStrIdVec& ids = AddIdList_le43acc(self->field_0x6320, vignette->owner->id);
        UnkShape_le43acc* shape = vignette->shape;
        // The key of every record whose centre lies inside the shape: the doors, then the other tables.
        for (UnkRectIter_le43acc<UnkRect60_le43acc> it = Begin_le43acc(self->field_0x6140);
             it != End_le43acc(self->field_0x6140); ++it)
            if (CentreInside_le43acc(shape, it.At().Record()))
                Append_le43acc(ids, it.current.Index());
        for (UnkRectIter_le43acc<UnkRect28_le43acc> it = Begin_le43acc(self->field_0x6168);
             it != End_le43acc(self->field_0x6168); ++it)
            if (CentreInside_le43acc(shape, it.At().Record()))
                Append_le43acc(ids, it.current.Index());
        for (UnkRectIter_le43acc<UnkRect28_le43acc> it = Begin_le43acc(self->field_0x6190);
             it != End_le43acc(self->field_0x6190); ++it)
            if (CentreInside_le43acc(shape, it.At().Record()))
                Append_le43acc(ids, it.current.Index());
        for (UnkRectIter_le43acc<UnkRect28_le43acc> it = Begin_le43acc(self->field_0x61b8);
             it != End_le43acc(self->field_0x61b8); ++it)
            if (CentreInside_le43acc(shape, it.At().Record()))
                Append_le43acc(ids, it.current.Index());
        for (UnkRectIter_le43acc<UnkRect28_le43acc> it = Begin_le43acc(self->field_0x61e0);
             it != End_le43acc(self->field_0x61e0); ++it)
            if (CentreInside_le43acc(shape, it.At().Record()))
                Append_le43acc(ids, it.current.Index());
        for (UnkRectIter_le43acc<UnkRect28_le43acc> it = Begin_le43acc(self->field_0x6208);
             it != End_le43acc(self->field_0x6208); ++it)
            if (CentreInside_le43acc(shape, it.At().Record()))
                Append_le43acc(ids, it.current.Index());
    }
}
