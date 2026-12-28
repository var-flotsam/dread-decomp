// Unit 2553 (CGameManager::CTunableGameManager): either clears the current scenario name and the four
// blackboards, or tells the object registered under an id's name about the request's two strings and flags
// the slot the second string selects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2727.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkFileMenu_l191684;
void fn_7101191684(UnkFileMenu_l191684* self, void* source, const CRntString* profile);

// An object registered by name: its flags sit in 0x50-byte slots.
struct UnkNamedObject_ldf7c68 {
    u8 pad_0x0[0x8];
    CRntString name;
    u8 pad_0x38[0x160 - 0x38];
    struct Slot {
        bool flag;
        u8 pad_0x1[0x4f];
    } slots[10];
};
static_assert(__builtin_offsetof(UnkNamedObject_ldf7c68, slots) == 0x160, "layout");

struct UnkNamedNode_ldf7c68 {
    UnkNamedObject_ldf7c68* value;
    UnkNamedNode_ldf7c68* next;
};

// The request's two strings (the second at +0x208).
struct UnkRequestStrings_ldf7c68 {
    CRntString first;
    u8 pad_0x30[0x208 - sizeof(CRntString)];
    CRntString second;
};
static_assert(__builtin_offsetof(UnkRequestStrings_ldf7c68, second) == 0x208, "layout");

struct UnkRequest_ldf7c68 {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u8 pad_0x44[0x14];
    UnkRequestStrings_ldf7c68* strings;  // 0x58
};

struct UnkGameManagerSlots_ldf7c68 {
    u8 pad_0x0[0x478];
    UnkNamedNode_ldf7c68* field_0x478;  // the objects registered by name
    u8 pad_0x480[0x370];
    CRntString field_0x7f0;  // the current scenario
    u8 field_0x820[0x968 - 0x820];
    u8 field_0x968[0xab0 - 0x968];
    u8 field_0xab0[0xbf8 - 0xab0];
    u8 field_0xbf8[0xd40 - 0xbf8];
    u8 field_0xd40[1];
};
static_assert(__builtin_offsetof(UnkGameManagerSlots_ldf7c68, field_0x7f0) == 0x7f0, "layout");
static_assert(__builtin_offsetof(UnkGameManagerSlots_ldf7c68, field_0xd40) == 0xd40, "layout");

// An id's text as the string it is (its pooled data holds a CRntString at +0x10), counting the read.
static inline const CRntString& IdString_ldf7c68(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether two strings are the same, by their keys.
static inline bool Same_ldf7c68(const CRntString& a, const CRntString& b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&a),
                         reinterpret_cast<const UnkCompared_0x30*>(&b));
}

void fn_7100df7c68(UnkGameManager* manager, UnkRequest_ldf7c68* request) {
    auto* self = reinterpret_cast<UnkGameManagerSlots_ldf7c68*>(manager);
    if (request->field_0x40) {
        CRntString none(g_empty_text);
        CRntString_Assign(&self->field_0x7f0, &none);
        fn_7101047ea8(&self->field_0x820);
        reinterpret_cast<CBlackboard*>(self->field_0x968)->vf_0x18();
        reinterpret_cast<CBlackboard*>(self->field_0xab0)->vf_0x18();
        reinterpret_cast<CBlackboard*>(self->field_0xbf8)->vf_0x18();
        reinterpret_cast<CBlackboard*>(self->field_0xd40)->vf_0x18();
        return;
    }
    const CRntString& key = IdString_ldf7c68(GameManagerIdTable().field_0x16a8);
    UnkNamedObject_ldf7c68* found = nullptr;
    for (UnkNamedNode_ldf7c68* n = self->field_0x478; n; n = n->next) {
        if (fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&n->value->name),
                          reinterpret_cast<const UnkCompared_0x30*>(&key))) {
            found = n->value;
            break;
        }
    }
    if (!found)
        return;
    CRntString first(request->strings->first);
    CRntString second(request->strings->second);
    fn_7101191684(reinterpret_cast<UnkFileMenu_l191684*>(found), &first, &second);
    u64 index;
    if (Same_ldf7c68(second, CRntString(IdString_ldf7c68(GameManagerIdTable().field_0x1ca8))))
        index = 1;
    else if (Same_ldf7c68(second, CRntString(IdString_ldf7c68(GameManagerIdTable().field_0x1cb0))))
        index = 5;
    else if (Same_ldf7c68(second, CRntString(IdString_ldf7c68(GameManagerIdTable().field_0x1cb8))))
        index = 9;
    else
        index = 1;
    found->slots[index].flag = true;
}
