// Unit 2508: records a contact hit, first letting an optional filter callback veto it, and pushes the
// tracked position out along the hit normal when the hit lies within the cast distance.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/CAbilityShinespark.h"
#include "types.h"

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
    f32 normal_x;  // 0x20
    f32 normal_y;  // 0x24
    f32 normal_z;  // 0x28
    u8 pad_0x2c[0xc];
    f32 distance;  // 0x38
    u8 pad_0x3c[0xc];
};
#pragma pack(pop)
static_assert(sizeof(UnkContactHit_ld4d924) == 0x48, "hit");

struct UnkContactCast_ld4d924 {
    u8 pad_0x0[0x50];
    f32 dir_x;     // 0x50
    f32 dir_y;     // 0x54
    f32 dir_z;     // 0x58
    u8 pad_0x5c[0x4];
    f32 distance;  // 0x60
};

struct UnkContactResult_ld4d924 {
    u8 pad_0x0[0x10];
    u32 index;  // 0x10
    f32 pos_x;  // 0x14
    f32 pos_y;  // 0x18
    f32 pos_z;  // 0x1c
    f32 off_x;  // 0x20
    f32 off_y;  // 0x24
    f32 off_z;  // 0x28
    u8 pad_0x2c[0x2c];
    u32 hit_count;                      // 0x58
    UnkContactHit_ld4d924 hits[30];     // 0x5c
    u8 pad_0x8cc[0x38];
    u32 layers;  // 0x904
};
static_assert(__builtin_offsetof(UnkContactResult_ld4d924, layers) == 0x904, "layers");

struct UnkContactQuery_ld4d924;
typedef u32 (*UnkContactFilter_ld4d924)(void* context, UnkContactHit_ld4d924* hit, void* shape,
                                        UnkContactQuery_ld4d924* query, f32* scale,
                                        UnkContactCast_ld4d924* cast, UnkContactResult_ld4d924* result);

struct UnkContactQuery_ld4d924 {
    u32 count;  // 0x0
    u8 pad_0x4[0xc];
    void* context;                      // 0x10
    UnkContactFilter_ld4d924 filter;    // 0x18
    u8 pad_0x20[0x54];
    u32 mask;       // 0x74
    u32 last_mask;  // 0x78
};

u32 fn_7100d4d924(void* self, UnkContactQuery_ld4d924* query, f32* scale, UnkContactCast_ld4d924* cast,
                  void* shape, UnkContactHit_ld4d924* hit, UnkContactResult_ld4d924* result) {
    u32 index = result->index;
    u32 count = query->count;
    u32 ret;
    if (!query->filter ||
        (ret = query->filter(query->context, hit, shape, query, scale, cast, result)) == 1) {
        if (hit->distance < cast->distance) {
            u32 mask = index + 1 == count ? query->last_mask : query->mask;
            if (hit->owner->object->GetLayerMask() & mask) {
                f32 remaining = cast->distance - hit->distance;
                f32 vx = cast->dir_x * remaining;
                f32 vy = remaining * cast->dir_y;
                f32 vz = remaining * cast->dir_z;
                f32 nx = hit->normal_x;
                f32 ny = hit->normal_y;
                f32 nz = hit->normal_z;
                f32 along = vx * nx + vy * ny + vz * nz;
                if (along > 1e-5f) {
                    f32 depth = along / *scale;
                    f32 back_x = -nx;
                    f32 back_y = -ny;
                    f32 back_z = -nz;
                    f32 px = result->off_x + result->pos_x;
                    f32 py = result->off_y + result->pos_y;
                    f32 pz = result->off_z + result->pos_z;
                    f32 current = px * back_x + py * back_y + pz * back_z;
                    if (depth > current + 1.1920929e-7f) {
                        f32 push = depth - current;
                        result->pos_y = result->pos_y + push * back_y;
                        result->pos_x = result->pos_x + push * back_x;
                        result->pos_z = result->pos_z + push * back_z;
                    }
                }
            }
        }
        ret = 1;
    }
    fn_7100331c7c(&result->hits[result->hit_count], hit);
    ++result->hit_count;
    result->layers = result->layers | hit->owner->object->GetLayerMask();
    return ret;
}
