// CCollisionComponent unit (tools/tu_map.py unit 1319): creates a collider under a name, with the shape its type
// names and the shape's callbacks, records it in the component and registers it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/CCharClassCollisionComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CCollisionComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStrIdTriple.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2514.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkCharClassCollision_ovb0107;
void fn_7100726674(UnkStrIdTriple* self);
void fn_7100866c68(void* collider);

// A function with its context.
struct UnkColliderCallback_l862924 {
    void* context;
    void (*fn)(void* context);
};

struct UnkColliderShape_l862924 {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88(u32 value);

    u8 pad_0x8[0x40];
    UnkColliderCallback_l862924 callbacks[3];  // 0x48
    UnkColliderCallback_l862924 changed;       // 0x78: tells the collider
    u32 callback_flags[3];                     // 0x88
};
static_assert(__builtin_offsetof(UnkColliderShape_l862924, callback_flags) == 0x88, "layout");

// A collider group the collider belongs to.
struct UnkColliderParent_l862924 {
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
    virtual u32 vf_0x58();
};

// The collider the manager creates (fn_71007e44b8).
struct UnkNewCollider_l862924 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(bool value);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(u32 flags);

    u8 pad_0x8[0x18];
    CStrId name;  // 0x20
    u8 pad_0x28[0x130];
    UnkColliderShape_l862924* shape;  // 0x158
    u8 pad_0x160[4];
    base::FixedVector<UnkColliderParent_l862924*, 4> parents;  // 0x164
};
static_assert(__builtin_offsetof(UnkNewCollider_l862924, parents) == 0x164, "layout");

// A string id of a record; the record releases it.
struct UnkRecordId_l862924 {
    base::global::StringPoolEntry* data;

    explicit UnkRecordId_l862924(const CStrId& id) : data(id.data) { Retain(); }
    UnkRecordId_l862924(const UnkRecordId_l862924& other) : data(other.data) { Retain(); }
    UnkRecordId_l862924(UnkRecordId_l862924&& other) : data(other.data) { other.data = &g_string_pool->empty; }

    void Retain() {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    void Release() { reinterpret_cast<base::UnkStrIdMember*>(this)->~UnkStrIdMemberOf(); }
};

// A record of the component (game/UnkCollisionRecord.h), which destroys its ids out of line.
struct UnkColliderRecord_l862924 {
    UnkRecordId_l862924 name;
    UnkRecordId_l862924 second;
    UnkRecordId_l862924 third;
    bool field_0x18;
    bool field_0x19;
    u32 frame;
    u32 flags;
    UnkNewCollider_l862924* collider;  // 0x28

    UnkColliderRecord_l862924(const UnkColliderRecord_l862924& other) = default;
    UnkColliderRecord_l862924(UnkColliderRecord_l862924&& other) = default;
    ~UnkColliderRecord_l862924() { fn_7100726674(reinterpret_cast<UnkStrIdTriple*>(this)); }
};
static_assert(sizeof(UnkColliderRecord_l862924) == 0x30, "layout");

// The same record while it is built; the function releases its ids itself.
struct UnkNewRecord_l862924 {
    UnkRecordId_l862924 name;
    UnkRecordId_l862924 second;
    UnkRecordId_l862924 third;
    bool field_0x18;
    bool field_0x19;
    u32 frame;
    u32 flags;
    UnkNewCollider_l862924* collider;  // 0x28

    UnkNewRecord_l862924(const CStrId& name_, const CStrId& second_, const CStrId& third_, bool a, bool b, u32 flags_,
                         UnkNewCollider_l862924* collider_)
        : name(name_), second(second_), third(third_), field_0x18(a), field_0x19(b), frame(0), flags(flags_),
          collider(collider_) {}

    const UnkColliderRecord_l862924& Record() const {
        return reinterpret_cast<const UnkColliderRecord_l862924&>(*this);
    }
};

// The component's CCharClassCollisionComponent, as src/game/CCollisionComponent/CCollisionComponent_Records_ovb0107.cpp
// sees it.
struct UnkColliderCharClass_l862924 : ReflectedObject {
    u8 pad_0x8[0x81];
    bool field_0x89;
};
static_assert(__builtin_offsetof(UnkColliderCharClass_l862924, field_0x89) == 0x89, "layout");

struct UnkColliderOwner_l862924 {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170(UnkNewRecord_l862924* record, bool flag);

    u8 pad_0x8[8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x30];
    base::global::CRntVector<UnkColliderRecord_l862924> records;  // 0x48
    u8 pad_0x70[0x28];
    base::global::CRntVector<UnkNewCollider_l862924*> colliders;  // 0x98
    UnkColliderCharClass_l862924* collision_class;                // 0xc0
    bool field_0xc8;
};
static_assert(__builtin_offsetof(UnkColliderOwner_l862924, collision_class) == 0xc0, "layout");

namespace {

UnkColliderCharClass_l862924* CollisionClassOf(const UnkColliderOwner_l862924* self) {
    ReflectedObject* object = self->char_class;
    return static_cast<UnkColliderCharClass_l862924*>(
        object ? (fn_710009d50c(object->refl_GetDynamicClass(), fn_710079a218()) ? object : nullptr) : nullptr);
}

// The collision manager, created on first use.
UnkManager_7100863a8c* CollisionManager() {
    UnkManager_7100863a8c* manager = g_unk_71726a4788;
    if (!manager) {
        manager = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(manager);
        g_unk_71726a4788 = manager;
    }
    return manager;
}

UnkNewCollider_l862924* NewCollider(UnkManager_7100863a8c* manager, void* owner, CStrId name, u32 index) {
    return reinterpret_cast<UnkNewCollider_l862924*>(
        fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), owner, &name, index));
}

template <void (*Construct)(void*)>
UnkColliderShape_l862924* NewShape(u64 size) {
    void* p = AllocateObject(size, 7);
    Construct(p);
    return static_cast<UnkColliderShape_l862924*>(p);
}

// The table's names of the capsule and the compound shape.
const CStrId& CapsuleName() { return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0xa08[0xa48 - 0xa08]); }
const CStrId& CompoundName() { return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0xc18[0]); }

void SetCallback(UnkColliderShape_l862924* shape, u32 index, const UnkColliderCallback_l862924* callback, u32 flags) {
    if (callback && callback->fn && shape) {
        shape->callbacks[index] = *callback;
        shape->callback_flags[index] = flags;
    }
}

// Gives the collider a shape of the named type and its callbacks; a type it doesn't know gives none.
void GiveShape(UnkNewCollider_l862924* collider, const CStrId& type, const UnkColliderCallback_l862924* first,
               u32 first_flags, const UnkColliderCallback_l862924* second, u32 second_flags,
               const UnkColliderCallback_l862924* third, u32 third_flags) {
    UnkColliderShape_l862924* shape;
    if (type == GameManagerIdTable().field_0x628)
        shape = NewShape<fn_7100d5e1b4>(0xc0);
    else if (type == GameManagerIdTable().field_0x1e70)
        shape = NewShape<fn_7100d6936c>(0xc0);
    else if (type == GameManagerIdTable().field_0x9f0)
        shape = NewShape<fn_7100d61664>(0xb0);
    else if (type == CapsuleName())
        shape = NewShape<fn_7100d5ff7c>(0xc0);
    else if (type == CompoundName())
        shape = NewShape<fn_7100d61d90>(0xd0);
    else if (type == GameManagerIdTable().field_0x19d0)
        shape = NewShape<fn_7100d682dc>(0xd8);
    else if (type == GameManagerIdTable().field_0x1f98)
        shape = NewShape<fn_7100d62b04>(0x120);
    else
        return;
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(collider),
                       reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    SetCallback(shape, 0, first, first_flags);
    SetCallback(shape, 1, second, second_flags);
    SetCallback(shape, 2, third, third_flags);
    if (shape)
        shape->changed = UnkColliderCallback_l862924{collider, fn_7100866c68};
}

}  // namespace

UnkNewCollider_l862924* fn_7100862924(UnkColliderOwner_l862924* self, const CStrId* name, const CStrId* second,
                                      const CStrId* third, const CStrId* type, u32 flags, bool field_0x18,
                                      bool field_0x19, const UnkColliderCallback_l862924* first_callback,
                                      u32 first_flags, const UnkColliderCallback_l862924* second_callback,
                                      u32 second_flags, const UnkColliderCallback_l862924* third_callback,
                                      u32 third_flags, bool use_value, bool value, bool listed) {
    if (!self->collision_class)
        self->collision_class = CollisionClassOf(self);
    UnkNewCollider_l862924* collider = NewCollider(CollisionManager(), self, *name, self->records.count);
    GiveShape(collider, *type, first_callback, first_flags, second_callback, second_flags, third_callback, third_flags);

    UnkNewRecord_l862924 record(*name, *second, *third, field_0x18, field_0x19, flags, collider);
    self->records.PushBackCopy(record.Record());
    if (listed)
        self->colliders.PushBack(collider);

    UnkColliderCharClass_l862924* char_class = CollisionClassOf(self);
    if (!use_value)
        value = char_class->field_0x89;
    collider->vf_0x30(value);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
    collider->vf_0x60(flags);
    collider->shape->vf_0x88(
        fn_710079a8b8(reinterpret_cast<UnkCharClassCollision_ovb0107*>(self->collision_class), &collider->name));
    if (fn_710024fbc8(self) && self->field_0xc8) {
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        fn_7100d59994(sub ? static_cast<UnkTracker_71008618cc*>(sub->field_0x820) : nullptr,
                      reinterpret_cast<ReflectedObject*>(collider));
    }

    UnkCollisionContainer* container = reinterpret_cast<UnkCollisionContainer*>(self);
    fn_71008633e0(container, reinterpret_cast<UnkCollisionNode_ovb0107*>(collider), flags);
    for (UnkColliderParent_l862924** it = collider->parents.items();
         it != collider->parents.items() + collider->parents.count; ++it) {
        UnkColliderParent_l862924* parent = *it;
        fn_71008633e0(container, reinterpret_cast<UnkCollisionNode_ovb0107*>(parent), parent->vf_0x58());
    }
    self->vf_0x170(&record, false);
    record.third.Release();
    record.second.Release();
    record.name.Release();
    return collider;
}
