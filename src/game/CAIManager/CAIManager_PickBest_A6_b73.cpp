// CAIManager's unit (tools/tu_map.py; the name from reflection): the packed list at +8 (u32 count,
// then pointers from +0xc) is scanned for the highest fn_710054ac7c score among entries whose
// object (+0x10) has its byte at +0x14b80 set and whose time stamp at +0x14b94 is no older than the
// frame clock's (+0x2c of the frame source, within FLT_EPSILON). The winner's score goes to
// fn_7100dae6dc twice: with the game manager's fn_7100defcd4 result, then with the target of its
// handle at +0x29a0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkGfxFrameSource.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkOwner;

namespace {

struct UnkScored_A6b73 {
    u8 pad_0x0[0x10];
    char* object;  // 0x10

    char* Get() { return this ? object : nullptr; }
};

}  // namespace

s32 fn_710054ac7c(char* object);
struct UnkDetectList_ldae6dc;
struct UnkDetectOwner_ldae6dc;
void fn_7100dae6dc(UnkDetectList_ldae6dc* list, s32 level, UnkDetectOwner_ldae6dc* owner);

void fn_7100dada0c(char* self) {
    UnkEmmyList_b55& list = reinterpret_cast<UnkEmmyRegistry_b55*>(self)->field_0x8;
    s32 best = 0;
    u64 bytes = (u64)list.count * 8;
    asm("" : "+r"(bytes));  // the original counts the byte size down
    UnkScored_A6b73** it = reinterpret_cast<UnkScored_A6b73**>(list.storage);
    for (; bytes; ++it, bytes -= 8) {
        if (!(*it)->object[0x14b80])
            continue;
        if (fn_710054ac7c((*it)->Get()) <= best)
            continue;
        float now = g_unk_7101d47328->field_0x2c;
        if (now - *reinterpret_cast<float*>((*it)->object + 0x14b94) <= 1.1920929e-7f)
            best = fn_710054ac7c((*it)->Get());
    }
    auto* detected = reinterpret_cast<UnkDetectList_ldae6dc*>(self);
    fn_7100dae6dc(detected, best, reinterpret_cast<UnkDetectOwner_ldae6dc*>(fn_7100defcd4(g_unk_7101d47310)));
    WeakHandle* handle = g_unk_7101d47310->field_0x29a0;
    fn_7100dae6dc(detected, best, reinterpret_cast<UnkDetectOwner_ldae6dc*>(handle ? handle->target : nullptr));
}
