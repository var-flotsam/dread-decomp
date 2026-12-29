#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/DamageRequest.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRequest;

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l4697e8 {
    void** vtable;
    alignas(DamageRequest) u8 damage[sizeof(DamageRequest)];  // 0x8
    bool field_0x108;
    u32 kind;  // 0x10c
    bool field_0x110;
    base::math::Vector3 position;  // 0x114
    bool field_0x120;
    f32 radius;  // 0x124
    f32 field_0x128;
    f32 angle;  // 0x12c
    f32 field_0x130;
    f32 field_0x134;
    bool field_0x138;
    base::global::StringPoolEntry* field_0x140;
    bool field_0x148;
    bool field_0x149;
    base::global::StringPoolEntry* field_0x150;
    base::UnkNamedEntry field_0x158;
    WeakHandle* owner;                 // 0x188
    bool tinted;                       // 0x190
    base::math::CVector4D color;       // 0x194
    bool field_0x1a4;
    f32 field_0x1a8;
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    bool field_0x1b8;
    u8 pad_0x1b9[0x7];
    bool field_0x1c0;
    f32 field_0x1c4;
    f32 speed;      // 0x1c8
    f32 direction;  // 0x1cc
    f32 field_0x1d0;
    f32 field_0x1d4;
    base::global::StringPoolEntry* path;  // 0x1d8: a file path id
    f32 field_0x1e0;
    base::math::Vector3 rotation;  // 0x1e4
    f32 field_0x1f0;
    f32 field_0x1f4;
    f32 field_0x1f8;
    bool field_0x1fc;
    f32 field_0x200;
    bool field_0x204;
    f32 field_0x208;

    UnkShockWaveDesc_l4697e8() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l4697e8() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    // The string ids live in the description, which its own constructor and destructor manage.
    base::global::CStrId& Name() { return reinterpret_cast<base::global::CStrId&>(name); }
    base::global::CFilePathStrId& Path() { return reinterpret_cast<base::global::CFilePathStrId&>(path); }
    DamageRequest& Damage() { return reinterpret_cast<DamageRequest&>(damage); }
    UnkRequest* Request() { return reinterpret_cast<UnkRequest*>(damage); }
};
static_assert(sizeof(UnkShockWaveDesc_l4697e8) == 0x210, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l4697e8, field_0x108) == 0x108, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l4697e8, field_0x158) == 0x158, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l4697e8, name) == 0x1b0, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l4697e8, path) == 0x1d8, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l4697e8, field_0x208) == 0x208, "");
