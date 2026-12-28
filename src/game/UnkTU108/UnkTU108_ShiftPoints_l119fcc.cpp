// Unit 108: moves every point of a polygon by an offset, passing each through a mapping function when
// a filter is given, then marks the polygon dirty. The mapping function is a std::function whose layout is
// written out here, so its callable's vtable is named by address.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygon2D_A1b71;

struct UnkPoint_l119fcc {
    f32 x, y, z;
};

struct UnkPoints_l119fcc {
    UnkPoint_l119fcc* data;
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];
    f32 field_0x28;
    u8 pad_0x2c;
    bool dirty;  // 0x2d
};

// The vtable of the callable that maps a point through the filter it refers to.
extern char g_unk_7101a1bdc0[] __attribute__((visibility("hidden")));

// A wrapped callable's interface, in libc++'s order.
struct UnkCallable_l119fcc {
    virtual ~UnkCallable_l119fcc();
    virtual UnkCallable_l119fcc* Clone() const;
    virtual void CloneInto(UnkCallable_l119fcc* to) const;
    virtual void Destroy();
    virtual void DestroyDeallocate();
    virtual base::math::Vector3 Call(const base::math::Vector3& point);
};

// The callable made from a filter.
struct UnkFilterCallable_l119fcc {
    char* vtable;
    const std::function<bool(const CVector2D&)>* filter;
};

// The mapping function: a buffer for a small callable, and the callable in use or null.
struct UnkMap_l119fcc {
    alignas(16) u8 buffer[0x20];
    UnkCallable_l119fcc* callable;  // 0x20

    UnkMap_l119fcc() : callable(nullptr) {}
    explicit UnkMap_l119fcc(const std::function<bool(const CVector2D&)>& filter) : callable(nullptr) {
        new (buffer) UnkFilterCallable_l119fcc{g_unk_7101a1bdc0, &filter};
        callable = InPlace();
    }
    UnkMap_l119fcc(const UnkMap_l119fcc&) = delete;
    ~UnkMap_l119fcc() {
        if (static_cast<void*>(callable) == &buffer)
            callable->Destroy();
        else if (callable)
            callable->DestroyDeallocate();
    }

    UnkCallable_l119fcc* InPlace() { return reinterpret_cast<UnkCallable_l119fcc*>(buffer); }
};

inline void ShiftPoints(UnkPoints_l119fcc* self, UnkVec2Result offset,
                        UnkMap_l119fcc map) {
    for (UnkPoint_l119fcc* p = self->data; p < self->data + self->count; ++p) {
        base::math::Vector3 v(p->x + offset.x, p->y + offset.y, 0.0f);
        if (map.callable)
            v = map.callable->Call(v);
        fn_710007b444(p, reinterpret_cast<const UnkVec3*>(&v));
    }
    self->dirty = true;
    self->field_0x28 = self->field_0x28 + 0.0f;
}

void fn_7100119fcc(UnkPolygon2D_A1b71* polygon, const CVector2D* point,
                   const std::function<bool(const CVector2D&)>& filter) {
    UnkPoints_l119fcc* self = reinterpret_cast<UnkPoints_l119fcc*>(polygon);
    const UnkVec2Result& offset = reinterpret_cast<const UnkVec2Result&>(*point);
    if (filter)
        ShiftPoints(self, offset, UnkMap_l119fcc(filter));
    else
        ShiftPoints(self, offset, UnkMap_l119fcc());
}
