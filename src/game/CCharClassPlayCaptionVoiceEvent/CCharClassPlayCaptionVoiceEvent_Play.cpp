// CCharClassPlayCaptionVoiceEvent (unit 1825 of tools/tu_map.py, the name from reflection): plays
// the event's caption (the string id at +0x10, a float at +0x18 and three flags at +0x1c..+0x1e)
// through the global caption player (0x40 bytes, created on first use).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU2728.h"
#include "types.h"

struct UnkCaptionId;
bool fn_7101192838(void* player, UnkCaptionId* caption, bool a, bool b, bool c, f32 value);

struct UnkCaptionVoiceEvent {
    u8 unk_0x0[0x10];
    u8 caption[0x8];
    f32 value;
    bool a;
    bool b;
    bool c;
};

void CCharClassPlayCaptionVoiceEvent_PlayCaptionVoice(UnkCaptionVoiceEvent* self) {
    void* player = g_unk_7172758b20;
    if (!player) {
        player = AllocateObject(0x40, 0x3f);
        fn_7101192628(player);
        g_unk_7172758b20 = player;
    }
    fn_7101192838(player, reinterpret_cast<UnkCaptionId*>(self->caption), self->a, self->b, self->c, self->value);
}
