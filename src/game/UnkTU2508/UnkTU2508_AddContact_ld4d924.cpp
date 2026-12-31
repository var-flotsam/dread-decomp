// Unit 2508: records a contact hit, first letting an optional filter callback veto it, and pushes the
// tracked position out along the hit normal when the hit lies within the cast distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "game/UnkUnusedArg_b49.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkContactObject_ld4d924 {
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
    virtual u32 GetLayerMask();  // 0x58
};

struct UnkContactOwner_ld4d924 {
    u8 pad_0x0[0x10];
    UnkContactObject_ld4d924* object;  // 0x10
};

#pragma pack(push, 4)
struct UnkContactHit_ld4d924 {
    UnkContactOwner_ld4d924* owner;  // 0x0
    u8 pad_0x8[0x18];
    Vector3 normal;  // 0x20
    u8 pad_0x2c[0xc];
    f32 distance;  // 0x38
    u8 pad_0x3c[0xc];
};
#pragma pack(pop)
static_assert(sizeof(UnkContactHit_ld4d924) == 0x48, "hit");

struct UnkContactCast_ld4d924 {
    u8 pad_0x0[0x50];
    Vector3 direction;  // 0x50
    u8 pad_0x5c[0x4];
    f32 distance;  // 0x60
};

// The contacts recorded so far and the layers their objects are on.
struct UnkContactList_ld4d924 {
    u32 count;
    UnkContactHit_ld4d924 hits[32];  // 0x4
    u32 layers;                      // 0x904

    void Add(UnkContactHit_ld4d924* hit) {
        fn_7100331c7c(&hits[count], hit);
        ++count;
        layers = layers | hit->owner->object->GetLayerMask();
    }
};
static_assert(__builtin_offsetof(UnkContactList_ld4d924, layers) == 0x904, "layers");

struct UnkContactResult_ld4d924 {
    u8 pad_0x0[0x10];
    u32 index;           // 0x10
    Vector3 position;  // 0x14
    Vector3 offset;    // 0x20
    u8 pad_0x2c[0x2c];
    UnkContactList_ld4d924 contacts;  // 0x58
};
static_assert(__builtin_offsetof(UnkContactResult_ld4d924, contacts) == 0x58, "contacts");

// As src/game/UnkTU2508/UnkTU2508_MoveAndCollide_ld4d054.cpp, which calls fn_7100d4d924, defines them.
struct UnkMover_ld4d054;
struct UnkStep_ld4d054;
struct UnkMove_ld4d054;
struct UnkHitSpan_ld4d054;
struct UnkHit_ld4d054;
struct UnkResult_ld4d054;

struct UnkContactQuery_ld4d924;
typedef u32 (*UnkContactFilter_ld4d924)(void* context, UnkContactHit_ld4d924* hit, const UnkHitSpan_ld4d054& hits,
                                        const UnkContactQuery_ld4d924* query, const f32* scale,
                                        const UnkContactCast_ld4d924* cast, UnkContactResult_ld4d924* result);

struct UnkContactQuery_ld4d924 {
    u32 count;  // 0x0
    u8 pad_0x4[0xc];
    void* context;                      // 0x10
    UnkContactFilter_ld4d924 filter;    // 0x18
    u8 pad_0x20[0x54];
    u32 mask;       // 0x74
    u32 last_mask;  // 0x78
};

// How far along n the sum of a and b reaches.
inline f32 SumAlong_ld4d924(const Vector3& a, const Vector3& b, const Vector3& n) {
    const f32 x = a.x + b.x;
    const f32 y = a.y + b.y;
    const f32 along_x = x * n.x;
    const f32 z = a.z + b.z;
    return along_x + y * n.y + z * n.z;
}

u32 fn_7100d4d924(UnkUnusedArg_b49, const UnkMover_ld4d054* mover, const UnkStep_ld4d054* step_,
                  const UnkMove_ld4d054* move, const UnkHitSpan_ld4d054& hits, UnkHit_ld4d054* hit_,
                  UnkResult_ld4d054* result_) {
    const UnkContactQuery_ld4d924* query = reinterpret_cast<const UnkContactQuery_ld4d924*>(mover);
    const f32* scale = reinterpret_cast<const f32*>(step_);
    const UnkContactCast_ld4d924* cast = reinterpret_cast<const UnkContactCast_ld4d924*>(move);
    UnkContactHit_ld4d924* hit = reinterpret_cast<UnkContactHit_ld4d924*>(hit_);
    UnkContactResult_ld4d924* result = reinterpret_cast<UnkContactResult_ld4d924*>(result_);
    u32 index = result->index;
    u32 count = query->count;
    u32 ret;
    if (!query->filter ||
        (ret = query->filter(query->context, hit, hits, query, scale, cast, result)) == 1) {
        if (hit->distance < cast->distance) {
            u32 mask = index + 1 == count ? query->last_mask : query->mask;
            if (hit->owner->object->GetLayerMask() & mask) {
                const f32 remaining = cast->distance - hit->distance;
                const Vector3 step = cast->direction * remaining;
                f32 depth = Dot(step, hit->normal);
                if (depth > 1e-5f) {
                    const Vector3 back = -hit->normal;
                    depth /= *scale;
                    const f32 current = SumAlong_ld4d924(result->offset, result->position, back);
                    if (depth > current + 1.1920929e-7f)
                        result->position = result->position + back * (depth - current);
                }
            }
        }
        ret = 1;
    }
    result->contacts.Add(hit);
    return ret;
}
