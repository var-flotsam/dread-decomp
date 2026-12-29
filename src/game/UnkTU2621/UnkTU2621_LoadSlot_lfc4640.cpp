// Unit 2621 (the save system): loads a save slot. Records the slot's path (without its "savedata://"
// prefix) and the path itself, reads the slot's file and the "common" file of its directory into two
// game blackboards, and when both read, takes the profile name from the second and reads the slot's
// values from the two.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkNoArg.h"
#include "base/UnkHashStream.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2621.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;

namespace base::reflection {
struct ReflectedObject;
}
struct UnkGameBlackboard_ovb0064;
struct UnkOwner_7100fc4b34;
struct UnkTuning_7100fc4b34;

void fn_7101046974(CBlackboard* blackboard);
void fn_7100aebde8(UnkGameBlackboard_ovb0064* self);
bool fn_71010477f0(base::reflection::ReflectedObject* self, const base::global::CRntFile* file);
bool fn_7100fc4b34(UnkOwner_7100fc4b34* self, CBlackboard* a, CBlackboard* b, UnkTuning_7100fc4b34* out);
extern void* g_unk_7101a978b8[];
extern const char* g_unk_7101aa99b0;
extern const char* g_unk_7101aa99b8;
extern const char g_unk_710164784b;  // the path separator

// Statics of this TU that aren't reconstructed: padding that puts the prefix at its original offset in
// the TU's merged globals (tools/gen_reflection.py's form).
namespace {
alignas(8) char unk_statics_0[0x30];
alignas(8) char unk_statics_1[0x30];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the save device's object between this function's guard and its prefix
void refl_UnkStaticsUse_7100fc4640(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

// A string on 0x40 bytes of inline storage: the first `length` characters of `str`.
struct UnkString40_fc4640 : UnkBufferString<0x40, g_inline_string_64_allocator_vtable> {
    UnkString40_fc4640(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
    CRntString&& Take() { return static_cast<CRntString&&>(*Str()); }
};

// Assigns another string's text.
static inline void Assign(CRntString* self, const CRntString& other) { CRntString_Assign(self, &other); }

// A string on 0x100 bytes of inline storage.
using UnkString100_fc4640 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// A game blackboard: a CBlackboard (fn_7101046974) with the game's vtable.
struct UnkGameBlackboardBase_fc4640 {
    void** vtable;
    u8 unk_0x8[0xe8];

    UnkGameBlackboardBase_fc4640() {
        fn_7101046974(Blackboard());
        vtable = &g_unk_7101a978b8[2];
    }
    CBlackboard* Blackboard() { return reinterpret_cast<CBlackboard*>(this); }
};

// One of its two dictionaries (base::global::CRntSmallDictionary's fields; the blackboard's
// destructor frees them).
struct UnkDictionary_fc4640 {
    void* values = nullptr;
    void* keys = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;
    u32 flags;
    base::IAllocator* allocator = GetDefaultAllocator();

    explicit UnkDictionary_fc4640(u32 flags) : flags(flags) {}
};

struct UnkGameBlackboard_fc4640 : UnkGameBlackboardBase_fc4640 {
    UnkDictionary_fc4640 sets{2};     // 0xf0
    UnkDictionary_fc4640 tables{0xe};  // 0x118
    u64 field_0x140;

    ~UnkGameBlackboard_fc4640() { fn_7100aebde8(reinterpret_cast<UnkGameBlackboard_ovb0064*>(this)); }
};
static_assert(sizeof(UnkGameBlackboard_fc4640) == 0x148, "UnkGameBlackboard_fc4640 layout");

// A file read whole into a buffer, which its owner deletes through its vtable.
struct UnkSaveBuffer_fc4640 {
    virtual void vf_0x0();
    virtual void vf_0x8();
};

struct UnkOwnedSaveBuffer_fc4640 {
    UnkSaveBuffer_fc4640* buffer = nullptr;

    ~UnkOwnedSaveBuffer_fc4640() {
        if (buffer) {
            buffer->vf_0x8();
            buffer = nullptr;
        }
    }
};

// `length` characters of a string from `start` on.
static inline UnkString40_fc4640 Substring(const CRntString& str, u32 start, u32 length) {
    return UnkString40_fc4640(str.data + start, length);
}

// Reads the file at `path` whole into `owner`; 0 when it could.
static inline u32 ReadFile(CRntString* path, UnkOwnedSaveBuffer_fc4640* owner) {
    return fn_710002ed98(g_unk_71729f0020, path, &owner->buffer, 1, nullptr, 8, 0x16);
}

// Parses a file's contents into the blackboard; nonzero when it parsed.
static inline s32 Parse(UnkGameBlackboard_fc4640* blackboard, UnkSaveBuffer_fc4640* buffer) {
    base::global::CRntFile file;
    fn_710007c080(&file, buffer, 0x16, 0);
    s32 ok = fn_71010477f0(reinterpret_cast<base::reflection::ReflectedObject*>(blackboard), &file);
    fn_710007c144(&file);
    fn_710007c0e4(&file);
    return ok;
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if ((u64)qid.id.data == (u64)&g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

struct UnkSaveSystem_b0235;

struct UnkSaveSlot_fc4640 {
    CRntString local_path;  // 0x0: the path without its "savedata://" prefix
    CRntString path;        // 0x30
    CRntString field_0x60;
    CRntString field_0x90;
    CRntString name;  // 0xc0
    u8 pad_0xf0[0x68];
    u8 valid;  // 0x158: the first of the values fn_7100fc4b34 reads
};

// CLEANUP(steering): padding: the save device's object between this function's guard and its prefix
bool fn_7100fc4640(UnkSaveSystem_b0235* self, const CRntString* path, UnkSaveSlot_fc4640* slot) {
    static const CRntString s_prefix("savedata://");
    Assign(&slot->local_path,
           CRntString_StartsWith(path, &s_prefix)
               ? CRntString(Substring(*path, s_prefix.length, path->length - s_prefix.length).Take())
               : CRntString(*path));
    CRntString_Assign(&slot->path, path);

    CRntString file_name(g_unk_7101aa99b0);
    CRntString_AppendCString(&file_name, g_unk_7101aa99b8);
    CRntString directory(*path);
    CRntString_AppendChar(&directory, g_unk_710164784b);

    UnkGameBlackboard_fc4640 slot_data;
    UnkGameBlackboard_fc4640 common_data;
    bool slot_loaded = false;
    {
        CRntString file = CRntString_Concat(&directory, &file_name);
        UnkOwnedSaveBuffer_fc4640 buffer;
        if (ReadFile(&file, &buffer) == 0)
            slot_loaded = Parse(&slot_data, buffer.buffer) != 0;
    }
    s32 loaded = slot_loaded;
    if (slot_loaded) {
        loaded = 0;
        CRntString file = CRntString_ConcatCString(&directory, "common");
        CRntString_AppendCString(&file, g_unk_7101aa99b8);
        UnkOwnedSaveBuffer_fc4640 buffer;
        if (ReadFile(&file, &buffer) == 0)
            loaded = Parse(&common_data, buffer.buffer);
    }
    slot->valid = loaded;
    if (loaded) {
        CRntString_Assign(&slot->field_0x60, &g_empty_rnt_string);
        CRntString_Assign(&slot->field_0x90, &g_empty_rnt_string);
        UnkString100_fc4640 name;
        const base::global::CStrId& section = GameManagerIdTable().field_0x1148;
        const CGameBBPropID& id = Qid(g_unk_7172758cb0);
        if (CBlackboard::CSection* s = fn_7101047270(common_data.Blackboard(), section))
            fn_7100395c38(s, &id, name.Str());
        CRntString_Assign(&slot->name, name.Str());
        reinterpret_cast<bool (*)(UnkNoArg, CBlackboard*, CBlackboard*, UnkTuning_7100fc4b34*)>(&fn_7100fc4b34)(
            UnkNoArg(), slot_data.Blackboard(), common_data.Blackboard(),
            reinterpret_cast<UnkTuning_7100fc4b34*>(&slot->valid));
    }
    return loaded;
}
