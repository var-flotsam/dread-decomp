// Unit 280: builds an entry from a description (a content object picked by the description's kind, wrapped in
// a 0x148-byte entry) and appends it to a vector, unless an entry with the same key is already there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "game/UnkEntry_l1fc1c4.h"
#include "game/UnkSceneLayerDesc.h"
#include "types.h"

struct UnkRectOwner_ovb0061;
struct UnkRectParent_ovb0061;

struct UnkContent_l1fc1c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Activate();
};

// The manager starts with its vector of entries (src/engine/scene/CSceneManager.cpp).
struct UnkSceneManager;

struct UnkContent_l21033c;
void fn_710021033c(UnkContent_l21033c* self, u32 id, bool large, bool with_helpers);
char* fn_710020e2fc(char* p0, u32 p1, bool p2);
char* fn_710020dfbc(char* p0, u32 p1);
char* fn_710020f13c(char* p0, u32 p1);
char* fn_710020ffbc(char* p0);
void fn_71001ffb38(UnkRectOwner_ovb0061* self, u32 a, UnkRectParent_ovb0061* parent, u32 b, bool flag);
void fn_71001ffea4(UnkEntry_l1fc1c4* self);

bool fn_71001fc1c4(UnkSceneManager* self, const UnkSceneLayerDesc* desc) {
    auto* entries = reinterpret_cast<base::global::CRntVector<UnkEntry_l1fc1c4*>*>(self);
    const u32 key = desc->index;
    for (UnkEntry_l1fc1c4* existing : *entries) {
        if (existing->key == key)
            return false;
    }

    UnkContent_l1fc1c4* content;
    switch (desc->field_0x4) {
    case 0:
        content = static_cast<UnkContent_l1fc1c4*>(AllocateObject(0x138, 0x39));
        fn_710021033c(reinterpret_cast<UnkContent_l21033c*>(content), desc->field_0x0, false, false);
        break;
    case 1:
        content = static_cast<UnkContent_l1fc1c4*>(AllocateObject(0x138, 0x39));
        fn_710021033c(reinterpret_cast<UnkContent_l21033c*>(content), desc->field_0x0, true, true);
        break;
    case 2:
        content = static_cast<UnkContent_l1fc1c4*>(AllocateObject(0x78, 0x39));
        fn_710020e2fc(reinterpret_cast<char*>(content), desc->field_0x0,true);
        break;
    case 3:
        content = static_cast<UnkContent_l1fc1c4*>(AllocateObject(0x20, 0x39));
        fn_710020dfbc(reinterpret_cast<char*>(content), desc->field_0x0);
        break;
    case 4:
        content = static_cast<UnkContent_l1fc1c4*>(AllocateObject(0x20, 0x39));
        fn_710020f13c(reinterpret_cast<char*>(content), desc->field_0x0);
        break;
    case 5:
        content = static_cast<UnkContent_l1fc1c4*>(AllocateObject(0x40, 0x39));
        fn_710020ffbc(reinterpret_cast<char*>(content));
        break;
    default:
        return false;
    }
    if (!content)
        return false;
    content->Activate();

    auto* entry = static_cast<UnkEntry_l1fc1c4*>(AllocateObject(0x148, 0x39));
    fn_71001ffb38(reinterpret_cast<UnkRectOwner_ovb0061*>(entry), desc->index,
                  reinterpret_cast<UnkRectParent_ovb0061*>(content), desc->mask, desc->field_0x10);
    UnkItem* item = reinterpret_cast<UnkItem*>(entry);
    fn_710020014c(item, desc->field_0x14);
    fn_7100200138(item, desc->field_0x13);
    fn_7100202d44(item, desc->field_0x15);
    const u8 flags17 = desc->field_0x17;
    const u8 flags16 = desc->field_0x16;
    entry->field_0x143 = flags17;
    entry->field_0x144 = flags16;
    fn_71001ffea4(entry);
    entries->PushBack(entry);
    return true;
}
