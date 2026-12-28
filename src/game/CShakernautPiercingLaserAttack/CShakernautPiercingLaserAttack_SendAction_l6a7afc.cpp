// CShakernautPiercingLaserAttack's unit: plays an animation id on the attack's animation component (+0x58) in
// mode 2. With `plain` set the id is sent as it is; otherwise the name of the side the attack is on (+0xb0)
// goes in front of it and the joined string's key is sent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkShakernautLaserState_ovb0037;

// The two sides' names.
extern CStrId g_unk_7172705cd8[2] __attribute__((visibility("hidden")));

static inline const CRntString* Address(const CRntString& s) {
    return &s;
}

struct UnkLaserAttack_l6a7afc {
    u8 pad_0x0[0x58];
    void* animation;  // 0x58
    u8 pad_0x60[0x50];
    s32 side;  // 0xb0
};
static_assert(__builtin_offsetof(UnkLaserAttack_l6a7afc, side) == 0xb0, "layout");

void fn_71006a7afc(UnkShakernautLaserState_ovb0037* attack, CStrId id, bool plain) {
    auto* self = reinterpret_cast<UnkLaserAttack_l6a7afc*>(attack);
    if (plain) {
        UnkSendAction(self->animation, id.data->Key(), 0xf4061ff25a2163d6, 2,
                      base::global::timeline::AllLayers().bits);
    } else {
        UnkTunableLine name;
        CRntString_AssignStrId(name.Str(), &id);
        const void* side_id = self->side == 1 ? &g_unk_7172705cd8[0] : &g_unk_7172705cd8[1];
        UnkTunableLine side;
        CRntString_AssignStrId(side.Str(), side_id);
        u64 key;
        fn_7100066630(&key, Address(CRntString_Concat(side.Str(), name.Str())));
        UnkSendAction(self->animation, key, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
    }
}
