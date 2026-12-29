// CAudioComponent unit (tools/tu_map.py): the per-frame update. The component's sounds leave the live
// count while the slots and links are updated, the stopped links are erased, and the sounds left are
// counted back in.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CAudioComponent.h"
#include "game/UnkTU32.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

extern bool g_unk_717270f624;
extern s32 g_unk_717270f620;

struct UnkAudioComponent_l71da58;
struct UnkAudioPlaceComponent_l71ddac;
struct UnkAudioComponent_l71e27c;
void fn_710071da58(UnkAudioComponent_l71da58* self);
void fn_710071ddac(UnkAudioPlaceComponent_l71ddac* self);
void fn_710071e27c(UnkAudioComponent_l71e27c* self, f32 dt);

struct UnkAudioLinkCopy_ovb0015;
void fn_710071f97c(UnkAudioLinkCopy_ovb0015* self, const UnkAudioLinkCopy_ovb0015* other);

// The ids and the preset a link plays, released with fn_7100026f70.
struct UnkPresetLink_l71dfc4 {
    u8 data[0x18];

    ~UnkPresetLink_l71dfc4() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(this)); }
};

// A sound link (0xb0 bytes), copied with fn_710071f97c.
struct UnkAudioLink_l71dfc4 {
    u8 pad_0x0[0x38];
    CStrId id;            // 0x38
    CFilePathStrId path;  // 0x40
    u8 pad_0x48[0x48];
    UnkPresetLink_l71dfc4 asset;  // 0x90
    u8 pad_0xa8[0x1];
    bool stopped;  // 0xa9
    u8 pad_0xaa[0x6];

    inline ~UnkAudioLink_l71dfc4() {}
};
static_assert(sizeof(UnkAudioLink_l71dfc4) == 0xb0, "layout");

// The component's array of sound links (a base::global::CRntVector).
struct UnkAudioLinks_l71dfc4 {
    UnkAudioLink_l71dfc4* data;
    u32 count;
    u32 capacity;

    // Destroys the link at `index` and moves the later ones down.
    void EraseAt(u32 index) {
        if (index < count) {
            data[index].~UnkAudioLink_l71dfc4();
            for (u64 i = index; i < count - 1; ++i) {
                UnkAudioLink_l71dfc4* link = &data[i];
                fn_710071f97c(reinterpret_cast<UnkAudioLinkCopy_ovb0015*>(link),
                              reinterpret_cast<const UnkAudioLinkCopy_ovb0015*>(&link[1]));
                (&data[i])[1].~UnkAudioLink_l71dfc4();
            }
            --count;
        }
    }
};

struct UnkAudioComponent_l71dfc4 {
    u8 pad_0x0[0x50];
    u32 sound_count;  // 0x50
    u8 pad_0x54[0x1c];
    UnkAudioLinks_l71dfc4 links;  // 0x70
    u8 pad_0x80[0x68];
    s32 field_0xe8;
};
static_assert(__builtin_offsetof(UnkAudioComponent_l71dfc4, field_0xe8) == 0xe8, "layout");

void fn_710071dfc4(UnkAudioComponent_l71dfc4* self, f32 dt) {
    g_unk_717270f624 = false;
    u32 playing = self->sound_count;
    s32 live = g_unk_717270f61c - playing;
    g_unk_717270f61c = live < 0 ? 0 : live;

    fn_710071da58(reinterpret_cast<UnkAudioComponent_l71da58*>(self));
    fn_710071ddac(reinterpret_cast<UnkAudioPlaceComponent_l71ddac*>(self));
    fn_710071e27c(reinterpret_cast<UnkAudioComponent_l71e27c*>(self), dt);

    // Drop the stopped links.
    UnkAudioLink_l71dfc4* data = self->links.data;
    UnkAudioLink_l71dfc4* it = data;
    while (data + self->links.count != it) {
        if (it->stopped) {
            u32 index = it - data;
            self->links.EraseAt(index);
            data = self->links.data;
            it = data + index;
        } else {
            ++it;
        }
    }

    g_unk_717270f61c += self->sound_count + self->links.count;
    g_unk_717270f620 += self->field_0xe8;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
