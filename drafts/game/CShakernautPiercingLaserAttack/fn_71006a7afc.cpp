// CShakernautPiercingLaserAttack's unit: plays an animation id on the attack's animation component (+0x58)
// in mode 2. With `plain` set the id is sent as it is; otherwise it is prefixed with the facing side's
// name (one of two ids, chosen by +0xb0) and the joined string's key is sent. Names and layouts are
// placeholders.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU57.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The ids of the two sides' names, picked by the side the attack faces.
extern CStrId g_unk_7172705cd8[2] __attribute__((visibility("hidden")));

static inline const CRntString* Address(const CRntString& s) {
    return &s;
}

struct UnkShakernautLaserPlay_l6a7afc {
    u8 pad_0x0[0x58];
    void* animation;  // 0x58
    u8 pad_0x60[0x50];
    s32 side;  // 0xb0
};
static_assert(__builtin_offsetof(UnkShakernautLaserPlay_l6a7afc, side) == 0xb0, "layout");

void fn_71006a7afc(UnkShakernautLaserPlay_l6a7afc* self, CStrId id, bool plain) {
    if (plain) {
        u64 hash_plain = id.data->Key();
        void* animation_plain = self->animation;
        UnkSendAction(animation_plain, hash_plain, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
    } else {
        UnkTunableLine name;
        CRntString_AssignStrId(name.Str(), &id);
        const CStrId* side_id = self->side == 1 ? &g_unk_7172705cd8[0] : &g_unk_7172705cd8[1];
        UnkTunableLine side;
        CRntString_AssignStrId(side.Str(), side_id);
        u64 hash;
        fn_7100066630(&hash, Address(CRntString_Concat(side.Str(), name.Str())));
        void* animation = self->animation;
        u64 key = hash;
        UnkSendAction(animation, key, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
    }
}
