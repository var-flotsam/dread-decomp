// CCharClassWaterPoolComponent unit: rebuilds the pool's collider as a box around the water polygon,
// after lowering its top edge by the current fill level.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/spatial/CPolygonCollection2D.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkBox2D.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkEntry.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU83.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

struct UnkTriggerCollider_b0058;

// The trigger's collider: configured through its vtable.
struct Unk2_7100a48de8 {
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

// The polygon's vertex array (a CRntVector of 3D points).
struct UnkVertices_710090a194 {
    base::math::CVector3D* data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;  // 0x20

    UnkVertices_710090a194(const UnkVertices_710090a194& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
    }
    ~UnkVertices_710090a194() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// A 2D polygon with a lazily updated bounding box (a 0x48-byte pool slot).
struct UnkPolygon_710090a194 {
    UnkVertices_710090a194 vertices;
    u32 field_0x28;
    u8 closed;       // 0x2c
    bool box_dirty;  // 0x2d
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u32 field_0x40;

    UnkPolygon_710090a194(const UnkPolygon_710090a194& other)
        : vertices(other.vertices), field_0x28(other.field_0x28), closed(other.closed), box_dirty(true),
          min_x(3.4028235e38f), min_y(3.4028235e38f), max_x(-3.4028235e38f), max_y(-3.4028235e38f),
          field_0x40(other.field_0x40) {}

    void UpdateBox() {
        if (box_dirty)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(this));
    }
    u32 NumEdges() const {
        const u32 n = vertices.count;
        const bool open = closed == 0;
        return n - ((n != 0) & open);
    }
    base::math::CVector2D GetSize() {
        UpdateBox();
        return {max_x - min_x, max_y - min_y};
    }
    base::math::CVector2D GetCenter() {
        UpdateBox();
        return {(min_x + max_x) * 0.5f, (min_y + max_y) * 0.5f};
    }
};
static_assert(sizeof(UnkPolygon_710090a194) == 0x48, "UnkPolygon_710090a194 layout");

// The logic shape the actor carries: its type, and its pool of polygons at +0xa8.
struct UnkLogicShape_710090a194 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 polygons;  // 0xa8
};

struct UnkTracker_710090a194 {
    u8 pad_0x0[0x30];
    UnkLogicShape_710090a194* shape;  // 0x30
};

struct UnkActor_710090a194 {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
};

struct UnkWaterPool_710090a194 {
    u8 pad_0x0[0x30];
    UnkActor_710090a194* owner;  // 0x30
    u8 pad_0x38[0xd00 - 0x38];
    base::global::CRntVector<f32> levels;  // 0xd00
    u8 pad_0xd28[8];
    bool enabled;                 // 0xd30
    Unk2_7100a48de8* collider;    // 0xd38
    UnkCollisionShape* shape;     // 0xd40
};

static inline UnkManager_7100863a8c* Manager_710090a194() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// Has the manager create a collider for `owner` under `name`.
static inline Unk2_7100a48de8* CreateCollider_710090a194(UnkManager_7100863a8c* manager, void* owner,
                                                         base::global::CStrId name) {
    return reinterpret_cast<Unk2_7100a48de8*>(
        fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), owner, &name, 0));
}

struct Unk1_7100a48de8 {
    base::math::CVector3D field_0x0;  // 0x0
    base::math::CVector3D field_0xc;  // 0xc
};

void fn_710090a194(UnkWaterPool1396* pool) {
    auto* self = reinterpret_cast<UnkWaterPool_710090a194*>(pool);
    if (!self->enabled)
        return;
    if (self->collider) {
        fn_7100d46c60(Manager_710090a194(), reinterpret_cast<UnkCollisionObject*>(self->collider));
        self->collider = nullptr;
    }

    UnkTracker_710090a194* tracker = reinterpret_cast<UnkTracker_710090a194*>(fn_710028aca8(self->owner));
    UnkLogicShape_710090a194* logic = tracker->shape;
    if (logic->GetType() != 0x10)
        logic = nullptr;
    UnkPolygon_710090a194 polygon(
        *reinterpret_cast<UnkPolygon_710090a194*>(fn_7100124344(&logic->polygons, 0)));

    // Find the top edge: the last vertices above the centre, on the right and on the left.
    const f32 height = polygon.GetSize().y;
    f32 top = 0.0f;
    u32 right = 0;
    u32 left = 0;
    for (u32 i = 0; i < polygon.NumEdges(); i++) {
        const f32 x = polygon.vertices.data[i].x;
        const f32 y = polygon.vertices.data[i].y;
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
    base::math::CVector3D& right_corner = polygon.vertices.data[right];
    const f32 missing = height * __builtin_fabsf(1.0f - level);
    right_corner.y = top - missing;
    base::math::CVector3D& left_corner = polygon.vertices.data[left];
    left_corner.y = top - missing;
    polygon.box_dirty = true;

    const base::math::CVector2D size = polygon.GetSize();
    const base::math::CVector2D center = polygon.GetCenter();
    UnkManager_7100863a8c* manager = Manager_710090a194();
    self->collider = CreateCollider_710090a194(manager, self, base::global::CStrId(self->owner->name));
    self->collider->vf_0x60(0);
    self->collider->vf_0x30(true);

    const f32 half_w = size.x * 0.5f;
    const f32 half_h = size.y * 0.5f;
    Unk1_7100a48de8 box;
    box.field_0x0 = {center.x - half_w, center.y - half_h, 0.0f};
    box.field_0xc = {half_w + center.x, half_h + center.y, 0.0f};
    UnkCollisionShape* shape = static_cast<UnkCollisionShape*>(AllocateObject(0xc0, 5));
    UnkBox2D box2d;
    fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&box2d.x0), &box.field_0x0);
    fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&box2d.x1), &box.field_0xc);
    fn_7100d5e1f8(shape, &box2d);
    self->shape = shape;
    fn_7100d36e24(reinterpret_cast<UnkTriggerCollider_b0058*>(self->collider), shape);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(self->collider), true);
}
