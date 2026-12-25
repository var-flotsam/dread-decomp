// navmesh::CDynamicSmartLinkRules's unit: reads the set's file. Deletes the old rules, reads the flag byte and
// kinds text, then creates each rule by class name, names it and lets it read its data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU56.h"
#include "game/UnkTU83.h"
#include "game/navmesh/CDynamicSmartLinkRules.h"
#include "reflected/navmesh/CDynamicSmartLinkRule.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

extern template navmesh::CDynamicSmartLinkRule*&
base::global::CRntVector<navmesh::CDynamicSmartLinkRule*>::GrowAt(u32);

// A registered class's descriptor as the factory reads it: the object's size and its in-place constructor.
struct UnkRuleType_l26ce78 {
    u8 pad_0x0[0x18];
    u64 size;  // 0x18
    u8 pad_0x20[0x8];
    void (*construct)(void* object);  // 0x28
};

// A rule as this reader uses it: its name, its set, and its own read at slot 0x48.
struct UnkRuleView_l26ce78 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Read(base::global::CRntFile* file);  // 0x48
    u8 pad_0x8[0x8];
    CStrId name;  // 0x10
    void* set;    // 0x18
};

// The set's members (the reflected class leaves them as padding).
struct UnkRuleSet_l26ce78 {
    u8 pad_0x0[0x8];
    u8 path[0x50];  // 0x8
    CStrId name;    // 0x58
    u8 field_0x60;
    u8 pad_0x61[3];
    u32 kinds;  // 0x64
    base::global::CRntVector<navmesh::CDynamicSmartLinkRule*> rules;  // 0x68
};

// The id and path pair built from a file name, destroyed out of line.
struct UnkScopedPair_l26ce78 : UnkStrPair_0x10 {
    ~UnkScopedPair_l26ce78() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

bool fn_710026ce78(UnkRuleSet_l26ce78* self) {
    {
        UnkPathPairTemp_b45a1 pair = fn_710001ab24(self->path);
        base::global::StringPoolEntry* entry = static_cast<base::global::StringPoolEntry*>(pair.path);
        ++entry->reads;
        self->name.ReleaseAndTake(CStrId(entry->String(), true));
    }
    UnkScopedRntFile file(4, nullptr);
    bool opened;
    {
        UnkScopedPair_l26ce78 pair;
        fn_710008d680(&pair, self->name.Text());
        CRntString mode("rb");
        opened = fn_710007c1ac(reinterpret_cast<UnkFileReader*>(&file), &pair, &mode);
    }
    if (!opened)
        return false;
    CRntFile_Seek(&file, 8, 0);
    for (u32 i = 0; i < self->rules.count; ++i) {
        if (self->rules.GrowAt(i)) {
            delete self->rules.GrowAt(i);
            self->rules.GrowAt(i) = nullptr;
        }
    }
    self->rules.count = 0;
    CRntFile_Read(&file, &self->field_0x60, 1, 1);
    char text[0x200];
    fn_710007ca94(&file, text);
    self->kinds = fn_710026d2e4(text);
    s32 count;
    CRntFile_Read(&file, &count, 4, 1);
    for (s32 i = 0; i < count; ++i) {
        const char* rule_name;
        const char* class_name;
        CRntFile_ReadCString(&file, &rule_name);
        CRntFile_ReadCString(&file, &class_name);
        const UnkRuleType_l26ce78* type;
        {
            // Looks up the reflected type by its name's 64-bit id.
            UnkVersionRegistry* registry = g_unk_7101d4c8d0;
            u64 id = StringCrc64(class_name, __builtin_strlen(class_name));
            type = reinterpret_cast<const UnkRuleType_l26ce78*>(fn_71000a5118(registry, &id));
        }
        if (!type)
            continue;
        UnkRuleView_l26ce78* rule = nullptr;
        if (fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(type),
                          navmesh::CDynamicSmartLinkRule::refl_GetClass()) &&
            type->construct) {
            void* object = GetDefaultAllocator()->Allocate(type->size, 8, 4);
            if (object)
                type->construct(object);
            rule = static_cast<UnkRuleView_l26ce78*>(object);
        }
        {
            CStrId id(rule_name, true);
            rule->name = id;
        }
        rule->set = self;
        self->rules.PushBack(reinterpret_cast<navmesh::CDynamicSmartLinkRule*>(rule));
        rule->Read(&file);
    }
    return true;
}
