// Copies of fn_7100331700 (src/game/CAbilityShinespark/fn_7100331700.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_710081cad8, fn_71008da4f0, fn_710097e418, fn_710098caac, fn_7100700d58, fn_71007bafa8.
// Destructor of an array of records (count at +0x8, each record 0x48 bytes starting at +0xc and
// holding two reference-counted pointers at its start): sets its vtable, releases both pointers of
// every record and empties the array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CDroppableComponent.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkHitRecordList.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU1376.h"
#include "game_s2/WeakHandle.h"

extern void* g_unk_7101a86478[];
extern void* g_unk_7101a85cd8[];

struct UnkSelf_81cad8;  // a UnkHitRecordList

static inline void Release(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

void fn_710081cad8(UnkSelf_81cad8* self) {
    auto* list = reinterpret_cast<UnkHitRecordList*>(self);
    list->vtable = g_unk_7101a75548 + 2;
    for (u64 i = 0; i < list->field_0x8; i++) {
        Release(list->field_0xc[i].field_0x8);
        Release(list->field_0xc[i].field_0x0);
    }
    list->field_0x8 = 0;
}

void fn_71008da4f0(UnkSelf_81cad8* self) {
    auto* list = reinterpret_cast<UnkHitRecordList*>(self);
    list->vtable = g_unk_7101a7eae0 + 2;
    for (u64 i = 0; i < list->field_0x8; i++) {
        Release(list->field_0xc[i].field_0x8);
        Release(list->field_0xc[i].field_0x0);
    }
    list->field_0x8 = 0;
}

void fn_710097e418(UnkSelf_81cad8* self) {
    auto* list = reinterpret_cast<UnkHitRecordList*>(self);
    list->vtable = g_unk_7101a85cd8 + 2;
    for (u64 i = 0; i < list->field_0x8; i++) {
        Release(list->field_0xc[i].field_0x8);
        Release(list->field_0xc[i].field_0x0);
    }
    list->field_0x8 = 0;
}

void fn_710098caac(UnkSelf_81cad8* self) {
    auto* list = reinterpret_cast<UnkHitRecordList*>(self);
    list->vtable = g_unk_7101a86478 + 2;
    for (u64 i = 0; i < list->field_0x8; i++) {
        Release(list->field_0xc[i].field_0x8);
        Release(list->field_0xc[i].field_0x0);
    }
    list->field_0x8 = 0;
}

void fn_7100700d58(UnkSelf_81cad8* self) {
    auto* list = reinterpret_cast<UnkHitRecordList*>(self);
    list->vtable = g_unk_7101a6ba70 + 2;
    for (u64 i = 0; i < list->field_0x8; i++) {
        Release(list->field_0xc[i].field_0x8);
        Release(list->field_0xc[i].field_0x0);
    }
    list->field_0x8 = 0;
}

void fn_71007bafa8(UnkSelf_81cad8* self) {
    auto* list = reinterpret_cast<UnkHitRecordList*>(self);
    list->vtable = g_unk_7101a70eb0 + 2;
    for (u64 i = 0; i < list->field_0x8; i++) {
        Release(list->field_0xc[i].field_0x8);
        Release(list->field_0xc[i].field_0x0);
    }
    list->field_0x8 = 0;
}
