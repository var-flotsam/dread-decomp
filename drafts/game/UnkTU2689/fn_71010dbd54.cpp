// Unit 2689 (CPlayerMovement hint): for each hit in the list (sorted), breaks the breakable tile it touched
// or, for the first hit pointing against the mover, stops the walk. Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkHitFlags_b152.h"
#include "types.h"

struct UnkBreakableTile;
struct UnkTileGroupC;
void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
void fn_7100ca35ec(UnkTileGroupC* self, u32 from, u32 kind, s32 a, s32 b);
char* fn_7100301f50(char* p0, char* p1, char* p2, u32 p3);

struct UnkRef_l0dbd54 {
    struct Counted {
        void** vtable;
        s32 count;
        void Release() { reinterpret_cast<void (*)(Counted*)>(vtable[2])(this); }
    };
    Counted* a;
    Counted* b;
    UnkRef_l0dbd54() : a(nullptr), b(nullptr) {}
    ~UnkRef_l0dbd54() {
        if (b && --b->count == 0)
            b->Release();
        if (a && --a->count == 0)
            a->Release();
    }
};

struct UnkHit_l0dbd54 {
    UnkRef_l0dbd54 ref;
    s32 index;  // 0x14 (entry + 0x18)
    f32 rest[12];
    u8 pad_0x48[4];
    UnkHit_l0dbd54() : index(-1), rest{} {}
};

struct UnkHitLink_l0dbd54 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
};
struct UnkHitLinkHolder_l0dbd54 {
    u8 pad_0x0[0x10];
    UnkHitLink_l0dbd54* field_0x10;
};
struct UnkHitRef_l0dbd54 {
    UnkHitLinkHolder_l0dbd54* field_0x0;
    u8 pad_0x8[0xc];
    u8 query[1];  // 0x14
    u8 pad_0x15[0x20 - 0x15];
    f32 normal[3];  // 0x20
};

struct UnkHitEntry_l0dbd54 {
    void* object;
    UnkHit_l0dbd54 hit;
};

struct UnkMoverOwner_l0dbd54 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x2e0 - 0x68];
    void* field_0x2e0;
};

struct UnkMover_l0dbd54 {
    u8 pad_0x0[0x30];
    UnkMoverOwner_l0dbd54* owner;
};

struct UnkBox_l0dbd54 {
    f32 min[3];
    f32 max[3];
};

struct UnkBoxSource_l0dbd54 {
    void** vtable;
    void GetBox(UnkBox_l0dbd54* out, void* arg) {
        reinterpret_cast<void (*)(UnkBox_l0dbd54*, UnkBoxSource_l0dbd54*, void*)>(vtable[0x28 / 8])(out, this, arg);
    }
};

struct UnkMoveCtx_l0dbd54 {
    u8 pad_0x0[8];
    struct Holder {
        u8 pad_0x0[0x158];
        UnkBoxSource_l0dbd54* source;
    }* field_0x8;
    u8 pad_0x10[0x38 - 0x10];
    f32 pos[3];  // 0x38
};

struct UnkHitList_l0dbd54 {
    UnkHitRef_l0dbd54* data;
    u64 count;
};

struct UnkQueryHead_l0dbd54 {
    u32 id;
};

bool fn_7100ca2bac(void* tile, const f32* lo, const f32* hi, u32 max, UnkHitEntry_l0dbd54* out, u32* count);
void fn_71010dd1d0(UnkHitRef_l0dbd54** begin, UnkHitRef_l0dbd54** end);

static inline bool InRange_l0dbd54(f32 v) {
    return !(v + 0.001f < 0.0f) && !(v - 0.001f > 0.0f);
}

void fn_71010dbd54(UnkMover_l0dbd54* self, UnkHitList_l0dbd54* list, void*, UnkMoveCtx_l0dbd54* ctx) {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 n = list->count;
    UnkHitRef_l0dbd54** hits = nullptr;
    u32 total = 0;
    if (n)
        hits = static_cast<UnkHitRef_l0dbd54**>(allocator->Allocate(u64(n) * 8, 8, 5));
    if (u64 left = list->count * 0x48) {
        UnkHitRef_l0dbd54* p = list->data;
        s64 i = 0;
        do {
            if (i >= s32(n))
                for (;;) {
                }
            hits[i++] = p;
            p = reinterpret_cast<UnkHitRef_l0dbd54*>(reinterpret_cast<u8*>(p) + 0x48);
                    left -= 0x48;
        } while (left);
        total = u32(i);
    }
    UnkHitRef_l0dbd54** end = hits + total;
    fn_71010dd1d0(hits, end);
    for (UnkHitRef_l0dbd54** it = hits; total && it != end; ++it) {
        UnkHitRef_l0dbd54* hit = *it;
        base::reflection::ReflectedObject* tile = hit->field_0x0->field_0x10->field_0x10;
        if (tile && fn_710009d50c(tile->refl_GetDynamicClass(), fn_7100ca0484())) {
            UnkQueryObj* query = fn_7100ca2048(tile, hit->query, 1);
            if (!query)
                continue;
            UnkHitFlags_b152 flags = fn_7100301c0c(self->owner->field_0x2e0, query, hit);
            if (!(flags.bits & 1))
                continue;
            u32 bit2 = (flags.bits >> 2) & 1;
            fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(query), bit2, 0, false, false);
            if (fn_7100c9e960(query) == 9)
                fn_7100ca35ec(reinterpret_cast<UnkTileGroupC*>(tile), reinterpret_cast<UnkQueryHead_l0dbd54*>(query)->id, 9, bit2, 0);
            if (!(flags.bits & 4)) {
                UnkBox_l0dbd54 box;
                ctx->field_0x8->source->GetBox(&box, allocator);
                f32 lo[3] = {ctx->pos[0] + box.min[0], ctx->pos[1] + box.min[1], ctx->pos[2] + box.min[2]};
                f32 hi[3] = {ctx->pos[0] + box.max[0], ctx->pos[1] + box.max[1], ctx->pos[2] + box.max[2]};
                UnkHitEntry_l0dbd54 entries[16];
                u32 found = 0;
                if (fn_7100ca2bac(tile, lo, hi, 16, entries, &found) && found) {
                    for (u32 i = 0; i < found; i++) {
                        UnkHitEntry_l0dbd54& e = entries[i];
                        if (*reinterpret_cast<s32*>(static_cast<u8*>(e.object) + 0x38) == 2)
                            continue;
                        UnkHitFlags_b152 more = fn_7100301c0c(self->owner->field_0x2e0, e.object, &e.hit);
                        if (more.bits & 1)
                            fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(e.object), 0, 0, false, true);
                    }
                }
            }
            fn_7100301f50(static_cast<char*>(self->owner->field_0x2e0), reinterpret_cast<char*>(tile),
                          reinterpret_cast<char*>(query), bit2);
            continue;
        }
        f32 dx = ctx->pos[0] - self->owner->x;
        f32 dy = ctx->pos[1] - self->owner->y;
        f32 dz = ctx->pos[2] - self->owner->z;
        if (InRange_l0dbd54(dx) && InRange_l0dbd54(dy) && InRange_l0dbd54(dz))
            break;
        f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        f32 nx = dx * inv, ny = dy * inv, nz = dz * inv;
        if (InRange_l0dbd54(nx) && InRange_l0dbd54(ny) && InRange_l0dbd54(nz))
            break;
        if (fabsf(nx * hit->normal[0] + ny * hit->normal[1] + nz * hit->normal[2]) >= 0.97f)
            break;
    }
    if (hits)
        allocator->Free(hits);
}
