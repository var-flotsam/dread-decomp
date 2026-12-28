// Constructor of a component: runs the base constructor, then sets its defaults (ids of -1,
// embedded objects with their vtables, empty records, a count of 0x13 and an allocator) and finishes
// with the vtable's slot at +0x18 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game/behaviortree/CEmmyStateAction.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

struct UnkEmmySearchingAction_b0068;
struct WeakHandle;

struct UnkComponent_710051d360 {
    void** vtable;
    u8 pad_0x8[0x28];
    u64 field_0x30;
    u64 field_0x38;
    void** field_0x40;
    void* field_0x48;
    void (*field_0x50)();
    WeakHandle* field_0x58;
    u32 field_0x60;
    bool field_0x64;
    u8 pad_0x65[3];
    u8 field_0x68[0x12a88];
    bool field_0x12af0;
    bool field_0x12af1;
    bool field_0x12af2;
    void** field_0x12af8;
    void** field_0x12b00;
    u32 field_0x12b08;
    void* field_0x12b10;
    void* field_0x12b18;
    void* field_0x12b20;
    u32 field_0x12b28;
    u8 pad_0x12b2c[4];
    s32 field_0x12b30;
    bool field_0x12b34;
    bool field_0x12b35;
    bool field_0x12b36;
    u64 field_0x12b38;
    UnkEmmySearchingAction_b0068* field_0x12b40;
    void (*field_0x12b48)(UnkEmmySearchingAction_b0068*, s32, s32);
};
static_assert(__builtin_offsetof(UnkComponent_710051d360, field_0x12b48) == 0x12b48, "layout");

void* fn_7100083990_alloc();

void fn_710051d360(UnkComponent_710051d360* self) {
    fn_710051dab0(self);
    self->vtable = g_unk_7101a47e90 + 2;
    self->field_0x30 = ~0ull;
    self->field_0x38 = ~0ull;
    self->field_0x40 = g_unk_7101a22d48 + 2;
    self->field_0x48 = nullptr;
    self->field_0x50 = nullptr;
    self->field_0x58 = nullptr;
    self->field_0x60 = 0;
    self->field_0x64 = false;
    fn_71002acfe4(self->field_0x68);
    self->field_0x12af0 = false;
    self->field_0x12af1 = false;
    self->field_0x12af2 = false;
    self->field_0x12af8 = g_unk_7101a47f48 + 2;
    self->field_0x12b00 = g_unk_7101a47f88 + 2;
    self->field_0x12b08 = 0;
    self->field_0x12b10 = nullptr;
    self->field_0x12b18 = nullptr;
    void* alloc = fn_7100083990_alloc();
    self->field_0x12b28 = 0x13;
    self->field_0x12b34 = true;
    self->field_0x12b35 = false;
    self->field_0x12b20 = alloc;
    self->field_0x12b30 = 0;
    self->field_0x12b36 = false;
    self->field_0x12b38 = ~0ull;
    self->field_0x12b40 = nullptr;
    self->field_0x12b48 = nullptr;
    reinterpret_cast<void (*)(UnkComponent_710051d360*)>(self->vtable[3])(self);
}
