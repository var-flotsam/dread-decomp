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
#include "base/UnkTunableLine.h"
#include "base/UnkTunableMember.h"
#include "base/UnkTunableObject.h"
#include "base/global/CRntVector.h"
#include "base/core/CBaseObject.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU112.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "game/UnkTU85.h"
#include "game/UnkTU99.h"
#include "game/UnkTypedValue.h"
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
                CStrId::MoveConstruct(dst, *old);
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

using base::global::CRntFile;
using base::global::CRntString;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;

// Reads a line of at most `size` bytes from the position; false when none could be read.
bool ReadRntFileLine(base::global::CRntFile* file, char* buffer, u32 size);
// Rewinds the file opened for writing to its buffer (fn_710007c1a4).
void fn_710007c610(base::global::CRntFile* file, u64 buffer);
// Saves the file to the path.
bool fn_710007c388(base::global::CRntFile* file, const UnkStrPair_0x10* path);
extern UnkStrPair_0x10 g_unk_710b372708 __attribute__((visibility("hidden")));  // the tunables file

void CRntString_Trim(CRntString* self);                           // trims both ends

struct UnkTunableRegistry;

struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;
struct UnkEnumType;
bool fn_71000e79a8(UnkReflField* field, const UnkReflFieldObject* obj, UnkReflValueArg* value);  // gets
bool fn_71000e74bc(UnkReflField* field);  // whether a field without an accessor can be set
UnkEnumType* fn_710009ffd4();  // base::global::TRntString256's type

// Opens the file on the path.
static inline bool Open_l13b0e0(CRntFile* file, const UnkStrPair_0x10* path, const CRntString& mode) {
    return fn_710007c1ac(reinterpret_cast<UnkFileReader*>(file), path, &mode);
}

static inline CClass* ClassOf_l13b0e0(const void* object) {
    return const_cast<CClass*>(reinterpret_cast<const ReflectedObject*>(object)->refl_GetDynamicClass());
}

static inline UnkReflTypedPtr Typed_l13b0e0(char* type, void* object) {
    UnkReflTypedPtr p;
    p.type = fn_710009dcd8(type, object);
    p.ptr = object;
    return p;
}

static inline u64 HashOf_l13b0e0(const UnkTunableLine& s) {
    const char* text = s.CStr();
    return StringCrc64(text, strlen(text));
}

// The class's field under the hash, or null.
inline CVariable* FindField_l13b0e0(CClass* cls, const u64& key) {
    CVariable* field = cls->m_fields.Find(key);
    return field == cls->m_fields.End() ? nullptr : field;
}

static inline CRntString Concat_l13b0e0(const CRntString& a, const CRntString& b) {
    return CRntString_Concat(&a, &b);
}

// `length` characters of the line from `start` on.
static inline UnkTunableLine Mid_l13b0e0(const UnkTunableLine& line, u32 start, u32 length) {
    return UnkTunableLine(line.Data() + start, length);
}

// Looks up the tunable a header names: prefix, then `middle`, then the name.
static inline UnkTunableObject* FindTunable_l13b0e0(UnkTunableRegistry* self, const UnkTunableLine& prefix,
                                                    const char* middle, const UnkTunableLine& name, bool qualified) {
    return FindTunableObjectByName(self, Concat_l13b0e0(CRntString_ConcatCString(prefix.Str(), middle), *name.Str()).data,
                                   qualified);
}

// The reflected type of a value a field is read into or set from.
template <class T>
static inline const CType* TypeOf_l13b0e0() {
    return base::reflection::ValueType<T>();
}
template <>
inline const CType* TypeOf_l13b0e0<UnkTunableLine>() {
    return reinterpret_cast<const CType*>(fn_710009ffd4());
}

// Reads the field of the object into `value`.
template <class T>
static inline void GetField_l13b0e0(CVariable* field, char* type, void* object, T* value) {
    const UnkReflTypedPtr owner = Typed_l13b0e0(type, object);
    UnkTypedValue out = {TypeOf_l13b0e0<T>(), value};
    fn_71000e79a8(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&owner),
                  reinterpret_cast<UnkReflValueArg*>(&out));
}

// Sets the field of the object from `value`.
static inline void SetField_l13b0e0(CVariable* field, const UnkReflTypedPtr& owner, const UnkTypedValue& value) {
    SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&owner),
                           reinterpret_cast<UnkReflValueArg*>(const_cast<UnkTypedValue*>(&value)));
}

template <class T>
static inline UnkTypedValue ValueOf_l13b0e0(T& value) {
    return {TypeOf_l13b0e0<T>(), &value};
}

// The member object the field of `object` holds.
static inline UnkReflTypedPtr Member_l13b0e0(CVariable* field, const UnkReflTypedPtr& object) {
    return GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), &object);
}

// The lines read, freed at the end of the scope.
struct UnkTunableLines_l13b0e0 : CRntVector<UnkTunableLine> {
    UnkTunableLines_l13b0e0() : CRntVector<UnkTunableLine>(0xf) {}
    ~UnkTunableLines_l13b0e0() { FreeLines(); }

    // Destroys the lines and frees the array.
    void FreeLines() {
        if (data) {
            u32 i = 0;
            while (i < count)
                data[i++].~UnkTunableLine();
            allocator->Free(data);
        }
    }

    // An array for `n` lines with the present ones moved over and the old array freed.
    void* MoveLines(u32 n) {
        void* moved = allocator->Allocate((u64)n * sizeof(UnkTunableLine), 8, flags);
        if (data) {
            UnkTunableLine* src = data;
            UnkTunableLine* dst = static_cast<UnkTunableLine*>(moved);
            for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                new (dst) UnkTunableLine(*src);
                src->~UnkTunableLine();
            }
            allocator->Free(data);
        }
        return moved;
    }

    // Appends a copy of `line`. A capacity that doesn't grow past the count (no step) hangs.
    void PushLine(const UnkTunableLine& line) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        CRntString* lines;
        if (capacity < new_capacity) {
            lines = static_cast<CRntString*>(MoveLines(new_capacity));
            data = reinterpret_cast<UnkTunableLine*>(lines);
            capacity = new_capacity;
        } else {
            lines = reinterpret_cast<CRntString*>(data);
        }
        new (reinterpret_cast<UnkTunableLine*>(lines) + count) UnkTunableLine(line);
        ++count;
    }

    // The line at `index`, the array grown to hold it.
    inline UnkTunableLine& At(u32 index) {
        if (grow_on_access && count <= index) {
            u32 new_capacity = capacity;
            if (new_capacity <= index && step != 0)
                new_capacity = (index / step + 1) * step;
            Reserve(new_capacity);
            Reserve(index + 1);
            for (; count < index + 1; ++count)
                new (&data[count]) UnkTunableLine();
        }
        return data[index];
    }
};

// The pieces a vector value is split into: a list of strings with inline storage, its nodes from a block pool
// (fn_71000fc570 fills it, fn_71000fc7cc destroys it).
struct UnkTunableToken_l13b0e0 {
    UnkTunableLine text;
    UnkTunableToken_l13b0e0* next;  // 0x148
};
struct UnkTunableTokenList_l13b0e0 {
    void** vtable;
    u32 count;
    UnkTunableToken_l13b0e0* head;
    UnkTunableToken_l13b0e0* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkTunableTokenList_l13b0e0()
        : vtable(g_unk_7101a1bcf0 + 2), count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()),
          flags(0x13) {}
};
struct UnkTunableTokens_l13b0e0 : UnkTunableTokenList_l13b0e0 {
    char* pool_vtable;  // 0x30: the node pool (base/BlockPool.h's layout)
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;
    u32 field_0x68;
    bool field_0x6c;

    UnkTunableTokens_l13b0e0() {
        vtable = g_unk_7101a1bcd0 + 2;
        pool_vtable = g_block_pool_vtable + 0x10;
        pool_parent = nullptr;
        BlockFreeList_Construct(&pool_blocks);
        field_0x68 = 0;
        field_0x6c = false;
    }
    ~UnkTunableTokens_l13b0e0() { fn_71000fc7cc(Tokens()); }

    UnkTunableTokens* Tokens() { return reinterpret_cast<UnkTunableTokens*>(this); }
};
static_assert(sizeof(UnkTunableTokens_l13b0e0) == 0x70, "");

// Reads the tunables file into the tunables (see above); false when it can't be opened or a header
// isn't closed.
static bool ReadTunables_l13b0e0(UnkTunableRegistry* self, const UnkStrPair_0x10& path, bool generate) {
    UnkScopedRntFile file(0x16, nullptr);
    if (!Open_l13b0e0(&file, &path, CRntString("rb")))
        return false;

    char buffer[0x100];
    UnkTunableLine line;
    UnkTunableObject* tunable = nullptr;
    UnkTunableLines_l13b0e0 lines;
    while (file.position < file.size) {
        if (ReadRntFileLine(&file, buffer, sizeof(buffer))) {
        CRntString_AssignCString(line.Str(), buffer);
        if (generate)
            lines.PushLine(line);
        const s32 comment = CRntString_FindChar(line.Str(), ';', 0);
        if (comment >= 0)
            line = Mid_l13b0e0(line, 0, comment);
        CRntString_Trim(line.Str());
        const s32 open = CRntString_FindChar(line.Str(), '[', 0);
        if (open >= 0) {
            // A header: the tunable the following pairs belong to.
            const s32 close = CRntString_FindChar(line.Str(), ']', open);
            if (close < 0)
                return false;
            const u32 start = open + 1;
            line = Mid_l13b0e0(line, start, close - start);
            CRntString_Trim(line.Str());
            const s32 bar = CRntString_FindChar(line.Str(), '|', 0);
            UnkTunableLine prefix(g_empty_text);
            if (bar >= 0) {
                const u32 length = bar + 1;
                prefix = Mid_l13b0e0(line, 0, length);
                line = Mid_l13b0e0(line, length, line.Length() - length);
            }
            tunable = FindTunable_l13b0e0(self, prefix, g_empty_text, line, bar >= 0);
            if (!tunable)
                tunable = FindTunable_l13b0e0(self, prefix, "CTunable", line, bar >= 0);
            if (!tunable)
                tunable = FindTunable_l13b0e0(self, prefix, "CTunableCharClass", line, bar >= 0);
        } else {
            const s32 equals = CRntString_FindChar(line.Str(), '=', 0);
            if (equals >= 0) {
                UnkTunableLine key(line.Data(), equals);
                const u32 after_equals = equals + 1;
                UnkTunableLine value = Mid_l13b0e0(line, after_equals, line.Length() - after_equals);
                CRntString_Trim(key.Str());
                CRntString_Trim(value.Str());
                if (tunable) {
                    // Walks the dotted members down to the last name.
                    void* object = tunable;
                    char* type = fn_710009dcd8(reinterpret_cast<char*>(ClassOf_l13b0e0(tunable)), object);
                    s32 dot = CRntString_FindChar(key.Str(), '.', 0);
                    while (dot >= 0) {
                        UnkTunableLine member(key.Data(), dot);
                        const u64 hash = HashOf_l13b0e0(member);
                        // The original searches the tunable's own class at every step.
                        CVariable* field = FindField_l13b0e0(ClassOf_l13b0e0(tunable), hash);
                        if (!field)
                            break;
                        {
                            const UnkReflTypedPtr inner = Member_l13b0e0(field, Typed_l13b0e0(type, object));
                            type = inner.type;
                            object = inner.ptr;
                        }
                        const u32 after = dot + 1;
                        key = Mid_l13b0e0(key, after, key.Length() - after);
                        dot = CRntString_FindChar(key.Str(), '.', 0);
                    }
                    if (type && fn_710009d50c(ClassOf_l13b0e0(type), fn_7100096100())) {
                        CClass* cls = reinterpret_cast<CClass*>(type);
                        CVariable* field = FindField_l13b0e0(cls, HashOf_l13b0e0(key));
                        // Tried again with each type's prefix.
                        for (u64 i = 0; !field && i < 5; ++i) {
                            const char prefix[2] = {"bifsv"[i], '\0'};
                            const CRntString name = CRntString_ConcatCStringFirst(prefix, key.Str());
                            u64 hash;
                            fn_7100066630(&hash, &name);
                            field = FindField_l13b0e0(cls, hash);
                        }
                        if (field) {
                            if (generate && value.IsEmpty()) {
                                // The line gets the current value.
                                UnkTunableLine& last = lines.At(lines.count - 1);
                                u32 length = CRntString_FindChar(last.Str(), '=', 0) + 1;
                                if (length == 0xffffffff)
                                    length = lines[lines.count - 1].Length();
                                last = Mid_l13b0e0(last, 0, length);
                                switch (fn_7100024140(field->type)) {
                                case 'b': {
                                    bool v = false;
                                    GetField_l13b0e0(field, type, object, &v);
                                    CRntString_AssignCString(value.Str(), v ? "true" : "false");
                                    break;
                                }
                                case 'f': {
                                    f32 v = 0.0f;
                                    GetField_l13b0e0(field, type, object, &v);
                                    char text[0x100];
                                    sprintf(text, "%f", v);
                                    CRntString_AssignCString(value.Str(), text);
                                    break;
                                }
                                case 'i': {
                                    s32 v = 0;
                                    GetField_l13b0e0(field, type, object, &v);
                                    char text[0x100];
                                    sprintf(text, "%i", v);
                                    CRntString_AssignCString(value.Str(), text);
                                    break;
                                }
                                case 's': {
                                    UnkTunableLine v;
                                    GetField_l13b0e0(field, type, object, &v);
                                    value = v;
                                    break;
                                }
                                case 'v': {
                                    base::math::CVector3D v;
 v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
                                    GetField_l13b0e0(field, type, object, &v);
                                    char text[0x100];
                                    sprintf(text, "V3D(%f,%f,%f)", v.x, v.y, v.z);
                                    CRntString_AssignCString(value.Str(), text);
                                    break;
                                }
                                }
                                CRntString_Append(last.Str(), value.Str());
                                CRntString_AppendCString(last.Str(), "\n");
                            }
                            if (!value.IsEmpty() &&
                                (field->setter.storage || fn_71000e74bc(reinterpret_cast<UnkReflField*>(field)))) {
                                switch (fn_7100024140(field->type)) {
                                case 'b': {
                                    const UnkReflTypedPtr owner = Typed_l13b0e0(type, object);
                                    bool v = (value.Data()[0] | 0x20) == 't';
                                    SetField_l13b0e0(field, owner, ValueOf_l13b0e0(v));
                                    break;
                                }
                                case 'f': {
                                    const UnkReflTypedPtr owner = Typed_l13b0e0(type, object);
                                    f32 v = atof(value.Data());
                                    SetField_l13b0e0(field, owner, ValueOf_l13b0e0(v));
                                    break;
                                }
                                case 'i': {
                                    const UnkReflTypedPtr owner = Typed_l13b0e0(type, object);
                                    s32 v = atoi(value.Data());
                                    SetField_l13b0e0(field, owner, ValueOf_l13b0e0(v));
                                    break;
                                }
                                case 's': {
                                    const UnkReflTypedPtr owner = Typed_l13b0e0(type, object);
                                    SetField_l13b0e0(field, owner, ValueOf_l13b0e0(value));
                                    break;
                                }
                                case 'v': {
                                    value = ReplaceAllSubstrings(
                                        ReplaceAllSubstrings(ReplaceAllSubstrings(value.Str(), "(", g_empty_text).Str(), ")",
                                                             g_empty_text)
                                            .Str(),
                                        "VEC3", g_empty_text);
                                    UnkTunableTokens_l13b0e0 tokens;
                                    fn_71000fc570(value.Data(), ",", tokens.Tokens());
                                    const UnkReflTypedPtr owner = Typed_l13b0e0(type, object);
                                    f32 y = 0.0f;
                                    f32 x = 0.0f;
                                    f32 z = 0.0f;
                                    if (tokens.count > 0) {
                                        const UnkTunableToken_l13b0e0* token = tokens.head;
                                        x = atof(token->text.Data());
                                        if (tokens.count > 1) {
                                            token = token->next;
                                            y = atof(token->text.Data());
                                            if (tokens.count > 2)
                                                z = atof(token->next->text.Data());
                                        }
                                    }
                                    base::math::CVector3D v = {x, y, z};
                                    SetField_l13b0e0(field, owner, ValueOf_l13b0e0(v));
                                    break;
                                }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    }

    fn_710007c144(&file);
    if (generate) {
        Open_l13b0e0(&file, &path, CRntString("wt"));
        fn_710007c610(&file, fn_710007c1a4(&file));
        for (const UnkTunableLine& written : lines)
            CRntFile_WriteElements(&file, written.CStr(), written.Length(), 1);
        CRntFile_WriteElements(&file, "", 1, 1);
        fn_710007c388(&file, &path);
        fn_710007c144(&file);
    }
    return true;
}

// Reads the tunables from their file (g_unk_710b372708).
bool fn_710013b0e0(UnkTunableRegistry* self, bool generate) {
    return ReadTunables_l13b0e0(self, g_unk_710b372708, generate);
}
