// Unit 2615 (the dialogs with ADAM, src/game/UnkAdamDialog.cpp): the dialog's update. Once a page is done, the
// next queued one opens (its text joins the mission log's entry and the speaker's name is set), or the dialog
// target closes and the music comes back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMissionLogTarget_ovb0079.h"
#include "game/UnkTU57.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkDlgId_ovb0069;
struct UnkMissionLog_b2de48;
struct UnkStateOwner;

void fn_7100b01c08(void* self, const UnkDlgId_ovb0069* text);
void fn_7100b02384(UnkMissionLogTarget_ovb0079* self);
UnkMissionLog_b2de48* CIngameMenu_GetOrCreateMissionMenu(UnkStateOwner* self);

struct UnkWordPair_fb89b4 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkAdamDialog;
bool fn_7100fb85cc(UnkAdamDialog* self, f32 volume, f32 fade, const CStrId& key, void* arg2, const char* voice,
                   bool stop, bool lower, const char* text, const UnkWordPair_fb89b4& pair);

// What the dialog calls when it closes: an object and a function.
struct UnkDialogCallback_lfb8b60 {
    void* object;
    void (*fn)(void*);

    UnkDialogCallback_lfb8b60(const UnkDialogCallback_lfb8b60& other) : object(other.object), fn(other.fn) {}
};

struct UnkDialog_lfb8b60 {
    CStrId key;                  // 0x0
    base::snd::SoundHandle voice;  // 0x8
    UnkDialogCallback_lfb8b60 on_close;  // 0x18
    CRntString text;              // 0x28
    f32 timer;                    // 0x58
    f32 interval;                 // 0x5c
    CRntVector<base::UnkStrIdMember> queue;  // 0x60
    f32 time;         // 0x88
    f32 music_level;  // 0x8c
    f32 volume;       // 0x90
    f32 fade;         // 0x94
    bool lower;       // 0x98
    bool done;        // 0x99
};
static_assert(__builtin_offsetof(UnkDialog_lfb8b60, done) == 0x99, "layout");

struct UnkDialogHolder_lfb8b60 {
    u8 pad_0x0[0x10];
    UnkMissionLogTarget_ovb0079* target;
};

// The game manager's message callbacks and dialog target.
struct UnkDialogManager_lfb8b60 {
    u8 pad_0x0[0x2128];
    u8 callbacks[0x138];              // 0x2128
    UnkDialogHolder_lfb8b60* holder;  // 0x2260
};

// Appends the id to the list, which takes it over.
static inline void PushBack(base::UnkStrIdVec& ids, CStrId&& id) {
    u32 count = ids.count;
    u32 capacity = ids.capacity;
    if (capacity <= count && ids.step != 0)
        capacity = (count / ids.step + 1) * ids.step;
    if ((s32)count >= (s32)capacity)
        for (;;) {
        }
    ids.Reserve(capacity);
    CStrId::MoveConstruct(&ids.data[ids.count], id);
    ++ids.count;
}

// A message of the mission log (UnkMlogMessage_b42a1): kind 1 collects the texts of a dialog.
struct UnkMissionLogEntry_lfb8b60 {
    u32 kind;
    CStrId text;
    base::UnkStrIdVec args;  // 0x10
};
static_assert(sizeof(UnkMissionLogEntry_lfb8b60) == 0x38, "layout");

struct UnkMissionLog_lfb8b60 {
    u8 pad_0x0[0x230];
    void* field_0x230;
    u8 pad_0x238[0x10];
    CRntVector<UnkMissionLogEntry_lfb8b60> entries;  // 0x248

    UnkMissionLogEntry_lfb8b60& LastEntry() { return entries.end()[-1]; }
};

static inline UnkDialogManager_lfb8b60* DialogManager() {
    return reinterpret_cast<UnkDialogManager_lfb8b60*>(g_unk_7101d47310);
}

static inline UnkMissionLogTarget_ovb0079* DialogTarget() {
    UnkDialogHolder_lfb8b60* holder = DialogManager()->holder;
    return holder ? holder->target : nullptr;
}

static inline UnkMissionLog_lfb8b60* MissionLog() {
    return reinterpret_cast<UnkMissionLog_lfb8b60*>(CIngameMenu_GetOrCreateMissionMenu(
        reinterpret_cast<UnkStateOwner*>(fn_7100deac84(g_unk_7101d47310))));
}

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// Whether the id's text contains `part` (never for the empty id).
static inline bool Contains(const CStrId& id, const char* part) {
    ++id.data->reads;
    return id.data != &g_string_pool->empty && CRntString_Contains(&id.data->string, part);
}

static inline const CRntString& StringOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

// Whether two strings are equal, by their hashes.
static inline bool SameText(const CRntString& a, const CRntString& b) { return a.key == b.key; }

// Drops the first id of the queue and moves the others down.
static inline void PopFront(CRntVector<base::UnkStrIdMember>& ids) {
    if (ids.count == 0)
        return;
    ids.data[0].~UnkStrIdMemberOf();
    for (u32 i = 0; i < ids.count - 1; ++i) {
        new (ids.begin() + i) base::UnkStrIdMember(static_cast<base::UnkStrIdMember&&>(*(ids.begin() + i + 1)));
        (ids.begin() + i + 1)->~UnkStrIdMemberOf();
    }
    ids.count = ids.count - 1;
}

static inline void SetSpeaker(UnkMissionLogTarget_ovb0079* target, const char* name) {
    CStrId id(name, true);
    fn_7100b01c08(target, reinterpret_cast<const UnkDlgId_ovb0069*>(&id));
}

// Plays the page's voice and opens it, stopping the one still playing.
static inline void OpenPage(UnkDialog_lfb8b60* self, f32 volume, f32 fade, const CStrId& key, CStrId* event,
                            bool lower, const char* text, UnkDialogCallback_lfb8b60 on_close) {
    fn_7100fb85cc(reinterpret_cast<UnkAdamDialog*>(self), volume, fade, key, event, g_empty_text, true, lower, text,
                  reinterpret_cast<const UnkWordPair_fb89b4&>(on_close));
}

void fn_7100fb8b60(void* dialog, f32 dt) {
    UnkDialog_lfb8b60* self = static_cast<UnkDialog_lfb8b60*>(dialog);
    self->timer += dt;
    if (self->timer < self->interval)
        return;
    self->timer = 0.0f;
    if (self->done) {
        self->done = false;
        u32 queued = self->queue.count;
        UnkMissionLogTarget_ovb0079* target = DialogTarget();
        if (queued != 0) {
            bool last = false;
            if (target) {
                if (queued > 1) {
                    CStrId event("OnPageClose", true);
                    target->field_0x260.ReleaseAndTake(event);
                } else {
                    CStrId event("OnExit", true);
                    target->field_0x260.ReleaseAndTake(event);
                    last = true;
                }
            }
            self->key = reinterpret_cast<const CStrId&>(*fn_71000ce740(&self->queue, 0));
            PopFront(self->queue);

            if (!Contains(self->key, "_FINAL_")) {
                if (UnkMissionLog_lfb8b60* log = MissionLog()) {
                    UnkMissionLogEntry_lfb8b60& entry = log->LastEntry();
                    if (entry.kind == 1) {
                        CRntString text("#");
                        CRntString_AppendCString(&text, self->key.Text());
                        PushBack(entry.args, CStrId(text.data ? text.data : g_empty_text, true));
                        if (UnkMissionLogTarget_ovb0079* speaker = DialogTarget()) {
                            if (CRntString_Contains(&text, "ADAM")) {
                                SetSpeaker(speaker, "#TERM_CHARACTER_ADAM");
                            } else if (CRntString_Contains(&text, "PROFESSOR")) {
                                bool samus = SameText(text, StringOf(CStrId("#CAPTION_PROFESSOREVENT_PAGE_23", true))) ||
                                             SameText(text, StringOf(CStrId("#CAPTION_PROFESSOREVENT_PAGE_24", true)));
                                if (samus)
                                    SetSpeaker(speaker, "#TERM_CHARACTER_SAMUS");
                                else
                                    SetSpeaker(speaker, "#TERM_CHARACTER_PROFESSOR");
                            }
                        }
                        fn_7100456b7c(DialogManager()->callbacks, reinterpret_cast<const UnkMlogMessage_b42a1*>(&entry));
                        if (last)
                            MissionLog()->field_0x230 = nullptr;
                    }
                }
            }

            CStrId event("OnPageOpen", true);
            OpenPage(self, self->volume, self->fade, self->key, &event, self->lower, self->text.data,
                     self->on_close);
        } else {
            if (target)
                fn_7100b02384(target);
            if (self->music_level >= 0.0f)
                fn_7100fd7af8(MusicManager(), self->music_level, 0.2f);
        }
    }
    self->time += dt;
}
