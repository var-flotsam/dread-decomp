// CCharClassWaterPoolComponent unit: rebuilds the pool's collider as a box around the water polygon,
// after lowering its top edge by the current fill level. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU83.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

struct UnkManager_7100863a8c;
struct UnkCollisionObject;
struct UnkStruct_71007e44b8;
struct UnkObj_71007e44b8;
struct UnkTriggerCollider_b0058;
struct UnkEntry;
struct UnkPart0;
struct UnkPolygon2D;
struct UnkCollisionShape;
struct UnkBox2D;
struct UnkTracker;
template <class T>
struct UnkFrameVector;

UnkStruct_0x48* fn_7100124344(UnkPool_0x48* pool, u32 handle);

// The polygon's vertex array (a CRntVector of 3D points).
struct UnkWaterVertices {
    base::math::CVector3D* data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;  // 0x20

    UnkWaterVertices(const UnkWaterVertices& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
    }
};

// A 2D polygon with a lazily updated bounding box (a 0x48-byte pool slot).
struct UnkWaterPolygon {
    UnkWaterVertices vertices;
    u32 field_0x28;
    bool closed;     // 0x2c
    bool box_dirty;  // 0x2d
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u32 field_0x40;

    UnkWaterPolygon(const UnkWaterPolygon& other)
        : vertices(other.vertices), field_0x28(other.field_0x28), closed(other.closed), box_dirty(true),
          min_x(3.4028235e38f), min_y(3.4028235e38f), max_x(-3.4028235e38f), max_y(-3.4028235e38f),
          field_0x40(other.field_0x40) {}
    ~UnkWaterPolygon() {
        if (vertices.data) {
            vertices.count = 0;
            vertices.allocator->Free(vertices.data);
            vertices.capacity = 0;
        }
    }

    void UpdateBox() {
        if (box_dirty)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(this));
    }
    u32 NumEdges() const { return vertices.count - ((vertices.count != 0) & !closed); }
    base::math::CVector2D GetSize() {
        UpdateBox();
        return {max_x - min_x, max_y - min_y};
    }
    base::math::CVector2D GetCenter() {
        UpdateBox();
        return {(min_x + max_x) * 0.5f, (min_y + max_y) * 0.5f};
    }
};
static_assert(sizeof(UnkWaterPolygon) == 0x48, "UnkWaterPolygon layout");

// The logic shape the actor carries: its type, and its pool of polygons at +0xa8.
struct UnkWaterLogicShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 polygons;  // 0xa8
};

struct UnkWaterTracker {
    u8 pad_0x0[0x30];
    UnkWaterLogicShape* shape;  // 0x30
};

struct UnkWaterPoolActor {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
};

struct UnkWaterPoolCollider {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(bool on);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(u32 value);
};

struct UnkWaterPoolCmp {
    u8 pad_0x0[0x30];
    UnkWaterPoolActor* owner;  // 0x30
    u8 pad_0x38[0xd00 - 0x38];
    base::global::CRntVector<f32> levels;  // 0xd00
    u8 pad_0xd28[8];
    bool enabled;                         // 0xd30
    UnkWaterPoolCollider* collider;        // 0xd38
    UnkCollisionShape* shape;              // 0xd40
};

struct UnkWaterBox2D {
    base::math::CVector2D min;
    base::math::CVector2D max;
};

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

static inline UnkWaterPoolCollider* CreateCollider(UnkManager_7100863a8c* manager, void* owner,
                                                   base::global::CStrId name) {
    return reinterpret_cast<UnkWaterPoolCollider*>(
        fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), owner, &name, 0));
}

void fn_710090a194(UnkWaterPoolCmp* self) {
    if (!self->enabled)
        return;
    if (self->collider) {
        fn_7100d46c60(Manager(), reinterpret_cast<UnkCollisionObject*>(self->collider));
        self->collider = nullptr;
    }

    UnkWaterTracker* tracker = reinterpret_cast<UnkWaterTracker*>(fn_710028aca8(self->owner));
    UnkWaterLogicShape* logic = tracker->shape;
    if (logic->GetType() != 0x10)
        logic = nullptr;
    UnkWaterPolygon polygon(
        *reinterpret_cast<UnkWaterPolygon*>(fn_7100124344(&logic->polygons, 0)));

    // Find the top edge: the last vertices above the centre, on the right and on the left.
    f32 height = polygon.GetSize().y;
    f32 top = 0.0f;
    u32 right = 0;
    u32 left = 0;
    for (u64 i = 0; i < polygon.NumEdges(); i++) {
        f32 x = polygon.vertices.data[i].x;
        f32 y = polygon.vertices.data[i].y;
        if (y > polygon.GetCenter().y) {
            if (x > polygon.GetCenter().x)
                right = i;
            else
                left = i;
            top = y;
        }
    }

    f32 level = 1.0f;
    if (self->levels.count > 1)
        level = *fn_71000d4a50(reinterpret_cast<UnkFrameVector<f32>*>(&self->levels), 1);
    f32 surface = top - height * fabsf(1.0f - level);
    polygon.vertices.data[right].y = surface;
    polygon.vertices.data[left].y = surface;
    polygon.box_dirty = true;

    base::math::CVector2D size = polygon.GetSize();
    base::math::CVector2D center = polygon.GetCenter();
    UnkManager_7100863a8c* manager = Manager();
    {
        base::global::CStrId name(self->owner->name);
        self->collider = reinterpret_cast<UnkWaterPoolCollider*>(
            fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), self, &name, 0));
    }
    self->collider->vf_0x60(0);
    self->collider->vf_0x30(true);

    f32 half_w = size.x * 0.5f;
    f32 half_h = size.y * 0.5f;
    base::math::CVector3D lo = {center.x - half_w, center.y - half_h, 0.0f};
    base::math::CVector3D hi = {half_w + center.x, half_h + center.y, 0.0f};
    UnkCollisionShape* shape = static_cast<UnkCollisionShape*>(AllocateObject(0xc0, 5));
    UnkWaterBox2D box;
    fn_710007b430(&box.min, &lo);
    fn_710007b430(&box.max, &hi);
    fn_7100d5e1f8(shape, reinterpret_cast<UnkBox2D*>(&box));
    self->shape = shape;
    fn_7100d36e24(reinterpret_cast<UnkTriggerCollider_b0058*>(self->collider), shape);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(self->collider), true);
}
