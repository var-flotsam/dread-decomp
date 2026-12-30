// A destructor in the CCharClassEmmyValveComponent unit (tools/tu_map.py unit 1212): a record of a
// string id (+0x8) and a string-id table (+0x10, base/UnkStrIdTable.h). The table is reset
// (fn_71004f11f8) and its two arrays freed, then the id is released, as the same members are in
// src/game/CUsableComponent/fn_7100a9e6bc.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlackboardIdList.h"

struct UnkValveRecord_b44a2;

void fn_71007b4578(UnkValveRecord_b44a2* self) {
    reinterpret_cast<UnkBlackboardIdList*>(self)->~UnkBlackboardIdList();
}
