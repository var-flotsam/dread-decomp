#pragma once

// UnkTU883: functions and globals of this translation unit that other files use (tools/tu_map.py unit 883,
// 0x71005ba094-0x71005c49d0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkHydrogigaAI_b57a3;
struct UnkActorWith_b0166;
struct UnkHydrogigaAI_b0166;
struct UnkCallback_ac3184;
struct UnkZiplineRailPart_b49;
struct UnkCollisionContainer;
struct UnkTable_926874;
struct UnkTimelineComponent;
struct UnkWorld;

// The collider a hit landed on: its group name at +0x20.
struct UnkHydrogigaHitCollider_l5bf3cc {
    u8 pad_0x0[0x20];
    base::global::CStrId group;
};

struct UnkHydrogigaHit_l5bf3cc {
    u8 pad_0x0[0x60];
    UnkHydrogigaHitCollider_l5bf3cc* collider;  // +0x60
    u8 pad_0x68[0x4c];
    u32 flags;  // +0xb4
    u8 pad_0xb8[0x40];
    f32 damage;  // +0xf8
};

// CCharClassHydrogigaAIComponent: its damage factor tables.
struct UnkHydrogigaCharClass_l5bf3cc {
    u8 pad_0x0[0x564];
    bool clear_on_hit;  // +0x564
    u8 pad_0x565[0x578 - 0x565];
    u8 field_0x578[0x658 - 0x578];
    u8 field_0x658[0x6c8 - 0x658];
    u8 field_0x6c8[0x8];
};

struct UnkHydrogigaOwner_l5bf3cc {
    u8 pad_0x0[0x220];
    void* field_0x220;
    u8 pad_0x228[0x58];
    UnkWorld* world;             // +0x280
    UnkTable_926874* materials;  // +0x288
    u8 pad_0x290[0x10];
    UnkCollisionContainer* colliders;  // +0x2a0
    u8 pad_0x2a8[0x40];
    UnkTimelineComponent* timeline;  // +0x2e8
};
static_assert(__builtin_offsetof(UnkHydrogigaOwner_l5bf3cc, timeline) == 0x2e8, "layout");

// A part's timer and name.
struct UnkHydrogigaTimer_l5bf75c {
    f32 time;
    u8 pad_0x4[0x44];
    base::global::CStrId name;  // +0x48
    u8 pad_0x50[8];
};
static_assert(sizeof(UnkHydrogigaTimer_l5bf75c) == 0x58, "layout");

using UnkHydrogigaTimers_l5bf75c =
    base::global::CRntSmallDictionary<base::global::CStrId, UnkHydrogigaTimer_l5bf75c>;

struct UnkHydrogigaAI_l5bf3cc {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_l5bf3cc* owner;  // +0x30
    u8 pad_0x38[0x149a0 - 0x38];
    UnkHydrogigaCharClass_l5bf3cc* char_class;  // +0x149a0
    u8 pad_0x149a8[0x14];
    f32 field_0x149bc;
    bool field_0x149c0;
    u8 pad_0x149c1[0xf];
    f32 field_0x149d0;
    u8 pad_0x149d4[4];
    f32 field_0x149d8;
    u8 pad_0x149dc[4];
    UnkHydrogigaTimers_l5bf75c timers;  // +0x149e0

    // Whether the part has a timer.
    bool HasTimer(const base::global::CStrId& part) { return timers.Find(part) != timers.End(); }
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bf3cc, timers) == 0x149e0, "layout");

void fn_71005c41bc(void*, UnkCallback_ac3184*);  // Registers.
UnkZiplineRailPart_b49* fn_71005c3084(void* object);
void fn_71005c4828(void*, void**);  // Unregisters.
extern base::global::CStrId g_unk_71726eb440 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726eb450 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726eb458 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726eb460 __attribute__((visibility("hidden")));
char* fn_71005c1008(u64 id);
extern void* g_unk_7101a50bc0[];
extern void* g_unk_7101a51460[];
extern void* g_unk_7101a514b8[];
extern void* const g_unk_71726eb438 __attribute__((visibility("hidden")));
void fn_71005c18dc(UnkHydrogigaAI_b0166* self, UnkActorWith_b0166* actor);
char* fn_71005c4824(char* p0, char* p1, char* p2);
s32 fn_71005c0f2c(UnkHydrogigaAI_b57a3* self);
bool fn_71005bf75c(UnkHydrogigaAI_l5bf3cc* self, UnkHydrogigaHit_l5bf3cc* hit);
