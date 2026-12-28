// CCharClassFanComponent's unit (1336): pushes the caught missiles. A slow one turns towards the fan's side and,
// once turned, is blown away and dropped from the list; a fast one that left the area is released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU1730.h"
#include "game/UnkVec3fOps.h"
#include "types.h"
#include <math.h>

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern base::global::timeline::TLayers g_unk_7101d57cc8;  // no timeline layer, built on first use
extern u64 g_unk_7101d57cd0;                              // its guard

// NoLayers() and AllLayers() with their guards named, so that they and the id table's can be told apart.
inline const base::global::timeline::TLayers& NoLayers_l87e648() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cd0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cd0)) {
            g_unk_7101d57cc8.bits = 0;
            __cxa_guard_release(&g_unk_7101d57cd0);
        }
    }
    return g_unk_7101d57cc8;
}

extern base::global::timeline::TLayers g_unk_7101d57cb8;  // every timeline layer, built on first use
extern u64 g_unk_7101d57cc0;                              // its guard

inline const base::global::timeline::TLayers& AllLayers_l87e648() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cc0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cc0)) {
            g_unk_7101d57cb8.bits = u8(~NoLayers_l87e648().bits);
            __cxa_guard_release(&g_unk_7101d57cc0);
        }
    }
    return g_unk_7101d57cb8;
}

// As src/game/CCharClassFanComponent/CFanComponent_Update_A4_b74.cpp declares it.
struct UnkFan_A4_b74;

// As src/game/CFXComponent/CFXComponent_Effects_ovb0051.cpp defines it.
struct UnkFXComponent_ovb51;
void fn_7101156a28(UnkFXComponent_ovb51* self, bool on, bool restart);

struct UnkFanArea_l87e648 {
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
    virtual bool vf_0x50(const base::math::CVector2D* point);
};

struct UnkFanShape_l87e648 {
    u8 pad_0x0[0x158];
    UnkFanArea_l87e648* area;  // 0x158
};

struct UnkFanMissileOwner_l87e648 {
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
    virtual void SetAngle(const base::math::Vector3& angle, bool now);  // 0xd8

    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x18c];
    void* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkFXComponent_ovb51* fx;  // 0x280
    u8 pad_0x288[0x128];
    bool moved;  // 0x3b0
};
static_assert(__builtin_offsetof(UnkFanMissileOwner_l87e648, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkFanMissileOwner_l87e648, moved) == 0x3b0, "layout");

struct UnkFanMissile_l87e648 {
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
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual void vf_0x2a8();
    virtual void vf_0x2b0();
    virtual void vf_0x2b8();
    virtual void vf_0x2c0();
    virtual void vf_0x2c8();
    virtual void vf_0x2d0();
    virtual void vf_0x2d8();
    virtual void vf_0x2e0();
    virtual void vf_0x2e8();
    virtual void vf_0x2f0();
    virtual void vf_0x2f8();
    virtual void vf_0x300();
    virtual void vf_0x308();
    virtual void vf_0x310();
    virtual void vf_0x318();
    virtual void vf_0x320();
    virtual void vf_0x328();
    virtual void vf_0x330();
    virtual void vf_0x338();
    virtual void vf_0x340();
    virtual void vf_0x348();
    virtual void vf_0x350();
    virtual void vf_0x358();
    virtual void vf_0x360();
    virtual void vf_0x368();
    virtual void vf_0x370();
    virtual void BlowAway();  // 0x378

    u8 pad_0x8[0x28];
    UnkFanMissileOwner_l87e648* owner;  // 0x30
    u8 pad_0x38[0x5d0];
    bool caught;  // 0x608
};
static_assert(__builtin_offsetof(UnkFanMissile_l87e648, caught) == 0x608, "layout");

struct UnkFanMissileNode_l87e648 {
    UnkFanMissile_l87e648* missile;
    base::math::Vector3 direction;    // 0x8
    base::math::Vector3 angle;        // 0x14
    f32 time;                         // 0x20
    f32 turn;                         // 0x24
    f32 slow_rate;                    // 0x28
    UnkFanMissileNode_l87e648* next;  // 0x30
};

struct UnkFanMissileList_l87e648 {
    u32 count;                        // 0x0
    UnkFanMissileNode_l87e648* head;  // 0x8
    UnkFanMissileNode_l87e648* tail;  // 0x10
    base::IAllocator* allocator;      // 0x18

    // Takes the node out of the list and frees it, giving the node after it; null if it is not listed.
    UnkFanMissileNode_l87e648* Erase(UnkFanMissileNode_l87e648* node) {
        UnkFanMissileNode_l87e648* it = nullptr;
        UnkFanMissileNode_l87e648* next = head;
        while (next) {
            UnkFanMissileNode_l87e648* prev = it;
            it = next;
            next = it->next;
            if (it == node) {
                if (prev) {
                    prev->next = next;
                    if (tail == node)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                allocator->Free(node);
                break;
            }
        }
        return next;
    }
};

struct UnkFan_l87e648 {
    u8 pad_0x0[0x88];
    UnkFanShape_l87e648* shape;  // 0x88
    u8 pad_0x90[0xa40];
    base::math::Vector3 direction;  // 0xad0
    u8 pad_0xadc[0x34];
    UnkFanMissileList_l87e648 missiles;  // 0xb10
};
static_assert(__builtin_offsetof(UnkFan_l87e648, missiles) == 0xb10, "layout");

// The angle part of the way from one to another.
static inline base::math::Vector3 TurnedAngle_l87e648(const base::math::Vector3& from, const base::math::Vector3& to,
                                                      f32 t) {
    if (t >= 1.0f)
        return to;
    const base::math::Vector3 left = from * (1.0f - t);
    return to * t + left;
}

void fn_710087e648(UnkFan_A4_b74* fan, f32 dt) {
    UnkFan_l87e648* self = reinterpret_cast<UnkFan_l87e648*>(fan);
    if (!self->missiles.count || !self->shape)
        return;
    UnkFanArea_l87e648* area = self->shape->area;
    if (!area)
        return;
    UnkFanMissileNode_l87e648* node = self->missiles.head;
    while (node) {
        node->time += dt;
        UnkFanMissileOwner_l87e648* owner = node->missile->owner;
        const base::math::Vector3 start = owner->transform.GetTranslation();
        const base::math::Vector3 velocity = node->direction * (1.0f - fminf(node->time * node->slow_rate, 1.0f));
        const base::math::Vector3 position = start + velocity * dt;
        owner->transform.SetTranslation(position);
        owner->moved = true;
        if (Length(velocity) < 1000.0f) {
            const f32 side = self->direction.x;
            const f32 yaw = static_cast<f32>((side > 0.0f) - (side < 0.0f)) * -1.5707964f;
            node->turn = fminf(dt * 5.0f + node->turn, 1.0f);
            owner->SetAngle(TurnedAngle_l87e648(node->angle, base::math::Vector3(0.0f, yaw, 0.0f), node->turn), true);
            if (node->turn >= 1.0f) {
                if (void* animation = owner->animation) {
                    if (UnkSendAction(animation, StringCrc64("blownaway", 9), 0xf4061ff25a2163d6, 0,
                                      AllLayers_l87e648().bits)) {
                        fn_7101156a28(node->missile->owner->fx, false, false);
                        node->missile->BlowAway();
                    }
                }
                node = self->missiles.Erase(node);
                continue;
            }
        } else {
            base::math::CVector2D point;
            fn_710007b430(&point, reinterpret_cast<const base::math::CVector3D*>(&position));
            if (!area->vf_0x50(&point)) {
                node->missile->caught = false;
                node = self->missiles.Erase(node);
                continue;
            }
        }
        node = node->next;
    }
}
