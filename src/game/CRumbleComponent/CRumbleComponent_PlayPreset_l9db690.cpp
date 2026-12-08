// CRumbleComponent's unit (tools/tu_map.py): plays the rumble of an audio preset at a position,
// filling the rumble's parameters from the preset (fn_71009dae9c) and starting it, named or not.
// Names and layouts are placeholders.
#include <cstdint>

#include "base/UnkNoArg.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CRumbleComponent.h"
#include "game/UnkHandle.h"
#include "game/UnkHyperBeamEffectHandle.h"
#include "game/UnkTU50.h"
#include "reflected/sound/CAudioPreset.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct CRumbleComponent;
struct UnkHyperBeamEffectDesc;
struct UnkSoundDef;
struct UnkRumbleDesc_l9dae9c;

// Three floats assigned one by one (a defaulted copy constructor).
struct UnkRumbleOffset_l9db690 {
    f32 x, y, z;
    UnkRumbleOffset_l9db690(const CVector3D& v) : x(v.x), y(v.y), z(v.z) {}
    UnkRumbleOffset_l9db690& operator=(const UnkRumbleOffset_l9db690& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A file-path id (pool g_file_path_pool) whose count is a plain int.
struct UnkRumblePath_l9db690 {
    StringPoolEntry* data;

    explicit UnkRumblePath_l9db690(const base::global::FilePathStrIdBase& other) : data(other.data) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkRumblePath_l9db690() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// What a rumble is played from.
struct UnkRumbleDesc_l9db690 {
    UnkRumblePath_l9db690 path;
    u64 field_0x8;
    u32 kind;  // 0x10
    UnkRumbleOffset_l9db690 offset;  // 0x14
    f32 field_0x20[4];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    bool field_0x40;
    bool field_0x41;

    UnkRumbleDesc_l9db690()
        : path(g_empty_file_path_id), field_0x8(0), kind(0x7fffffff), offset(g_unk_710164779c),
          field_0x20{0.0f, 0.0f, 1.0f, 1.0f}, field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(false), field_0x41(false) {}
};

// The part of an audio preset the rumble reads.
struct UnkAudioPreset_l9db690 {
    u8 pad_0x0[0x60];
    CStrId name;  // 0x60
    u8 pad_0x68[0x55d];
    bool named;  // 0x5c5
    bool flag_a;  // 0x5c6
    bool flag_b;  // 0x5c7
};

// A reference to a preset: its id, its file and the loaded object.
struct UnkPresetRef_l9db690 {
    CStrId id;
    CFilePathStrId path;
    ReflectedObject* object;
};

UnkHandle fn_71009db690(CRumbleComponent* self, void* a, void* b, void* c, u32 index) {
    const UnkPresetRef_l9db690* ref = static_cast<const UnkPresetRef_l9db690*>(a);
    f32* scales = static_cast<f32*>(c);
    UnkRumbleDesc_l9db690 desc;
    if (ref->id.data == &g_string_pool->empty || ref->path.data == &g_file_path_pool->empty)
        return g_unk_7101d586c0;
    ReflectedObject* object = ref->object;
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), sound::CAudioPreset::refl_GetClass()))
        return g_unk_7101d586c0;
    UnkAudioPreset_l9db690* preset = reinterpret_cast<UnkAudioPreset_l9db690*>(object);

    // fn_71009dae9c does not read its first argument (src/game/CRumbleComponent/).
    using FillFn = void (*)(UnkNoArg, UnkAudioPreset_l9db690*, f32*, u32, UnkRumbleDesc_l9db690*);
    reinterpret_cast<FillFn>(&fn_71009dae9c)(UnkNoArg(), preset, scales, index, &desc);
    desc.offset = *static_cast<const UnkRumbleOffset_l9db690*>(b);
    if (preset->named) {
        UnkHyperBeamEffectHandle handle =
            fn_71009da8f4(self, reinterpret_cast<const UnkHyperBeamEffectDesc*>(&desc), &preset->name,
                          preset->flag_a, preset->flag_b, false);
        return reinterpret_cast<const UnkHandle&>(handle);
    }
    // fn_71009dacbc is given a third flag it does not read (src/game/CRumbleComponent.cpp).
    using PlayFn = UnkHandle (*)(CRumbleComponent*, const UnkRumbleParams*, bool, bool, bool);
    return reinterpret_cast<PlayFn>(&fn_71009dacbc)(self, reinterpret_cast<const UnkRumbleParams*>(&desc),
                                                   preset->flag_a, preset->flag_b, false);
}
