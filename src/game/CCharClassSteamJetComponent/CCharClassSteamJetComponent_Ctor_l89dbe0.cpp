// CCharClassSteamJetComponent's unit (tools/tu_map.py): a constructor: the object cleared, the base
// constructor fn_71011acd10, the vtable and seven empty file-path string ids, built with the flag at
// +0x58 raised.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkCharClassComponent_71011acd10.h"
#include "types.h"

using base::global::CFilePathStrId;

extern void* g_unk_7101a7cc60[];

struct UnkTriggerDef_l89dbe0 : UnkCharClassComponent_71011acd10 {
    bool field_0x58 = true;
};

struct UnkDamageTriggerDef_l89dbe0 : UnkTriggerDef_l89dbe0 {
    UnkDamageTriggerDef_l89dbe0() : UnkTriggerDef_l89dbe0() {}
};

struct UnkSteamJetDef_l89dbe0 : UnkDamageTriggerDef_l89dbe0 {
    CFilePathStrId path_a;  // 0x60
    CFilePathStrId path_b;
    CFilePathStrId path_c;
    CFilePathStrId path_d;
    CFilePathStrId path_e;
    CFilePathStrId path_f;
    CFilePathStrId path_g;
};
static_assert(__builtin_offsetof(UnkSteamJetDef_l89dbe0, path_a) == 0x60, "layout");

void fn_710089dbe0(UnkSteamJetDef_l89dbe0* self) {
    new (static_cast<UnkDamageTriggerDef_l89dbe0*>(self)) UnkDamageTriggerDef_l89dbe0();
    self->vtable = g_unk_7101a7cc60 + 2;
    new (&self->path_a) CFilePathStrId();
    new (&self->path_b) CFilePathStrId();
    new (&self->path_c) CFilePathStrId();
    new (&self->path_d) CFilePathStrId();
    new (&self->path_e) CFilePathStrId();
    new (&self->path_f) CFilePathStrId();
    new (&self->path_g) CFilePathStrId();
    self->field_0x58 = false;
}
