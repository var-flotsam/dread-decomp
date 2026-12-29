// Unit 665 (CChozoCommanderAIComponent's neighbours): calls a bound handler with a copy of a message
// (a word, a string id and a list of string ids) passed by value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "game/UnkIdList_l457274.h"
#include "types.h"

struct UnkMsg_l457274 {
    u32 field_0x0;
    base::UnkPooledStrId<g_string_pool> id;  // 0x8
    UnkIdList_l457274 ids;                      // 0x10
};
static_assert(sizeof(UnkMsg_l457274) == 0x38, "UnkMsg_l457274 layout");

struct UnkMsgHandler_l457274 {
    void* context;
    u32 (*fn)(void* context, UnkMsg_l457274 msg);
};

u32 fn_7100457274(UnkMsgHandler_l457274* handler, const UnkMsg_l457274& msg) {
    return handler->fn(handler->context, msg);
}
