// CGameManager::CTunableGameManager's unit: loads a saved game: reads each file a load request's walk names from the
// directory `key`, returning 1 when one does not open; then copies the blackboards on and, when `a`, asks for the
// "INGAME" mode and tells the script.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/UnkNamedRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/UnkVtableList.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkPtrList.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2622.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkCounters_ec6c58;
void fn_7100dfe36c(UnkGameManager* manager);
void fn_7100ec6c58(UnkCounters_ec6c58* self, bool keep);
void fn_7101048af8(CBlackboard* self);

// The members of the game manager this function uses that the shared layout leaves as padding.
struct UnkGameManagerSave_ldff1a8 {
    u8 pad_0x0[0x5c8];
    bool field_0x5c8;  // a mode change is pending
    u8 pad_0x5c9[0x7];
    CRntString field_0x5d0;  // the mode asked for
    u32 field_0x600;
    u32 field_0x604;
    u8 pad_0x608[0x1e8];
    CRntString field_0x7f0;
    CBlackboard field_0x820;
    u8 pad_0x910[0x58];
    CBlackboard field_0x968;
    u8 pad_0xa58[0x58];
    CBlackboard field_0xab0;
    u8 pad_0xba0[0x58];
    CBlackboard field_0xbf8;
    u8 pad_0xce8[0x58];
    CBlackboard field_0xd40;
};
static_assert(__builtin_offsetof(UnkGameManagerSave_ldff1a8, field_0x7f0) == 0x7f0, "layout");
static_assert(__builtin_offsetof(UnkGameManagerSave_ldff1a8, field_0xd40) == 0xd40, "layout");

// The load request (src/game/UnkScenarioLoadRequest.cpp) and its entries.
struct UnkRequestListNode {
    void* value;
    UnkRequestListNode* next;
};
struct UnkRequestList : base::UnkVtableList<UnkRequestListNode> {
    ~UnkRequestList() {
        vtable = reinterpret_cast<void**>(g_unk_7101aa9ac0 + 0x10);
        Clear();
    }
};
struct UnkScenarioLoadEntry {
    CRntString scenario;         // 0x0
    CRntString name;             // 0x30
    CRntString project;          // 0x60
    CRntString s2;               // 0x90
    CRntString s3;               // 0xc0
    UnkRequestList blackboards;  // 0xf0
    CRntString c;                // 0x120
    u8 unk_0x150[0x88];
    CRntString field_0x1d8;

    inline ~UnkScenarioLoadEntry() {}
};
static_assert(sizeof(UnkScenarioLoadEntry) == 0x208, "UnkScenarioLoadEntry placeholder layout");

struct UnkLoadRequest_ldff1a8 {
    u32 kind;
    bool flag;
    void (*fn)();
    // A union member: the request's constructor builds it.
    union {
        base::global::CRntVector<UnkScenarioLoadEntry> entries;  // 0x10
    };
    bool pending;  // 0x38

    UnkLoadRequest_ldff1a8() { fn_7100fc71ac(this); }
    ~UnkLoadRequest_ldff1a8() { entries.Free(); }
};
static_assert(sizeof(UnkLoadRequest_ldff1a8) == 0x40, "UnkLoadRequest_ldff1a8 layout");

void fn_7100fc7920(void* loader, u32 kind, const CRntString* scenario, const CRntString* name,
                   UnkPtrList* blackboards, bool a, void (*fn)(), const CRntString* c, CRntString* project,
                   CRntString* s2, CRntString* s3);

// The walk over the request's files (src/game/UnkTU2621/UnkTU2621_Save_ovb0235.cpp).
struct UnkSaveCommand_b0235;
struct UnkDirItem_b0235;
struct UnkDirIter_b0235 {
    u8 pad_0x0[0x10];
    UnkDirItem_b0235** node;  // 0x10
    u8 pad_0x18[8];
};
// A string with inline storage (0x148 bytes), returned by the iterator.
struct UnkInlineString_b0235 {
    // A union member: the destructor below clears and destroys it itself.
    union {
        CRntString str;
    };
    u8 storage[0x118];
    ~UnkInlineString_b0235() {
        CRntString_Clear(&str);
        CRntString_Destroy(&str);
    }
};
static_assert(sizeof(UnkInlineString_b0235) == 0x148, "UnkInlineString_b0235 layout");

UnkDirIter_b0235 fn_7100fc7b3c(UnkSaveCommand_b0235* command);
bool fn_7100fc7c5c(UnkDirIter_b0235* it);
bool fn_7100fc7b78(UnkDirIter_b0235* it);
UnkInlineString_b0235 fn_7100fc7c7c(UnkDirIter_b0235* it);
void fn_7100fc7d88(UnkDirIter_b0235* it, base::global::CRntFile* file);

struct UnkDevicePath_ldff1a8 : UnkStrPair_0x10 {
    explicit UnkDevicePath_ldff1a8(const CRntString& path) {
        fn_710008d4c0(this, reinterpret_cast<const UnkEntry_0x30*>(&path));
    }
    ~UnkDevicePath_ldff1a8() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

template <class T>
static inline T* Instance(T*& slot, u64 size, void (*construct)(T*)) {
    T* object = slot;
    if (!object) {
        object = static_cast<T*>(AllocateObject(size, 0x3f));
        construct(object);
        slot = object;
    }
    return object;
}

// fn_7100dee46c ends an asynchronous profile operation (src/game/CGameManager.cpp).
static inline void EndProfileOperation(UnkGameManager* manager) {
    fn_7101203768(Instance(g_unk_7101d47308, 0x2b8, fn_710120320c));
    fn_7100dee46c(manager);
}

// An id's text as the string it is (its pooled data holds a CRntString at +0x10), counting the read.
static inline const CRntString& IdString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline CRntString Concat(const CRntString& a, const UnkInlineString_b0235& b) {
    return CRntString_Concat(&a, &b.str);
}

static inline bool OpenFile(UnkScopedRntFile& file, const UnkDevicePath_ldff1a8& path, const CRntString& mode) {
    return fn_710007c1ac(reinterpret_cast<UnkFileReader*>(&file), &path, &mode);
}

static inline CRntString ConcatText(const CRntString& a, const char* b) { return CRntString_ConcatCString(&a, b); }

static inline void Request(UnkLoadRequest_ldff1a8* request, u32 kind, const CRntString& scenario,
                           const CRntString& name, UnkPtrList* blackboards, const CRntString& c,
                           const CRntString& project, const CRntString& s2, const CRntString& s3) {
    fn_7100fc7920(request, kind, &scenario, &name, blackboards, true, nullptr, &c, const_cast<CRntString*>(&project),
                  const_cast<CRntString*>(&s2), const_cast<CRntString*>(&s3));
}

static inline bool IsMode(UnkGameManager* manager, const char* name) {
    auto* mode = static_cast<UnkNamedMode*>(manager->field_0x498);
    return mode && !StringBuffer_Differs(reinterpret_cast<char*>(&mode->name), name);
}

static inline void RequestMode(UnkGameManager* manager, const CRntString& mode) {
    auto* request = reinterpret_cast<UnkGameManagerSave_ldff1a8*>(manager);
    CRntString_Assign(&request->field_0x5d0, &mode);
    request->field_0x5c8 = true;
    request->field_0x600 = 0;
    request->field_0x604 = 2;
}

// CLEANUP(steering): union: the request's entries and the walk's string are built and destroyed outside their members' own
// constructors and destructors
s32 fn_7100dff1a8(UnkGameManager* manager, const base::UnkNamedEntry* key, bool a, bool b) {
    EndProfileOperation(manager);
    auto* self = reinterpret_cast<UnkGameManagerSave_ldff1a8*>(manager);
    if (!(self->field_0x7f0.data && self->field_0x7f0.data[0])) {
        fn_7100df97b4(manager, CRntString(IdString(GameManagerIdTable().field_0x1ca8)), true, false);
        CRntString name(IdString(GameManagerIdTable().field_0x1ca8));
        CRntString_Assign(&self->field_0x7f0, &name);
        fn_7101047ea8(&self->field_0x820);
        (&self->field_0x968)->vf_0x18();
        (&self->field_0xab0)->vf_0x18();
        (&self->field_0xbf8)->vf_0x18();
        (&self->field_0xd40)->vf_0x18();
    }

    UnkPtrList blackboards;
    CBlackboard* saved = &self->field_0xbf8;
    if (b)
        blackboards.PushBack(&self->field_0x820);
    blackboards.PushBack(saved);
    for (UnkPtrListNode* n = blackboards.head; n; n = n->next)
        static_cast<CBlackboard*>(n->value)->vf_0x18();

    CRntString name(self->field_0x7f0);
    UnkLoadRequest_ldff1a8 request;
    Request(&request, 2, self->field_0x7f0, name, &blackboards, CRntString(""), CRntString(""), CRntString(""),
            CRntString(""));

    const CRntString& directory = *reinterpret_cast<const CRntString*>(key);
    UnkDirIter_b0235 it = fn_7100fc7b3c(reinterpret_cast<UnkSaveCommand_b0235*>(&request));
    s32 result = 0;
    while (result == 0 && fn_7100fc7c5c(&it)) {
        result = 1;
        {
            UnkScopedRntFile file(0x16, nullptr);
            if (OpenFile(file, UnkDevicePath_ldff1a8(Concat(ConcatText(directory, "/"), fn_7100fc7c7c(&it))),
                         CRntString("rb"))) {
                fn_7100fc7d88(&it, &file);
                fn_710007c144(&file);
                result = 0;
            }
        }
        fn_7100fc7b78(&it);
    }

    if (result == 0) {
        fn_7101047068(&self->field_0xab0, saved);
        if (a) {
            if (!IsMode(g_unk_7101d47310, "INGAME"))
                RequestMode(g_unk_7101d47310, CRntString("INGAME"));
            fn_7100000790("Scenario.OnLoadGameFromSaveData", "s", g_empty_text);
            fn_7100dfe36c(manager);
            fn_7100ec6c58(reinterpret_cast<UnkCounters_ec6c58*>(Instance(g_unk_71726bc558, 0x10, fn_7100ec65fc)), false);
        } else {
            EndProfileOperation(manager);
            fn_7101047068(&self->field_0x968, &self->field_0xab0);
        }
        fn_7101198c0c(g_unk_7101d47330);
        fn_7101048af8(&self->field_0x968);
        fn_7101048af8(&self->field_0x820);
    }
    return result;
}
