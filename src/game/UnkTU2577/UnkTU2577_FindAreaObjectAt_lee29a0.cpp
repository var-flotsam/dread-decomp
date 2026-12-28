// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100ee29a0 finds the last
// object of the manager's list at +0x930, other than `skipped`, whose flags have a bit of `mask`, whose
// polygons contain `point` and whose id names a sub-area that is not loaded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2577.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;

struct UnkShape_lee29a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 Kind();
};

// A shape of kind 0x10: an area made of polygons.
struct UnkPolygonShape_lee29a0 : UnkShape_lee29a0 {
    u8 pad_0x8[0xa0];
    u8 area[1];  // 0xa8
};

struct UnkNamedObject_lee29a0 {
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
struct UnkAreaObject_lee29a0 : UnkNamedObject_lee29a0 {
    u8 pad_0x28[0x130];
    UnkShape_lee29a0* shape;  // 0x158

    bool Contains(const base::math::CVector2D* point) const {
        UnkShape_lee29a0* own = shape;
        auto* polygons = own->Kind() == 0x10 ? static_cast<UnkPolygonShape_lee29a0*>(own) : nullptr;
        return fn_7100d65fb0(polygons->area, point);
    }
};
static_assert(__builtin_offsetof(UnkAreaObject_lee29a0, shape) == 0x158, "layout");

struct UnkAreaNode_lee29a0 {
    u8 pad_0x0[0x10];
    UnkNamedObject_lee29a0* object;  // 0x10
};

static inline UnkNamedObject_lee29a0* ObjectOf(const UnkAreaNode_lee29a0* node) {
    return node ? node->object : nullptr;
}

struct UnkAreaList_lee29a0 {
    u8 pad_0x0[0x8];
    UnkAreaNode_lee29a0** nodes;  // 0x8
    u32 count;                    // 0x10

    UnkAreaNode_lee29a0** begin() const { return nodes; }
    UnkAreaNode_lee29a0** end() const { return nodes + count; }
};

struct UnkSubAreaMgr_lee29a0 {
    u8 pad_0x0[0x930];
    UnkAreaList_lee29a0* areas;  // 0x930
};

struct UnkSubArea_lee29a0 {
    u8 pad_0x0[0x105];
    bool loaded;  // 0x105
};

UnkAreaObject_lee29a0* fn_7100ee29a0(UnkSubAreaMgr_lee29a0* self, const base::math::CVector2D* point, u32 mask,
                                     const UnkNamedObject_lee29a0* skipped) {
    UnkAreaObject_lee29a0* best = nullptr;
    for (UnkAreaNode_lee29a0* node : *self->areas) {
        UnkNamedObject_lee29a0* named = ObjectOf(node);
        auto* object = static_cast<UnkAreaObject_lee29a0*>(named);
        u32 flags = object->Flags();
        if (named != skipped && (flags & mask) && object->Contains(point)) {
            auto* area = reinterpret_cast<UnkSubArea_lee29a0*>(
                fn_7100ee2aa0(reinterpret_cast<UnkSubAreaMgr_lee2aa0*>(self), &object->id));
            if (area && !area->loaded)
                best = object;
        }
    }
    return best;
}
