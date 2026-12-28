// UnkTU277: true when every condition of a list holds for the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkConditionList_b0235.h"
#include "game/UnkCondition_b0235.h"
#include "types.h"

struct UnkMapOwnerA_A1b71;

char* fn_71001ef008(char* p0, char* p1, char* p2);
bool fn_71001efbec(char* p0, char* p1);

bool fn_71001f9e8c(void* value, UnkMapOwnerA_A1b71* owner_) {
    auto* list = static_cast<UnkConditionList_b0235*>(value);
    char* owner = reinterpret_cast<char*>(owner_);
    if (list->count == 0)
        return true;
    for (UnkCondition_b0235* c = list->data; c != list->data + list->count; ++c) {
        u8 ok = 0;
        if (c->kind == 1) {
            fn_71001ef008(owner, reinterpret_cast<char*>(c->key), reinterpret_cast<char*>(&ok));
        } else {
            u64 key = c->key;
            ok = fn_71001efbec(owner, reinterpret_cast<char*>(&key));
        }
        if (!ok)
            return false;
    }
    return true;
}
