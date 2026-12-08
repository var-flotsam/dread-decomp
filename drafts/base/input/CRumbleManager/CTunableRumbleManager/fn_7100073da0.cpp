#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "types.h"
#include "base/UnkAssetResRef.h"
#include "base/global/CRntVector.h"
#include "game/operator_new.h"
#include "base/UnkHandle.h"
#include "base/snd/UnkSoundVoice2.h"

struct UnkFileHashMap;
struct FileKey;
struct UnkHandleTarget;

void* fn_71000741d4(UnkFileHashMap* m, const FileKey* key);

// The string data a file-path id points at: the two hash words.
struct UnkStrData_7100073da0 {
    u8 pad_0x0[0x30];
    u32 field_0x30;  // 0x30
    u32 field_0x34;  // 0x34
};

// A loaded rumble file: its counted resource and its path id.
struct UnkRumbleFile_7100073da0 {
    base::core::CAsset* field_0x0;  // 0x0
    u8 pad_0x8[0x10];
    UnkStrData_7100073da0* field_0x18;  // 0x18
};

struct UnkRumbleEffect_7100073da0 {
    u8 pad_0x0[0x68];
    UnkRumbleFile_7100073da0* field_0x68;  // 0x68
    u8 pad_0x70[0x2c];
    bool field_0x9c;  // 0x9c
};

struct Unk2_7100073da0 {
    UnkStrData_7100073da0* field_0x0;  // 0x0
    u8 pad_0x8[0x18];
    Unk2_7100073da0* field_0x20;  // 0x20
};

struct UnkFileMap_7100073da0 {
    u8 pad_0x0[0x10];
    Unk2_7100073da0** field_0x10;  // 0x10
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
};

struct UnkEffectPool_7100073da0 {
    u8 pad_0x0[0x28];
};

struct Unk5_7100073da0 {
    u8 pad_0x0[0x8];
    u64 field_0x8;  // 0x8
};

struct Unk7_7100073da0 {
    u8 pad_0x0[0x20d0];
    UnkFileMap_7100073da0 field_0x20d0;  // 0x20d0
    u8 pad_0x20f0[0x2158 - 0x20f0];
    base::global::CRntVector<UnkRumbleEffect_7100073da0*> field_0x2158;  // 0x2158
    u8 pad_0x2180[0x10];
    UnkEffectPool_7100073da0 field_0x2190;  // 0x2190
    base::global::CRntVector<Unk5_7100073da0> field_0x21b8;  // 0x21b8
    u64 field_0x21e0;  // 0x21e0
};

void fn_7100070548(Unk7_7100073da0* self, UnkRumbleEffect_7100073da0* effect);
void fn_7100071e9c(UnkRumbleEffect_7100073da0* self);

// The node of the file map whose key is *key, or null.
static inline Unk2_7100073da0* FindFile(UnkFileMap_7100073da0* m, UnkStrData_7100073da0* const* key) {
    if (m->field_0x18 == 0)
        return nullptr;
    UnkStrData_7100073da0* k = *key;
    u32 h = k->field_0x30 ^ k->field_0x34;
    u32 i = h % m->field_0x1c;
    Unk2_7100073da0** slot = m->field_0x10 + i;
    if (!slot)
        return nullptr;
    for (Unk2_7100073da0* n = *slot; n; n = n->field_0x20) {
        if (n->field_0x0 == k)
            return n;
    }
    return nullptr;
}

bool fn_7100073da0(Unk7_7100073da0* self, UnkRumbleEffect_7100073da0* effect) {
    if (!effect)
        return false;
    bool found = false;
    for (u32 i = 0; i < self->field_0x2158.count; ++i) {
        if (self->field_0x2158.data[i] == effect) {
            found = true;
            break;
        }
    }
    if (!found)
        return false;
    if (effect->field_0x9c) {
        UnkRumbleFile_7100073da0* file = effect->field_0x68;
        if (FindFile(&self->field_0x20d0, &file->field_0x18)) {
            base::core::CAsset* res = file->field_0x0;
            if (--res->ref_count == 0) {
                fn_710001737c(res);
                fn_71000741d4(reinterpret_cast<UnkFileHashMap*>(&self->field_0x20d0),
                              reinterpret_cast<const FileKey*>(&file->field_0x18));
                GetDefaultAllocator()->Free(file);
            }
        }
        fn_7100070548(self, effect);
        fn_7100071e9c(effect);
    }
    self->field_0x2158.Remove(effect);
    UnkVoicePool_b56* pool = reinterpret_cast<UnkVoicePool_b56*>(&self->field_0x2190);
    UnkSoundVoice2_b56* voice = reinterpret_cast<UnkSoundVoice2_b56*>(effect);
    u64 index = BlockFreeList_IndexOf(pool, voice);
    Unk5_7100073da0* slot = reinterpret_cast<Unk5_7100073da0*>(fn_7100075b9c(&self->field_0x21b8, index));
    ++slot->field_0x8;
    BlockFreeList_Push(pool, voice);
    ++self->field_0x21e0;
    return true;
}
