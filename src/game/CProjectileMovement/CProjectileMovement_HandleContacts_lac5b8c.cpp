// CProjectileMovement unit (tools/tu_map.py unit 1623): goes through the projectile's contacts and
// hands each one to the hit handler its object calls for (a collision component, a breakable tile
// group, or a scenario or liquid pool), keeping the last contact handled. With `facing` set only
// contacts flagged for it that the projectile moves into count. True as soon as a handler reports
// the projectile done.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CLifeComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CClass;

struct UnkCastMovement_lac4fcc;
struct UnkSortedHits_lac4fcc;
struct UnkProjectileMovement5_b46a3;
bool CProjectileMovement_CheckDestroyOnImpactSpeedBooster(UnkProjectileMovement5_b46a3* self, WeakHandle** hit);
s32 fn_710113912c(void* object);

struct UnkContactActor {
    u8 pad_0x0[0x1b8];
    void* life;  // 0x1b8
    u8 pad_0x1c0[0x70];
    void* field_0x230;
};

// What a contact's object resolves to: a reflected component.
struct UnkContactComponent {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x28];
    UnkContactActor* actor;  // 0x30

    // vtable slot 0x210 (a liquid pool's): whether it takes hits.
    bool vf_0x210() {
        return reinterpret_cast<bool (*)(UnkContactComponent*)>((*reinterpret_cast<void***>(this))[0x210 / 8])(this);
    }
};

struct UnkContactShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // the shape's kind
};

struct UnkContactEntity {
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
    virtual u32 vf_0x58();  // flags
    u8 pad_0x8[0x8];
    UnkContactComponent* component;  // 0x10
    u8 pad_0x18[0x140];
    UnkContactShape* shape;  // 0x158
};

// A counted reference to a weak handle.
struct UnkContactRef {
    WeakHandle* handle;

    UnkContactRef(const UnkContactRef& other) : handle(nullptr) { Set(other.handle); }
    ~UnkContactRef() {
        WeakHandle* p = handle;
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
    UnkContactRef& operator=(const UnkContactRef& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(WeakHandle* p) {
        if (handle != p) {
            if (p)
                ++p->ref_count;
            if (WeakHandle* old = handle) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            handle = p;
        }
    }
};

// A contact (0x48 bytes): the object hit and what hit it, where, and the surface normal.
struct UnkContact {
    UnkContactRef object;  // 0x0
    UnkContactRef source;  // 0x8
    s32 field_0x10;
    Vector3 position;  // 0x14
    Vector3 field_0x20;
    Vector3 normal;  // 0x2c
    u32 field_0x38;
    u32 flags;  // 0x3c
    u32 field_0x40;

    UnkContact(const UnkContact& other)
        : object(other.object), source(other.source), field_0x10(other.field_0x10), position(other.position),
          field_0x20(other.field_0x20), normal(other.normal), field_0x38(other.field_0x38), flags(other.flags),
          field_0x40(other.field_0x40) {}
    UnkContact& operator=(const UnkContact& other) {
        if (this != &other) {
            object = other.object;
            source = other.source;
            field_0x10 = other.field_0x10;
            position = other.position;
            field_0x20 = other.field_0x20;
            normal = other.normal;
            field_0x38 = other.field_0x38;
            flags = other.flags;
            field_0x40 = other.field_0x40;
        }
        return *this;
    }

    UnkContactEntity* Entity() const { return reinterpret_cast<UnkContactEntity*>(object.handle->target); }
    void* Source() const { return source.handle ? source.handle->target : nullptr; }
};

static_assert(sizeof(UnkContact) == 0x48, "layout");

struct UnkContactList {
    u8 pad_0x0[0x8];
    u32 count;
    u8 storage[32 * sizeof(UnkContact)];  // 0xc

    UnkContact* begin() { return reinterpret_cast<UnkContact*>(storage); }
    UnkContact* end() { return begin() + count; }
};

struct UnkContactListener {
    virtual void vf_0x0();
    void vf_0x158(u32 id, const Vector3* position, u32 value, void* extra) {
        reinterpret_cast<void (*)(UnkContactListener*, u32, const Vector3*, u32, void*)>(
            (*reinterpret_cast<void***>(this))[0x158 / 8])(this, id, position, value, extra);
    }
};

struct UnkContactListenerSlot {
    u8 pad_0x0[0x10];
    UnkContactListener* listener;  // 0x10
};

struct UnkProjectileOwner {
    u8 pad_0x0[0x64];
    f32 field_0x64;  // translation z
    u8 pad_0x68[0x200];
    void* field_0x268;
};

struct UnkProjectileSettings {
    u8 pad_0x0[0xe0];
    u32 hit_mask;  // 0xe0
    u8 pad_0xe4[0x44];
    bool check_life;  // 0x128
};

struct UnkProjectileTargetInfo {
    u8 pad_0x0[0x1f0];
    void* field_0x1f0;
};

struct UnkProjectileTarget {
    u8 pad_0x0[0x10];
    UnkProjectileTargetInfo* info;  // 0x10
};

struct UnkProjectileMovement_lac5b8c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkProjectileOwner* owner;  // 0x30
    u8 pad_0x38[0x1f8];
    UnkProjectileTarget* field_0x230;
    u8 pad_0x238[0x1c4];
    u32 field_0x3fc;
    u8 pad_0x400[0xd0];
    UnkContactListenerSlot* listener;  // 0x4d0
    u8 pad_0x4d8[0x50];
    UnkContact last_contact;  // 0x528
    u8 pad_0x570[0x58];
    UnkProjectileSettings* settings;  // 0x5c8

    // vtable slots 0x320, 0x328 and 0x330: the hit handlers.
    bool vf_0x320(UnkContactComponent* tiles, const Vector3& from, const Vector3& delta, UnkContact* contact, void* source) {
        return reinterpret_cast<bool (*)(UnkProjectileMovement_lac5b8c*, UnkContactComponent*, const Vector3&, const Vector3&, UnkContact*,
                                         void*)>(vtable[0x320 / 8])(this, tiles, from, delta, contact, source);
    }
    bool vf_0x328(const Vector3& from, const Vector3& delta, UnkContact* contact, void* source) {
        return reinterpret_cast<bool (*)(UnkProjectileMovement_lac5b8c*, const Vector3&, const Vector3&, UnkContact*, void*)>(
            vtable[0x328 / 8])(this, from, delta, contact, source);
    }
    bool vf_0x330(UnkContactActor* actor, const Vector3& from, const Vector3& delta, UnkContact* contact, void* source) {
        return reinterpret_cast<bool (*)(UnkProjectileMovement_lac5b8c*, UnkContactActor*, const Vector3&, const Vector3&, UnkContact*,
                                         void*)>(vtable[0x330 / 8])(this, actor, from, delta, contact, source);
    }

    UnkContactListener* Listener() const { return listener ? listener->listener : nullptr; }
};
static_assert(__builtin_offsetof(UnkProjectileMovement_lac5b8c, last_contact) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkProjectileMovement_lac5b8c, settings) == 0x5c8, "layout");

template <const CClass* (*GetClass)()>
static inline bool IsA(UnkContactComponent* component) {
    return fn_710009d50c(component->vf_0x0(), GetClass());
}

template <const CClass* (*GetClass)()>
static inline UnkContactComponent* CastTo(UnkContactComponent* component) {
    return IsA<GetClass>(component) ? component : nullptr;
}

static inline bool IsNearZero(f32 v, f32 epsilon) {
    return v - epsilon <= 0.0f && v + epsilon >= 0.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100ac5b8c(UnkCastMovement_lac4fcc* movement, UnkSortedHits_lac4fcc* hits, bool facing, const Vector3& dir,
                   const Vector3& from, const Vector3& delta) {
    auto* self = reinterpret_cast<UnkProjectileMovement_lac5b8c*>(movement);
    auto* contacts = reinterpret_cast<UnkContactList*>(hits);
    bool done = false;
    for (UnkContact* it = contacts->begin(); it != contacts->end(); ++it) {
        UnkContact contact = *it;
        bool solid = false;
        UnkContactComponent* component = nullptr;
        bool has_component = false;
        if (UnkContactEntity* entity = it->Entity()) {
            component = entity->component;
            if (component) {
                solid = IsA<fn_710085fc44>(component) && component->actor->field_0x230 != nullptr;
                has_component = true;
            }
        }
        if (it->Entity()->shape->vf_0x18() == 0x10)
            contact.position.z = self->owner->field_0x64;

        if (facing) {
            if (!(it->flags & 0x10))
                continue;
            if (!(IsNearZero(dir.x, 1e-5f) && IsNearZero(dir.y, 1e-5f) && IsNearZero(dir.z, 1e-5f))) {
                const f32 dot = Dot(it->normal, dir);
                if (!solid && (dot > 0.0f || IsNearZero(dot, 0.001f)))
                    continue;
            }
        }

        if (has_component) {
            self->last_contact = *it;
            if (UnkContactComponent* collision = CastTo<fn_710085fc44>(component)) {
                if (!self->settings->check_life || !collision->actor->life || !fn_7101161088(collision->actor->life)) {
                    u32 mask = self->settings->hit_mask;
                    if (void* side = self->owner->field_0x268) {
                        switch (fn_710113912c(side)) {
                        case 1:
                            mask |= 0x81480;
                            break;
                        case 2:
                            mask |= 0x10a0;
                            break;
                        case 4:
                            mask |= 0x80420;
                            break;
                        }
                    }
                    if (mask & 0x4000000) {
                        if (!(it->Entity()->vf_0x58() & 0x800000) && !(it->Entity()->vf_0x58() & 0x40))
                            done = self->vf_0x330(collision->actor, from, delta, &contact, it->Source());
                    } else {
                        done = CProjectileMovement_CheckDestroyOnImpactSpeedBooster(
                                   reinterpret_cast<UnkProjectileMovement5_b46a3*>(self), &it->object.handle) ||
                               self->vf_0x330(collision->actor, from, delta, &contact, it->Source());
                    }
                }
            } else if (UnkContactComponent* tiles = CastTo<fn_7100ca0484>(component)) {
                done = self->vf_0x320(tiles, from, delta, &contact, it->Source());
                if (UnkContactListener* listener = self->Listener())
                    listener->vf_0x158(self->field_0x3fc, &contact.position, 1, nullptr);
            } else {
                bool scenario = IsA<fn_710119ea84>(component);
                UnkContactComponent* pool = CastTo<fn_71008fe62c>(component);
                bool liquid = pool ? pool->vf_0x210() : false;
                if (scenario || liquid) {
                    UnkProjectileTarget* target = self->field_0x230;
                    if (!target || !target->info || !target->info->field_0x1f0 || !(Dot(dir, contact.normal) > 0.9f)) {
                        done = self->vf_0x328(from, delta, &contact, it->Source());
                        if (UnkContactListener* listener = self->Listener())
                            listener->vf_0x158(self->field_0x3fc, &contact.position,
                                               (contact.flags & 0x40) ? contact.field_0x40 : 0, nullptr);
                    }
                }
            }
        }
        if (done)
            break;
    }
    return done;
}
