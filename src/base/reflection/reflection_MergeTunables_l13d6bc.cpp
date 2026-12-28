// Unit 112 (the tunables' registry): merges a table of tunable values into the text of the tunables file: rewrites
// the values of the lines it has, adds the rest at the end of their sections and the sections that are missing at
// the end. Returns whether the file could be read.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkFileReader.h"
#include "base/UnkHashStream.h"
#include "base/UnkNoArg.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/UnkTunableLine.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunableManager.h"
#include "base/tunable/UnkTunableRecords.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "game/UnkTunableMenuTable.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkTunableWriteList_l13d35c;
void WriteGroupedIdValueLinesToFile(UnkNoArg, UnkTunableWriteList_l13d35c* list, CRntFile* file);
bool ReadRntFileLine(base::global::CRntFile* file, char* buffer, u32 size);
void CRntString_Trim(CRntString* self);
UnkTunableRecord* fn_7100133380(UnkTunableRecords* self, const CStrId* name);
bool fn_7100133464(UnkTunableRecords* self, const CStrId* name);

struct UnkClone_fn_7100133714;  // finds a section's values
extern template void* base::refl_KeyedFind<UnkClone_fn_7100133714, 0x0, 0x28>(char*, const base::UnkStrIdMember*);
struct UnkClone_fn_7100133a18;  // removes a section
void* fn_7100133780(char*, void*);
template <> struct base::UnkKeyedFoundTraits<UnkClone_fn_7100133a18> {
    static void found(char* s, void* v) { fn_7100133780(s, v); }
};
extern template void base::refl_KeyedFindThen<UnkClone_fn_7100133a18, 0, 0x28>(char*, const base::UnkStrIdMember*);

extern CStrId g_unk_710b3726f8[2] __attribute__((visibility("hidden")));  // the line end and the separator line
extern UnkStrIdPathPair g_unk_710b372718 __attribute__((visibility("hidden")));  // the file

// A copy of the file's id and path.
struct UnkTunablesPath_l13d6bc {
    UnkStrPair_0x10 pair;

    explicit UnkTunablesPath_l13d6bc(const UnkStrIdPathPair& other) {
        fn_710008d830(reinterpret_cast<UnkStrIdPathPair*>(&pair), &other);
    }
    ~UnkTunablesPath_l13d6bc() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&pair)); }
};

static inline bool Open_l13d6bc(CRntFile* file, const UnkTunablesPath_l13d6bc& path, const CRntString& mode) {
    return fn_710007c1ac(reinterpret_cast<UnkFileReader*>(file), &path.pair, &mode);
}

static inline CRntString Concat_l13d6bc(const CRntString& a, const CRntString& b) {
    return CRntString_Concat(&a, &b);
}

static inline void Write_l13d6bc(CRntFile* file, const CRntString& s) {
    CRntFile_WriteElements(file, s.data ? s.data : g_empty_text, s.length, 1);
}

// Writes an id's text, counting the read.
static inline void WriteId_l13d6bc(CRntFile* file, const CStrId& id) {
    StringPoolEntry* d = id.data;
    ++d->reads;
    Write_l13d6bc(file, d->String());
}

// Appends an id's text, counting the read.
static inline void AppendId_l13d6bc(CRntString* line, const CStrId& id) {
    StringPoolEntry* d = id.data;
    ++d->reads;
    CRntString_Append(line, &d->String());
}

static inline void WriteValues_l13d6bc(UnkTunableRecords* values, CRntFile* file) {
    WriteGroupedIdValueLinesToFile(UnkNoArg(), reinterpret_cast<UnkTunableWriteList_l13d35c*>(values), file);
}

static inline UnkTunableRecords* FindSection_l13d6bc(UnkTunableMenuTable* table, const CRntString& name) {
    CStrId id(name, true);
    return static_cast<UnkTunableRecords*>(base::refl_KeyedFind<UnkClone_fn_7100133714, 0x0, 0x28>(
        reinterpret_cast<char*>(table), reinterpret_cast<const base::UnkStrIdMember*>(&id)));
}

static inline void RemoveSection_l13d6bc(UnkTunableMenuTable* table, const CRntString& name) {
    CStrId id(name, true);
    base::refl_KeyedFindThen<UnkClone_fn_7100133a18, 0, 0x28>(reinterpret_cast<char*>(table),
                                                              reinterpret_cast<const base::UnkStrIdMember*>(&id));
}

static inline UnkTunableRecord* FindValue_l13d6bc(UnkTunableRecords* values, const CRntString& name) {
    CStrId id(name, true);
    return fn_7100133380(values, &id);
}

static inline void RemoveValue_l13d6bc(UnkTunableRecords* values, const CRntString& name) {
    CStrId id(name, true);
    fn_7100133464(values, &id);
}

static inline const CStrId& Key_l13d6bc(const UnkTunableMenuIterator& it) {
    return it.kind == 2 ? *it.at.key : it.own.key;
}

bool fn_710013d6bc(base::tunable::CTunableManager* self, UnkTunableMenuTable* table) {
    UnkTunablesPath_l13d6bc path(g_unk_710b372718);
    UnkScopedRntFile in(0x16, nullptr);
    if (!Open_l13d6bc(&in, path, CRntString("rb")))
        return false;

    UnkScopedRntFile out(0x16, nullptr);
    char buffer[0x100];
    UnkTunableLine line;
    UnkTunableLine section;
    const CStrId& line_end = g_unk_710b3726f8[0];
    UnkTunableRecords* values = nullptr;
    u32 blank_lines = 0;
    while (in.position < in.size) {
        if (ReadRntFileLine(&in, buffer, sizeof(buffer))) {
            CRntString_AssignCString(line.Str(), buffer);
            CRntString_Trim(line.Str());
            if (line.Length() == 0) {
                // Held back: a section's new values go before the empty lines that end it.
                ++blank_lines;
            } else {
                bool keep = true;
                const char first = line.Data()[0];
                if (first == '[') {
                    const s32 close = CRntString_FindChar(line.Str(), ']', 0);
                    if (close == -1) {
                        fn_710007c144(&in);
                        fn_710007c144(&out);
                        return false;
                    }
                    if (values) {
                        if (values->count)
                            WriteValues_l13d6bc(values, &out);
                        RemoveSection_l13d6bc(table, *section.Str());
                    }
                    for (; blank_lines != 0; --blank_lines)
                        WriteId_l13d6bc(&out, line_end);
                    const u32 length = close - 1;
                    section = UnkTunableLine(line.Data() + 1, length);
                    CRntString_Trim(section.Str());
                    values = FindSection_l13d6bc(table, *section.Str());
                } else if (first == ';') {
                    for (; blank_lines != 0; --blank_lines)
                        WriteId_l13d6bc(&out, line_end);
                } else {
                    for (; blank_lines != 0; --blank_lines)
                        WriteId_l13d6bc(&out, line_end);
                    if (values) {
                        const s32 equals = CRntString_FindChar(line.Str(), '=', 0);
                        if (equals != -1) {
                            UnkTunableLine name(line.Data(), equals);
                            CRntString_Trim(name.Str());
                            if (UnkTunableRecord* value = FindValue_l13d6bc(values, *name.Str())) {
                                line = Concat_l13d6bc(CRntString_ConcatCString(name.Str(), " = "), *value->line.Str());
                            }
                            RemoveValue_l13d6bc(values, *name.Str());
                        } else {
                            keep = false;
                        }
                    }
                }
                if (keep) {
                    AppendId_l13d6bc(line.Str(), line_end);
                    Write_l13d6bc(&out, *line.Str());
                }
                blank_lines = 0;
            }
        }
    }
    fn_710007c144(&in);
    for (; blank_lines != 0; --blank_lines)
        WriteId_l13d6bc(&out, line_end);
    for (UnkTunableMenuIterator it = table->begin(), end = table->end(); it != end; ++it) {
        CRntString header("\r\n[");
        const CStrId& key = Key_l13d6bc(it);
        ++key.data->reads;
        CRntString_Append(&header, &key.data->String());
        CRntString_AppendCString(&header, "]\r\n");
        Write_l13d6bc(&out, header);
        WriteValues_l13d6bc(reinterpret_cast<UnkTunableRecords*>(&*it), &out);
    }
    return true;
}
