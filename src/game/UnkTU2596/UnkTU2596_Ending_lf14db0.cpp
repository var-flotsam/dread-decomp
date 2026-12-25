// Unit 2596: the rewards screen's ending text getter: refreshes the "REWARDS" entry, reads the timer and
// gives the ending celebration text for the known ending kinds, an empty text otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2596.h"
#include "types.h"

using base::global::CRntString;

struct UnkEndingText_lf14db0 {
    u8 raw[0x20];
    explicit UnkEndingText_lf14db0(const char* str) {
        fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str);
    }
};

static inline u8* Timer() {
    u8* t = g_unk_71726bc558;
    if (!t) {
        t = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(t);
        g_unk_71726bc558 = t;
    }
    return t;
}

UnkEndingText_lf14db0 fn_7100f14db0() {
    fn_7100deab70(g_unk_7101d47310, CRntString("REWARDS"));
    switch (fn_7100f14e80()) {
    case 0:
        fn_7100ec73b4(Timer());
        return UnkEndingText_lf14db0("#GUI_ENDING_CELEBRATION");
    case 1:
        fn_7100ec73b4(Timer());
        return UnkEndingText_lf14db0("#GUI_ENDING_CELEBRATION");
    case 2:
        fn_7100ec73b4(Timer());
        return UnkEndingText_lf14db0("#GUI_ENDING_CELEBRATION");
    case 3:
        fn_7100ec73b4(Timer());
        return UnkEndingText_lf14db0("#GUI_ENDING_CELEBRATION");
    }
    return UnkEndingText_lf14db0(g_empty_text);
}
