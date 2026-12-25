// Unit 2596: the rewards screen's play time text: refreshes the "REWARDS" entry and gives the timer's value as
// "HH:MM:SS" wide text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "types.h"

using base::global::CRntString;

extern "C" int sprintf(char* buf, const char* fmt, ...);

static inline u8* Timer() {
    u8* t = g_unk_71726bc558;
    if (!t) {
        t = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(t);
        g_unk_71726bc558 = t;
    }
    return t;
}

// Writes a time in seconds as "HH:MM:SS", capped at 999:59:59.
static inline void FormatTime(char* buf, f32 time) {
    u32 secs = (u32)time;
    const u16 rest = secs % 3600;
    const u32 hours = secs > 0x36ee7f ? 999 : secs / 3600;
    const u32 minutes = secs > 0x36ee7f ? 59 : rest / 60;
    const u32 seconds = secs > 0x36ee7f ? 59 : rest % 60;
    sprintf(buf, "%02u:%02u:%02u", hours, minutes, seconds);
}

UnkWideStr_0x20 fn_7100f14b90() {
    fn_7100deab70(g_unk_7101d47310, CRntString("REWARDS"));
    UnkWideStr_0x20 result;
    char buf[0x80];
    FormatTime(buf, fn_7100ec73b4(Timer()));
    fn_7100066b38(&result, buf);
    return result;
}
