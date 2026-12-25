// The tunable manager's unit (the one lua_bind::GenerateMissingTunables reaches). The manager is
// base::tunable::CTunableManager (base/tunable/CTunableManager.h; UnkTunableRegistry here): 0x58 bytes,
// the registered tunables by name in a small dictionary at +0x00 (its reflected member hashTunables), a
// word at +0x28 its constructor leaves unset, and at +0x30 the part this file works on, the manager's
// change_callbacks: groups (0x80 bytes each) of the callbacks to call when a tunable changes, kept in two
// parallel arrays, the groups and their names (CStrId, the tunables' keys), that share a count, a capacity
// and a growth step (the constructor, CTunableManager_Construct, builds both parts; fn_710013c2ac appends a
// group; src/game_lo/fn_710013c3c8.cpp looks one up). A group is a base::DeferredSet. The names and
// layouts defined here are placeholders inferred from the code.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableField.h"
#include "base/UnkTunableLine.h"
#include "base/UnkTunableMember.h"
#include "base/UnkTunableObject.h"
#include "base/UnkTunableType.h"
#include "base/global/CRntVector.h"
#include "base/core/CBaseObject.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU112.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "game/UnkTU85.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::IAllocator;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkTunableGroup;

struct UnkTunableGroup {
    CRntVector<UnkTunableMember*> members;  // flags 0xf, like the two other lists
    CRntVector<void*> field_0x28;
    CRntVector<void*> field_0x50;
    bool field_0x78;

    // The members are detached and the three lists emptied, then freed last to first.
    ~UnkTunableGroup() {
        for (UnkTunableMember **p = members.data, **end = members.data + members.count; p != end; ++p)
            (*p)->owner = nullptr;
        members.count = 0;
        field_0x28.count = 0;
        field_0x50.count = 0;
        field_0x50.Free();
        field_0x28.Free();
        members.Free();
    }
};
static_assert(sizeof(UnkTunableGroup) == 0x80, "");

// Builds a group as a copy of another, taking its members over (out of line).
void MoveConstructTunableGroup(UnkTunableGroup* self, UnkTunableGroup* other);

struct UnkTunableGroupArrays {
    UnkTunableGroup* groups;
    CStrId* names;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    IAllocator* allocator;
};

// Grows both arrays to `new_capacity`: the groups are copied and destroyed, the names moved.
void fn_710013ec80(UnkTunableGroupArrays* self, u32 new_capacity) {
    if (self->capacity < new_capacity) {
        UnkTunableGroup* groups = static_cast<UnkTunableGroup*>(
            self->allocator->Allocate((u64)new_capacity * sizeof(UnkTunableGroup), 8, self->flags));
        CStrId* names = static_cast<CStrId*>(self->allocator->Allocate((u64)new_capacity * sizeof(CStrId), 8, self->flags));
        if (UnkTunableGroup* old = self->groups) {
            UnkTunableGroup* dst = groups;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
                MoveConstructTunableGroup(dst, old);
                old->~UnkTunableGroup();
            }
            self->allocator->Free(self->groups);
        }
        if (CStrId* old = self->names) {
            CStrId* dst = names;
            for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
                // The moved-from id is cleared through a union, so its pool is reloaded.
                union Slot {
                    base::global::StringPoolEntry* p;
                };
                dst->data = old->data;
                reinterpret_cast<Slot*>(&old->data)->p = &g_string_pool->empty;
                old->Reset();
            }
            self->allocator->Free(self->names);
        }
        self->groups = groups;
        self->names = names;
        self->capacity = new_capacity;
    }
}

// ---- fn_710013b0e0: reading the tunables file ----
//
// The file (g_unk_710b372708) holds lines of `[section]` headers, `key=value` pairs and `;`
// comments. A header names the tunable object the following pairs set (looked up as written, then
// with "CTunable" and "CTunableCharClass" put in front of the name, after an optional `prefix|`).
// A key may walk into members with dots (each step looks the name up in the tunable's own class,
// as the original does) and, when it isn't found, is tried with the type prefixes b, i, f, s and v.
// Values are bools (true when they start with t or T), ints, floats, strings and 3D vectors
// (VEC3(x, y, z) or (x, y, z)). With `generate`, a pair without a value gets the current one and
// the file is written back.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "base/BlockFreeList.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntStringAssign.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/UnkStrPair.h"
#include "base/UnkFileReader.h"

using base::global::CRntString;
using base::reflection::UnkReflTypedPtr;

// `count` characters of `str`, as a string with inline storage.
static inline UnkTunableLine Mid(const char* str, u32 count) {
    UnkTunableLine s;
    CRntString_AssignPrefix(s.Str(), str, count);
    return s;
}

// The tunables file reader (as in src/game/CSubAreaManager.cpp): the file held in memory and two
// words the opener sets.
// The id and path pair (base/UnkStrIdPathPair.h) the file is opened with.
// Reads a line of at most `size` bytes from the position; false when none could be read.
bool ReadRntFileLine(base::global::CRntFile* file, char* buffer, u32 size);
// Rewinds the file opened for writing to its buffer (fn_710007c1a4).
void fn_710007c610(base::global::CRntFile* file, u64 buffer);
// Writes `count` blocks of `size` bytes.
// Saves the file to the path.
bool fn_710007c388(base::global::CRntFile* file, const UnkStrPair_0x10* path);
extern UnkStrPair_0x10 g_unk_710b372708 __attribute__((visibility("hidden")));  // the tunables file

void CRntString_Trim(CRntString* self);                           // trims both ends
// The string's key (its CRC-64) into *out.
// A copy of `str` with every `from` replaced by `to`.

struct UnkTunableRegistry;

static_assert(sizeof(UnkTunableField) == 0xb0, "");

// The field calls' argument: a value's type and where it is.
struct UnkTunableValue_UnkTunableRegistry {
    const void* type;
    void* value;
};
struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;
struct UnkEnumType;
bool fn_71000e79a8(UnkReflField* field, const UnkReflFieldObject* obj, UnkReflValueArg* value);  // gets
bool fn_71000e74bc(UnkReflField* field);  // whether a field without an accessor can be set
// The member object a field of `obj` holds.
UnkEnumType* fn_710009ffd4();  // base::global::TRntString256's type

static inline void SetField(UnkTunableField* field, UnkReflTypedPtr* obj, UnkTunableValue_UnkTunableRegistry* value) {
    SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(obj),
                  reinterpret_cast<UnkReflValueArg*>(value));
}
static inline void GetField(UnkTunableField* field, UnkReflTypedPtr* obj, UnkTunableValue_UnkTunableRegistry* value) {
    fn_71000e79a8(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(obj),
                  reinterpret_cast<UnkReflValueArg*>(value));
}
static inline UnkReflTypedPtr Typed(char* type, void* obj) {
    UnkReflTypedPtr p;
    p.ptr = obj;
    p.type = fn_710009dcd8(type, obj);
    return p;
}

// The pieces a vector value is split into (a list of strings with inline storage, its nodes from a
// block pool; fn_71000fc570 fills it, fn_71000fc7cc destroys it).
struct UnkTunableToken {
    UnkTunableLine text;
    UnkTunableToken* next;  // +0x148
};
struct UnkTunableTokens {
    char* vtable;
    u32 count;
    UnkTunableToken* head;
    UnkTunableToken* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // +0x30: the node pool (base::BlockPool's layout)
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;
    u32 field_0x68;
    bool field_0x6c;
};
static_assert(sizeof(UnkTunableTokens) == 0x70, "");

// Looks up the tunable a header names: prefix, then `middle`, then the name.
static inline UnkTunableObject* FindTunable(UnkTunableRegistry* self, const UnkTunableLine& prefix,
                                            const char* middle, const UnkTunableLine& name, bool qualified) {
    CRntString a = CRntString_ConcatCString(prefix.Str(), middle);
    CRntString b = CRntString_Concat(&a, name.Str());
    return FindTunableObjectByName(self, b.data, qualified);
}

static inline u64 HashOf(const UnkTunableLine& s) {
    const char* str = s.CStr();
    return StringCrc64(str, strlen(str));
}

// Reads the tunables file into the tunables (see above); false when it can't be opened or a header
// isn't closed.
// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: written for the behaviour, block by block from the original's code (the same
// calls with the same arguments in the same order); the stack slots, register allocation, block order
// and the temporaries' placement differ.
bool fn_710013b0e0(UnkTunableRegistry* self, bool generate) {
    UnkFileReader reader;
    fn_710007be8c(&reader.file, 0x16, nullptr);
    bool opened;
    {
        CRntString mode("rb");
        opened = fn_710007c1ac(&reader, &g_unk_710b372708, &mode);
    }
    bool result = false;
    if (opened) {
        UnkTunableLine line;
        base::global::CRntVector<UnkTunableLine> lines(0xf);
        UnkTunableObject* tunable = nullptr;
        result = true;
        while (reader.file.position < reader.file.size) {
            char buffer[0x100];
            if (!ReadRntFileLine(&reader.file, buffer, 0x100))
                continue;
            CRntString_AssignCString(line.Str(), buffer);
            if (generate)
                lines.PushBackCopy(line);
            s32 comment = CRntString_FindChar(line.Str(), ';', 0);
            if (comment >= 0)
                line = Mid(line.Data(), comment);
            CRntString_Trim(line.Str());

            s32 open = CRntString_FindChar(line.Str(), '[', 0);
            if (open >= 0) {
                s32 close = CRntString_FindChar(line.Str(), ']', open);
                if (close < 0) {
                    result = false;
                    break;
                }
                u32 start = open + 1;
                line = Mid(line.Data() + start, close - start);
                CRntString_Trim(line.Str());
                s32 bar = CRntString_FindChar(line.Str(), '|', 0);
                UnkTunableLine prefix;
                CRntString_AssignCString(prefix.Str(), g_empty_text);
                if (bar >= 0) {
                    u32 n = bar + 1;
                    prefix = Mid(line.Data(), n);
                    line = Mid(line.Data() + n, line.Length() - n);
                }
                bool qualified = bar >= 0;
                tunable = FindTunable(self, prefix, g_empty_text, line, qualified);
                if (!tunable)
                    tunable = FindTunable(self, prefix, "CTunable", line, qualified);
                if (!tunable)
                    tunable = FindTunable(self, prefix, "CTunableCharClass", line, qualified);
                continue;
            }

            s32 equals = CRntString_FindChar(line.Str(), '=', 0);
            if (equals < 0)
                continue;
            UnkTunableLine key = Mid(line.Data(), equals);
            u32 after = equals + 1;
            UnkTunableLine value = Mid(line.Data() + after, line.Length() - after);
            CRntString_Trim(key.Str());
            CRntString_Trim(value.Str());
            if (!tunable)
                continue;

            // Walks the dotted members down to the last name.
            char* type = fn_710009dcd8(tunable->GetClass(), tunable);
            void* object = tunable;
            for (s32 dot = CRntString_FindChar(key.Str(), '.', 0); dot >= 0; dot = CRntString_FindChar(key.Str(), '.', 0)) {
                UnkTunableLine member = Mid(key.Data(), dot);
                u64 hash = HashOf(member);
                UnkTunableType* cls = reinterpret_cast<UnkTunableType*>(tunable->GetClass());
                UnkTunableField* field = cls->Find(hash);
                if (field == cls->End() || !field)
                    break;
                UnkReflTypedPtr outer = Typed(type, object);
                UnkReflTypedPtr inner = GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), &outer);
                type = inner.type;
                object = inner.ptr;
                key = Mid(key.Data() + (dot + 1), key.Length() - (dot + 1));
            }
            UnkTunableType* owner = reinterpret_cast<UnkTunableType*>(type);
            if (!owner)
                continue;
            if (!fn_710009d50c(owner->GetClass(), fn_7100096100()))
                continue;
            UnkTunableField* field = owner->Find(HashOf(key));
            if (field == owner->End())
                field = nullptr;
            if (!field) {
                static const char kPrefixes[] = "bifsv";
                u64 i = 0;
                do {
                    char prefix[2] = {kPrefixes[i], 0};
                    CRntString name = CRntString_ConcatCStringFirst(prefix, key.Str());
                    u64 hash;
                    fn_7100066630(&hash, &name);
                    field = owner->Find(hash);
                    if (field == owner->End())
                        field = nullptr;
                    ++i;
                } while (i < 5 && !field);
                if (!field)
                    continue;
            }

            if (generate && value.IsEmpty()) {
                // The line gets the current value.
                UnkTunableLine& last = lines.GrowAt(lines.count - 1);
                u32 n = CRntString_FindChar(last.Str(), '=', 0) + 1;
                if (n == 0xffffffff)
                    n = last.Length();
                last = Mid(last.Data(), n);
                char text[0x100];
                switch (fn_7100024140(field->type)) {
                case 'b': {
                    u8 v = 0;  // a bool, tested as a byte
                    UnkReflTypedPtr obj = Typed(type, object);
                    UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<bool>(), &v};
                    GetField(field, &obj, &arg);
                    CRntString_AssignCString(value.Str(), v != 0 ? "true" : "false");
                    break;
                }
                case 'f': {
                    f32 v = 0.0f;
                    UnkReflTypedPtr obj = Typed(type, object);
                    UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<f32>(), &v};
                    GetField(field, &obj, &arg);
                    sprintf(text, "%f", (f64)v);
                    CRntString_AssignCString(value.Str(), text);
                    break;
                }
                case 'i': {
                    s32 v = 0;
                    UnkReflTypedPtr obj = Typed(type, object);
                    UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<s32>(), &v};
                    GetField(field, &obj, &arg);
                    sprintf(text, "%i", v);
                    CRntString_AssignCString(value.Str(), text);
                    break;
                }
                case 's': {
                    UnkTunableLine v;
                    UnkReflTypedPtr obj = Typed(type, object);
                    UnkTunableValue_UnkTunableRegistry arg = {fn_710009ffd4(), &v};
                    GetField(field, &obj, &arg);
                    value = v;
                    break;
                }
                case 'v': {
                    base::math::CVector3D v = {0.0f, 0.0f, 0.0f};
                    UnkReflTypedPtr obj = Typed(type, object);
                    UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<base::math::CVector3D>(), &v};
                    GetField(field, &obj, &arg);
                    sprintf(text, "V3D(%f,%f,%f)", (f64)v.x, (f64)v.y, (f64)v.z);
                    CRntString_AssignCString(value.Str(), text);
                    break;
                }
                default:
                    break;
                }
                CRntString_Append(last.Str(), value.Str());
                CRntString_AppendCString(last.Str(), "\n");
                if (value.IsEmpty())
                    continue;
            } else if (!generate && value.IsEmpty()) {
                continue;
            }

            // Sets the field from the value.
            if (!field->field_0x28 && !fn_71000e74bc(reinterpret_cast<UnkReflField*>(field)))
                continue;
            switch (fn_7100024140(field->type)) {
            case 'b': {
                UnkReflTypedPtr obj = Typed(type, object);
                bool v = (value.Data()[0] | 0x20) == 't';
                UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<bool>(), &v};
                SetField(field, &obj, &arg);
                break;
            }
            case 'f': {
                UnkReflTypedPtr obj = Typed(type, object);
                f32 v = (f32)atof(value.Data());
                UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<f32>(), &v};
                SetField(field, &obj, &arg);
                break;
            }
            case 'i': {
                UnkReflTypedPtr obj = Typed(type, object);
                s32 v = atoi(value.Data());
                UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<s32>(), &v};
                SetField(field, &obj, &arg);
                break;
            }
            case 's': {
                UnkReflTypedPtr obj = Typed(type, object);
                UnkTunableValue_UnkTunableRegistry arg = {fn_710009ffd4(), &value};
                SetField(field, &obj, &arg);
                break;
            }
            case 'v': {
                {
                    UnkTunableLine a = ReplaceAllSubstrings(value.Str(), "(", g_empty_text);
                    UnkTunableLine b = ReplaceAllSubstrings(a.Str(), ")", g_empty_text);
                    UnkTunableLine c = ReplaceAllSubstrings(b.Str(), "VEC3", g_empty_text);
                    value = c;
                }
                UnkTunableTokens tokens;
                tokens.vtable = reinterpret_cast<char*>(g_unk_7101a1bcf0 + 2);
                tokens.count = 0;
                tokens.head = nullptr;
                tokens.tail = nullptr;
                tokens.allocator = GetDefaultAllocator();
                tokens.flags = 0x13;
                tokens.vtable = reinterpret_cast<char*>(g_unk_7101a1bcd0 + 2);
                tokens.pool_vtable = g_block_pool_vtable + 0x10;
                tokens.pool_parent = nullptr;
                BlockFreeList_Construct(&tokens.pool_blocks);
                tokens.field_0x68 = 0;
                tokens.field_0x6c = false;
                fn_71000fc570(value.Data(), ",", &tokens);
                UnkReflTypedPtr obj = Typed(type, object);
                base::math::CVector3D v = {0.0f, 0.0f, 0.0f};
                u32 count = tokens.count;
                if (count) {
                    UnkTunableToken* t = tokens.head;
                    v.x = (f32)atof(t->text.Data());
                    if (count != 1) {
                        t = t->next;
                        v.y = (f32)atof(t->text.Data());
                        if (count >= 3)
                            v.z = (f32)atof(t->next->text.Data());
                    }
                }
                UnkTunableValue_UnkTunableRegistry arg = {base::reflection::ValueType<base::math::CVector3D>(), &v};
                SetField(field, &obj, &arg);
                fn_71000fc7cc(&tokens);
                break;
            }
            default:
                break;
            }
        }
        if (result) {
            fn_710007c144(&reader.file);
            if (generate) {
                {
                    CRntString mode("wt");
                    fn_710007c1ac(&reader, &g_unk_710b372708, &mode);
                }
                fn_710007c610(&reader.file, fn_710007c1a4(&reader.file));
                for (UnkTunableLine *p = lines.data, *end = lines.data + lines.count; p != end; ++p)
                    CRntFile_WriteElements(&reader.file, p->CStr(), p->Length(), 1);
                CRntFile_WriteElements(&reader.file, "", 1, 1);
                fn_710007c388(&reader.file, &g_unk_710b372708);
                fn_710007c144(&reader.file);
            }
        }
        lines.Free();
    }
    fn_710007c0e4(&reader.file);
    return result;
}
