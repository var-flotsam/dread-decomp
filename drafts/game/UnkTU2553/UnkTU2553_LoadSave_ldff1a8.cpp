// Unit 2553 (CGameManager::CTunableGameManager): loads a game from save data: falls back to the default
// scenario name, copies the blackboards, runs the loader over the save and, when asked, switches to the INGAME
// mode and calls the script. Only the main path is written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkPtrList.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2768.h"
#include "types.h"
#include "../../../src/game_aca57c/UnkBufferString.h"

using base::global::CRntString;

void fn_7100fc71ac(void* loader);
void fn_7100fc7920(void* loader, u32 kind, const CRntString& name, void* source, UnkPtrList* list, bool flag, void* a,
                   const CRntString& b, const CRntString& c, const CRntString& d, const CRntString& e);
void fn_7100dfe36c(UnkGameManager* self);

struct UnkListener_ldff1a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
};

struct UnkSaveManager_ldff1a8 {
    u8 pad_0x0[0x498];
    u8 field_0x498[8];
    u8 pad_0x4a0[0x5c8 - 0x4a0];
    bool field_0x5c8;
    u8 pad_0x5c9[7];
    CRntString field_0x5d0;
    u64 field_0x600;
    u8 pad_0x608[0x7f0 - 0x608];
    CRntString field_0x7f0;
    u8 pad_0x820[0x820 - 0x820];
    CBlackboard field_0x820;
};

static inline UnkUserDataOwner* UserData() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

s32 fn_7100dff1a8(UnkGameManager* manager, const base::UnkNamedEntry* key, bool a, bool b) {
    fn_7101203768(UserData());
    fn_7100dee46c(manager);
    auto* self = reinterpret_cast<UnkSaveManager_ldff1a8*>(manager);
    if (!(self->field_0x7f0.data && self->field_0x7f0.data[0])) {
        UnkGameManagerIdTable& table = GameManagerIdTable();
        ++table.field_0x1ca8.data->reads;
        {
            CRntString fallback(table.field_0x1ca8.data->string);
            fn_7100df97b4(manager, fallback, true, false);
        }
        ++table.field_0x1ca8.data->reads;
        CRntString fallback(table.field_0x1ca8.data->string);
        CRntString_Assign(&self->field_0x7f0, &fallback);
        fn_7101047ea8(&self->field_0x820);
        static_cast<UnkListener_ldff1a8*>(reinterpret_cast<void*>(reinterpret_cast<char*>(manager) + 0x968))->vf_0x18();
        static_cast<UnkListener_ldff1a8*>(reinterpret_cast<void*>(reinterpret_cast<char*>(manager) + 0xab0))->vf_0x18();
        static_cast<UnkListener_ldff1a8*>(reinterpret_cast<void*>(reinterpret_cast<char*>(manager) + 0xbf8))->vf_0x18();
        static_cast<UnkListener_ldff1a8*>(reinterpret_cast<void*>(reinterpret_cast<char*>(manager) + 0xd40))->vf_0x18();
    }
    UnkPtrList sources;
    CBlackboard* first = reinterpret_cast<CBlackboard*>(reinterpret_cast<char*>(manager) + 0x820);
    CBlackboard* second = reinterpret_cast<CBlackboard*>(reinterpret_cast<char*>(manager) + 0xbf8);
    if (b)
        sources.PushBack(first);
    sources.PushBack(second);
    for (UnkPtrListNode* n = sources.head; n; n = n->next)
        static_cast<UnkListener_ldff1a8*>(n->value)->vf_0x18();
    CRntString name(self->field_0x7f0);
    char loader[0x100];
    fn_7100fc71ac(loader);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> p1(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> p2(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> p3(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> p4(g_empty_text);
    fn_7100fc7920(loader, 2, self->field_0x7f0, &name, &sources, true, nullptr, *p1.Str(), *p2.Str(), *p3.Str(),
                  *p4.Str());
    fn_7101047068(reinterpret_cast<CBlackboard*>(reinterpret_cast<char*>(manager) + 0xab0), second);
    if (a) {
        fn_7100000790("Scenario.OnLoadGameFromSaveData", "s", g_empty_text);
        fn_7100dfe36c(manager);
    }
    return 1;
}
