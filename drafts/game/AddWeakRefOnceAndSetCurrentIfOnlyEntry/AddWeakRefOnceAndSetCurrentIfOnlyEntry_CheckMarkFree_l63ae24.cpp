// Unit 958 of tools/tu_map.py: decides whether a mark is usable (no other live mark close to it and the
// point it names around the player passes three tests) and stores that in its flag. Names and layouts
// are placeholders.
#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;

struct UnkActor;

struct UnkMark_b256 {
    u32 field_0x8, field_0xc, field_0x10;
    f32 x, y, z;
    WeakHandle* handle;  // 0x20
    u8 flag;                // 0x28

    UnkMark_b256(const f32* v, bool f) : field_0x8(0), field_0xc(0), field_0x10(0), x(v[0]), y(v[1]), z(v[2]), handle(nullptr), flag(f) {}
    UnkMark_b256(const UnkMark_b256& o)
        : field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10), x(o.x), y(o.y), z(o.z), handle(nullptr) {
        AssignRef(&handle, o.handle);
        __builtin_memcpy(&flag, &o.flag, 1);
    }
    virtual ~UnkMark_b256() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

struct UnkMarkArray_b256 {
    UnkMark_b256* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkPosWords_ovb0133 {
    u32 x, y, z;
};

bool fn_710063a7ec(void* registry, UnkActor* actor, const UnkPosWords_ovb0133* pos);
bool fn_710063acc4(void* registry, UnkActor* actor, const UnkPosWords_ovb0133* pos);
bool fn_710063afd4(UnkNoArg, const UnkPosWords_ovb0133* pos);

struct UnkMarkParams_ae24 {
    u8 pad_0x0[0x37c];
    f32 field_0x37c;
};

struct UnkMarkParamsOwner_ae24 {
    u8 pad_0x0[0x10];
    UnkMarkParams_ae24* params;  // 0x10
};

struct UnkMarkRegistry_ae24 {
    u8 pad_0x0[8];
    UnkMarkArray_b256 marks;  // 0x8
    u8 pad_0x30[0x70];
    UnkMarkParamsOwner_ae24* owner;  // 0xa0
};

struct UnkPlayerPlacement_ae24 {
    u8 pad_0x0[0x38];
    f32 m[16];  // 0x38
};

inline CVector3D PositionOf(const UnkMark_b256* mark) {
    return CVector3D{mark->x, mark->y, mark->z};
}

inline CVector3D PointAroundPlayer(const UnkPlayer* player, const UnkMark_b256* mark) {
    const UnkPlayerPlacement_ae24* placement = reinterpret_cast<const UnkPlayerPlacement_ae24*>(player);
    return CVector3D{placement->m[3], placement->m[7], placement->m[11]} + PositionOf(mark);
}

inline UnkActor* OwnerOf(const UnkMark_b256* mark) {
    return mark->handle ? reinterpret_cast<UnkActor*>(mark->handle->target) : nullptr;
}

inline const UnkPosWords_ovb0133* Words(const CVector3D& position) {
    return reinterpret_cast<const UnkPosWords_ovb0133*>(&position);
}

inline bool HasMarkNear(const UnkMarkRegistry_ae24* self, const UnkMark_b256* mark) {
    const u32 count = self->marks.count;
    if (count != 0) {
        const f32 radius = self->owner->params->field_0x37c * 1.5f;
        for (const UnkMark_b256* other = self->marks.data; other != self->marks.data + count; ++other) {
            if (other->handle) {
                if (mark != other && other->handle->target) {
                    if (DistanceSq(PositionOf(mark), PositionOf(other)) < radius * radius)
                        return true;
                }
            }
        }
    }
    return false;
}

bool fn_710063ae24(UnkMarkRegistry_ae24* self, UnkMark_b256* mark) {
    const UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    const bool usable = !HasMarkNear(self, mark) &&
                        fn_710063a7ec(self, OwnerOf(mark), Words(PointAroundPlayer(player, mark))) &&
                        fn_710063acc4(self, OwnerOf(mark), Words(PointAroundPlayer(player, mark))) &&
                        !fn_710063afd4(UnkNoArg(), Words(PointAroundPlayer(player, mark)));
    mark->flag = usable;
    return usable;
}
