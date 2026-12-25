// msapi::res::CProgramResource's unit: brings a loaded program resource to life once: numbers its uniforms by
// their ids, creates each program from its shaders, looks its uniforms, samplers and blocks up by name and fills
// the table of variants.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "game/UnkTU180.h"
#include "types.h"

struct UnkCache;
struct UnkGfxShader_b0233;
struct UnkGfxProgram_b0233d4;
struct UnkUnit181Cache;

void fn_71001b05f4(UnkCache* self, void* p, void* q);
void fn_710015c9b0(UnkGfxShader_b0233** out, u32 stage, const void* code, u32 size);  // creates a shader
void fn_710015d760(UnkGfxProgram_b0233d4** out, UnkGfxShader_b0233* a, UnkGfxShader_b0233* b, UnkGfxShader_b0233* c);
void fn_710015e5a0(UnkUnit181Cache* self, u32 slot, const void* key, u32* out);

// Something a program reads by name.
struct UnkProgramName_l1b0050 {
    const char* name;
    s32 id;  // 0x8
};

struct UnkShaderCode_l1b0050 {
    u32 size;
    const void* data;  // 0x8
};

struct UnkProgramCode_l1b0050 {
    UnkShaderCode_l1b0050 stage_2;
    UnkShaderCode_l1b0050 stage_0;  // 0x10
    UnkShaderCode_l1b0050 stage_1;  // 0x20
};

struct UnkVariantCode_l1b0050 {
    u32 mask;
    u32 value;
    UnkProgramCode_l1b0050* program;  // 0x8
};

template <class T>
struct UnkLink_l1b0050 {
    T* object;
    UnkLink_l1b0050* next;
};

struct UnkProgramSource_l1b0050 {
    u8 pad_0x0[0x8];
    UnkLink_l1b0050<UnkProgramCode_l1b0050>* programs;  // 0x8
    UnkLink_l1b0050<UnkVariantCode_l1b0050>* variants;  // 0x10
    UnkProgramCode_l1b0050* default_program;            // 0x18
    UnkLink_l1b0050<UnkProgramName_l1b0050>* names_2;   // 0x20
    UnkLink_l1b0050<UnkProgramName_l1b0050>* names_0;   // 0x28
    UnkLink_l1b0050<UnkProgramName_l1b0050>* names_1;   // 0x30
    UnkLink_l1b0050<UnkProgramName_l1b0050>* blocks;    // 0x38
};

struct UnkProgramEntry_l1b0050 {
    UnkGfxProgram_b0233d4* program = nullptr;
    UnkGfxShader_b0233* shader_2 = nullptr;
    UnkGfxShader_b0233* shader_0 = nullptr;
    UnkGfxShader_b0233* shader_1 = nullptr;
    u64* locations_2 = nullptr;  // 0x20
    u64* locations_0 = nullptr;
    u64* locations_1 = nullptr;

    static void* operator new[](decltype(sizeof(0)) size, u32 flags) { return AllocateArray(size, flags); }
};
static_assert(sizeof(UnkProgramEntry_l1b0050) == 0x38, "layout");

struct UnkProgramVariant_l1b0050 {
    u32 mask = 0;
    u32 key = 0;
    u32 program = 0;

    static void* operator new[](decltype(sizeof(0)) size, u32 flags) { return AllocateArray(size, flags); }
};

struct UnkProgramResource_l1b0050 {
    u8 pad_0x0[0xc];
    bool active;                       // 0xc
    UnkProgramSource_l1b0050* source;  // 0x10
    s32 index_2[0x181];                // 0x18
    s32 index_0[0x181];                // 0x61c
    s32 index_1[0x181];                // 0xc20
    u8 pad_0x1224[0x4c];
    u32 entry_count;  // 0x1270
    u32 count_2;
    u32 count_0;
    u32 count_1;
    u32 variant_count;  // 0x1280
    u32 default_entry;
    UnkProgramEntry_l1b0050* entries;     // 0x1288
    UnkProgramVariant_l1b0050* variants;  // 0x1290
};
static_assert(__builtin_offsetof(UnkProgramResource_l1b0050, entry_count) == 0x1270, "layout");
static_assert(__builtin_offsetof(UnkProgramResource_l1b0050, variants) == 0x1290, "layout");

// Ids come in two ranges; the second starts at 0x2cd and follows the first in the index arrays.
static inline s32 IdToIndex_l1b0050(s32 id) {
    return static_cast<u32>(id) < 0x11b ? id : id - 0x2cd;
}

static inline UnkUniformTables* Tables_l1b0050(UnkGfxProgram_b0233d4* program) {
    return reinterpret_cast<UnkUniformTables*>(program);
}

void fn_71001b0050(UnkProgramResource_l1b0050* self, void*) {
    if (!self->source || self->active)
        return;
    fn_71001b05f4(reinterpret_cast<UnkCache*>(self), nullptr, self->source);

    memset(self->index_2, 0xff, sizeof(self->index_2));
    self->count_2 = 0;
    memset(self->index_0, 0xff, sizeof(self->index_0));
    self->count_0 = 0;
    memset(self->index_1, 0xff, sizeof(self->index_1));
    self->count_1 = 0;
    for (auto* link = self->source->names_2; link;) {
        const s32 index = IdToIndex_l1b0050(link->object->id);
        link = link->next;
        self->index_2[index] = self->count_2++;
    }
    for (auto* link = self->source->names_0; link;) {
        const s32 index = IdToIndex_l1b0050(link->object->id);
        link = link->next;
        self->index_0[index] = self->count_0++;
    }
    for (auto* link = self->source->names_1; link;) {
        const s32 index = IdToIndex_l1b0050(link->object->id);
        link = link->next;
        self->index_1[index] = self->count_1++;
    }

    for (auto* link = self->source->programs; link;) {
        link = link->next;
        ++self->entry_count;
    }
    self->entries = new (0x2f) UnkProgramEntry_l1b0050[self->entry_count];
    u32 i = 0;
    for (auto* link = self->source->programs; link; ++i) {
        const UnkProgramCode_l1b0050* code = link->object;
        link = link->next;
        if (code->stage_2.data)
            fn_710015c9b0(&self->entries[i].shader_2, 2, code->stage_2.data, code->stage_2.size);
        if (code->stage_0.data)
            fn_710015c9b0(&self->entries[i].shader_0, 0, code->stage_0.data, code->stage_0.size);
        if (code->stage_1.data)
            fn_710015c9b0(&self->entries[i].shader_1, 1, code->stage_1.data, code->stage_1.size);
        fn_710015d760(&self->entries[i].program, self->entries[i].shader_2, self->entries[i].shader_0,
                      self->entries[i].shader_1);

        self->entries[i].locations_2 =
            static_cast<u64*>(AllocateArray(static_cast<u64>(self->count_2) * sizeof(u64), 0x2f));
        for (u32 j = 0; j < self->count_2; ++j)
            self->entries[i].locations_2[j] = 0;
        u32 index = 0;
        for (auto* names = self->source->names_2; names; ++index) {
            const UnkProgramName_l1b0050* name = names->object;
            names = names->next;
            u64 location;
            FindUniformLocationByName(Tables_l1b0050(self->entries[i].program), 2, &location, name->name);
            self->entries[i].locations_2[index] = location;
        }

        self->entries[i].locations_0 =
            static_cast<u64*>(AllocateArray(static_cast<u64>(self->count_0) * sizeof(u64), 0x2f));
        for (u32 j = 0; j < self->count_0; ++j)
            self->entries[i].locations_0[j] = 0;
        index = 0;
        for (auto* names = self->source->names_0; names; ++index) {
            const UnkProgramName_l1b0050* name = names->object;
            names = names->next;
            u64 location;
            FindUniformLocationByName(Tables_l1b0050(self->entries[i].program), 0, &location, name->name);
            self->entries[i].locations_0[index] = location;
        }

        self->entries[i].locations_1 =
            static_cast<u64*>(AllocateArray(static_cast<u64>(self->count_1) * sizeof(u64), 0x2e));
        for (u32 j = 0; j < self->count_1; ++j)
            self->entries[i].locations_1[j] = 0;
        index = 0;
        for (auto* names = self->source->names_1; names; ++index) {
            const UnkProgramName_l1b0050* name = names->object;
            names = names->next;
            u64 location;
            FindUniformLocationByName(Tables_l1b0050(self->entries[i].program), 1, &location, name->name);
            self->entries[i].locations_1[index] = location;
        }

        for (auto* blocks = self->source->blocks; blocks;) {
            const UnkProgramName_l1b0050* block = blocks->object;
            blocks = blocks->next;
            u32 handle;
            fn_710015e5a0(reinterpret_cast<UnkUnit181Cache*>(self->entries[i].program), block->id, block->name,
                          &handle);
        }
        if (code == self->source->default_program)
            self->default_entry = i;
    }

    for (auto* link = self->source->variants; link;) {
        link = link->next;
        ++self->variant_count;
    }
    self->variants = new (0x2f) UnkProgramVariant_l1b0050[self->variant_count];
    u64 v = 0;
    for (auto* link = self->source->variants; link; ++v) {
        const UnkVariantCode_l1b0050* variant = link->object;
        link = link->next;
        u32 program = 0;
        for (auto* programs = self->source->programs; programs; programs = programs->next) {
            if (variant->program == programs->object)
                break;
            ++program;
        }
        self->variants[v].mask = variant->mask;
        self->variants[v].key = variant->value & variant->mask;
        self->variants[v].program = program;
    }
    self->active = true;
}
