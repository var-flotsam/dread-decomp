// Unit 2553 (CGameManager::CTunableGameManager): either clears the current scenario name and the four
// blackboards, or finds the object registered under the id table's name, tells it about the request's two
// strings and flags the slot the request's first string selects. Names and layouts are placeholders.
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
    CBlackboard field_0x820;
    u8 pad_0x910[0x58];
    u8 field_0x968[sizeof(CBlackboard)];
    u8 pad_0xa58[0x58];
    u8 field_0xab0[sizeof(CBlackboard)];
    u8 pad_0xba0[0x58];
    u8 field_0xbf8[sizeof(CBlackboard)];
    u8 pad_0xce8[0x58];
    u8 field_0xd40[sizeof(CBlackboard)];
};
static_assert(__builtin_offsetof(UnkGameManagerSlots_ldf7c68, field_0x7f0) == 0x7f0, "layout");
static_assert(__builtin_offsetof(UnkGameManagerSlots_ldf7c68, field_0xd40) == 0xd40, "layout");

void fn_7101191684(UnkNamedObject* self, const CRntString& first, const CRntString& second);

// An id's text as the string it is (its pooled data holds a CRntString at +0x10), counting the read.
static inline const CRntString& IdString_ldf7c68(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether `text` is the text of `id`.
static inline bool IsId_ldf7c68(const CRntString& text, const CStrId& id) {
    CRntString name(IdString_ldf7c68(id));
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&text),
                         reinterpret_cast<const UnkCompared_0x30*>(&name));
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
    fn_7101191684(reinterpret_cast<UnkNamedObject*>(found), first, second);
    u64 index = 1;
    bool match;
    {
        CRntString name(IdString_ldf7c68(GameManagerIdTable().field_0x1ca8));
        match = fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&second),
                              reinterpret_cast<const UnkCompared_0x30*>(&name));
    }
    if (!match) {
        {
            CRntString name(IdString_ldf7c68(GameManagerIdTable().field_0x1cb0));
            match = fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&second),
                                  reinterpret_cast<const UnkCompared_0x30*>(&name));
        }
        if (match) {
            index = 5;
        } else {
            CRntString name(IdString_ldf7c68(GameManagerIdTable().field_0x1cb8));
            match = fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&second),
                                  reinterpret_cast<const UnkCompared_0x30*>(&name));
            if (match)
                index = 9;
        }
    }
    found->slots[index].flag = true;
}
