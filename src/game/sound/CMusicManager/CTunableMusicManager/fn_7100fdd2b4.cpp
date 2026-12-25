// For every active entry whose target matches the given id, asks the manager to fade it out over
// the given time, or over the entry's own time when the given time is negative.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"
#include "game/sound/CMusicManager.h"

struct UnkStrBody_0x38 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkHandle_7100fdd2b4 {
    UnkStrBody_0x38* field_0x0;
};

struct UnkEntry_0x60_fdd2b4 {
    u8 pad_0x0[0x8];
    f32 field_0x8;
    u8 pad_0xc[0x1c];
    UnkHandle_7100fdd2b4* field_0x28;
    u32 field_0x30;
    u8 pad_0x34[0x2c];
};

struct UnkArray_fdd2b4 {
    UnkEntry_0x60_fdd2b4* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    void Reserve(u32 n);   // fn_7100fddcb4
    void Resize(u32 n);    // fn_7100fde4d8

    UnkEntry_0x60_fdd2b4& operator[](u64 i);
};

inline UnkEntry_0x60_fdd2b4& UnkArray_fdd2b4::operator[](u64 i) {
    if (autoGrow && i >= count) {
        u32 n = capacity;
        if (i >= capacity && step != 0)
            n = ((u32)i / step + 1) * step;
        fn_7100fddcb4(reinterpret_cast<base::global::CRntVector<UnkMusicEntry_0x60>*>(this), n);  // the same array
        fn_7100fde4d8(this, i + 1);
    }
    return data[i];
}

struct UnkStruct_0xd0_fdd2b4 {
    u8 pad_0x0[0xb8];
    UnkArray_fdd2b4 field_0xb8;
};

struct UnkMgr;

struct UnkSoundMgr;

static inline f32 Max(f32 a, f32 b) { return a < b ? b : a; }

void fn_7100fdd2b4(UnkStruct_0xd0_fdd2b4* self, u64* id, f32 time) {
    UnkArray_fdd2b4& arr = self->field_0xb8;
    for (u64 i = 0; i < arr.count; ++i) {
        UnkEntry_0x60_fdd2b4& e = arr.data[i];
        if (e.field_0x30 == 0)
            continue;
        UnkHandle_7100fdd2b4* h = e.field_0x28;
        // Skip the empty path.
        if (h->field_0x0 == reinterpret_cast<UnkStrBody_0x38*>(&g_file_path_pool->empty))
            continue;
        if (h->field_0x0->field_0x30 != *id)
            continue;
        f32 t = time >= 0.0f ? time : arr[i].field_0x8;
        fn_7100108abc(reinterpret_cast<UnkMgr*>(g_unk_7101d4d820), h, 0.2f, Max(t, 0.001f));
    }
}
