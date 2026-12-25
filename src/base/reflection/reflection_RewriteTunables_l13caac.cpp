// Unit 112 (the tunables' registry): reads a tunables file and writes its lines out again, each `key=value` pair
// whose tunable field is found as "key = <the field's current value>". Returns whether the file could be read.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkFileReader.h"
#include "base/UnkHashStream.h"
#include "base/UnkStrPair.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU112.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "game/UnkTunableFieldHandle.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;

bool ReadRntFileLine(base::global::CRntFile* file, char* buffer, u32 size);
void CRntString_Trim(CRntString* self);
UnkTunableLine fn_710013ab54(UnkTunableFieldHandle* field, const UnkReflTypedPtr* obj);

extern const char g_unk_71015abdba[] __attribute__((visibility("hidden")));  // the line end

// Constructs a file and destroys it at the end of the scope.
struct FileScope_l13caac {
    CRntFile* file;

    explicit FileScope_l13caac(CRntFile* f) : file(f) { fn_710007be8c(file, 0x16, nullptr); }
    ~FileScope_l13caac() { fn_710007c0e4(file); }
};

static inline bool Open_l13caac(CRntFile* file, const UnkStrPair_0x10* path, const CRntString& mode) {
    return fn_710007c1ac(reinterpret_cast<UnkFileReader*>(file), path, &mode);
}

static inline CClass* ClassOf_l13caac(const void* object) {
    return const_cast<CClass*>(reinterpret_cast<const ReflectedObject*>(object)->refl_GetDynamicClass());
}

static inline UnkReflTypedPtr Typed_l13caac(char* type, void* object) {
    UnkReflTypedPtr p;
    p.type = fn_710009dcd8(type, object);
    p.ptr = object;
    return p;
}

static inline u64 HashOf_l13caac(const UnkTunableLine& s) {
    const char* text = s.CStr();
    return StringCrc64(text, strlen(text));
}

// The class's field under the hash, or null.
inline CVariable* FindField_l13caac(CClass* cls, const u64& key) {
    CVariable* field = cls->m_fields.Find(key);
    return field == cls->m_fields.End() ? nullptr : field;
}

static inline CRntString Concat_l13caac(const CRntString& a, const CRntString& b) {
    return CRntString_Concat(&a, &b);
}

// `length` characters of the line from `start` on.
static inline UnkTunableLine Mid_l13caac(const UnkTunableLine& line, u32 start, u32 length) {
    return UnkTunableLine(line.Data() + start, length);
}

// Looks up the tunable a header names: prefix, then `middle`, then the name.
static inline UnkTunableObject* FindTunable_l13caac(UnkTunableRegistry* self, const UnkTunableLine& prefix,
                                                    const char* middle, const UnkTunableLine& name, bool qualified) {
    return FindTunableObjectByName(self, Concat_l13caac(CRntString_ConcatCString(prefix.Str(), middle), *name.Str()).data,
                                   qualified);
}

bool fn_710013caac(UnkTunableRegistry* self, const UnkStrPair_0x10* path) {
    CRntFile in;
    const FileScope_l13caac in_scope(&in);
    if (!Open_l13caac(&in, path, CRntString("rb")))
        return false;

    CRntFile out;
    const FileScope_l13caac out_scope(&out);
    char buffer[0x100];
    UnkTunableLine line;
    UnkTunableObject* tunable = nullptr;
    while (in.position < in.size) {
        if (ReadRntFileLine(&in, buffer, sizeof(buffer))) {
            CRntString_AssignCString(line.Str(), buffer);
            CRntString_Trim(line.Str());
            if (line.Length() != 0 && line.Data()[0] != ';') {
                const s32 open = CRntString_FindChar(line.Str(), '[', 0);
                if (open != -1) {
                    // A header: the tunable the following pairs belong to.
                    const s32 close = CRntString_FindChar(line.Str(), ']', 0);
                    if (close == -1) {
                        fn_710007c144(&in);
                        fn_710007c144(&out);
                        return false;
                    }
                    const u32 start = open + 1;
                    UnkTunableLine name = Mid_l13caac(line, start, close - start);
                    CRntString_Trim(name.Str());
                    const s32 bar = CRntString_FindChar(name.Str(), '|', 0);
                    UnkTunableLine prefix(g_empty_text);
                    if (bar >= 0) {
                        const u32 length = bar + 1;
                        prefix = Mid_l13caac(name, 0, length);
                        name = Mid_l13caac(name, length, name.Length() - length);
                    }
                    tunable = FindTunable_l13caac(self, prefix, g_empty_text, name, bar >= 0);
                    if (!tunable)
                        tunable = FindTunable_l13caac(self, prefix, "CTunable", name, bar >= 0);
                    if (!tunable)
                        tunable = FindTunable_l13caac(self, prefix, "CTunableCharClass", name, bar >= 0);
                } else {
                    const s32 equals = CRntString_FindChar(line.Str(), '=', 0);
                    if (equals != -1) {
                        UnkTunableLine key(line.Data(), equals);
                        CRntString_Trim(key.Str());
                        UnkTunableLine written(key);
                        if (tunable) {
                            // Walks the dotted members down to the last name.
                            void* object = tunable;
                            char* type = fn_710009dcd8(reinterpret_cast<char*>(ClassOf_l13caac(tunable)), object);
                            UnkReflTypedPtr owner;
                            owner.type = type;
                            owner.ptr = object;
                            s32 dot = CRntString_FindChar(key.Str(), '.', 0);
                            while (dot >= 0) {
                                UnkTunableLine member(key.Data(), dot);
                                const u64 hash = HashOf_l13caac(member);
                                // The original searches the tunable's own class at every step.
                                CVariable* field = FindField_l13caac(ClassOf_l13caac(tunable), hash);
                                if (!field)
                                    break;
                                const UnkReflTypedPtr outer = Typed_l13caac(type, object);
                                owner = GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), &outer);
                                type = owner.type;
                                object = owner.ptr;
                                const u32 after = dot + 1;
                                key = Mid_l13caac(key, after, key.Length() - after);
                                dot = CRntString_FindChar(key.Str(), '.', 0);
                            }
                            if (type && fn_710009d50c(ClassOf_l13caac(type), fn_7100096100())) {
                                CClass* cls = reinterpret_cast<CClass*>(type);
                                CVariable* field = FindField_l13caac(cls, HashOf_l13caac(key));
                                // Tried again with each type's prefix.
                                for (u64 i = 0; i < 5 && !field; ++i) {
                                    const char prefix[2] = {"bifsv"[i], '\0'};
                                    const CRntString name = CRntString_ConcatCStringFirst(prefix, key.Str());
                                    u64 hash;
                                    fn_7100066630(&hash, &name);
                                    field = FindField_l13caac(cls, hash);
                                }
                                if (field) {
                                    const UnkTunableLine value =
                                        fn_710013ab54(reinterpret_cast<UnkTunableFieldHandle*>(field), &owner);
                                    line = Concat_l13caac(CRntString_ConcatCString(written.Str(), " = "), *value.Str());
                                }
                            }
                        }
                    }
                }
            }
            CRntString_AppendCString(line.Str(), g_unk_71015abdba);
            CRntFile_WriteElements(&out, line.CStr(), line.Length(), 1);
        }
    }
    // The original closes the input twice when all was read, and leaves `out` to its destructor.
    fn_710007c144(&in);
    fn_710007c144(&in);
    return true;
}
