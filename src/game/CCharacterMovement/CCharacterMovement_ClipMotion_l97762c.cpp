// CCharacterMovement's unit (tools/tu_map.py unit 1445): on the frame after a contact, stops a body's two
// velocities when the surface stops it; otherwise takes out the part of each along the surface's normal and
// damps the rest by the surface's friction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/CVectorOps.h"
#include "game/CCharacterMovement.h"
#include "types.h"

using base::math::CVector3D;

struct UnkBodyLink_l97762c {
    u8 pad_0x0[0x10];
    void* body;  // 0x10
};

struct UnkBodyRef_l97762c {
    UnkBodyLink_l97762c* link;

    void* Get() const { return link ? link->body : nullptr; }
};

// The bodies whose contacts do not count.
struct UnkIgnoredBody_l97762c {
    UnkBodyRef_l97762c ref;
    u8 pad_0x8[0x8];
};

struct UnkIgnoredBodies_l97762c {
    UnkIgnoredBody_l97762c* data;
    u32 count;

    const UnkIgnoredBody_l97762c* begin() const { return data; }
    const UnkIgnoredBody_l97762c* end() const { return data + count; }
};

struct UnkContact_l97762c {
    UnkBodyRef_l97762c ref;
    u8 pad_0x8[0x18];
    CVector3D normal;  // 0x20
    u8 pad_0x2c[0x1c];

    bool FacesAway(const CVector3D& direction) const { return Dot(normal, direction) < 0.0f; }

    bool IsIn(const UnkIgnoredBodies_l97762c& ignored) const {
        void* body = ref.Get();
        if (!body)
            return false;
        for (const UnkIgnoredBody_l97762c& entry : ignored) {
            void* other = entry.ref.Get();
            if (body == other && other)
                return true;
        }
        return false;
    }
};
static_assert(sizeof(UnkContact_l97762c) == 0x48, "layout");

struct UnkContacts_l97762c : base::FixedVector<UnkContact_l97762c, 1> {
    UnkContact_l97762c* begin() { return items(); }
    UnkContact_l97762c* end() { return items() + count; }
};

struct UnkMotion_l97762c {
    CVector3D velocity;
    CVector3D push;

    void Stop() {
        velocity = {0.0f, 0.0f, 0.0f};
        push = {0.0f, 0.0f, 0.0f};
    }
};

struct UnkMoveState_l97762c {
    u8 pad_0x0[0x10];
    u32 frame;                 // 0x10
    UnkMotion_l97762c motion;  // 0x14
    u8 pad_0x2c[0x2c];
    UnkContacts_l97762c contacts;  // 0x58
};
static_assert(__builtin_offsetof(UnkMoveState_l97762c, contacts) == 0x58, "layout");

struct UnkSurface_l97762c {
    u8 pad_0x0[0x20];
    CVector3D normal;  // 0x20
    u8 pad_0x2c[0x4];
    f32 friction;  // 0x30
    u8 pad_0x34[0x4];
    f32 grip;  // 0x38
};

struct UnkContactInfo_l97762c {
    u32 frame;
    u8 pad_0x4[0x8];
    s32 kind;  // 0xc
};

struct UnkMoveConfig_l97762c {
    u8 pad_0x0[0x60];
    f32 min_grip;  // 0x60
};

inline void Subtract(CVector3D& v, const CVector3D& part) {
    v.x -= part.x;
    v.y -= part.y;
    v.z -= part.z;
}

// Takes out of `v` its part along the normal.
inline void Clip(CVector3D& v, const CVector3D& normal) {
    f32 along = Dot(v, normal);
    along = !(along < 0.0f) ? along : 0.0f;
    Subtract(v, normal * along);
}

void fn_710097762c(UnkContact_l9778e8* contact, void* contact_info, void*, void* move_config,
                   UnkMoveState_l9778e8* move_state, void* ignored_bodies) {
    auto* surface = reinterpret_cast<const UnkSurface_l97762c*>(contact);
    auto* info = static_cast<const UnkContactInfo_l97762c*>(contact_info);
    auto* config = static_cast<const UnkMoveConfig_l97762c*>(move_config);
    auto* state = reinterpret_cast<UnkMoveState_l97762c*>(move_state);
    auto* ignored = static_cast<const UnkIgnoredBodies_l97762c*>(ignored_bodies);
    UnkMotion_l97762c& motion = state->motion;
    bool stop_filtered = false;
    bool stop = false;
    if (state->frame + 1 == info->frame) {
        switch (info->kind) {
        case 1:
            if (surface->grip >= config->min_grip) {
                state->motion.velocity = {0.0f, 0.0f, 0.0f};
                state->motion.push = {0.0f, 0.0f, 0.0f};
                return;
            }
            break;
        case 2: {
            // One of the contacts that count faces away from the surface: the body is caught between them.
            const UnkContact_l97762c* other = state->contacts.begin();
            const UnkContact_l97762c* const end = state->contacts.end();
            if (ignored) {
                for (; other != end; ++other) {
                    if (!other->IsIn(*ignored) && other->FacesAway(surface->normal)) {
                        stop_filtered = true;
                        break;
                    }
                }
            } else if (other != end) {
                do {
                    if (other->FacesAway(surface->normal)) {
                        stop = true;
                        break;
                    }
                } while (++other != end);
            }
            break;
        }
        }
    }
    if (!stop_filtered) {
        if (!stop) {
            Clip(motion.velocity, surface->normal);
            Clip(motion.push, surface->normal);
            f32 friction = surface->friction;
            if (friction < 0.0f) {
                f32 damping = (friction + 1.0f) * 0.5f;
                Subtract(motion.velocity, motion.velocity * damping);
                Subtract(motion.push, motion.push * damping);
            }
        } else {
            motion.Stop();
        }
    } else {
        motion.Stop();
    }
}
